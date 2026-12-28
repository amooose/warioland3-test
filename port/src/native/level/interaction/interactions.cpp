// What each interaction does (src/engine/level/object_interactions.asm),
// and the original's routines by name, for the callers elsewhere and for
// the tests.
#include "interactions.hpp"

#include "../frame.hpp"
#include "../wario/hurt.hpp"
#include "../wario/on_fire.hpp"
#include "../wario/swimming.hpp"

namespace wl3::level {

// By OBJ_INTERACTION_*
const Interactions::Handler Interactions::HANDLERS[NUM_OBJ_INTERACTIONS] = {
	&Interactions::pick_up_or_step_on, // OBJ_INTERACTION_00
	&Interactions::touch_enemy, // OBJ_INTERACTION_01
	&Interactions::touch_sting_front, // OBJ_INTERACTION_FRONT_STING
	&Interactions::touch_sting_back, // OBJ_INTERACTION_BACK_STING
	&Interactions::touch_sting_top, // OBJ_INTERACTION_TOP_STING
	&Interactions::sting, // OBJ_INTERACTION_FULL_STING
	&Interactions::touch_in_water, // OBJ_INTERACTION_06
	&Interactions::knock_back_in_water, // OBJ_INTERACTION_07
	&Interactions::touch_sting_in_water, // OBJ_INTERACTION_08
	&Interactions::touch_hard_front, // OBJ_INTERACTION_09
	&Interactions::bump_off, // OBJ_INTERACTION_0A
	&Interactions::bump_off_loudly, // OBJ_INTERACTION_0B
	&Interactions::touch_walkable, // OBJ_INTERACTION_WALKABLE
	&Interactions::take_musical_coin, // OBJ_INTERACTION_MUSICAL_COIN
	&Interactions::set_on_fire, // OBJ_INTERACTION_FIRE
	&Interactions::touch_richtertoffen, // OBJ_INTERACTION_RICHTERTOFFEN
	&Interactions::take_grey_key, // OBJ_INTERACTION_GREY_KEY
	&Interactions::take_red_key, // OBJ_INTERACTION_RED_KEY
	&Interactions::take_green_key, // OBJ_INTERACTION_GREEN_KEY
	&Interactions::take_blue_key, // OBJ_INTERACTION_BLUE_KEY
	&Interactions::touch_grey_chest, // OBJ_INTERACTION_GREY_TREASURE
	&Interactions::touch_red_chest, // OBJ_INTERACTION_RED_TREASURE
	&Interactions::touch_green_chest, // OBJ_INTERACTION_GREEN_TREASURE
	&Interactions::touch_blue_chest, // OBJ_INTERACTION_BLUE_TREASURE
	&Interactions::hold_up, // OBJ_INTERACTION_OMODONMEKA
	&Interactions::touch_silky, // OBJ_INTERACTION_SILKY
	&Interactions::make_fat, // OBJ_INTERACTION_FOOD
	&Interactions::take_coin, // OBJ_INTERACTION_REGULAR_COIN
	&Interactions::electrify, // OBJ_INTERACTION_ELECTRIC
	&Interactions::make_invisible, // OBJ_INTERACTION_INVISIBILITY_POTION
	&Interactions::touch_pneumo, // OBJ_INTERACTION_PNEUMO
	&Interactions::make_zombie, // OBJ_INTERACTION_ZOMBIE_HEAD
	&Interactions::touch_bouncy, // OBJ_INTERACTION_BOUNCY
	&Interactions::touch_fire_bot, // OBJ_INTERACTION_FIRE_BOT
	&Interactions::touch_solid, // OBJ_INTERACTION_SOLID
	&Interactions::touch_omodon, // OBJ_INTERACTION_OMODON
	&Interactions::touch_orange_bird, // OBJ_INTERACTION_ORANGE_BIRD
	&Interactions::make_vampire, // OBJ_INTERACTION_VAMPIRE
	&Interactions::put_in_bubble, // OBJ_INTERACTION_BUBBLE
	&Interactions::freeze, // OBJ_INTERACTION_ICE
	&Interactions::hang_on_owl, // OBJ_INTERACTION_OWL
	&Interactions::hang_on_rail, // OBJ_INTERACTION_RAIL
	&Interactions::touch_haridama, // OBJ_INTERACTION_HARIDAMA
	&Interactions::wrap_in_string, // OBJ_INTERACTION_ANONSTER_WAVE
	&Interactions::touch_silk, // OBJ_INTERACTION_ANONSTER_SILK
	&Interactions::make_snowman, // OBJ_INTERACTION_SNOW
	&Interactions::light_torch, // OBJ_INTERACTION_UNLIT_TORCH
	&Interactions::touch_stove, // OBJ_INTERACTION_STOVE
	&Interactions::touch_robo_mouse, // OBJ_INTERACTION_ROBO_MOUSE
	&Interactions::touch_solid_or_step_on, // OBJ_INTERACTION_31
	&Interactions::make_bouncy, // OBJ_INTERACTION_DOLL_BOY_HAMMER
	&Interactions::hit_by_rock, // OBJ_INTERACTION_ROLLING_ROCK
	&Interactions::touch_wormwould, // OBJ_INTERACTION_WORMWOULD
	&Interactions::split, // OBJ_INTERACTION_BEAM
	&Interactions::smash_or_bump_off, // OBJ_INTERACTION_36
	&Interactions::blow_up, // OBJ_INTERACTION_YELLOW_BELLY_ARROW
	&Interactions::make_blind, // OBJ_INTERACTION_TERUTERU
	&Interactions::wash_off, // OBJ_INTERACTION_WATER_DROP
	&Interactions::touch_pesce, // OBJ_INTERACTION_PESCE
	&Interactions::stand_on_or_pick_up, // OBJ_INTERACTION_3B
	&Interactions::touch_tadpole, // OBJ_INTERACTION_TADPOLE
	&Interactions::touch_hebarii, // OBJ_INTERACTION_HEBARII
	&Interactions::touch_froggy, // OBJ_INTERACTION_PRINCE_FROGGY
	&Interactions::grab_by_hand, // OBJ_INTERACTION_HAND
	&Interactions::teleport_in_water, // OBJ_INTERACTION_WATER_TELEPORTING
	&Interactions::touch_scowler, // OBJ_INTERACTION_SCOWLER
	&Interactions::touch_and_mark, // OBJ_INTERACTION_INK
	&Interactions::sting_in_water, // OBJ_INTERACTION_43
	&Interactions::teleport_on_land, // OBJ_INTERACTION_JAMANO
	&Interactions::touch_turtle, // OBJ_INTERACTION_TURTLE
	&Interactions::touch_boss_sting_front, // OBJ_INTERACTION_46
	&Interactions::touch_boss_sting_top, // OBJ_INTERACTION_47
	&Interactions::touch_boss_sting_bottom, // OBJ_INTERACTION_48
	&Interactions::touch_launcher_in_water, // OBJ_INTERACTION_49
	&Interactions::take_colour_coin, // OBJ_INTERACTION_COLOUR_COIN
	&Interactions::carry_by_magic, // OBJ_INTERACTION_MAGICAL_SPIRAL
	&Interactions::touch_sting_bottom, // OBJ_INTERACTION_BOTTOM_STING
	&Interactions::touch_shooter, // OBJ_INTERACTION_SHOOT
	&Interactions::touch_tortoise, // OBJ_INTERACTION_GK_TORTOISE
	&Interactions::block_front, // OBJ_INTERACTION_4F
	&Interactions::grab_by_front, // OBJ_INTERACTION_50
	&Interactions::knock_back_in_water_from_above, // OBJ_INTERACTION_51
	&Interactions::touch_boss_sting_front_or_smash, // OBJ_INTERACTION_52
	&Interactions::touch_nothing, // OBJ_INTERACTION_UNUSED_1
	&Interactions::touch_nothing, // OBJ_INTERACTION_UNUSED_2
	&Interactions::touch_nothing, // OBJ_INTERACTION_UNUSED_3
	&Interactions::touch_nothing, // OBJ_INTERACTION_UNUSED_4
	&Interactions::touch_nothing, // OBJ_INTERACTION_UNUSED_5
	&Interactions::touch_nothing, // OBJ_INTERACTION_UNUSED_6
};

void process_interactions(GB *gb) { Interactions(gb).process(); }

} // namespace wl3::level

