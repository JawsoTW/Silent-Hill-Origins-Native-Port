// port 12411 (step 4a, first group): the game's 2D (RwIm2D: menus, HUD, text, prompts, sprites) is drawn on the PC
// from each call as it is made (2134, ps2xUi2DCallsOnIm2D, before the call runs). With the GS front end off (5527 /
// 9605, the normal mode) the GS packets the PS2 driver then builds for the same 2D are parsed for register writes
// nothing reads (the game only reads the GS CSR field bit; SIGNAL / FINISH only set CSR bits) and dropped. So the four
// RwIm2D entry points (line, triangle, primitive, indexed primitive) return 1 at once, as they do after drawing, and
// build no packet. With the GS front end on (the debug GS modes) they run as before.
// PS2X_12411_OFF=1: the packets are built as before.
#pragma once
#include <cstdlib>

bool ps2xGsFrontOff5527(); // port 5527 (ps2_runtime.cpp)

namespace ps2x_im2d_12411
{
    inline bool skipGsPackets()
    {
        static const bool on = []
        {
            const char *e = std::getenv("PS2X_12411_OFF");
            return !(e && e[0] == '1');
        }();
        return on && ps2xGsFrontOff5527();
    }
}
