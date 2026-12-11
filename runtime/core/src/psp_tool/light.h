// light_port.py (psp_lighting.txt: the PSP's light / fog / bloom values) and room_light_port.py (psp_room_light.bin:
// the PSP levels' vertex colours).
#pragma once
#include "disc.h"

#include <set>

namespace pt
{
Bytes light_build(const Game &ps2, const Game &psp, const Log &log);                          // light_port.build
Bytes room_light_build(const Game &psp, const std::set<Bytes> *only, const Log &log);         // room_light_port.build
} // namespace pt
