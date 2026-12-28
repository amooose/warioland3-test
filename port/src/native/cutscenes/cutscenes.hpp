// The overworld's event cutscenes: the one of wEventWithCutscene, played a
// frame at a time. See cutscene.hpp for the cutscenes themselves.
#pragma once

#include "../routines.hpp"

namespace wl3::cutscenes {

void load(GB *gb); // InitEventCutscene
void update(GB *gb); // DoCutsceneFunc

} // namespace wl3::cutscenes
