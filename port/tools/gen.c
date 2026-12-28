// Build-time code generator for the port.
//
//   gen syms <warioland3.sym> <warioland3.gbc> <out.h>
//     Turns the linker's symbol file into C constants, so ported code can
//     refer to labels from the disassembly by name:
//       RAM labels:  #define wROMBank 0xc5ff / #define BANK_wROMBank 0x00
//       ROM labels:  #define ADDR_Foo 0x4a12 / #define BANK_Foo 0x05
//     and what identifies the ROM they belong to, WL3_ROM_SHA1 etc.
//
//   gen consts <state.asm> <out.h>
//     Turns an rgbasm state dump (rgbasm -s equ:state.asm) of the
//     disassembly's includes into C constants: every DEF ... EQU and const
//     from src/constants, with the exact value the assembler computed.
//
//   gen symtab <warioland3.sym> <out.c>
//     Builds the whole symbol table (local labels too) into the development
//     build, for its tests and reports.
//
//   gen ram <warioland3.sym> <out.h>
//     Lists the RAM labels (wFoo, hFoo) with C++ names for the C++ modules
//     (src/native/native.hpp): WRAM(foo_bar, wFooBar) / HRAM(...), one per
//     label, wFooBar -> foo_bar.
//
//   gen ports <out.c> <list of files>
//     In the files listed (tests/hooks), finds every PORT(Name) / PORT_JUMP(Name) / PORT_EX(Name, ...) and writes the
//     table that registers them as hooks at startup.
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../src/sha1.h"

// The file name without its directories, so generated files don't depend
// on where the repository is checked out.
static const char *base_name(const char *path)
{
	const char *b = path;
	for (const char *p = path; *p; p++)
		if (*p == '/' || *p == '\\')
			b = p + 1;
	return b;
}

static int valid_c_ident(const char *s)
{
	if (!isalpha((unsigned char)*s) && *s != '_')
		return 0;
	for (; *s; s++)
		if (!isalnum((unsigned char)*s) && *s != '_')
			return 0;
	return 1;
}

typedef struct {
	char sha1[41];
	uint32_t crc32;
	long size;
} Identity;

static uint32_t crc32_of(const uint8_t *data, size_t size)
{
	uint32_t c = 0xffffffffu;
	for (size_t i = 0; i < size; i++) {
		c ^= data[i];
		for (int k = 0; k < 8; k++)
			c = (c & 1) ? 0xedb88320u ^ (c >> 1) : c >> 1;
	}
	return ~c;
}

// What identifies a ROM; false if it can't be read
static int identify(const char *rom, Identity *id)
{
	FILE *r = fopen(rom, "rb");
	if (!r) {
		fprintf(stderr, "gen: can't read %s\n", rom);
		return 0;
	}
	fseek(r, 0, SEEK_END);
	long size = ftell(r);
	fseek(r, 0, SEEK_SET);
	uint8_t *data = malloc(size > 0 ? (size_t)size : 1);
	if (size <= 0 || fread(data, 1, (size_t)size, r) != (size_t)size) {
		fprintf(stderr, "gen: can't read %s\n", rom);
		return 0;
	}
	fclose(r);
	sha1_hex(data, (size_t)size, id->sha1);
	id->crc32 = crc32_of(data, (size_t)size);
	id->size = size;
	free(data);
	return 1;
}

