// port 12413 (fixes 12409): with 12409 the world's bump top (gp-0x74F4) is left 0, but AllocWorkBuffer (0x2D5608) and
// AllocAlignedWorkBuffer (0x2D5678) still moved a 0 top up by each size: the first buffer came from the heap, and every
// later one was handed out as a low address (0x10, 0x30, ...) over the bottom of game memory. FreeMeshBuffers
// (0x2C5180) then gave those low addresses to the heap's free. Now, while 12409 moves the scratchpad out, both always
// take the heap path (the game's own fallback, used on the PS2 when the 16 KB was full) and never touch the top, so
// every buffer is a real heap block and FreeMeshBuffers frees what was taken. The first room's buffers, which still
// used the scratchpad (the top's start value), now come from the heap too.
// PS2X_12413_OFF=1: the 12409 behaviour (only for checking); PS2X_12409_OFF=1: the scratchpad as on the PS2.
#pragma once
#include "ps2x_work_12409.h"

namespace ps2x_work_12413
{
    inline bool heapOnly()
    {
        static const bool on = []
        {
            const char *e = std::getenv("PS2X_12413_OFF");
            return !(e && e[0] == '1');
        }();
        return on && ps2x_work_12409::wanted();
    }
}
