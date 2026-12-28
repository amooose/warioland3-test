#include "object_updates.hpp"

#include <unordered_map>

namespace wl3::level {

namespace {

// Built as the objects' files' lists are, before main
std::unordered_map<uint32_t, ObjectUpdate> &all()
{
	static std::unordered_map<uint32_t, ObjectUpdate> updates;
	return updates;
}

uint32_t key(uint8_t bank, uint16_t address) { return static_cast<uint32_t>(bank << 16 | address); }

} // namespace

ObjectUpdates::ObjectUpdates(std::initializer_list<ObjectUpdate> updates)
{
	for (const ObjectUpdate &update : updates)
		all().emplace(key(update.bank, update.address), update);
}

const ObjectUpdate *ObjectUpdates::find(uint8_t bank, uint16_t address)
{
	const auto found = all().find(key(bank, address));
	return found == all().end() ? nullptr : &found->second;
}

void ObjectUpdates::for_each(void (*visit)(const ObjectUpdate &update))
{
	for (const auto &[at, update] : all())
		visit(update);
}

} // namespace wl3::level
