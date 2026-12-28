// The tests' entry points into overworld/temple_scene.cpp: each runs as the
// original's routine of that name, and is checked against it.
#include "native/overworld/temple_scene.cpp"
#include "hook.hpp"

using wl3::overworld::TempleScene;

// Farcalled by the map's sub-state table.
PORT_EX(HandleEnterTempleWithAllMusicBoxesScene, 0, ALL_REGISTERS) { TempleScene(gb).enter_with_music_boxes(); }
PORT_EX(Func_ad445, 0, ALL_REGISTERS) { TempleScene(gb).show_music_boxes(); }
PORT_EX(HandleHiddenFigureReveal, 0, ALL_REGISTERS) { TempleScene(gb).figure_appears(); }
PORT_EX(HandleTempleMusicBoxes, 0, ALL_REGISTERS) { TempleScene(gb).music_boxes(); }
PORT_EX(HandleTempleShakeScene, 0, ALL_REGISTERS) { TempleScene(gb).shake_scene(); }
PORT_EX(HandleTempleWarioPanic, 0, ALL_REGISTERS) { TempleScene(gb).wario_panic(); }
PORT_EX(DoHiddenFigureLeftHandMovement, 0, ALL_REGISTERS) { TempleScene(gb).left_hand(); }
PORT_EX(DoHiddenFigureRightHandMovement, 0, ALL_REGISTERS) { TempleScene(gb).right_hand(); }
PORT_EX(HiddenFigureRevealScene, 0, ALL_REGISTERS) { TempleScene(gb).reveal(); }

// Only the reveal runs this.
PORT_COVERED(SetFightAgainstAHiddenFigure);
PORT_COVERED(HandleTempleMusicBox1Hover);
PORT_COVERED(HandleTempleMusicBox2Hover);
PORT_COVERED(HandleTempleMusicBox3Hover);
PORT_COVERED(HandleTempleMusicBox4Hover);
PORT_COVERED(HandleTempleMusicBox5Hover);
PORT_COVERED(InitTempleSceneMusicBox);
PORT_COVERED(MoveMusicBoxUpLeft);
PORT_COVERED(Func_ad557);
PORT_COVERED(InvalidMusicBoxAction);
