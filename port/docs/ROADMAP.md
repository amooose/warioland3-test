# Roadmap

The goal was a full modern rewrite of Wario Land 3 for PC that plays exactly
like the original. **The game stays playable and checked at every step.**

## Done

1. **Foundation**: a Game Boy Color in C (video, sound, memory), an SDL2
   frontend, an interpreter, recordings and save states.
2. **Every routine ported** (3,497), each checked against the original by
   running both on the same state, and by fuzzing. Tag `faithful-native`.
3. **Modernised**, with the original as the reference throughout:
   - the main loop, V-Blank and renderer of its own (whole frames);
   - no bank switching;
   - classes for every part: Wario, objects, enemies and bosses, the level
     engine, the overworld, cutscenes, menus, golf, action help, audio,
     saves;
   - the game's state in classes, and its data by name;
   - no trace of the original's routines: the recordings, compared frame by
     frame, are the tests;
   - a game build without CPU, registers or hooks;
   - graphics, maps, text, music and tables from files.

## What could come next

None of these is started, and each changes how the game plays or looks, so
they are for the player to choose:

- **Widescreen and higher resolution.** `FrameRenderer` already draws whole
  frames from the map and the sprites. The camera, the edges where objects
  appear and the 160x144 screen are the work, and the 40 sprites, 10 to a
  line, are limits that can go.
- **Controls and options**: rebindable keys, save slots, an options menu.
- **Audio**: higher-quality output from the same music data.
- **Fixing the original's bugs**, behind an option: [ASM_BUGS.md](ASM_BUGS.md).
- **Modding.** The assets can already be edited: pictures, palettes, text,
  maps, tables. Next would be files that may change size, a way to put a mod
  beside the original assets, then scripting and a level editor.
- **The original's slowdown**, as an option: the game runs without it.
