// Where the ROM has the data seeing_eye_door uses.
#pragma once

#include "../../named.hpp"

namespace wl3::level {

constexpr uint16_t CHECK_DISTANCE = ADDR_SeeingEyeDoorFunc__CheckWarioDistance;
constexpr uint16_t WAIT_FOR_WARIO = ADDR_SeeingEyeDoorFunc__WaitForWarioInRange;
constexpr uint16_t LOOK_AROUND = ADDR_SeeingEyeDoorFunc__LookAround;
constexpr uint16_t WATCHING = ADDR_SeeingEyeDoorFunc__Default;

namespace frames {
constexpr uint16_t INIT = ADDR_Frameset_68c47;
constexpr uint16_t CHECK_DISTANCE = ADDR_Frameset_68c59;
constexpr uint16_t SET_LOOK_AROUND_RIGHT = ADDR_Frameset_68c56;
constexpr uint16_t SET_LOOK_AROUND_LEFT = ADDR_Frameset_68c4a;
constexpr uint16_t WAIT = ADDR_Frameset_68c36;
constexpr uint16_t WATCHING = ADDR_Frameset_68c50;
}

} // namespace wl3::level
