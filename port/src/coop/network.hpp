// The connection to the other player: messages over TCP, in order, without
// ever waiting for the network.
#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace wl3::coop {

using Bytes = std::vector<uint8_t>;

// Builds a message: numbers are little-endian
class Writer {
public:
	explicit Writer(uint8_t type)
	{
		bytes_.reserve(64);
		bytes_.push_back(type);
	}
	Writer &u8(unsigned v)
	{
		bytes_.push_back(static_cast<uint8_t>(v));
		return *this;
	}
	Writer &u16(unsigned v) { return u8(v).u8(v >> 8); }
	Writer &u32(uint32_t v) { return u16(v & 0xffff).u16(v >> 16); }
	Writer &raw(const uint8_t *from, size_t size)
	{
		bytes_.insert(bytes_.end(), from, from + size);
		return *this;
	}
	const Bytes &bytes() const { return bytes_; }

private:
	Bytes bytes_;
};

// Reads one. Past its end it gives zeros, and ok() is false: nothing the
// other side sends can make it read anything else.
class Reader {
public:
	explicit Reader(const Bytes &bytes) : bytes_(bytes) {}
	uint8_t u8()
	{
		if (at_ >= bytes_.size()) {
			ok_ = false;
			return 0;
		}
		return bytes_[at_++];
	}
	uint16_t u16()
	{
		const uint8_t low = u8();
		return static_cast<uint16_t>(low | u8() << 8);
	}
	uint32_t u32()
	{
		const uint16_t low = u16();
		return low | static_cast<uint32_t>(u16()) << 16;
	}
	void raw(uint8_t *to, size_t size)
	{
		for (size_t i = 0; i < size; i++)
			to[i] = u8();
	}
	bool ok() const { return ok_; }
	size_t left() const { return bytes_.size() - at_; }

private:
	const Bytes &bytes_;
	size_t at_ = 0;
	bool ok_ = true;
};

class Connection {
public:
	explicit Connection(intptr_t socket, bool connected) : socket_(socket), connected_(connected) {}
	~Connection();
	Connection(const Connection &) = delete;
	Connection &operator=(const Connection &) = delete;

	// Starts connecting; null if there's no such address
	static std::unique_ptr<Connection> to(const std::string &host, int port);

	void send(const Writer &message);
	// Sends and receives what it can; false once it's lost
	bool update();
	bool next(Bytes &message); // the next one received
	bool connected() const { return connected_; }
	// What's still to be sent
	size_t backlog() const { return out_.size() - sent_; }
	void wait(int milliseconds) const; // until there's something to receive

private:
	bool finish_connecting();
	bool send_waiting();
	bool receive_waiting();

	intptr_t socket_;
	bool connected_;
	Bytes out_, in_;
	size_t sent_ = 0, read_ = 0;
};

class Listener {
public:
	static std::unique_ptr<Listener> on(int port); // null if it can't be used
	~Listener();
	Listener(const Listener &) = delete;
	Listener &operator=(const Listener &) = delete;

	std::unique_ptr<Connection> accept(); // null if nobody's there

private:
	explicit Listener(intptr_t socket) : socket_(socket) {}
	intptr_t socket_;
};

} // namespace wl3::coop