static int gen_syms(const char *in, const char *rom, const char *out)
{
	Identity id;
	if (!identify(rom, &id))
		return 1;
	FILE *f = fopen(in, "r");
	if (!f) {
		fprintf(stderr, "gen: can't read %s\n", in);
		return 1;
	}
	FILE *o = fopen(out, "w");
	if (!o) {
		fprintf(stderr, "gen: can't write %s\n", out);
		return 1;
	}
	fprintf(o, "// Generated from %s by port/tools/gen.c. Do not edit.\n", base_name(in));
	fprintf(o, "#ifndef WL3_SYMS_H\n#define WL3_SYMS_H\n\n");
	fprintf(o, "// The ROM these labels are of\n#define WL3_ROM_SHA1 \"%s\"\n", id.sha1);
	fprintf(o, "#define WL3_ROM_CRC32 0x%08xu\n#define WL3_ROM_SIZE 0x%lx\n\n", (unsigned)id.crc32, id.size);
	char line[512];
	while (fgets(line, sizeof(line), f)) {
		unsigned bank, addr;
		char name[400];
		if (line[0] == ';' || sscanf(line, "%x:%x %399s", &bank, &addr, name) != 3)
			continue;
		// a local label in ROM (Foo.bar): ADDR_Foo__bar
		char *dot = strchr(name, '.');
		if (dot && addr < 0x8000) {
			*dot = 0;
			if (valid_c_ident(name) && valid_c_ident(dot + 1))
				fprintf(o, "#define ADDR_%s__%s 0x%04x\n#define BANK_%s__%s 0x%02x\n", name, dot + 1, addr, name, dot + 1, bank);
			continue;
		}
		if (!valid_c_ident(name))
			continue; // other local labels and anonymous ones
		if (addr >= 0x8000) {
			fprintf(o, "#define %s 0x%04x\n#define BANK_%s 0x%02x\n", name, addr, name, bank);
		} else {
			fprintf(o, "#define ADDR_%s 0x%04x\n#define BANK_%s 0x%02x\n", name, addr, name, bank);
		}
	}
	fprintf(o, "\n#endif\n");
	fclose(f);
	return fclose(o) != 0;
}

