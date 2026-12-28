// A menu_obj_struct (src/macros/wram.asm), as the title screen, game over
// and other menus keep their sprites: y, x, frame and attributes, animated
// by UpdateObjAnim from a frameset; and the menu_obj_ext_struct fields that
// follow it in some.
#pragma once

#include "home/memory.hpp"
#include "home/sprites.hpp"
#include "native.hpp"

extern "C" void port_farcall(GB *gb, int bank, uint16_t addr);

namespace wl3 {

class MenuObject : public Sprite<BANK_wMenuObj1, 12> {
public:
	using Sprite::Sprite;

	uint8_t &frameset_offset() const { return byte(4); }
	uint8_t &duration() const { return byte(5); }
	// menu_obj_ext_struct
	uint8_t &var() const { return byte(8); }
	Big16 &oam_data() const { return word_be(8); } // the action help's
	uint8_t &frameset_bank() const { return byte(10); } // (its OAM data's bank)
	uint8_t &animation_ended() const { return byte(11); }

	// all but animation_ended
	void copy_from(const MenuObject &from) const
	{
		for (int i = 0; i < 11; i++)
			byte(i) = from.byte(i);
	}

	// at (y, x), with a new frame, attributes and animation
	void init(uint8_t y_, uint8_t x_, uint16_t frameset)
	{
		y() = y_;
		x() = x_;
		frame() = 0;
		attributes() = 0;
		set_frameset(frameset);
	}

	// restarts the animation with frameset (stored high byte first)
	void set_frameset(uint16_t frameset)
	{
		frameset_offset() = 0;
		duration() = 0;
		word_be(6) = frameset;
	}

	// UpdateObjAnim, its frameset in the bank mapped or (farcall) in bank;
	// whether the animation restarted (wObjAnimWasReset)
	bool animate(uint8_t bank = 0)
	{
		if (bank)
			home::farcall(gb_, bank, ADDR_UpdateObjAnim, [&] { home::step_animation(gb_, animation(), bank); });
		else
			home::step_animation(gb_, animation());
		return GameState(gb_).obj_anim_was_reset();
	}

	// UpdateObjAnim run from code in code_bank (mapped, its frameset in
	// it): animate() with the frameset read from code_bank
	bool animate_in(uint8_t code_bank)
	{
		home::step_animation(gb_, animation(), code_bank);
		return GameState(gb_).obj_anim_was_reset();
	}

	// UpdateObjAnim through farcall with bank mapped, whatever it is (bank 0
	// too, as hCallFunc maps it)
	bool animate_far(uint8_t bank)
	{
		home::farcall(gb_, bank, ADDR_UpdateObjAnim, [&] { home::step_animation(gb_, animation(), bank); });
		return GameState(gb_).obj_anim_was_reset();
	}

	// LoadSprite with the OAM data at oam, the y relative to the background
	// (wSCY) (or, scrolled false, the y on screen)
	void load_sprite(RomPtr oam, bool scrolled = true)
	{
		set_cur_sprite(scrolled);
		home::load_sprite(gb_, oam);
	}

	// wCurSprite*, for LoadSprite: its y relative to the background (or,
	// scrolled false, on screen)
	void set_cur_sprite(bool scrolled = true) const
	{
		Memory mem(gb_);
		uint8_t scroll = scrolled ? static_cast<uint8_t>(mem.scy()) : 0;
		mem.cur_sprite_y_coord() = static_cast<uint8_t>(y() + OAM_Y_OFS - scroll);
		mem.cur_sprite_x_coord() = static_cast<uint8_t>(x() + OAM_X_OFS);
		mem.cur_sprite_frame() = frame();
		mem.cur_sprite_attributes() = attributes();
	}

private:
	home::Animation animation() const
	{
		return {word_be(6), frame(), frameset_offset(), duration(), GameState(gb_).obj_anim_was_reset()};
	}
};

// A screen's main sprite: its Wario, the intro's plane or the credits' music box
inline MenuObject screen_object(GB *gb) { return MenuObject(gb, wPlaneWario); }

// The menus' and screens' objects, 1 to 11 (the action help's 4 to 7 have
// the longer struct's fields)
inline MenuObject menu_object(GB *gb, int n)
{
	static constexpr uint16_t PLACES[] = {
		wMenuObj1, wMenuObj2, wMenuObj3, wMenuObj4, wMenuObj5, wMenuObj6, wMenuObj7,
		wMenuObj8, wMenuObj9, wMenuObj10, wMenuObj11,
	};
	return MenuObject(gb, PLACES[n - 1]);
}

} // namespace wl3
