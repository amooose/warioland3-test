#include "cutscene.hpp"
#include "loaders.hpp"

namespace wl3::cutscenes {

namespace {

constexpr uint8_t OAM2_BANK = BANK_Frameset_bc1f3; // "Overworld OAM 2"

// Cutscene02Func: an axe swings in, speed lines, and the tree is cut
class CutTree final : public Cutscene {
public:
	using Cutscene::Cutscene;

	void load() override;
	void play() override;

private:
	void draw_scene();
};

void CutTree::load()
{
	load_north(ADDR_Pals_b8c00, BANK_Pals_b8c00, load_cutscenes1_gfx_vram0);
}

void CutTree::play()
{
	switch (mem_.scene_step()) {
	case 0: // StartCutsceneDelay
		wait(30);
		break;
	case 1: // .ShowAxe
		place(object(2), SCREEN_HEIGHT_PX, 0x6c, 0x01);
		object(1).y() = 3; // its shadow (draw_shadow)
		advance();
		break;
	case 2: // .RaiseAxe: up and left a pixel a frame
		rise(object(2), 0x86, 0x60, 0xff);
		break;
	case 3: // .Wait30
		wait(30);
		break;
	case 4: // .ShowSpeedLines
		mem_.lcdc_flags_to_flip() = LCDC_BG_MAP;
		advance();
		break;
	case 5: // .Wait60
		wait(60);
		break;
	case 6: // .HideAxe
		mem_.lcdc_flags_to_flip() = LCDC_BG_MAP;
		set_state(object(2), 0);
		object(1).y() = 0;
		advance();
		break;
	case 7: // .Wait16
		wait(16);
		break;
	case 8: // .ShowCut
		place(object(2), 96, 66, 0x02);
		play_sfx(mem_, SFX_101);
		advance();
		break;
	case 9: // .WaitCutAnimation
		if (!object(2).state())
			advance();
		break;
	case 10:
		end(40);
		break;
	default:
		impossible(gb_);
		return;
	}
	draw_scene();
}

// OWCutTree: the axe (state 1) or the cut (state 2, gone when it ends),
// with the shadow
void CutTree::draw_scene()
{
	const SceneObject obj = object(2);
	for (;;) {
		draw_shadow(obj, SHADOW_1, 0x03, 0x05); // Func_9fb97
		uint8_t state = obj.state();
		if (!state)
			return;
		if (state == 1) {
			animate(obj, ADDR_Frameset_bc1f3, OAM2_BANK);
			break;
		}
		if (state != 2) { // debug_nop
			impossible(gb_);
			return;
		}
		animate(obj, ADDR_Frameset_bc1e8, OAM2_BANK);
		if (!next_state_when_done(obj, 0))
			break;
	}
	draw(obj, ADDR_OAM_bc122);
}

} // namespace

const Scene cut_tree = scene<CutTree>();

} // namespace wl3::cutscenes
