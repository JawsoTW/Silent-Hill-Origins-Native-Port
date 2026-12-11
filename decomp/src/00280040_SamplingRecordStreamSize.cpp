// 0x280040 SamplingRecordStreamSize(object): the stream size of the object's sampling record (its plugin slot at
// the offset in gp-0x77E8; 0 when it has none or its mode +0x80 is 0): 4, plus for each of its two 0x40-byte halves
// 4 and, by the half's kind (+0x20, a jump table at 0x6ACCA0 in the game): kind 1 4 + two names (+4 and +8), kind 2
// 8 + the name at +4, kind 4 8 + the name at +0; a name counts 0x10 + 0x223278(name), or 4 when missing.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x280040, SamplingRecordStreamSize, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0);
    const uint32_t record = g.ld32(object + g.ld32(reg(ctx, 28) - 0x77E8u));
    if (record == 0 || g.ld32(record + 0x80u) == 0)
        return ret(ctx, 0);
    uint32_t size = 4;
    for (uint32_t half = 0; half < 2; ++half)
    {
        const uint32_t at = record + half * 0x40u;
        auto nameSize = [&](uint32_t name) -> uint32_t
        {
            if (name == 0)
                return 4;
            setReg(ctx, 5, half * 0x40u); // the game's a1
            return call(rdram, ctx, runtime, 0x223278u, {name}) + 0x10u;
        };
        size += 4;
        switch (g.ld32(at + 0x20u))
        {
        case 1:
            size += 4;
            size += nameSize(g.ld32(at + 4u));
            size += nameSize(g.ld32(at + 8u));
            break;
        case 2:
            size += 8;
            size += nameSize(g.ld32(at + 4u));
            break;
        case 4:
            size += 8;
            size += nameSize(g.ld32(at));
            break;
        default: // 0, 3, 5 and others add nothing more
            break;
        }
    }
    return ret(ctx, size);
}