// Names for labels the disassembly has only by address
static const char *const names[][2] = {
	{"w2d011", "is_night"},
	{"w2d013", "scene_step"},
	{"w2d014", "scene_frames"},
	{"w2d890", "scene_sub_step"},
	{"w2d891", "scene_sub_frames"},
	{"w2d062", "map_function_step"},
	{"w2d065", "event_status"},
	{"w2d068", "wario_map_level"},
	{"w2d069", "wario_level_y"},
	{"w2d06a", "wario_level_x"},
	{"w2d06f", "path_target_y"},
	{"w2d070", "path_target_x"},
	{"w2d0a0", "path_line_flags"},
	{"w2d0a1", "path_line_steps_left"},
	{"w2d0e0", "level_name_state"},
	{"w2d0e2", "path_preview_frames"},
	{"w2d0e3", "path_preview_step"},
	{"w2d0e4", "temple_visit_step"},
	{"w2d100", "map_wario_y"},
	{"w2d101", "map_wario_x"},
	{"w2d104", "map_wario_duration"},
	{"w2d106", "map_wario_pose"},
	{"w2d107", "map_wario_sprites"},
	{"w2d109", "map_wario_frameset"},
	{"w2d809", "pal_transition_delay"},
	{"wc1ca", "touched_floor"},
	{"wc0e1", "swim_direction"},
	{"wc0dc", "feet_block_row"},
	{"wccec", "object_map_bank"},
	{"wc08a", "hidden_figure_scy"},
	{"wc08b", "hidden_figure_shown_scx"},
	{"wc08c", "hidden_figure_scx"},
	{"wc08d", "hidden_figure_wy"},
	{"wc0c4", "room_bottom_edge"},
	{"wc0c5", "room_top_edge"},
	{"wc0c6", "room_left_edge"},
	{"wc0c7", "room_right_edge"},
	{"wc0d0", "loaded_block_function_bank"},
	{"wc0d4", "camera_y_wait"},
	{"wc0d5", "camera_x_wait"},
	{"wc0e0", "unused_c0e0"},
	{"wc18e", "changed_blocks"},
	{"wc19e", "changed_blocks_end"},
	{"wc19f", "changed_blocks_next"},
	{"wc1c1", "depth_above"},
	{"wc1c2", "depth_below"},
	{"wc1c3", "depth_on_right"},
	{"wc1c4", "depth_on_left"},
	{"wca94", "spike_reaction"},
	{"wcaa1", "level_ob_pals"},
	{"wcedb", "multi_block_sram_bank"},
	{"wcede", "multi_block_flag"},
	{"wcedf", "multi_block_id"},
	{"wcee4", "clear_tiles_queued"},
	{"wceee", "good_save_copies"},
	{"wceef", "restored_save_copies"},
	{"wcef1", "save_check_step"},
	{"w1d149", "jamano_skulls_out"},
	{"w1d14b", "hidden_figure_hands_attack"},
	{"w1d14c", "left_hand_hit"},
	{"w1d14d", "right_hand_hit"},
	{"w1d14e", "hidden_figure_grab"},
	{"w1d14f", "left_hand_grab"},
	{"w1d150", "right_hand_grab"},
	{"w1d151", "hidden_figure_hands_back_off"},
	{"w1d15a", "hidden_figure_lives"},
	{"w1d15b", "right_hand_stuck"},
	{"w1d15c", "left_hand_stuck"},
	{"w1d15d", "hidden_figure_carries_wario"},
	{"w1d15e", "hidden_figure_swept"},
	{"w1d15f", "hidden_figure_hands_fall"},
	{"w1d160", "hidden_figure_sweeps"},
	{"w1d161", "hidden_figure_attacks"},
	{"w1d162", "hidden_figure_slams_left"},
	{"w1d800", "golf_area"},
	{"w1db00", "golf_bg_pals"},
	{"w1db90", "golf_queued_tiles"},
	{"w1dc00", "golf_building_state"},
	{"w1dc01", "golf_next_hole_state"},
	{"w1dc0b", "golf_pin_flag_counter"},
	{"w1dc13", "golf_attributes_dma_length"},
	{"w1dc20", "golf_para_goom_stopped"},
	{"w1dc21", "golf_view_jumped"},
	{"w1dc3e", "golf_block"},
	{"w1dc47", "golf_terrain_landed_on"},
	{"w1dc51", "golf_shot_frames"},
	{"w1dc53", "golf_terrain_before_shot"},
	{"w2d015", "unused_scene_byte"},
	{"w2d018", "temp_unused_scene_byte"},
	{"w2d02c", "bar_transition_param"},
	{"w2d031", "animated_tiles_to_copy"},
	{"w2d044", "cliffs_gfx"},
	{"w2d049", "sea_shaking"},
	{"w2d072", "path_leg"},
	{"w2d074", "level_arrow_tiles1"},
	{"w2d076", "level_arrow_tiles2"},
	{"w2d078", "unused_2d078"},
	{"w2d07c", "moon_rising"},
	{"w2d07d", "moon_moving"},
	{"w2d07f", "queued_map_tiles"},
	{"w2d096", "unused_2d096"},
	{"w2d0a2", "path_line_longer"},
	{"w2d0a3", "path_line_accumulated"},
	{"w2d0a4", "path_line_shorter"},
	{"w2d0a5", "path_line_step_y"},
	{"w2d0a6", "path_line_step_x"},
	{"w2d0b5", "queued_vdma"},
	{"w2d0c0", "unused_2d0c0"},
	{"w2d0e5", "temple_visit_frames"},
	{"w2d0ee", "time_attack_score_hi"},
	{"w2d0ef", "time_attack_score_lo"},
	{"w2d10c", "shown_level_arrows"},
	{"w2d10d", "map_step_sfx_frames"},
	{"w2d10e", "map_run"},
	{"w2d14c", "scene_wario_sounds"},
	{"w2d14e", "scene_wario_animation_finished"},
	{"w2d150", "wario_flicker_step"},
	{"w2d151", "wario_flicker_frames"},
	{"wd152", "prologue_note3"},
	{"wd153", "prologue_note4"},
	{"wd154", "prologue_note5"},
	{"wd155", "prologue_note6"},
	{"w2d800", "preview_arrows"},
	{"w2d801", "unused_2d801"},
	{"w2d807", "fading_colours"},
	{"w2d880", "prologue_fade"},
	{"w2d88b", "preview_arrow_index"},
	{"w2d88e", "preview_wario_y"},
	{"w2d88f", "preview_wario_x"},
	{"w2d892", "wario_bounce_step"},
	{"w2d893", "wario_bounce_frames"},
	{"w2d894", "wario_bounce_shake"},
	{"w2d896", "temple_shake_step"},
	{"w2d897", "temple_shake_frames"},
	{"w2d8a0", "music_boxes_step"},
	{"w2d8a1", "music_boxes_frames"},
	{"w2d8b0", "music_box_glow_step"},
	{"w2d8b1", "music_box_glow_frames"},
	{"w2d8da", "temple_left_hand_step"},
	{"w2d8dc", "temple_right_hand_step"},
	{"w2da04", "temple_scene_state"},
	{"w2df00", "best_time_tiles"},
	{"w2dffd", "event_treasure3"},
	{"w2dffe", "event_treasure2"},
	{"w2dfff", "event_treasure1"},
	{"w3d01a", "frequency_drift_counter"},
	{"w3d025", "music_channels_off"},
	{"w3d280", "backup_bg_pals"},
	{"w3d500", "backup_scy"},
	{"w3d501", "backup_scx"},
	{"w3d50d", "unused_3d50d"},
	{"w4d000", "backup_vram0_tiles0"},
	{"w5d000", "backup_vram0_tiles2"},
	{"w6d000", "backup_vram1_tiles0"},
	{"w7d000", "backup_vram1_tiles2"},
	{"hffa0", "obj_fall_speed"},
	{"hffac", "audio_mod"},
	{"w1d147", "jamano_circling_skulls"},
	{"w1d147", "muddee_hit_state"},
	{"w1d147", "pesce_knocks"},
	{"w1d147", "scowler_flash_frames"},
	{"w1d147", "yellow_belly_hit"},
	{"wcee4", "save_bar_step"},
	{"w2d880", "moved_preview_arrow"},
	{"w2d892", "wario_panic_step"},
	{"w2d893", "wario_panic_frames"},
	{"w2d894", "wario_panicking"},
	{"w2d8a0", "note_staff_step"},
	{"w2d8a1", "note_staff_frames"},
	{"w2d150", "prologue_note1"},
	{"w2d151", "prologue_note2"},
	{"w2d8a0", "plane_parts_step"},
	{"w2d8a1", "plane_parts_frames"},
	{"w2dfff", "printed_level"},
	{"w2dfff", "map_tilemap_bank"},
	{"w2dffe", "pal_cell"},
	{"w2dfff", "pal_treasure"},
	{"hffa0", "flagged_level"},
	{"hffa0", "objects_left"},
	{"wObj1Unk01", "obj1_map_spot_lo"},
	{"wObj1Unk02", "obj1_map_spot_hi"},
	{"wObj1Unk1d", "obj1_touched_side"},
	{"wObj2Unk01", "obj2_map_spot_lo"},
	{"wObj2Unk02", "obj2_map_spot_hi"},
	{"wObj2Unk1d", "obj2_touched_side"},
	{"wObj3Unk01", "obj3_map_spot_lo"},
	{"wObj3Unk02", "obj3_map_spot_hi"},
	{"wObj3Unk1d", "obj3_touched_side"},
	{"wObj4Unk01", "obj4_map_spot_lo"},
	{"wObj4Unk02", "obj4_map_spot_hi"},
	{"wObj4Unk1d", "obj4_touched_side"},
	{"wObj5Unk01", "obj5_map_spot_lo"},
	{"wObj5Unk02", "obj5_map_spot_hi"},
	{"wObj5Unk1d", "obj5_touched_side"},
	{"wObj6Unk01", "obj6_map_spot_lo"},
	{"wObj6Unk02", "obj6_map_spot_hi"},
	{"wObj6Unk1d", "obj6_touched_side"},
	{"wObj7Unk01", "obj7_map_spot_lo"},
	{"wObj7Unk02", "obj7_map_spot_hi"},
	{"wObj7Unk1d", "obj7_touched_side"},
	{"wObj8Unk01", "obj8_map_spot_lo"},
	{"wObj8Unk02", "obj8_map_spot_hi"},
	{"wObj8Unk1d", "obj8_touched_side"},
	{"wCurObjUnk01", "cur_obj_map_spot_lo"},
	{"wCurObjUnk02", "cur_obj_map_spot_hi"},
	{"wCurObjUnk1d", "cur_obj_touched_side"},
	{"wCompassObjUnk7", "compass_obj_script_var"},
	{"wOWUIObj1Unk7", "owui_obj1_script_var"},
	{"wSceneWarioUnk7", "scene_wario_script_var"},
	{"wOWUIObj2Unk7", "owui_obj2_script_var"},
	{"wCurSceneObjUnk7", "cur_scene_obj_script_var"},
	{"wSceneObj1Unk7", "scene_obj1_script_var"},
	{"wSceneObj2Unk7", "scene_obj2_script_var"},
	{"wSceneObj3Unk7", "scene_obj3_script_var"},
	{"wSceneObj4Unk7", "scene_obj4_script_var"},
	{"wSceneObj5Unk7", "scene_obj5_script_var"},
	{"wSceneObj6Unk7", "scene_obj6_script_var"},
	{"wSceneObj7Unk7", "scene_obj7_script_var"},
	{"wSceneObj8Unk7", "scene_obj8_script_var"},
	{"wSceneObj9Unk7", "scene_obj9_script_var"},
	{"wSceneObj10Unk7", "scene_obj10_script_var"},
	{"wSceneObj11Unk7", "scene_obj11_script_var"},
	{"wSceneObj12Unk7", "scene_obj12_script_var"},
	{"wSceneObj13Unk7", "scene_obj13_script_var"},
	{"wSceneObj14Unk7", "scene_obj14_script_var"},
	{"wSceneObj15Unk7", "scene_obj15_script_var"},
	{"wTempTrackUnk02", "temp_track_owner"},
};

