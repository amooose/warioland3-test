// title/raster (src/engine/title/raster.asm): the title screen's raster
// effects, which tell the renderer where the scroll changes rather than
// waiting for the screen to get there (rLY), and the V-Blank
// function copied to wVBlankFunc, as plain C++. The raster effects' callers
// are the title's state table (C++, by address), which leaves a and f as
// the asm does: their hooks set them.
#include "../flags.hpp"
#include "../home/memory.hpp"
#include "../home/system.hpp"
#include "../home/vblank_routines.hpp"
#include "../routines.hpp"
#include "../video/renderer.hpp"
#include "title.hpp"

namespace wl3::title {

namespace {

// The original waits for line ly, then its H-Blank, and changes the scroll:
// the next line is the first to show it.
void scroll_after(GB *gb, uint8_t ly, uint8_t scx, uint8_t scy)
{
	video::scroll_from(gb, ly + 1, scx, scy);
	Memory mem(gb);
	mem[rSCX] = scx;
	mem[rSCY] = scy;
}

} // namespace

// PanIntroBackgroundLayers: the intro airplane scene's background, each
// horizontal layer scrolling at its own speed (unless wceef); false if
// skipped
bool pan_intro_background_layers(GB *gb)
{
	Memory mem(gb);
	if (mem.unk_ceef())
		return false;
	static const struct {
		uint8_t ly;
		Field scx;
	} layers[] = {
		{0x5b, &GameState::intro_bgx_offset_far},    // after the sky
		{0x63, &GameState::intro_bgx_offset_centre}, // the far layer
		{0x73, &GameState::intro_bgx_offset_near},   // the centre layer
		{0x83, &GameState::scx},                  // the near layer
	};
	for (const auto &layer : layers)
		scroll_after(gb, layer.ly, mem[layer.scx], mem[rSCY]);
	return true;
}

// AdjustJapaneseTimeAttackDescriptionWindow: rSCY 7 lower at each of its
// lines (the Japanese text's spacing); false if English. Returns the last
// rSCY before its add.
bool adjust_japanese_time_attack_description_window(GB *gb, uint8_t *last)
{
	Memory mem(gb);
	if (mem.language())
		return false;
	uint8_t scy = 0;
	static const uint8_t lines[] = {0x2f, 0x38, 0x41, 0x5a, 0x63, 0x6c};
	for (uint8_t ly : lines) {
		scy = mem[rSCY];
		scroll_after(gb, ly, mem[rSCX], static_cast<uint8_t>(scy + 0x07));
	}
	if (last)
		*last = scy;
	return true;
}

namespace {

class TitleVBlank : public home::VBlankFunction {
public:
	explicit TitleVBlank(GB *gb) : VBlankFunction(gb) {}

	// VBlank_Title.Func, as copied to wVBlankFunc, plain over memory: the
	// V-Blank handler pushes and pops every register around it. The title
	// box's two tilemap rows (wcee4 bit 7), the scroll, then
	// hTransferVirtualOAM (a = wVirtualOAM's page).
	void run()
	{
		uint8_t bank = mem_.rom_bank();
		Routines routines(gb_);
		routines.switch_bank(BANK_TitleScreenBoxTilemap);
		if (mem_.unk_cee4() & 0x80) {
			mem_[rVBK] = 0;
			constexpr uint16_t dest = v0BGMap0 + 14 * TILEMAP_WIDTH + 4; // debgcoord 4, 14
			home::copy(gb_, ROM(gb_, TitleScreenBoxTilemap), dest, 12);
			home::copy(gb_, ROM(gb_, TitleScreenBoxTilemap) + 12, dest + TILEMAP_WIDTH, 12);
			mem_.unk_cee4() &= 0x7f;
		}
		routines.switch_bank(bank);
		scroll();
		transfer_sprites();
	}
};

} // namespace

const VBlankRoutine VBLANK_TITLE{VBLANK_ROUTINE(VBlank_Title__Func, VBlank_Title__end),
	[](GB *gb) { TitleVBlank(gb).run(); }};

} // namespace wl3::title

using namespace wl3::title;
namespace flags = wl3::flags;

// a = wceef and its and, or the last layer's wSCX after WaitNextHBlank's
// and STAT_MODE
PORT_EX(PanIntroBackgroundLayers, 0, ALL_REGISTERS & ~(R_A | R_F))
{
	if (pan_intro_background_layers(gb)) {
		gb->cpu.a = wl3::Memory(gb).scx();
		gb->cpu.f = FLAG_Z | FLAG_H;
	} else {
		gb->cpu.a = wl3::Memory(gb).unk_ceef();
		gb->cpu.f = flags::and_(gb->cpu.a);
	}
}
// a = the language and its and, or the last rSCY and its add
PORT_EX(AdjustJapaneseTimeAttackDescriptionWindow, 0, ALL_REGISTERS & ~(R_A | R_F))
{
	uint8_t last = 0;
	if (adjust_japanese_time_attack_description_window(gb, &last)) {
		gb->cpu.a = static_cast<uint8_t>(last + 0x07);
		gb->cpu.f = flags::add(last, 0x07);
	} else {
		gb->cpu.a = wl3::Memory(gb).language();
		gb->cpu.f = flags::and_(gb->cpu.a);
	}
}
