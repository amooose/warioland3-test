// The functions that run the objects, a frame at a time. An object keeps
// the one it's on as the original does, by its address in the ROM (its bank
// follows from the object's id): that's what the ROM's object data, the
// saved states and the tests hold. Each object's file lists its own:
//
//	static const ObjectUpdates UPDATES{
//		{OBJECT_UPDATE(TorchFunc), [](GB *gb) { Torch(gb).torch(); }},
//	};
#pragma once

#include "../native.hpp"

#include <initializer_list>

namespace wl3::level {

struct ObjectUpdate {
	const char *label; // the original's, with __ for the dot of a local one
	uint8_t bank;
	uint16_t address;
	void (*run)(GB *gb);
};

#define OBJECT_UPDATE(label) #label, BANK_##label, ADDR_##label

class ObjectUpdates {
public:
	ObjectUpdates(std::initializer_list<ObjectUpdate> updates);

	// The one at bank:address, or null
	static const ObjectUpdate *find(uint8_t bank, uint16_t address);
	// Every object's
	static void for_each(void (*visit)(const ObjectUpdate &update));
};

} // namespace wl3::level
