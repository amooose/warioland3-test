// Wario Land 3 PC port: SDL2 frontend and command line.
#include "assets.h"
#include "coop/coop.h"
#include "game.h"
#include "gb.h"
#include "input.h"
#include "png.h"
#include "savestate.h"
#include "sha1.h"
#include "syms.h"
#if WL3_INTERPRETER
#include "cpu.h"
#include "symtab.h"
#include "trace.h"
#endif

#include <SDL.h>
#include <setjmp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef WL3_DEFAULT_ROM
#define WL3_DEFAULT_ROM "warioland3.gbc"
#endif

typedef struct {
	int frame;
	const char *path;
} FrameFile;

typedef struct {
	bool headless;
	bool quit;
	int quit_wait_frames;
	bool trace; // print CPU state every frame
	uint16_t watch[16]; // RAM addresses printed every frame
	const char *watch_names[16];
	int nwatch;
	const char *pokes[64]; // --poke's
	int npokes;
	FILE *wav;
	uint32_t wav_frames;
	int stop_frame; // stop at this frame (0: run until quit)

	InputScript script;
	bool have_script;
	const char *record_path;
	InputRecorder recorder;

	FrameFile shots[64];
	int nshots;
	FrameFile state_saves[64];
	int nstate_saves;

	const char *sav_path; // battery save, or NULL to not use one
	int frames_since_sram_write;
	const char *state_path; // F5/F7 quick save state

	// Save states can only be taken or loaded between routines, so the
	// frontend asks for them and the main loop does them when it's safe.
	const char *pending_save;
	const char *pending_load;

	char title[256];
	int go_frames[8]; // --go-at's
	int ngo_frames;
	FrameFile says[16]; // --say's
	int nsays;

	SDL_Window *window;
	SDL_Renderer *renderer;
	SDL_Texture *texture;
	SDL_Texture *chat; // drawn finer than the game, as the window has room for
	uint32_t *chat_pixels;
	int chat_width, chat_height;
	bool enter_taken; // by the chat, until it's let go
	SDL_AudioDeviceID audio;
	SDL_GameController *pad;
	bool fast_forward;
	uint64_t next_frame_time;
} Frontend;

static uint8_t keyboard_buttons(Frontend *fe)
{
	const Uint8 *k = SDL_GetKeyboardState(NULL);
	uint8_t b = 0;
	static const Uint8 none[SDL_NUM_SCANCODES];
	if (coop_chat_typing())
		k = none;
	if (k[SDL_SCANCODE_RIGHT]) b |= BTN_RIGHT;
	if (k[SDL_SCANCODE_LEFT]) b |= BTN_LEFT;
	if (k[SDL_SCANCODE_UP]) b |= BTN_UP;
	if (k[SDL_SCANCODE_DOWN]) b |= BTN_DOWN;
	if (k[SDL_SCANCODE_X]) b |= BTN_A;
	if (k[SDL_SCANCODE_Z]) b |= BTN_B;
	if (k[SDL_SCANCODE_RETURN] && !fe->enter_taken) b |= BTN_START;
	if (k[SDL_SCANCODE_SPACE]) b |= BTN_START;
	if (k[SDL_SCANCODE_RSHIFT] || k[SDL_SCANCODE_BACKSPACE]) b |= BTN_SELECT;
	if (fe->pad) {
		SDL_GameController *p = fe->pad;
		if (SDL_GameControllerGetButton(p, SDL_CONTROLLER_BUTTON_DPAD_RIGHT)) b |= BTN_RIGHT;
		if (SDL_GameControllerGetButton(p, SDL_CONTROLLER_BUTTON_DPAD_LEFT)) b |= BTN_LEFT;
		if (SDL_GameControllerGetButton(p, SDL_CONTROLLER_BUTTON_DPAD_UP)) b |= BTN_UP;
		if (SDL_GameControllerGetButton(p, SDL_CONTROLLER_BUTTON_DPAD_DOWN)) b |= BTN_DOWN;
		if (SDL_GameControllerGetButton(p, SDL_CONTROLLER_BUTTON_A)) b |= BTN_A;
		if (SDL_GameControllerGetButton(p, SDL_CONTROLLER_BUTTON_B)) b |= BTN_B;
		if (SDL_GameControllerGetButton(p, SDL_CONTROLLER_BUTTON_X)) b |= BTN_B;
		if (SDL_GameControllerGetButton(p, SDL_CONTROLLER_BUTTON_START)) b |= BTN_START;
		if (SDL_GameControllerGetButton(p, SDL_CONTROLLER_BUTTON_BACK)) b |= BTN_SELECT;
		int x = SDL_GameControllerGetAxis(p, SDL_CONTROLLER_AXIS_LEFTX);
		int y = SDL_GameControllerGetAxis(p, SDL_CONTROLLER_AXIS_LEFTY);
		if (x > 16000) b |= BTN_RIGHT;
		if (x < -16000) b |= BTN_LEFT;
		if (y > 16000) b |= BTN_DOWN;
		if (y < -16000) b |= BTN_UP;
	}
	// The hardware can't report opposite directions at once.
	if ((b & (BTN_LEFT | BTN_RIGHT)) == (BTN_LEFT | BTN_RIGHT))
		b &= (uint8_t)~(BTN_LEFT | BTN_RIGHT);
	if ((b & (BTN_UP | BTN_DOWN)) == (BTN_UP | BTN_DOWN))
		b &= (uint8_t)~(BTN_UP | BTN_DOWN);
	return b;
}

