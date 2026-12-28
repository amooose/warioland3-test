#include "cutscene.hpp"
#include "loaders.hpp"

namespace wl3::cutscenes {

namespace {

// Cutscene39Func: the lever drops in and is pulled
class RaisePipe final : public Cutscene {
public:
	using Cutscene::Cutscene;

	void load() override;
	void play() override;
};

// InitCutscene39
void RaisePipe::load()
{
	load_pals1(BANK_Pals_b8380, ADDR_Pals_b8380);
	load_pals2(BANK_Pals_b8fc0, ADDR_Pals_b8fc0);
	load_cutscene_bg_maps(gb_, 15);
}

void RaisePipe::play()
{
	switch (mem_.scene_step()) {
	case 0:
		wait(30);
		break;
	case 1: // .Func_9dfe3
		place(object(2), 0x18, 0x54, 0x01); // Func_9ccf9
		advance();
		break;
	case 2: // .Func_9dff1
		if (++object(2).y() != 0x50)
			break;
		play_sfx(mem_, SFX_CLICK);
		advance();
		break;
	case 3: // .Func_9e004
		if (frame() < 0x2d)
			break;
		set_state(object(2), 0x02);
		advance();
		break;
	case 4: // .Func_9e013
		wait(100);
		break;
	case 5:
		end(40);
		break;
	default:
		impossible(gb_);
		return;
	}
	// Func_9f607: a sound when state 2's animation ends
	uint8_t state = object(2).state();
	if (!state)
		return;
	const SceneObject obj = animate(object(2), frameset(ADDR_Func_9f607__framesets, state));
	if (object(2).state() == 0x02 && mem_.ow_animation_finished() == 0xff) // .Func_9f629
		play_sfx(mem_, SFX_085);
	draw(obj, ADDR_OAM_be8fe);
}

} // namespace

const Scene raise_pipe = scene<RaisePipe>();

} // namespace wl3::cutscenes
