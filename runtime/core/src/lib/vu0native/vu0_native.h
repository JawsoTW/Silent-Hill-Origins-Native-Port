// vu0_native.h (sho patch 4839): the game's VU0 microprograms as native C++.
//
// The game uploads three VU0 code sets and starts programs in them with VCALLMS (40 places): the collision code
// (A, from 0x3372F0: the support-point programs at 0xDD0, 0xDF0, 0xE68), the row programs laid over A's start
// (R, from 0x335D80: 0x0 .. 0x1D0 and 0x4B0 / 0x4E8 / 0x520, RunRowPrograms and BestPickSearch) and the contact
// code (B, from 0x336300: 0xC08, 0x0, 0xC58, FindPairContact / GjkDistance). Each program is translated to C++
// ahead of time (tools/vu0/vu0_translate.py) with the VU's timing worked out there, so it gives the same results
// as the VU interpreter, flags and Q included, without stepping a pipeline. Nothing here is tied to a platform.
#pragma once
#include "vu0_native_core.h"
#include <cstddef>

namespace vu0native
{
    enum Image : int
    {
        kNone = -1,
        kA = 0,
        kAR = 1,
        kB = 2
    };
    // which of the game's VU0 code sets is in VU0 code memory (4096 bytes); kNone for anything else
    int identify(const uint8_t *code);
    const char *imageName(int image);
    using RunFn = bool (*)(Core &, bool);
    // the translated program starting at entry in that image, or null
    RunFn find(int image, uint32_t entry);
    // runs it (VU arithmetic rounds toward zero, as the interpreter sets it); false: it went somewhere the
    // translation doesn't cover (a jump to an unknown place, or a runaway loop), registers and VU0 data are then
    // half-done and the caller runs the program on the interpreter from its saved inputs
    bool run(RunFn fn, Core &c, bool hwVf0);
}