// Enter opens the chat while there's someone to talk to, and sends what's
// typed. True if the key was for it.
static bool chat_key(Frontend *fe, const SDL_KeyboardEvent *key)
{
	bool typing = coop_chat_typing();
	switch (key->keysym.sym) {
	case SDLK_RETURN:
	case SDLK_KP_ENTER:
		if (!typing && !coop_connected())
			return false;
		if (key->repeat)
			return true;
		fe->enter_taken = key->keysym.sym == SDLK_RETURN;
		if (typing) {
			coop_chat_close(true);
			SDL_StopTextInput();
		} else {
			coop_chat_open();
			SDL_StartTextInput();
		}
		return true;
	case SDLK_ESCAPE:
		if (!typing)
			return false;
		coop_chat_close(false);
		SDL_StopTextInput();
		return true;
	case SDLK_BACKSPACE:
		if (typing)
			coop_chat_erase();
		return typing;
	case SDLK_TAB:
		return typing;
	}
	return false;
}

static void handle_events(Frontend *fe)
{
	SDL_Event ev;
	while (SDL_PollEvent(&ev)) {
		switch (ev.type) {
		case SDL_QUIT:
			fe->quit = true;
			break;
		case SDL_TEXTINPUT:
			coop_chat_type(ev.text.text);
			break;
		case SDL_KEYDOWN:
			if (chat_key(fe, &ev.key))
				break;
			switch (ev.key.keysym.sym) {
			case SDLK_ESCAPE:
				fe->quit = true;
				break;
			case SDLK_TAB:
				fe->fast_forward = true;
				break;
			case SDLK_F5:
				fe->pending_save = fe->state_path;
				break;
			case SDLK_F7:
				if (!coop_active()) // the other player's game would be another
					fe->pending_load = fe->state_path;
				break;
			case SDLK_F8:
				coop_go_to_partner();
				break;
			case SDLK_F11: {
				Uint32 fs = SDL_GetWindowFlags(fe->window) & SDL_WINDOW_FULLSCREEN_DESKTOP;
				SDL_SetWindowFullscreen(fe->window, fs ? 0 : SDL_WINDOW_FULLSCREEN_DESKTOP);
				break;
			}
			}
			break;
		case SDL_KEYUP:
			if (ev.key.keysym.sym == SDLK_TAB)
				fe->fast_forward = false;
			if (ev.key.keysym.sym == SDLK_RETURN)
				fe->enter_taken = false;
			break;
		case SDL_CONTROLLERDEVICEADDED:
			if (!fe->pad)
				fe->pad = SDL_GameControllerOpen(ev.cdevice.which);
			break;
		}
	}
}

// Over the game, in pixels half the size of its own (or so: whole ones of the
// window)
static void draw_chat(Frontend *fe)
{
	float scale;
	SDL_RenderGetScale(fe->renderer, &scale, NULL);
	int whole = scale < 1 ? 1 : (int)scale;
	int pixel = (whole + 1) / 2;
	int width = GB_SCREEN_W * whole / pixel, height = GB_SCREEN_H * whole / pixel;
	if (width != fe->chat_width || height != fe->chat_height) {
		if (fe->chat)
			SDL_DestroyTexture(fe->chat);
		free(fe->chat_pixels);
		fe->chat = SDL_CreateTexture(fe->renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, width, height);
		fe->chat_pixels = malloc((size_t)width * (size_t)height * 4);
		SDL_SetTextureBlendMode(fe->chat, SDL_BLENDMODE_BLEND);
		fe->chat_width = width;
		fe->chat_height = height;
	}
	if (!fe->chat || !fe->chat_pixels || !coop_chat_draw(fe->chat_pixels, width, height))
		return;
	SDL_UpdateTexture(fe->chat, NULL, fe->chat_pixels, width * 4);
	SDL_FRect at = {0, 0, (float)(width * pixel) / (float)whole, (float)(height * pixel) / (float)whole};
	SDL_RenderCopyF(fe->renderer, fe->chat, NULL, &at);
}

