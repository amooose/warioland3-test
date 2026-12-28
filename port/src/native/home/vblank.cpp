// The V-Blank interrupt and its functions. See vblank.hpp.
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
	copy(gb, RomPtr(gb, bank_, address_), &GameState(gb).vblank_func(), size_);
}

bool VBlankRoutine::is_at(const uint8_t *code, GB *gb) const
{
	const RomPtr own = RomPtr::unmapped(gb, bank_, address_);
	for (int i = 0; i < size_; i++)
		if (own[i] != code[i])
			return false;
	return true;
}

const VBlankRoutine *VBlankRoutine::installed(GB *gb)
{
	const uint8_t *code = &GameState(gb).vblank_func();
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
	GameState state(gb);
	copy(gb, &state.vblank_func(), &state.backup_vblank_func(), JUMP_SIZE);
	stand_in.install(gb);
}

void put_back_vblank(GB *gb)
{
	const WithoutInterrupts critical(gb);
	GameState state(gb);
	copy(gb, &state.backup_vblank_func(), &state.vblank_func(), JUMP_SIZE);
}

void transfer_sprites(GB *gb)
{
	Memory mem(gb);
	mem[rDMA] = static_cast<uint8_t>(wVirtualOAM >> 8);
	idle(gb, 8 + 40 * 16); // the original waits for it
}

void run_vblank_function(GB *gb)
{
	const VBlankRoutine *routine = VBlankRoutine::installed(gb);
	if (!routine) {
		if (gb->test.active)
			gb->test.unrealistic = true;
		else
			std::fprintf(stderr, "home: an unknown V-Blank function\n");
		return;
	}
	routine->run(gb);
	idle(gb, 4); // (time moves on: an H-Blank DMA it started copies its next chunk)
}

// The function may switch any bank
void vblank_interrupt(GB *gb)
{
	Memory mem(gb);
	if (!mem.enable_vblank_func())
		return;
	const uint8_t rom_bank = mem.rom_bank(), sram_bank = mem.sram_bank();
	const uint8_t wram_bank = mem[rWBK], vram_bank = mem[rVBK];
	run_vblank_function(gb);
	mem[rVBK] = vram_bank;
	map_wram(gb, wram_bank);
	mem.sram_bank() = sram_bank;
	mem[rRAMB + 0x100] = sram_bank;
	bankswitch(gb, rom_bank, ADDR_VBlank);
	mem.vblank_func_executed() = TRUE;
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
