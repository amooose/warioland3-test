// title/raster (src/engine/title/raster.asm): the title screen's raster
// effects, which tell the renderer where the scroll changes rather than
// waiting for the screen to get there, and the V-Blank
// function copied to wVBlankFunc, as plain C++.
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
	Display(gb).set_scroll(scx, scy);
}

} // namespace

// PanIntroBackgroundLayers: the intro airplane scene's background, each
// horizontal layer scrolling at its own speed (unless restored_save_copies); false if
// skipped
bool pan_intro_background_layers(GB *gb)
{
	const state::Save save(gb);
	if (save.restored_save_copies())
		return false;
	const state::Intro intro(gb);
	const struct {
		uint8_t ly;
		uint8_t scx;
	} layers[] = {
		{0x5b, intro.bgx_offset_far()},    // after the sky
		{0x63, intro.bgx_offset_centre()}, // the far layer
		{0x73, intro.bgx_offset_near()},   // the centre layer
		{0x83, state::Screen(gb).scx()},                  // the near layer
	};
	for (const auto &layer : layers)
		scroll_after(gb, layer.ly, layer.scx, Display(gb).scroll_y());
	return true;
}

// AdjustJapaneseTimeAttackDescriptionWindow: the scroll 7 lower at each of its
// lines (the Japanese text's spacing); false if English. Returns the last
// scroll before its add.
bool adjust_japanese_time_attack_description_window(GB *gb, uint8_t *last)
{
	const state::Progress progress(gb);
	if (progress.language())
		return false;
	uint8_t scy = 0;
	static const uint8_t lines[] = {0x2f, 0x38, 0x41, 0x5a, 0x63, 0x6c};
	for (uint8_t ly : lines) {
		scy = Display(gb).scroll_y();
		scroll_after(gb, ly, Display(gb).scroll_x(), static_cast<uint8_t>(scy + 0x07));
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
	// box's two tilemap rows (clear_tiles_queued bit 7), the scroll, then
	// hTransferVirtualOAM (a = wVirtualOAM's page).
	void run()
	{
		if (game_.clear_tiles_queued() & 0x80) {
			display_.use_vram(0);
			constexpr uint16_t dest = v0BGMap0 + 14 * TILEMAP_WIDTH + 4; // debgcoord 4, 14
			home::copy(gb_, ROM(gb_, TitleScreenBoxTilemap), dest, 12);
			home::copy(gb_, ROM(gb_, TitleScreenBoxTilemap) + 12, dest + TILEMAP_WIDTH, 12);
			game_.clear_tiles_queued() &= 0x7f;
		}
		scroll();
		transfer_sprites();
	}
};

} // namespace

const VBlankRoutine VBLANK_TITLE{VBLANK_ROUTINE(VBlank_Title__Func, VBlank_Title__end),
	[](GB *gb) { TitleVBlank(gb).run(); }};

} // namespace wl3::title
