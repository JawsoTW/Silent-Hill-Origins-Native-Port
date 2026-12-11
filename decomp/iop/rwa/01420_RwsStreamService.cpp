// rwa 0x1420 RwsStreamService(RwsStream *st): keeps an RWS stream going. When the command queue holds a command
// and no step is under way (flags 0x2FF8 and 0x20000 clear at st[0x188]), the next command is popped and run
// (RwsStreamRunCommand). Then, unless the block at the play position st[0x15C] is still being filled (flag 1) or
// there is no second buffer (st[0x168]), or its block at st[0x174] is busy (flags 6): when either the read block
// at st[0x154] or the second-buffer block holds data (+0xC), or the read block was asked for (0x10) with st[0xEC]
// != -1, the copy runs (flag 0x10000, RwsStreamCopy); otherwise, when the second-buffer block at st[0x178] is
// empty (state 1), flag 0x10000 is cleared. v0 is what the last call left, or as it came in.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t CommandQueuePop = 0x30D8, RwsStreamRunCommand = 0x15FC, RwsStreamCopy = 0x16B0;

IOP_DECOMP(rwa, 0x1420, RwsStreamService)
{
    const uint32_t st = arg(c, 0), q = st + 0x8C;
    frame(c, 0x18);
    if (ld16(c, q + cmdq::write) != ld16(c, q + cmdq::read) || ld16(c, q + cmdq::full) != 0)
    {
        if (!(ld32(c, st + 0x188) & 0x2FF8) && !(ld32(c, st + 0x188) & 0x20000) &&
            call(c, mod(c, CommandQueuePop), q, st + 0xD8) != 0)
            call(c, mod(c, RwsStreamRunCommand), st);
    }
    const uint32_t reads = ld32(c, st + 0x148), readFlags = reads + 0x10;
    if (ld32(c, readFlags + ld32(c, st + 0x15C) * 20) & 1)
        return;
    if (ld32(c, st + 0x168) == 0)
        return;
    const uint32_t seconds = ld32(c, st + 0x16C), secondFlags = seconds + 0x10;
    if (ld32(c, secondFlags + ld32(c, st + 0x174) * 20) & 6)
        return;
    if (ld32(c, ld32(c, st + 0x154) * 20 + reads + 0xC) != 0 ||
        ld32(c, ld32(c, st + 0x174) * 20 + seconds + 0xC) != 0 ||
        ((ld32(c, readFlags + ld32(c, st + 0x154) * 20) & 0x10) && ld32(c, st + 0xEC) != 0xFFFFFFFFu))
    {
        st32(c, st + 0x188, ld32(c, st + 0x188) | 0x10000);
        call(c, mod(c, RwsStreamCopy), st);
        return;
    }
    if (ld32(c, secondFlags + ld32(c, st + 0x178) * 20) == 1)
        st32(c, st + 0x188, ld32(c, st + 0x188) & 0xFFFEFFFFu);
}