// wFooBar -> foo_bar (VBlank counts as one word; an unnamed label such as
// w3d50d -> unk_3d50d). Returns 0 if the result isn't usable.
static int snake_name(const char *label, char *out, size_t size)
{
	for (size_t i = 0; i < sizeof(names) / sizeof(*names); i++) {
		if (!strcmp(names[i][0], label)) {
			snprintf(out, size, "%s", names[i][1]);
			return 1;
		}
	}
	char buf[400];
	snprintf(buf, sizeof(buf), "%s", label + 1); // drop the w / h
	for (char *p = strstr(buf, "VBlank"); p; p = strstr(p + 1, "VBlank"))
		p[1] = 'b';
	int hex = strlen(buf) >= 4;
	for (const char *p = buf; *p; p++)
		hex &= isxdigit((unsigned char)*p) && !isupper((unsigned char)*p);
	size_t n = 0;
	if (hex || isdigit((unsigned char)buf[0]))
		n += snprintf(out, size, "unk_");
	for (size_t i = 0; buf[i] && n + 2 < size; i++) {
		char c = buf[i];
		if (isupper((unsigned char)c) && i > 0) {
			char prev = buf[i - 1], next = buf[i + 1];
			if (islower((unsigned char)prev) || isdigit((unsigned char)prev) ||
			    (isupper((unsigned char)prev) && islower((unsigned char)next)))
				out[n++] = '_';
		}
		out[n++] = (char)tolower((unsigned char)c);
	}
	out[n] = 0;
	static const char *const keywords[] = {"new", "delete", "default", "switch", "case",
		"class", "this", "register", "char", "int", "long", "short", "auto", "break",
		"continue", "return", "for", "while", "do", "if", "else", "goto", "union", "struct"};
	for (size_t i = 0; i < sizeof(keywords) / sizeof(*keywords); i++)
		if (!strcmp(out, keywords[i]) && n + 1 < size) {
			out[n++] = '_';
			out[n] = 0;
		}
	return valid_c_ident(out);
}

