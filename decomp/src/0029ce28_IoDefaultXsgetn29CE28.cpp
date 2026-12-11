// 0x29CE28 IoDefaultXsgetn29CE28(fp, data, n) (C library, _IO_default_xsgetn): copies n bytes out of the get area
// (+4 next, +8 end), up to 20 at a time byte by byte, more with memcpy (0x1D7F70), refilling it (0x29C9D0
// underflow) until n are copied or the refill gives -1. Returns how many were copied.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29CE28, IoDefaultXsgetn29CE28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x70);
    const uint32_t fp = arg(ctx, 0), n = arg(ctx, 2);
    uint32_t data = arg(ctx, 1);
    uint64_t left = reg64(ctx, 6); // the game's first test looks at the whole register
    for (;;)
    {
        const uint32_t ptr = g.ld32(fp + 4u);
        const int32_t count = static_cast<int32_t>(g.ld32(fp + 8u) - ptr);
        setReg(ctx, 5, ptr);
        setReg(ctx, 6, static_cast<uint32_t>(count));
        if (count > 0)
        {
            const uint64_t avail = static_cast<uint64_t>(static_cast<int64_t>(count));
            const uint64_t take = left < avail ? static_cast<uint64_t>(static_cast<uint32_t>(left)) : avail;
            setReg64(ctx, 6, take);
            int32_t moved = 0;
            if (static_cast<int64_t>(take) >= 0x15)
            {
                moved = static_cast<int32_t>(take);
                call(rdram, ctx, runtime, 0x1D7F70u, {data, ptr, static_cast<uint32_t>(moved)});
                data += static_cast<uint32_t>(moved);
                g.st32(fp + 4u, g.ld32(fp + 4u) + static_cast<uint32_t>(moved));
            }
            else if (static_cast<int64_t>(take) > 0)
            {
                moved = static_cast<int32_t>(take);
                for (int32_t i = 0; i < moved; ++i)
                    g.st8(data + i, g.ld8(ptr + i));
                data += static_cast<uint32_t>(moved);
                setReg(ctx, 5, ptr + static_cast<uint32_t>(moved));
                g.st32(fp + 4u, ptr + static_cast<uint32_t>(moved));
            }
            left = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(left) - moved)));
        }
        if (left == 0)
            break;
        if (call(rdram, ctx, runtime, 0x29C9D0u, {fp}) == 0xFFFFFFFFu)
            break;
    }
    return ret(ctx, n - static_cast<uint32_t>(left));
}
