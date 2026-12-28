// The audio entry points (src/home/audio.asm), and the way the original
// calls into the engine around them (src/home/audio_functions.asm).
#include "audio.hpp"
#include "engine.hpp"

namespace wl3::audio {

namespace {

constexpr uint8_t AUDIO_RAM_BANK = BANK_wAudioEngineFlags;  // BANK("Audio RAM")
constexpr uint8_t AUDIO_ENGINE_BANK = BANK__InitAudio;      // BANK("Audio Engine")
// What says a deferred update is waiting: the address the original resumes
// it from
constexpr uint16_t UPDATE_AUDIO_CALLBACK = ADDR_AudioFunc_UpdateAudio + 3;

// One call into the engine, with its RAM and its code mapped.
//
// A call made while the engine is running (from an interrupt, in the
// original) does nothing, except update, which is deferred until the running
// call returns. Native code never interrupts the engine, but a save state or
// the fuzzer can start with the engine's flags saying it's busy.
class AudioCall {
public:
	explicit AudioCall(GB *gb) : gb_(gb), wram_(gb), mapped_(gb, AUDIO_RAM_BANK) {}

	// Whether the engine is free to run
	bool begin()
	{
		uint8_t &flags = wram_.audio_engine_flags();
		if (has_bit(flags, AUDIOENG_HAS_BACKUP_BANK_F))
			return false;
		set_bit(flags, AUDIOENG_HAS_BACKUP_BANK_F);
		map_engine();
		return true;
	}

	// The same for an update, which waits for its turn
	bool begin_update()
	{
		if (begin())
			return true;
		uint8_t &flags = wram_.audio_engine_flags();
		if (!has_bit(flags, AUDIOENG_HAS_CALLBACK_F)) {
			set_bit(flags, AUDIOENG_HAS_CALLBACK_F);
			wram_.audio_bank_callback() = UPDATE_AUDIO_CALLBACK;
		}
		return false;
	}

	void map_engine()
	{
		wram_.audio_bank_backup() = wram_.rom_bank();
		map_rom_bank(AUDIO_ENGINE_BANK);
	}
	void unmap_engine() { map_rom_bank(wram_.audio_bank_backup()); }

	// Runs a deferred update (fade_param: see update), then lets the engine go
	void finish(Engine &engine, uint8_t fade_param)
	{
		uint8_t &flags = wram_.audio_engine_flags();
		while (has_bit(flags, AUDIOENG_HAS_CALLBACK_F)) {
			uint16_t callback = wram_.audio_bank_callback();
			clear_bit(flags, AUDIOENG_HAS_CALLBACK_F);
			if (callback != UPDATE_AUDIO_CALLBACK) {
				// the original returns to whatever the garbage address holds
				if (gb_->test.active)
					gb_->test.unrealistic = true;
				break;
			}
			engine.update(fade_param);
		}
		unmap_engine();
		clear_bit(flags, AUDIOENG_HAS_BACKUP_BANK_F);
	}

private:
	void map_rom_bank(uint8_t bank)
	{
		if (!gb_switches_banks(gb_))
			return;
		wram_.rom_bank() = bank;
		Memory mem(gb_);
		mem[rROMB0] = bank;
	}

	GB *gb_;
	Wram wram_;
	WramBank mapped_;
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
	call.map_engine();
	Engine(gb).init();
	call.unmap_engine();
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
	Memory(gb).unk_ffac() = mod;
	engine_call(gb, [&](Engine &e) { e.execute_audio_mod(mod, value, 0, sfx_channels, music_channels); });
}

} // namespace wl3::audio
