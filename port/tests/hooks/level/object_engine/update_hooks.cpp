// The objects' update functions and the V-Blank functions as hooks, for the
// tests: each is checked against the original routine at its address. (No
// caller reads a register after one.)
#include "native/level/object_updates.hpp"
#include "native/home/vblank.hpp"
#include "hook.hpp"

#include <map>
#include <string>

// The original's name for a label: Object.state
static std::string name(std::string label)
{
	if (const auto local = label.find("__", 1); local != std::string::npos)
		label.replace(local, 2, ".");
	return label;
}

extern "C" void port_register_object_updates(void)
{
	static std::map<std::string, wl3::level::ObjectUpdate> hooks; // by name, so in a fixed order
	wl3::level::ObjectUpdates::for_each([](const wl3::level::ObjectUpdate &update) {
		// (one whose test needs more has a hook of its own)
		if (!hook_at(update.address < 0x4000 ? 0 : update.bank, update.address))
			hooks.emplace(name(update.label), update);
	});
	wl3::home::VBlankRoutine::for_each([](const wl3::home::VBlankRoutine &routine) {
		hooks.emplace(name(routine.label()),
			wl3::level::ObjectUpdate{routine.label(), routine.bank(), routine.address(), routine.function()});
	});
	for (const auto &[label, update] : hooks)
		hook_register(label.c_str(), update.run, 0, ALL_REGISTERS);
}
