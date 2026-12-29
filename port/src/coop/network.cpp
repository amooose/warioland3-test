#include "network.hpp"

#ifdef _WIN32
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0600
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <cerrno>
#include <fcntl.h>
#include <netdb.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <unistd.h>
#endif

namespace wl3::coop {

namespace {

#ifdef _WIN32
using Handle = SOCKET;
const Handle NONE = INVALID_SOCKET;
constexpr int SEND_FLAGS = 0;

bool start()
{
	static const bool started = [] {
		WSADATA data;
		return WSAStartup(MAKEWORD(2, 2), &data) == 0;
	}();
	return started;
}
void close_socket(Handle s) { closesocket(s); }
bool would_wait()
{
	const int error = WSAGetLastError();
	return error == WSAEWOULDBLOCK || error == WSAEINPROGRESS;
}
void dont_wait(Handle s)
{
	u_long on = 1;
	ioctlsocket(s, FIONBIO, &on);
}
#else
using Handle = int;
constexpr Handle NONE = -1;
constexpr int SEND_FLAGS = MSG_NOSIGNAL;

bool start() { return true; }
void close_socket(Handle s) { close(s); }
bool would_wait() { return errno == EAGAIN || errno == EWOULDBLOCK || errno == EINPROGRESS || errno == EINTR; }
void dont_wait(Handle s) { fcntl(s, F_SETFL, fcntl(s, F_GETFL, 0) | O_NONBLOCK); }
#endif

Handle handle(intptr_t socket) { return static_cast<Handle>(socket); }

void set_option(Handle s, int level, int option)
{
	const int on = 1;
	setsockopt(s, level, option, reinterpret_cast<const char *>(&on), sizeof(on));
}

// A frame's news should leave at once, not wait to be sent with the next
void set_up(Handle s)
{
	dont_wait(s);
	set_option(s, IPPROTO_TCP, TCP_NODELAY);
	set_option(s, SOL_SOCKET, SO_KEEPALIVE);
}

constexpr size_t HEADER = 4; // a message's length
constexpr size_t LONGEST_MESSAGE = 0x40000;

} // namespace

// ---- Connection ----

Connection::~Connection() { close_socket(handle(socket_)); }

std::unique_ptr<Connection> Connection::to(const std::string &host, int port)
{
	if (!start())
		return nullptr;
	addrinfo wanted{}, *found = nullptr;
	wanted.ai_family = AF_INET;
	wanted.ai_socktype = SOCK_STREAM;
	if (getaddrinfo(host.c_str(), std::to_string(port).c_str(), &wanted, &found) != 0 || !found)
		return nullptr;
	const Handle s = socket(found->ai_family, found->ai_socktype, found->ai_protocol);
	bool ok = s != NONE;
	if (ok) {
		set_up(s);
		ok = connect(s, found->ai_addr, static_cast<socklen_t>(found->ai_addrlen)) == 0 || would_wait();
		if (!ok)
			close_socket(s);
	}
	freeaddrinfo(found);
	return ok ? std::make_unique<Connection>(static_cast<intptr_t>(s), false) : nullptr;
}

void Connection::send(const Writer &message)
{
	const Bytes &bytes = message.bytes();
	for (size_t i = 0; i < HEADER; i++)
		out_.push_back(static_cast<uint8_t>(bytes.size() >> (8 * i)));
	out_.insert(out_.end(), bytes.begin(), bytes.end());
}

bool Connection::update()
{
	return (connected_ || finish_connecting()) && (!connected_ || (send_waiting() && receive_waiting()));
}

bool Connection::finish_connecting()
{
	const Handle s = handle(socket_);
	fd_set ready, failed;
	FD_ZERO(&ready);
	FD_ZERO(&failed);
	FD_SET(s, &ready);
	FD_SET(s, &failed);
	timeval now{};
	if (select(static_cast<int>(s) + 1, nullptr, &ready, &failed, &now) <= 0)
		return true; // not yet
	int error = 0;
	socklen_t size = sizeof(error);
	getsockopt(s, SOL_SOCKET, SO_ERROR, reinterpret_cast<char *>(&error), &size);
	connected_ = !error && !FD_ISSET(s, &failed);
	return connected_;
}

bool Connection::send_waiting()
{
	while (sent_ < out_.size()) {
		const auto n = ::send(handle(socket_), reinterpret_cast<const char *>(out_.data() + sent_),
			static_cast<int>(out_.size() - sent_), SEND_FLAGS);
		if (n <= 0)
			return n < 0 && would_wait();
		sent_ += static_cast<size_t>(n);
	}
	out_.clear();
	sent_ = 0;
	return true;
}

bool Connection::receive_waiting()
{
	uint8_t part[0x4000];
	in_.erase(in_.begin(), in_.begin() + static_cast<ptrdiff_t>(read_));
	read_ = 0;
	// (no more than this at once: the rest can wait for the next frame)
	while (in_.size() < 2 * LONGEST_MESSAGE) {
		const auto n = recv(handle(socket_), reinterpret_cast<char *>(part), sizeof(part), 0);
		if (n < 0)
			return would_wait();
		if (n == 0)
			return false;
		in_.insert(in_.end(), part, part + n);
	}
	return true;
}

bool Connection::next(Bytes &message)
{
	if (in_.size() - read_ < HEADER)
		return false;
	size_t size = 0;
	for (size_t i = 0; i < HEADER; i++)
		size |= static_cast<size_t>(in_[read_ + i]) << (8 * i);
	if (!size || size > LONGEST_MESSAGE) { // it isn't the game at the other end
		message.clear();
		read_ = in_.size();
		return true;
	}
	if (in_.size() - read_ - HEADER < size)
		return false;
	const auto from = in_.begin() + static_cast<ptrdiff_t>(read_ + HEADER);
	message.assign(from, from + static_cast<ptrdiff_t>(size));
	read_ += HEADER + size;
	return true;
}

void Connection::wait(int milliseconds) const
{
	const Handle s = handle(socket_);
	fd_set ready;
	FD_ZERO(&ready);
	FD_SET(s, &ready);
	timeval time{milliseconds / 1000, milliseconds % 1000 * 1000};
	select(static_cast<int>(s) + 1, &ready, nullptr, nullptr, &time);
}

// ---- Listener ----

std::unique_ptr<Listener> Listener::on(int port)
{
	if (!start())
		return nullptr;
	const Handle s = socket(AF_INET, SOCK_STREAM, 0);
	if (s == NONE)
		return nullptr;
	// (On Windows the port isn't asked for alone: Apple's service for iPhones
	// has 127.0.0.1:27015, which is no trouble. Another host is still refused.)
#ifndef _WIN32
	set_option(s, SOL_SOCKET, SO_REUSEADDR);
#endif
	dont_wait(s);
	sockaddr_in address{};
	address.sin_family = AF_INET;
	address.sin_addr.s_addr = htonl(INADDR_ANY);
	address.sin_port = htons(static_cast<uint16_t>(port));
	if (bind(s, reinterpret_cast<const sockaddr *>(&address), sizeof(address)) != 0 || listen(s, 2) != 0) {
		close_socket(s);
		return nullptr;
	}
	return std::unique_ptr<Listener>(new Listener(static_cast<intptr_t>(s)));
}

Listener::~Listener() { close_socket(handle(socket_)); }

std::unique_ptr<Connection> Listener::accept()
{
	const Handle s = ::accept(handle(socket_), nullptr, nullptr);
	if (s == NONE)
		return nullptr;
	set_up(s);
	return std::make_unique<Connection>(static_cast<intptr_t>(s), true);
}

} // namespace wl3::coop
