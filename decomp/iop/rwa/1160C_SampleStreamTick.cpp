// rwa 0x1160C int SampleStreamTick(Obj *o): moves an object's sample stream on (s = o + 0x40, state s+0x108), unless
// it is held (o+0x140). Idle (0): starts the next block (SampleStreamStart), moving when it did (1). Through (2):
// the block is released as SampleBlockRelease does; the stream counts as finished (s+0x100) when the block was the
// last or the slot came round to s+0xFC, and goes back to idle. Returns 1 when finished or the slot is not at s+0xFC.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t SampleStreamStart = 0x11334;

IOP_DECOMP(rwa, 0x1160C, SampleStreamTick)
{
    const uint32_t o = arg(c, 0), s = o + 0x40;
    const uint32_t state = frame(c, 0x28) + 0x24;
    if (ld32(c, o + 0x140) == 0)
    {
        switch (ld32(c, s + 0x108))
        {
        case 0:
            if (call(c, mod(c, SampleStreamStart), o) != 0)
                st32(c, s + 0x108, 1);
            break;
        case 2:
        {
            const bool last = (ld32(c, ld32(c, s + 0x98)) & 8) != 0;
            call(c, mod(c, stub::CpuSuspendIntr), state);
            const uint32_t block = ld32(c, s + 0x98), cb = ld32(c, block + 0x10);
            c.v0 = ld32(c, cb); // jalr v0
            call(c, c.v0, block, ld32(c, cb + 4), arg(c, 2), arg(c, 3));
            call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
            st32(c, s + 0x98, 0);
            st32(c, s + 0xF8, ld32(c, s + 0xF8) + 1);
            if (ld32(c, s + 0xF8) == ld32(c, s + 0x88))
                st32(c, s + 0xF8, 0);
            st32(c, s + 0x100, last ? 1 : (ld32(c, s + 0xF8) == ld32(c, s + 0xFC) ? 1 : 0));
            st32(c, s + 0x108, 0);
            break;
        }
        default:
            break;
        }
    }
    if (ld32(c, s + 0x100) != 0)
        return ret(c, 1);
    ret(c, ld32(c, s + 0xF8) != ld32(c, s + 0xFC) ? 1 : 0);
}