// The 16-bit fields native code uses whole, by the byte order the game keeps
// each in (BE: its high byte first): words, WRAM_BE(foo, wFoo) and so on
static const char *const be_words[] = {
	"wCameraSCY",
	"wCameraSCX",
	"wTransformationDuration",
	"wActionHelpWarioOAMPtr",
	"wWarioOAMPtr",
	"wWarioFramesetPtr",
	"wDMASourcePtr",
	"wPendingDMASourcePtr",
	"wPendingDMADestinationPtr",
	"wCompressedLevelBlockMapPtr",
	"wObjPtr",
	"hMusicIDBackup",
	"wGolfOAMPtr",
	"wWarioPalsPtr",
	"wGolfWarioTilesPtr",
	"wRoomPalCyclePtr",
	"wNumCoins",
	"wGolfNumCoins",
	"wNumCollectedTreasures",
	"w2d044",
	"wCreditsMusicBoxOAMPtr",
	"wChecksum",
};
static const char *const le_words[] = {
	"wPendingCharDest",
	"wGolfXScroll",
	"wTempGolfXScroll",
	"wGolfParaGoomXPos",
	"wLastGolfParaGoomXPos",
	"wGolfHoleHoleXPos",
	"wShotYVel",
	"wCurSoundID",
	"hCallFuncPointer",
	"wDoorTransitionEffectBGPtr",
	"wWarioTileBGPtr",
	"hPickedUpObjPos",
	"w1dc3e",
	"w2d107",
	"w2d109",
	"wAudioBankCallback",
	"wAudioCmdPtr",
	"wCurChannelPtr",
	"wCurSceneObjPtr",
	"wCurTrackPtr",
	"wGolfParaGoomYPos",
	"wGolfWarioTargetXPos",
	"wGolfWarioXPos",
	"wLastGolfParaGoomYPos",
	"wLoadedMusic",
	"wOWSceneParamsPtr",
	"wOWTilemapPtr",
	"wSceneWarioOAMPtr",
	"wTempOWTilemapPtr",
	"wUnlockedLevelArrowsPtr",
	"wTempOWSceneParamsPtr",
};
static const char *word_order(const char *label)
{
	for (size_t i = 0; i < sizeof(be_words) / sizeof(be_words[0]); i++)
		if (!strcmp(be_words[i], label))
			return "_BE";
	for (size_t i = 0; i < sizeof(le_words) / sizeof(le_words[0]); i++)
		if (!strcmp(le_words[i], label))
			return "_LE";
	return "";
}