static void pace_frame(Frontend *fe, GB *gb)
{
	if (fe->audio) {
		if (!fe->fast_forward)
			SDL_QueueAudio(fe->audio, gb->apu.buffer, (Uint32)gb->apu.buffer_len * 4);
		// Pace to the audio clock: wait while more than ~3 frames are queued.
		while (!fe->fast_forward && SDL_GetQueuedAudioSize(fe->audio) > (AUDIO_SAMPLE_RATE / 60) * 4 * 3)
			SDL_Delay(1);
	}
	gb->apu.buffer_len = 0;
	if (fe->audio || fe->fast_forward)
		return;

	uint64_t freq = SDL_GetPerformanceFrequency();
	uint64_t frame = freq * GB_CYCLES_PER_FRAME / GB_CLOCK_HZ;
	uint64_t now = SDL_GetPerformanceCounter();
	if (!fe->next_frame_time || now > fe->next_frame_time + frame * 4)
		fe->next_frame_time = now;
	fe->next_frame_time += frame;
	while (SDL_GetPerformanceCounter() < fe->next_frame_time)
		SDL_Delay(1);
}

static void put_le(uint8_t *p, uint32_t v, int n)
{
	for (int i = 0; i < n; i++)
		p[i] = (uint8_t)(v >> (8 * i));
}

static void wav_header(Frontend *fe)
{
	uint8_t h[44] = {'R', 'I', 'F', 'F', 0, 0, 0, 0, 'W', 'A', 'V', 'E', 'f', 'm', 't', ' ', 16, 0, 0, 0, 1, 0, 2, 0};
	put_le(h + 4, 36 + fe->wav_frames * 4, 4);
	put_le(h + 24, AUDIO_SAMPLE_RATE, 4);
	put_le(h + 28, AUDIO_SAMPLE_RATE * 4, 4);
	put_le(h + 32, 4, 2);
	put_le(h + 34, 16, 2);
	memcpy(h + 36, "data", 4);
	put_le(h + 40, fe->wav_frames * 4, 4);
	fseek(fe->wav, 0, SEEK_SET);
	fwrite(h, 1, sizeof(h), fe->wav);
}

// Frames are delivered from deep inside emulation (possibly nested native
// calls), so quitting exits from here rather than unwinding.
static void shutdown(Frontend *fe, GB *gb)
{
	if (fe->wav) {
		wav_header(fe);
		fclose(fe->wav);
	}
	if (fe->record_path) {
		if (recorder_save(&fe->recorder, fe->record_path))
			printf("recorded frames %d-%d to %s\n", fe->recorder.start,
				fe->recorder.start + fe->recorder.len - 1, fe->record_path);
		else
			fprintf(stderr, "can't write recording %s\n", fe->record_path);
	}
	if (fe->frames_since_sram_write >= 0 && fe->sav_path)
		gb_save_sram(gb, fe->sav_path);
	coop_stop();
	if (!fe->headless)
		SDL_Quit();
	exit(0);
}

static void start_recording(Frontend *fe, GB *gb)
{
	// Recordings always start from a full snapshot (including save RAM), so
	// they replay identically whatever the replaying machine's save file is.
	size_t len;
	uint8_t *state = savestate_save(gb, &len);
	recorder_start(&fe->recorder, (int)gb->frame_count, state, len);
}

// The game goes on from a state saved between two of its frames. The
// development build, which can also save one in the middle of the original's
// code, goes on from that on its CPU.
static bool load_state_file(GB *gb, const char *path)
{
#if WL3_INTERPRETER
	return savestate_load_file(gb, path);
#else
	size_t len;
	uint8_t *now = savestate_save(gb, &len);
	bool ok = savestate_load_file(gb, path);
	if (ok && !game_can_play(gb)) {
		fprintf(stderr, "%s was saved in the middle of a frame, by the development build: only it can load it\n", path);
		savestate_load(gb, now, len);
		ok = false;
	}
	free(now);
	return ok;
#endif
}

// Runs between two frames of the game (or, on the CPU, two instructions).
static void do_pending(Frontend *fe, GB *gb)
{
	if (fe->pending_save) {
		if (savestate_save_file(gb, fe->pending_save))
			printf("frame %llu: saved state to %s\n", (unsigned long long)gb->frame_count, fe->pending_save);
		else
			fprintf(stderr, "can't write state %s\n", fe->pending_save);
		fe->pending_save = NULL;
	}
	if (fe->pending_load) {
		if (load_state_file(gb, fe->pending_load)) {
			printf("frame %llu: loaded state from %s\n", (unsigned long long)gb->frame_count, fe->pending_load);
			if (fe->record_path)
				start_recording(fe, gb);
		}
		fe->pending_load = NULL;
	}
}

