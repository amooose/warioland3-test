// The V-Blank interrupt and its functions. See vblank.hpp.
#include "../platform/machine.hpp"
#include "vblank_routines.hpp"
#include "memory.hpp"

#include <cstdio>
#include <vector>

namespace wl3::home {

namespace {

std::vector<const VBlankRoutine *> &routines()
{
	static std::vector<const VBlankRoutine *> all;
	return all;
}

constexpr int JUMP_SIZE = 3; // what the stand-ins are, and overwrite

} // namespace

VBlankRoutine::VBlankRoutine(const char *label, uint8_t bank, uint16_t address, uint16_t size, void (*run)(GB *gb))
	: label_(label), bank_(bank), address_(address), size_(size), run_(run)
{
	routines().push_back(this);
}

void VBlankRoutine::install(GB *gb) const
{
	copy(gb, RomPtr(gb, bank_, address_), &state::VBlank(gb).vblank_func(), size_);
}

bool VBlankRoutine::is_at(const uint8_t *code, GB *gb) const
{
	const RomPtr own = RomPtr(gb, bank_, address_);
	for (int i = 0; i < size_; i++)
		if (own[i] != code[i])
			return false;
	return true;
}

const VBlankRoutine *VBlankRoutine::installed(GB *gb)
{
	const uint8_t *code = &state::VBlank(gb).vblank_func();
	for (const VBlankRoutine *routine : routines())
		if (routine->is_at(code, gb))
			return routine;
	return nullptr;
}

void VBlankRoutine::for_each(void (*visit)(const VBlankRoutine &routine))
{
	for (const VBlankRoutine *routine : routines())
		visit(*routine);
}

void put_aside_vblank(GB *gb, const VBlankRoutine &stand_in)
{
	const WithoutInterrupts critical(gb);
	const state::VBlank state(gb);
	copy(gb, &state.vblank_func(), &state.backup_vblank_func(), JUMP_SIZE);
	stand_in.install(gb);
}

void put_back_vblank(GB *gb)
{
	const WithoutInterrupts critical(gb);
	const state::VBlank state(gb);
	copy(gb, &state.backup_vblank_func(), &state.vblank_func(), JUMP_SIZE);
}

void transfer_sprites(GB *gb)
{
	Machine(gb).copy_sprites(static_cast<uint8_t>(wVirtualOAM >> 8));
}

void run_vblank_function(GB *gb)
{
	const VBlankRoutine *routine = VBlankRoutine::installed(gb);
	if (!routine) {
		impossible(gb);
		return;
	}
	routine->run(gb);
	idle(gb, 4); // (time moves on: an H-Blank DMA it started copies its next chunk)
}

// The function may leave other banks in use
void vblank_interrupt(GB *gb)
{
	const state::VBlank vblank(gb);
	const state::Game game(gb);
	if (!vblank.enable_vblank_func())
		return;
	const uint8_t sram_bank = game.sram_bank();
	const uint8_t vram_bank = Display(gb).vram_in_use();
	run_vblank_function(gb);
	Display(gb).use_vram(vram_bank);
	use_sram(gb, sram_bank);
	vblank.vblank_func_executed() = TRUE;
}

const VBlankRoutine VBLANK_NOTHING{VBLANK_ROUTINE(VBlank_Ret__Func, VBlank_Ret__end), [](GB *) {}};

namespace {

class ScreenVBlank : public VBlankFunction {
public:
	explicit ScreenVBlank(GB *gb) : VBlankFunction(gb) {}

	void run()
	{
		scroll();
		transfer_sprites();
	}
};

} // namespace

const VBlankRoutine VBLANK_SCREEN{VBLANK_ROUTINE(VBlank_TimeAttackDescription__Func, VBlank_TimeAttackDescription__end),
	[](GB *gb) { ScreenVBlank(gb).run(); }};

} // namespace wl3::home
