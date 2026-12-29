// The audio entry points (src/home/audio.asm), and the way the original
// calls into the engine around them (src/home/audio_functions.asm).
#include "audio.hpp"
#include "engine.hpp"
#include "../data/audio/audio.hpp"

namespace wl3::audio {

namespace {

// One call into the engine, once it's free.
//
// A call made while the engine is running (from an interrupt, in the
// original) does nothing, except update, which is deferred until the running
// call returns. Native code never interrupts the engine, but a save state or
// the fuzzer can start with the engine's flags saying it's busy.
class AudioCall {
public:
	explicit AudioCall(GB *gb) : gb_(gb), mem_(gb) {}

	// Whether the engine is free to run
	bool begin()
	{
		uint8_t &flags = audio_.engine_flags();
		if (has_bit(flags, AUDIOENG_HAS_BACKUP_BANK_F))
			return false;
		set_bit(flags, AUDIOENG_HAS_BACKUP_BANK_F);
		return true;
	}

	// The same for an update, which waits for its turn
	bool begin_update()
	{
		if (begin())
			return true;
		uint8_t &flags = audio_.engine_flags();
		if (!has_bit(flags, AUDIOENG_HAS_CALLBACK_F)) {
			set_bit(flags, AUDIOENG_HAS_CALLBACK_F);
			audio_.bank_callback() = UPDATE_AUDIO_CALLBACK;
		}
		return false;
	}

	// Runs a deferred update (fade_param: see update), then lets the engine go
	void finish(Engine &engine, uint8_t fade_param)
	{
		uint8_t &flags = audio_.engine_flags();
		while (has_bit(flags, AUDIOENG_HAS_CALLBACK_F)) {
			uint16_t callback = audio_.bank_callback();
			clear_bit(flags, AUDIOENG_HAS_CALLBACK_F);
			if (callback != UPDATE_AUDIO_CALLBACK) {
				// the original returns to whatever the garbage address holds
				impossible(gb_);
				break;
			}
			engine.update(fade_param);
		}
		clear_bit(flags, AUDIOENG_HAS_BACKUP_BANK_F);
	}

private:
	GB *gb_;
	Memory mem_;
	state::Audio audio_{gb_};
};

// Runs body on the engine; returns whether it was free
template <class Body> bool engine_call(GB *gb, Body body, uint8_t fade_param = 0)
{
	AudioCall call(gb);
	if (!call.begin())
		return false;
	Engine engine(gb);
	body(engine);
	call.finish(engine, fade_param);
	return true;
}

bool update_engine(GB *gb, uint8_t fade_param)
{
	AudioCall call(gb);
	if (!call.begin_update())
		return false;
	Engine engine(gb);
	engine.update(fade_param);
	call.finish(engine, fade_param);
	return true;
}

} // namespace

void init(GB *gb)
{
	AudioCall call(gb);
	Engine(gb).init();
}

void update(GB *gb) { update_engine(gb, 0); }

void play_sfx(GB *gb, uint16_t id)
{
	engine_call(gb, [&](Engine &e) { e.play_sfx(id); });
}

void play_new_music(GB *gb, uint16_t id)
{
	engine_call(gb, [&](Engine &e) { e.play_new_music(id); });
}

void play_new_music_set_noise(GB *gb, uint16_t id)
{
	engine_call(gb, [&](Engine &e) { e.play_new_music_set_noise(id); });
}

void turn_off_sfx(GB *gb, uint16_t id)
{
	engine_call(gb, [&](Engine &e) { e.turn_off_sfx(id); });
}

void turn_music_off(GB *gb)
{
	engine_call(gb, [](Engine &e) { e.turn_music_off(); });
}

void execute_audio_mod(GB *gb, uint8_t mod, uint8_t value, uint8_t sfx_channels, uint8_t music_channels)
{
	state::Audio(gb).mod() = mod;
	engine_call(gb, [&](Engine &e) { e.execute_audio_mod(mod, value, 0, sfx_channels, music_channels); });
}

} // namespace wl3::audio