#if WL3_INTERPRETER
// --poke N:LABEL=VALUE: a byte of the game's memory changed at frame N
static bool poke(GB *gb, const char *spec, bool only_check)
{
	int frame, bank;
	unsigned value;
	char label[128];
	uint16_t addr;
	if (sscanf(spec, "%d:%127[^=]=%i", &frame, label, (int *)&value) != 3 || !sym_lookup(label, &bank, &addr))
		return false;
	if (only_check || frame != (int)gb->frame_count)
		return true;
	if (addr >= 0xd000 && addr < 0xe000)
		gb->wram[bank][addr - 0xd000] = (uint8_t)value;
	else
		gb_write(gb, addr, (uint8_t)value);
	return true;
}
#endif

static void show_coop_status(Frontend *fe)
{
	char title[256];
	snprintf(title, sizeof(title), "Wario Land 3 - %s", coop_status());
	if (!strcmp(title, fe->title))
		return;
	strcpy(fe->title, title);
	if (fe->window)
		SDL_SetWindowTitle(fe->window, title);
	printf("%s\n", coop_status());
	fflush(stdout);
}

// Between two frames of the game, where states are saved and loaded
static void on_loop(GB *gb)
{
	Frontend *fe = gb->user;
	do_pending(fe, gb);
	if (fe->quit)
		shutdown(fe, gb);
#if WL3_INTERPRETER
	for (int i = 0; i < fe->npokes; i++)
		poke(gb, fe->pokes[i], false);
#endif
	if (coop_active()) {
		for (int i = 0; i < fe->ngo_frames; i++)
			if (fe->go_frames[i] == (int)gb->frame_count)
				coop_go_to_partner();
		for (int i = 0; i < fe->nsays; i++)
			if (fe->says[i].frame == (int)gb->frame_count)
				coop_say(fe->says[i].path);
		coop_frame(gb);
		show_coop_status(fe);
	}
#if WL3_INTERPRETER
	if (!game_can_play(gb)) // a loaded one's: on the CPU until it can
		longjmp(*(jmp_buf *)gb->reset_unwind, 1);
#endif
}

static void on_frame(GB *gb)
{
	Frontend *fe = gb->user;
	int frame = (int)gb->frame_count;

	for (int i = 0; i < fe->nshots; i++) {
		if (fe->shots[i].frame == frame) {
			if (png_write(fe->shots[i].path, gb->ppu.framebuffer, GB_SCREEN_W, GB_SCREEN_H))
				printf("frame %d: wrote %s\n", frame, fe->shots[i].path);
		}
	}
	for (int i = 0; i < fe->nstate_saves; i++)
		if (fe->state_saves[i].frame == frame)
			fe->pending_save = fe->state_saves[i].path;

	if (gb->sram_dirty)
		fe->frames_since_sram_write = 0;
	else if (fe->frames_since_sram_write >= 0)
		fe->frames_since_sram_write++;
	// Flush saves shortly after the game stops writing.
	if (fe->frames_since_sram_write == 30 && fe->sav_path) {
		gb_save_sram(gb, fe->sav_path);
		fe->frames_since_sram_write = -1;
	}
	gb->sram_dirty = false;

#if WL3_INTERPRETER
	if (fe->trace) {
		uint16_t pc = gb->cpu.pc;
		const char *name = sym_name_at(pc < 0x4000 ? 0 : gb->rom_bank, pc);
		printf("frame %d: pc=%02x:%04x (%s) sp=%04x ime=%d ie=%02x if=%02x lcdc=%02x halt=%d\n", frame,
			gb->rom_bank, pc, name ? name : "?", gb->cpu.sp, gb->cpu.ime, gb->ie, gb->io[0x0f],
			gb->io[0x40], gb->cpu.halted);
	}

	if (fe->nwatch) {
		printf("frame %d:", frame);
		for (int i = 0; i < fe->nwatch; i++)
			printf(" %s=%02x", fe->watch_names[i], gb_read(gb, fe->watch[i]));
		printf("\n");
	}
#endif

	if (fe->wav) {
		fwrite(gb->apu.buffer, 4, (size_t)gb->apu.buffer_len, fe->wav);
		fe->wav_frames += (uint32_t)gb->apu.buffer_len;
	}

	uint8_t scripted = fe->have_script ? input_buttons(&fe->script, frame) : 0;
	if (fe->headless) {
		gb->apu.buffer_len = 0;
		gb->joypad = scripted;
	} else {
		SDL_UpdateTexture(fe->texture, NULL, gb->ppu.framebuffer, GB_SCREEN_W * 4);
		SDL_RenderClear(fe->renderer);
		SDL_RenderCopy(fe->renderer, fe->texture, NULL, NULL);
		if (coop_active())
			draw_chat(fe);
		SDL_RenderPresent(fe->renderer);

		handle_events(fe);
		gb->joypad = keyboard_buttons(fe) | scripted;
		pace_frame(fe, gb);
	}
	if (fe->record_path)
		recorder_frame(&fe->recorder, frame, gb->joypad);

	if (fe->stop_frame && frame >= fe->stop_frame)
		fe->quit = true;
	// Normally the main loop quits, between instructions. If native code is
	// mid-routine and stays there, quit from here instead.
	if (fe->quit && ++fe->quit_wait_frames > 2)
		shutdown(fe, gb);
}

