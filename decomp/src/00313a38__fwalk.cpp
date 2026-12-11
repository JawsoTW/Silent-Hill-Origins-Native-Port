// 0x313A38 _fwalk (reent, fn) (newlib fwalk.c): calls fn(fp) for every FILE in use (_flags at +0xC not 0) in the glue blocks
// from reent+0x1D8 (next +0, count +4, FILEs of 0x58 bytes at +8); returns the results or'd together
#include "decomp_d.h"

PS2X_DECOMP(0x313A38, _fwalk, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t fn64 = reg64(ctx, 5);
    uint64_t all = 0;
    for (uint32_t glue = arg(ctx, 0) + 0x1D8; glue != 0; glue = g.ld32(glue))
    {
        uint32_t fp = g.ld32(glue + 8);
        for (int32_t n = static_cast<int32_t>(g.ld32(glue + 4)) - 1; n >= 0; n--, fp += 0x58)
        {
            if (static_cast<int16_t>(g.ld16(fp + 0xC)) == 0)
                continue;
            setReg(ctx, 4, fp);
            jal(rdram, ctx, runtime, static_cast<uint32_t>(fn64));
            all |= reg64(ctx, 2);
        }
    }
    setReg64(ctx, 2, all);
    retVoid(ctx);
}
