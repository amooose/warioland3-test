#include "cutscene.hpp"
#include "loaders.hpp"

namespace wl3::cutscenes {

namespace {

static_assert(wSceneObj2Duration == wSceneObj2State - 2);
constexpr uint16_t MUSIC_BOX_FRAMESETS = ADDR_Func_9fc1d + 0x27; // Func_9fc1d.framesets

// Func_9d6f0: box is the box's first state (1, 3, 5, 7, 9)
class MusicBox final : public Cutscene {
public:
	explicit MusicBox(GB *gb, uint16_t pals, uint8_t box) : Cutscene(gb), pals_(pals), box_(box) {}

	void load() override;
	void play() override;

private:
	void draw_scene();

	uint16_t pals_;
	uint8_t box_;
};

// InitCutscene08, 10, 17, 1d and 25 (Func_9c25f): the box's palettes
void MusicBox::load()
{
	load_pals2(BANK_Pals_b8ac0, pals_);
	load_pals1(BANK_Pals_b8200, ADDR_Pals_b8200);
	wram_.lcdc_flags_to_flip() = LCDC_BG_MAP;
	load_cutscenes2_gfx(gb_);
	load_cutscene_bg_maps(gb_, 1);
	load_cutscene_bg_maps(gb_, 4);
}

void MusicBox::play()
{
	switch (wram_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9d70c
		place(wSceneObj2, 176, 74, box_);
		mem_.scene_obj1_y_coord() = 1; // its shadows (draw_shadow)
		advance();
		break;
	case 2: // .Func_9d723
		rise(wSceneObj2, 0x88, 0x62);
		break;
	case 3: // .Func_9d733
		wait(30);
		break;
	case 4: // .Func_9d738: open
		set_state(wSceneObj2, static_cast<uint8_t>(mem_.scene_obj2_state() + 1));
		advance();
		break;
	case 5: // .Func_9d744
		wait(50);
		break;
	case 6: { // .Func_9d749: its tune
		advance();
		static constexpr uint16_t TUNES[5] = {SFX_11E, SFX_11F, SFX_120, SFX_121, SFX_122};
		uint8_t closed = static_cast<uint8_t>(mem_.scene_obj2_state() - 1);
		if (closed < 10 && (closed & 1))
			play_sfx(mem_, TUNES[closed / 2]);
		break;
	}
	case 7: // .Func_9d792
		wait(254);
		break;
	case 8:
		end(80);
		break;
	default:
		unrealistic();
		return;
	}
	draw_scene();
}

// Func_9fc1d: the box, between its two shadow sprites
void MusicBox::draw_scene()
{
	draw_shadow(wSceneObj2, wCurSceneObj, 0x01, 0x00); // Func_9fb4c
	uint8_t state = mem_.scene_obj2_state(); // .Func_9fc2c
	if (state)
		draw(animate(wSceneObj2State, frameset(MUSIC_BOX_FRAMESETS, state)), ADDR_OAM_bc1f6);
	draw_shadow(wSceneObj2, wCurSceneObjDuration, 0x01, 0x01); // Func_9fb6c
}

} // namespace

const Scene yellow_music_box = scene<MusicBox, ADDR_Pals_b8ac0, 1>();
const Scene blue_music_box = scene<MusicBox, ADDR_Pals_b8b00, 3>();
const Scene green_music_box = scene<MusicBox, ADDR_Pals_b8b40, 5>();
const Scene red_music_box = scene<MusicBox, ADDR_Pals_b8b80, 7>();
const Scene gold_music_box = scene<MusicBox, ADDR_Pals_b8bc0, 9>();

} // namespace wl3::cutscenes