static bool frontend_init(Frontend *fe, int scale)
{
	if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_GAMECONTROLLER) < 0) {
		fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
		return false;
	}
	fe->window = SDL_CreateWindow("Wario Land 3", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
		GB_SCREEN_W * scale, GB_SCREEN_H * scale, SDL_WINDOW_RESIZABLE);
	if (!fe->window) {
		fprintf(stderr, "SDL_CreateWindow: %s\n", SDL_GetError());
		return false;
	}
	fe->renderer = SDL_CreateRenderer(fe->window, -1, SDL_RENDERER_ACCELERATED);
	if (!fe->renderer)
		fe->renderer = SDL_CreateRenderer(fe->window, -1, 0);
	SDL_RenderSetLogicalSize(fe->renderer, GB_SCREEN_W, GB_SCREEN_H);
	SDL_RenderSetIntegerScale(fe->renderer, SDL_TRUE);
	fe->texture = SDL_CreateTexture(fe->renderer, SDL_PIXELFORMAT_ARGB8888,
		SDL_TEXTUREACCESS_STREAMING, GB_SCREEN_W, GB_SCREEN_H);

	SDL_AudioSpec want = {0}, have;
	want.freq = AUDIO_SAMPLE_RATE;
	want.format = AUDIO_S16SYS;
	want.channels = 2;
	want.samples = 1024;
	SDL_StopTextInput(); // (on from the start; only the chat wants it)
	fe->audio = SDL_OpenAudioDevice(NULL, 0, &want, &have, 0);
	if (fe->audio)
		SDL_PauseAudioDevice(fe->audio, 0);
	else
		fprintf(stderr, "no audio: %s\n", SDL_GetError());
	return true;
}

static void usage(const char *argv0)
{
	fprintf(stderr,
		"usage: %s [options]\n"
		"  --rom PATH            your Wario Land 3 ROM (default: " WL3_DEFAULT_ROM ",\n"
		"                        else warioland3.gbc next to the executable)\n"
#if WL3_INTERPRETER
		"  --assets DIR          play from the game's data in this folder, extracted\n"
		"                        from the ROM first if it isn't there\n"
#else
		"                        only needed once, to extract the game's data\n"
		"  --assets DIR          the folder of the game's data (default: assets next\n"
		"                        to the executable)\n"
#endif
		"  --sav PATH            battery save file (default: warioland3.sav next to\n"
		"                        the ROM, or without one, the assets; headless\n"
		"                        runs only use one if this is given)\n"
		"  --scale N             window scale (default 4)\n"
		"\n"
		"  --record PATH         record your input to an input script (plus PATH.state)\n"
		"  --input PATH          play an input script (see src/input.h for the format)\n"
		"  --load-state PATH     start from a save state\n"
		"  --save-state N:PATH   save a state at frame N (repeatable)\n"
		"\n"
		"  --host [PORT]         let another player join your game (default port 27015)\n"
		"  --join ADDRESS[:PORT] join another player's game; it's saved in a file of\n"
		"                        its own, not over yours\n"
		"\n"
		"  --headless            no window or audio\n"
		"  --frames N            stop after running N frames\n"
		"  --screenshot N:PATH   write a PNG of frame N (repeatable)\n"
		"  --wav PATH            record the audio output\n"
#if WL3_INTERPRETER
		"\n"
		"  development:\n"
		"  --original            run the original's code\n"
		"  --game                use the game's code even when recording or\n"
		"                        replaying (which otherwise use the original's timing)\n"
		"  --trace-write PATH    replay --input in the asm and write its per-frame trace\n"
		"  --trace-check PATH    replay --input with the game and compare\n"
		"                        every game frame against the trace\n"
		"  --screen-diffs DIR    with --trace-check: write a picture of each frame\n"
		"                        the asm tore (the asm's, the port's before and\n"
		"                        after the update) and a report\n"
		"  --trace               print CPU state every frame\n"
		"  --break LABEL         print recent instructions whenever LABEL is reached\n"
		"  --watch LABEL         print the byte at LABEL every frame (repeatable)\n"
		"  --poke N:LABEL=VALUE  change the byte at LABEL at frame N (repeatable)\n"
#endif
		"  --coop-step LAG       with --host or --join: each game waits for the other's\n"
		"                        every frame, or the one LAG frames before, so that\n"
		"                        it's always the same (for tests)\n"
		"  --go-at N             go to the other player at frame N, as with F8\n"
		"  --say N:TEXT          say it to the other player at frame N (repeatable)\n"
		"\n"
		"Frame numbers count from power-on, and carry on from a loaded state.\n"
		"\n"
		"keys: arrows, X = A, Z = B, Enter or Space = Start, Backspace = Select,\n"
		"      Tab = fast forward, F5 = save state, F7 = load state,\n"
		"      F8 = go to the other player, F11 = fullscreen, Esc = quit\n"
		"      With another player, Enter is the chat (and Space still Start).\n",
		argv0);
}