static int gen_ram(const char *in, const char *out)
{
	FILE *f = fopen(in, "r");
	if (!f) {
		fprintf(stderr, "gen: can't read %s\n", in);
		return 1;
	}
	FILE *o = fopen(out, "w");
	if (!o) {
		fprintf(stderr, "gen: can't write %s\n", out);
		return 1;
	}
	fprintf(o, "// Generated from %s by port/tools/gen.c. Do not edit.\n", base_name(in));
	fprintf(o, "// The RAM labels' C++ names, for src/native/native.hpp.\n");
	static char seen[8192][64];
	int nseen = 0;
	char line[512];
	while (fgets(line, sizeof(line), f)) {
		unsigned bank, addr;
		char label[400], name[400];
		if (line[0] == ';' || sscanf(line, "%x:%x %399s", &bank, &addr, label) != 3)
			continue;
		if (addr < 0xc000 || (label[0] != 'w' && label[0] != 'h') || !valid_c_ident(label))
			continue;
		if (!snake_name(label, name, sizeof(name) - 8) || strlen(name) >= 56)
			continue;
		int dup = 0;
		for (int i = 0; i < nseen && !dup; i++)
			dup = !strcmp(seen[i], name);
		if (dup) // two labels with one name: the second gets its address
			snprintf(name + strlen(name), 8, "_%04x", addr);
		if (nseen < 8192)
			snprintf(seen[nseen++], sizeof(seen[0]), "%s", name);
		if (label[0] == 'w')
			fprintf(o, "WRAM%s(%s, %s, %u)\n", word_order(label), name, label, bank);
		else
			fprintf(o, "HRAM%s(%s, %s)\n", word_order(label), name, label);
		// its other names in the table: other things kept there
		int first = 1;
		for (size_t i = 0; i < sizeof(names) / sizeof(*names); i++) {
			if (strcmp(names[i][0], label))
				continue;
			if (!first && label[0] == 'w')
				fprintf(o, "WRAM%s(%s, %s, %u)\n", word_order(label), names[i][1], label, bank);
			else if (!first)
				fprintf(o, "HRAM%s(%s, %s)\n", word_order(label), names[i][1], label);
			first = 0;
		}
	}
	fclose(f);
	return fclose(o) != 0;
}

