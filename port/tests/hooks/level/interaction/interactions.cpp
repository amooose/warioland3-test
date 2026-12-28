// The tests' entry points into level/interaction/interactions.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/level/interaction/interactions.cpp"
#include "hook.hpp"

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