static char *replace_ext(const char *path, const char *ext)
{
	size_t n = strlen(path);
	const char *dot = strrchr(path, '.');
	if (dot && !strchr(dot, '/') && !strchr(dot, '\\'))
		n = (size_t)(dot - path);
	char *out = malloc(n + strlen(ext) + 1);
	memcpy(out, path, n);
	strcpy(out + n, ext);
	return out;
}

static bool file_exists(const char *path)
{
	FILE *f = fopen(path, "rb");
	if (f)
		fclose(f);
	return f != NULL;
}

static const char *beside_executable(const char *name)
{
	char *base = SDL_GetBasePath();
	char *path = malloc((base ? strlen(base) : 0) + strlen(name) + 1);
	strcpy(path, base ? base : "");
	strcat(path, name);
	SDL_free(base);
	return path;
}

// The default ROM, else warioland3.gbc next to the executable.
static const char *default_rom(void)
{
	if (file_exists(WL3_DEFAULT_ROM))
		return WL3_DEFAULT_ROM;
	const char *path = beside_executable("warioland3.gbc");
	return file_exists(path) ? path : WL3_DEFAULT_ROM;
}

// The game reads its data from the ROM by address, so it only works with the
// exact ROM its labels were built from.
static bool check_rom(const GB *gb, const char *path)
{
	char sha1[41];
	sha1_hex(gb->rom, gb->rom_size, sha1);
	if (!strcmp(sha1, WL3_ROM_SHA1))
		return true;
	fprintf(stderr,
		"%s is not the Wario Land 3 ROM this port was built for\n"
		"  its SHA-1:  %s\n"
		"  expected:   %s\n"
		"(Wario Land 3 for the Game Boy Color, worldwide release)\n",
		path, sha1, WL3_ROM_SHA1);
	return false;
}

// Playing from the assets' files, extracted from the ROM the first time
static bool load_assets(GB *gb, const char *rom_path, const char *folder)
{
	if (!assets_exist(folder)) {
		if (!file_exists(rom_path)) {
			fprintf(stderr,
				"The game's data isn't in %s yet, and there's no ROM to extract it from:\n"
				"put your Wario Land 3 ROM at %s, or give it with --rom PATH\n", folder, rom_path);
			return false;
		}
		bool ok = gb_init(gb, rom_path) && check_rom(gb, rom_path);
		if (ok) {
			fprintf(stderr, "extracting the game's data from %s to %s\n", rom_path, folder);
			ok = assets_extract(gb->rom, gb->rom_size, folder);
		}
		gb_free(gb);
		if (!ok)
			return false;
	}
	if (!gb_init(gb, NULL) || !assets_load(gb, folder))
		return false;
#if WL3_INTERPRETER
	static GB original;
	if (file_exists(rom_path) && gb_init(&original, rom_path) && check_rom(&original, rom_path))
		assets_compare_with(gb, original.rom);
#endif
	return true;
}

// The player's save or quick save state: next to the ROM (where it stays if
// the ROM goes), or without one, next to the assets
static const char *player_file(const char *rom_path, const char *assets_path, const char *ext)
{
	const char *by_rom = replace_ext(rom_path, ext);
	if (!assets_path || file_exists(by_rom) || file_exists(rom_path))
		return by_rom;
	size_t n = strlen(assets_path);
	while (n && (assets_path[n - 1] == '/' || assets_path[n - 1] == '\\'))
		n--;
	while (n && assets_path[n - 1] != '/' && assets_path[n - 1] != '\\')
		n--;
	char *path = malloc(n + sizeof("warioland3") + strlen(ext));
	memcpy(path, assets_path, n);
	strcpy(path + n, "warioland3");
	strcat(path, ext);
	return path;
}

