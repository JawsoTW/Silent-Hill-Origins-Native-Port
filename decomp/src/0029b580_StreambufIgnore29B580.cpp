// 0x29B580 StreambufIgnore29B580(sb, n) (C++ library, streambuf::ignore): skips up to n characters, first what is
// left in the get area (+4 next, +8 end), then refilling it (0x29C9D0 underflow) until n are skipped or the refill
// gives -1. Returns how many were skipped.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29B580, StreambufIgnore29B580, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    const uint32_t sb = arg(ctx, 0), n = arg(ctx, 1);
    uint32_t left = n;
    for (;;)
    {
        const uint32_t next = g.ld32(sb + 4u);
        int32_t avail = static_cast<int32_t>(g.ld32(sb + 8u) - next);
        setReg(ctx, 4, static_cast<uint32_t>(avail));
        if (avail > 0)
        {
            if (static_cast<int32_t>(left) < avail)
                avail = static_cast<int32_t>(left);
            setReg(ctx, 4, static_cast<uint32_t>(avail));
            left -= static_cast<uint32_t>(avail);
            g.st32(sb + 4u, next + static_cast<uint32_t>(avail));
        }
        if (left == 0)
            break;
        if (call(rdram, ctx, runtime, 0x29C9D0u, {sb}) == 0xFFFFFFFFu)
            break;
    }
    return ret(ctx, n - left);
}