using namespace wl3::level;
using namespace wl3::level::wario;

// Every caller of these reads no register after them (the asm liveness
// check): they clobber them all.
PORT_EX(ProcessInteractions, 0, ALL_REGISTERS) { process_interactions(gb); }
PORT_COVERED(SetObjAction);
PORT_COVERED(Func_20a63);
PORT_COVERED(Func_20a69);
PORT_COVERED(Func_21cc9);
PORT_COVERED(CollectKey);
PORT_EX(SetState_OnFire, 0, ALL_REGISTERS) { OnFire(gb).enter_running(); }
PORT_COVERED(VanishObjectAndKnockBackIfZombie);
PORT_EX(SetState_OnFire_ResetStateCounter, 0, ALL_REGISTERS) { OnFire(gb).catch_fire(); }
PORT_COVERED(ObjInteraction_RedKey);
PORT_COVERED(ObjInteraction_GreyKey);
PORT_COVERED(ObjInteraction_GreenKey);
PORT_COVERED(ObjInteraction_BlueKey);
PORT_COVERED(Func_20fe8);
PORT_COVERED(ObjInteraction_None);
PORT_COVERED(ObjInteraction_Ink);
PORT_COVERED(Func_2092d);
PORT_COVERED(ObjInteraction_Hand);
PORT_COVERED(ObjInteraction_UnlitTorch);
PORT_COVERED(SetState_FlatStretching);
PORT_COVERED(TreasureClearObjects);
PORT_COVERED(SetState_EnemyBumping);
PORT_COVERED(ObjInteraction_Food);
PORT_COVERED(ObjInteraction_Electric);
PORT_COVERED(ObjInteraction_RegularCoin);
PORT_COVERED(CollectMusicalCoin);
PORT_COVERED(ObjInteraction_ColourCoin);
PORT_COVERED(ObjInteraction_MusicalCoin);
PORT_COVERED(ObjInteraction_InvisibilityPotion);
PORT_COVERED(ObjInteraction_RollingRock);
PORT_COVERED(ObjInteraction_Vampire);
PORT_COVERED(ObjInteraction_Bubble);
PORT_COVERED(ObjInteraction_ZombieHead);
PORT_COVERED(Func_2028a);
PORT_COVERED(Func_208f2);
PORT_COVERED(Func_20899);
PORT_EX(SetState_WaterStung, 0, ALL_REGISTERS) { Swimming(gb).enter_stung(); }
PORT_COVERED(ObjInteraction_Rail);
PORT_COVERED(GetTreasure);
PORT_EX(SetState_Stung, 0, ALL_REGISTERS) { Hurt(gb).enter_stung(); }
PORT_EX(Func_206eb, 0, ALL_REGISTERS) { Hurt(gb).lose_transformation_to_sting(); }
PORT_COVERED(Func_207ed);
PORT_COVERED(ObjInteraction_WaterTeleporting);
PORT_COVERED(ObjInteraction_Jamano);
PORT_COVERED(Func_21e8a);
PORT_COVERED(Func_20d81);
PORT_COVERED(Func_2168b);
PORT_COVERED(ObjInteraction_Snow);
PORT_COVERED(ObjInteraction_Ice);
PORT_COVERED(Func_209ca);
PORT_COVERED(Func_20a6f);
PORT_COVERED(AttackObject);
PORT_COVERED(Func_217a9);
PORT_COVERED(Func_20d8c);
PORT_COVERED(Func_20deb);
PORT_COVERED(ObjInteraction_Haridama);
PORT_COVERED(ObjInteraction_Pesce);
PORT_COVERED(ObjInteraction_Scowler);
PORT_COVERED(ObjInteraction_GreyTreasure);
PORT_COVERED(ObjInteraction_RedTreasure);
PORT_COVERED(ObjInteraction_GreenTreasure);
PORT_COVERED(ObjInteraction_BlueTreasure);
PORT_COVERED(ObjInteraction_Solid);
PORT_COVERED(ObjInteraction_Omodon);
PORT_COVERED(Func_21abb);
PORT_COVERED(Func_21f01);
PORT_COVERED(Func_20602);
PORT_COVERED(Func_21aac);
PORT_COVERED(ObjInteraction_Stove);
PORT_COVERED(ObjInteraction_WaterDrop);
PORT_COVERED(Func_2023b);
PORT_COVERED(Func_2022c);
PORT_COVERED(Func_20939);
PORT_COVERED(Func_20932);
PORT_COVERED(StepOnObject);
PORT_COVERED(Func_20670);
PORT_COVERED(Func_20b6b);
PORT_COVERED(Func_20b41);
PORT_COVERED(Func_20d1d);
PORT_COVERED(ObjInteraction_FrontSting);
PORT_COVERED(ObjInteraction_BackSting);
PORT_COVERED(ObjInteraction_TopSting);
PORT_COVERED(ObjInteraction_FullSting);
PORT_COVERED(Func_20e39);
PORT_COVERED(Func_20e60);
PORT_COVERED(Func_20e6a);
PORT_COVERED(Func_20e63);
PORT_COVERED(ObjInteraction_Walkable);
PORT_COVERED(ObjInteraction_Fire);
PORT_COVERED(Func_2126a);
PORT_COVERED(ObjInteraction_Silky);
PORT_COVERED(ObjInteraction_Teruteru);
PORT_COVERED(ObjInteraction_Beam);
PORT_COVERED(Func_21b3a);
PORT_COVERED(Func_21b78);
PORT_COVERED(ObjInteraction_YellowBellyArrow);
PORT_COVERED(ObjInteraction_Pneumo);
PORT_COVERED(Func_2160a);
PORT_COVERED(ObjInteraction_Bouncy);
PORT_COVERED(ObjInteraction_FireBot);
PORT_COVERED(Func_21c56);
PORT_COVERED(ObjInteraction_Tadpole);
PORT_COVERED(ObjInteraction_Hebarii);
PORT_COVERED(ObjInteraction_PrinceFroggy);
PORT_COVERED(Func_21d3b);
PORT_COVERED(Func_21d64);
PORT_COVERED(Func_21d6f);
PORT_COVERED(Func_21f28);
PORT_COVERED(Func_21dac);
PORT_COVERED(Func_21d88);
PORT_COVERED(Func_21ea6);
PORT_COVERED(Func_21ecd);
PORT_COVERED(ObjInteraction_MagicalSpiral);
PORT_COVERED(ObjInteraction_BottomSting);
PORT_COVERED(ObjInteraction_AnonsterSilk);
PORT_COVERED(ObjInteraction_AnonsterWave);
PORT_COVERED(ObjInteraction_RoboMouse);
PORT_COVERED(Func_21af1);
PORT_COVERED(ObjInteraction_DollBoyHammer);
PORT_COVERED(ObjInteraction_Wormwould);
PORT_COVERED(ObjInteraction_Turtle);
PORT_COVERED(ObjInteraction_Shoot);
PORT_COVERED(Func_21e9c);
PORT_COVERED(ObjInteraction_Richtertoffen);
PORT_COVERED(ObjInteraction_Omodonmeka);
PORT_COVERED(ObjInteraction_OrangeBird);
PORT_COVERED(ObjInteraction_Owl);