static bool parse_frame_file(char *spec, FrameFile *out)
{
	char *colon = strchr(spec, ':');
	// Allow Windows drive letters in the path: only split at the first colon.
	if (!colon || colon == spec)
		return false;
	*colon = 0;
	out->frame = atoi(spec);
	out->path = colon + 1;
	return true;
}

int main(int argc, char **argv)
{
	const char *rom_path = NULL, *assets_path = NULL;
	const char *sav_path = NULL, *input_path = NULL, *load_state = NULL;
	int scale = 4, run_frames = 0;
	int host_port = 0;
	const char *join_address = NULL;
#if WL3_INTERPRETER
	const char *break_sym = NULL;
	static bool force_original = false, force_game = false; // (kept over reset's jump)
	const char *trace_write_path = NULL, *trace_check_path = NULL;
#endif
	static Frontend fe;

	for (int i = 1; i < argc; i++) {
		const char *a = argv[i];
		const char *next = i + 1 < argc ? argv[i + 1] : NULL;
		if (!strcmp(a, "--help") || !strcmp(a, "-h")) {
			usage(argv[0]);
			return 0;
		}
		else if (!strcmp(a, "--rom") && next) rom_path = argv[++i];
		else if (!strcmp(a, "--assets") && next) assets_path = argv[++i];
		else if (!strcmp(a, "--sav") && next) sav_path = argv[++i];
		else if (!strcmp(a, "--scale") && next) scale = atoi(argv[++i]);
		else if (!strcmp(a, "--input") && next) input_path = argv[++i];
		else if (!strcmp(a, "--record") && next) fe.record_path = argv[++i];
		else if (!strcmp(a, "--load-state") && next) load_state = argv[++i];
		else if (!strcmp(a, "--frames") && next) run_frames = atoi(argv[++i]);
		else if (!strcmp(a, "--headless")) fe.headless = true;
		else if (!strcmp(a, "--host")) {
			host_port = COOP_DEFAULT_PORT;
			if (next && next[0] >= '0' && next[0] <= '9')
				host_port = atoi(argv[++i]);
		}
		else if (!strcmp(a, "--join") && next) join_address = argv[++i];
		else if (!strcmp(a, "--coop-step") && next) coop_play_in_step(atoi(argv[++i]));
		else if (!strcmp(a, "--go-at") && next && fe.ngo_frames < 8) fe.go_frames[fe.ngo_frames++] = atoi(argv[++i]);
		else if (!strcmp(a, "--say") && next && fe.nsays < 16) {
			if (!parse_frame_file(argv[++i], &fe.says[fe.nsays++])) {
				usage(argv[0]);
				return 1;
			}
		}
#if WL3_INTERPRETER
		else if (!strcmp(a, "--game") || !strcmp(a, "--hooks")) force_game = true;
		else if (!strcmp(a, "--original") || !strcmp(a, "--no-hooks")) force_original = true;
		else if (!strcmp(a, "--screen-diffs") && next) trace_screen_diffs(argv[++i]);
		else if (!strcmp(a, "--trace-write") && next) trace_write_path = argv[++i];
		else if (!strcmp(a, "--trace-check") && next) trace_check_path = argv[++i];
		else if (!strcmp(a, "--trace")) fe.trace = true;
		else if (!strcmp(a, "--poke") && next && fe.npokes < 64) fe.pokes[fe.npokes++] = argv[++i];
		else if (!strcmp(a, "--break") && next) break_sym = argv[++i];
		else if (!strcmp(a, "--watch") && next && fe.nwatch < 16) fe.watch_names[fe.nwatch++] = argv[++i];
#else
		else if (!strcmp(a, "--game") || !strcmp(a, "--hooks")) {} // always
#endif
		else if (!strcmp(a, "--wav") && next) {
			fe.wav = fopen(argv[++i], "wb");
			if (fe.wav)
				wav_header(&fe);
		} else if (!strcmp(a, "--screenshot") && next && fe.nshots < 64) {
			if (!parse_frame_file(argv[++i], &fe.shots[fe.nshots++])) {
				usage(argv[0]);
				return 1;
			}
		} else if (!strcmp(a, "--save-state") && next && fe.nstate_saves < 64) {
			if (!parse_frame_file(argv[++i], &fe.state_saves[fe.nstate_saves++])) {
				usage(argv[0]);
				return 1;
			}
		} else {
			usage(argv[0]);
			return 1;
		}
	}

	static GB gb;
	if (!rom_path)
		rom_path = default_rom();
#if !WL3_INTERPRETER
	if (!assets_path)
		assets_path = beside_executable("assets");
#endif
	if (assets_path ? !load_assets(&gb, rom_path, assets_path) : !gb_init(&gb, rom_path) || !check_rom(&gb, rom_path))
		return 1;
#if WL3_INTERPRETER
	if (break_sym) {
		int bank;
		uint16_t addr;
		if (!sym_lookup(break_sym, &bank, &addr)) {
			fprintf(stderr, "unknown label %s\n", break_sym);
			return 1;
		}
		cpu_set_breakpoint(bank, addr);
	}
	for (int i = 0; i < fe.npokes; i++) {
		if (!poke(&gb, fe.pokes[i], true)) {
			fprintf(stderr, "can't do --poke %s (N:LABEL=VALUE)\n", fe.pokes[i]);
			return 1;
		}
	}
	for (int i = 0; i < fe.nwatch; i++) {
		int bank;
		if (!sym_lookup(fe.watch_names[i], &bank, &fe.watch[i])) {
			fprintf(stderr, "unknown label %s\n", fe.watch_names[i]);
			return 1;
		}
	}
	// The game's own code takes no emulated time, so it spends less time on
	// slow frames and loading than the original does, and button presses at
	// fixed frame numbers land at different moments. Recordings and replays
	// therefore use the original's code and timing: then a recording stays
	// valid whatever changes in the game, and replays exactly in the
	// traces (which always use that timing).
	// (Two play together only in the game's own code.)
	const bool original = !host_port && !join_address
		&& (force_original || ((fe.record_path || input_path) && !force_game));
#else
	// (a recording made here replays the same way elsewhere with --game)
	const bool original = false;
#endif
	if (!original)
		gb.ppu.draw_frame = native_draw_frame;

	if (input_path) {
		if (!input_load(&fe.script, input_path)) {
			fprintf(stderr, "can't read input script %s\n", input_path);
			return 1;
		}
		fe.have_script = true;
		if (!load_state)
			load_state = fe.script.state_path;
	}

#if WL3_INTERPRETER
	if (trace_write_path || trace_check_path) {
		if (load_state && !savestate_load_file(&gb, load_state))
			return 1;
		int end = run_frames ? (int)gb.frame_count + run_frames :
			(fe.have_script ? input_end(&fe.script) : 3000);
		const InputScript *script = fe.have_script ? &fe.script : NULL;
		if (trace_write_path)
			return trace_write(&gb, script, end, trace_write_path) ? 0 : 1;
		return trace_check(&gb, script, trace_check_path) ? 0 : 1;
	}
#endif

	// Headless runs are tests and tools: they leave the player's save alone
	// unless asked otherwise.
	fe.sav_path = sav_path ? sav_path : (fe.headless ? NULL : player_file(rom_path, assets_path, join_address ? ".coop.sav" : ".sav"));
	if (fe.sav_path)
		gb_load_sram(&gb, fe.sav_path);
	fe.frames_since_sram_write = -1;
	fe.state_path = player_file(rom_path, assets_path, ".state");

	if (load_state && !load_state_file(&gb, load_state))
		return 1;
	if (run_frames)
		fe.stop_frame = (int)gb.frame_count + run_frames;
	else if (fe.headless && fe.have_script)
		fe.stop_frame = input_end(&fe.script);
	if (fe.record_path)
		start_recording(&fe, &gb);

	if (host_port && join_address) {
		fprintf(stderr, "a game is either hosted or joined\n");
		return 1;
	}
	if (host_port && !coop_host(host_port)) {
		fprintf(stderr, "can't host a game on port %d: is another one running?\n", host_port);
		return 1;
	}
	if (join_address && !coop_join(join_address)) {
		fprintf(stderr, "%s isn't an address to join (ADDRESS or ADDRESS:PORT)\n", join_address);
		return 1;
	}

	if (!fe.headless && !frontend_init(&fe, scale))
		return 1;
	gb.frame_cb = on_frame;
	gb.loop_cb = on_loop;
	gb.user = &fe;

#if WL3_INTERPRETER
	// The CPU runs the original; or, for the game, only a state saved in the
	// middle of the original's code, to where the game goes on from it. A
	// loaded state comes back here for that.
	static jmp_buf reset;
	gb.reset_unwind = &reset;
	setjmp(reset);
	while (original || !game_can_play(&gb)) {
		if (fe.pending_save || fe.pending_load || fe.quit) {
			do_pending(&fe, &gb);
			if (fe.quit)
				shutdown(&fe, &gb);
		}
		gb_tick(&gb, cpu_step(&gb));
	}
#endif
	game_play(&gb);
	return 0;
}