// asm constants whose names already mean something in C.
static const char *const skip_consts[] = {"NULL"};

static int gen_consts(const char *in, const char *out)
{
	FILE *f = fopen(in, "r");
	if (!f) {
		fprintf(stderr, "gen: can't read %s\n", in);
		return 1;
	}
	FILE *o = fopen(out, "w");
	if (!o) {
		fprintf(stderr, "gen: can't write %s\n", out);
		return 1;
	}
	fprintf(o, "// Generated from the disassembly's constants by port/tools/gen.c. Do not edit.\n");
	fprintf(o, "#ifndef WL3_CONSTANTS_H\n#define WL3_CONSTANTS_H\n\n");
	char line[512];
	while (fgets(line, sizeof(line), f)) {
		char name[400];
		unsigned long value;
		if (sscanf(line, "def %399s equ $%lx", name, &value) != 2 || !valid_c_ident(name))
			continue;
		int skip = 0;
		for (size_t i = 0; i < sizeof(skip_consts) / sizeof(*skip_consts); i++)
			skip |= !strcmp(name, skip_consts[i]);
		if (!skip)
			fprintf(o, "#define %s 0x%lx\n", name, value);
	}
	fprintf(o, "\n#endif\n");
	fclose(f);
	return fclose(o) != 0;
}

static int gen_symtab(const char *in, const char *out)
{
	FILE *f = fopen(in, "r");
	if (!f) {
		fprintf(stderr, "gen: can't read %s\n", in);
		return 1;
	}
	FILE *o = fopen(out, "w");
	if (!o) {
		fprintf(stderr, "gen: can't write %s\n", out);
		return 1;
	}
	fprintf(o, "// Generated from %s by port/tools/gen.c. Do not edit.\n", base_name(in));
	fprintf(o, "#include \"symtab.h\"\n\n");
	fprintf(o, "const SymEntry wl3_syms[] = {\n");
	int n = 0;
	char line[512];
	while (fgets(line, sizeof(line), f)) {
		unsigned bank, addr;
		char name[400];
		if (line[0] == ';' || sscanf(line, "%x:%x %399s", &bank, &addr, name) != 3)
			continue;
		fprintf(o, "\t{\"");
		for (const char *p = name; *p; p++) {
			if (*p == '"' || *p == '\\')
				fputc('\\', o);
			fputc(*p, o);
		}
		fprintf(o, "\", 0x%02x, 0x%04x},\n", bank, addr);
		n++;
	}
	fprintf(o, "};\n\nconst int wl3_nsyms = %d;\n", n);
	fclose(f);
	return fclose(o) != 0;
}

