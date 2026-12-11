// rwa 0x139D4 Object *StreamPlayerSuspend(Object *o): the stream player class's per-pass step. By the request
// o[0x60]: 1 (stop) stops the player unless it is stopped (state 3); 2 (play) stops it first unless it plays
// (states 6, 7), then the state becomes 7 (starved) or 6: with stream flag 0x10000 by the current block's flags (1
// or 4 set: 7), otherwise 7 when the read and play positions meet on a block marked 1; 2 and 3 (pause) then step
// the stream (fn_2378): on its answer 3 or 4 a pausing player (state 4) is stopped, and on 4 a playing request
// becomes a stop; then fn_1420. Other requests do nothing. Returns o.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t PlayerStop = 0x9968, StreamStep = 0x2378, StreamAfterStep = 0x1420;

IOP_DECOMP(rwa, 0x139D4, StreamPlayerSuspend)
{
    const uint32_t o = arg(c, 0), st = o + 0x74;
    frame(c, 0x20);
    const uint32_t request = ld32(c, o + 0x60);
    if (request == 1)
    {
        if (ld32(c, o + 0x68) != 3)
            call(c, mod(c, PlayerStop), o);
        ret(c, o);
        return;
    }
    if (request != 3 && request != 2)
    {
        ret(c, o);
        return;
    }
    if (request == 2)
    {
        if (ld32(c, o + 0x68) - 6 >= 2)
            call(c, mod(c, PlayerStop), o);
        bool starved = false;
        if (ld32(c, st + 0x188) & 0x10000)
        {
            const uint32_t flags = ld32(c, st + 0x16C) + 0x10;
            starved = (ld32(c, flags + ld32(c, st + 0x178) * 20) & 1) != 0 ||
                      (ld32(c, flags + ld32(c, st + 0x178) * 20) & 4) != 0;
        }
        else
        {
            const uint32_t read = ld32(c, st + 0x14C);
            if (ld32(c, st + 0x154) == read && ld32(c, read * 20 + ld32(c, st + 0x148) + 0x10) == 1)
                starved = true;
        }
        st32(c, o + 0x68, starved ? 7 : 6);
    }
    const uint32_t answer = call(c, mod(c, StreamStep), st);
    if (answer == 3 || answer == 4)
    {
        if (ld32(c, o + 0x68) == 4)
            call(c, mod(c, PlayerStop), o);
        if (answer == 4 && ld32(c, o + 0x60) == 2)
        {
            st32(c, o + 0x60, 1);
            call(c, mod(c, PlayerStop), o);
        }
    }
    call(c, mod(c, StreamAfterStep), st);
    ret(c, o);
}
