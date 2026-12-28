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
	switch (wram_.scene_step()) {
	case 0: // StartCutsceneDelay
		wait(30);
		break;
	case 1: // .ShowAxe
		place(wSceneObj2, SCREEN_HEIGHT_PX, 0x6c, 0x01);
		mem_.scene_obj1_y_coord() = 3; // its shadow (draw_shadow)
		advance();
		break;
	case 2: // .RaiseAxe: up and left a pixel a frame
		rise(wSceneObj2, 0x86, 0x60, 0xff);
		break;
	case 3: // .Wait30
		wait(30);
		break;
	case 4: // .ShowSpeedLines
		wram_.lcdc_flags_to_flip() = LCDC_BG_MAP;
		advance();
		break;
	case 5: // .Wait60
		wait(60);
		break;
	case 6: // .HideAxe
		wram_.lcdc_flags_to_flip() = LCDC_BG_MAP;
		set_state(wSceneObj2, 0);
		mem_.scene_obj1_y_coord() = 0;
		advance();
		break;
	case 7: // .Wait16
		wait(16);
		break;
	case 8: // .ShowCut
		place(wSceneObj2, 96, 66, 0x02);
		play_sfx(mem_, SFX_101);
		advance();
		break;
	case 9: // .WaitCutAnimation
		if (!mem_.scene_obj2_state())
			advance();
		break;
	case 10:
		end(40);
		break;
	default:
		unrealistic();
		return;
	}
	draw_scene();
}

// OWCutTree: the axe (state 1) or the cut (state 2, gone when it ends),
// with the shadow
void CutTree::draw_scene()
{
	uint16_t obj;
	for (;;) {
		draw_shadow(wSceneObj2, wCurSceneObj, 0x03, 0x05); // Func_9fb97
		uint8_t state = mem_.scene_obj2_state();
		if (!state)
			return;
		if (state == 1) {
			obj = animate(wSceneObj2State, ADDR_Frameset_bc1f3, OAM2_BANK);
			break;
		}
		if (state != 2) { // debug_nop
			unrealistic();
			return;
		}
		obj = animate(wSceneObj2State, ADDR_Frameset_bc1e8, OAM2_BANK);
		if (!next_state_when_done(obj, 0))
			break;
	}
	draw(obj, ADDR_OAM_bc122);
}

} // namespace

const Scene cut_tree = scene<CutTree>();

} // namespace wl3::cutscenes