static int gen_ports(const char *out, const char *list_path)
{
	FILE *list = fopen(list_path, "r");
	if (!list) {
		fprintf(stderr, "gen: can't read %s\n", list_path);
		return 1;
	}
	char path[4096];
	char **names = NULL;
	int n = 0, cap = 0;
	while (fgets(path, sizeof(path), list)) {
		path[strcspn(path, "\r\n")] = 0;
		if (!*path)
			continue;
		FILE *f = fopen(path, "r");
		if (!f) {
			fprintf(stderr, "gen: can't read %s\n", path);
			return 1;
		}
		char line[512];
		while (fgets(line, sizeof(line), f)) {
			// Any PORT macro at the start of a line: PORT(Name), PORT_JUMP(Name),
			// PORT_EX(Name, ...)
			if (strncmp(line, "PORT", 4))
				continue;
			// PORT_RAM(Name): native as a RAM hook (ram_code.c), no ROM hook
			if (!strncmp(line, "PORT_RAM", 8))
				continue;
			// PORT_COVERED(Name): implemented inside a C++ module, no hook
			if (!strncmp(line, "PORT_COVERED", 12))
				continue;
			const char *p = line + 4;
			while (*p == '_' || (*p >= 'A' && *p <= 'Z'))
				p++;
			int local = !strncmp(line, "PORT_LOCAL", 10);
			if (*p++ != '(')
				continue;
			size_t len = strcspn(p, ",) \t");
			if (n == cap) {
				cap = cap ? cap * 2 : 256;
				names = realloc(names, (size_t)cap * sizeof(char *));
			}
			// PORT_LOCAL(Parent, local) defines portinfo_Parent__local
			const char *q = p + len;
			size_t len2 = 0;
			if (local) {
				q += strspn(q, ", \t");
				len2 = strcspn(q, ",) \t");
			}
			names[n] = malloc(len + 2 + len2 + 1);
			memcpy(names[n], p, len);
			names[n][len] = 0;
			if (local) {
				strcat(names[n], "__");
				strncat(names[n], q, len2);
			}
			n++;
		}
		fclose(f);
	}
	fclose(list);

	FILE *o = fopen(out, "w");
	if (!o) {
		fprintf(stderr, "gen: can't write %s\n", out);
		return 1;
	}
	fprintf(o, "// Generated by port/tools/gen.c. Do not edit.\n");
	fprintf(o, "#include \"ported.h\"\n\nvoid port_register_object_updates(void); // update_hooks.cpp\n");
	for (int i = 0; i < n; i++)
		fprintf(o, "extern const PortInfo portinfo_%s;\n", names[i]);
	fprintf(o, "\nvoid ported_register_all(void)\n{\n");
	for (int i = 0; i < n; i++)
		fprintf(o, "\tport_register(&portinfo_%s);\n", names[i]);
	fprintf(o, "\tport_register_object_updates();\n}\n");
	return fclose(o) != 0;
}

int main(int argc, char **argv)
{
	if (argc == 5 && !strcmp(argv[1], "syms"))
		return gen_syms(argv[2], argv[3], argv[4]);
	if (argc == 4 && !strcmp(argv[1], "symtab"))
		return gen_symtab(argv[2], argv[3]);
	if (argc == 4 && !strcmp(argv[1], "ram"))
		return gen_ram(argv[2], argv[3]);
	if (argc == 4 && !strcmp(argv[1], "consts"))
		return gen_consts(argv[2], argv[3]);
	if (argc == 4 && !strcmp(argv[1], "ports"))
		return gen_ports(argv[2], argv[3]);
	fprintf(stderr, "usage: gen syms <in.sym> <rom> <out.h> | gen symtab <in.sym> <out.c> |\n"
		"       gen ram <in.sym> <out.h> | gen consts <state.asm> <out.h> | gen ports <out.c> <list of files>\n");
	return 1;
}
