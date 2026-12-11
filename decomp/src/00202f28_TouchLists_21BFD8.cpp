// 0x202F28 TouchLists_21BFD8(mgr): walks (and does nothing with) the 65 chains at mgr+0x18 and the mgr+0x14 chains
// at (mgr+0x10), each linked by its first word; then 0x21BFD8(mgr+0x120) and 0x21BFA8(mgr+0x120).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x202F28, TouchLists_21BFD8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t o = arg(ctx, 0);
    const uint32_t n = g.ld32(o + 0x14u);
    setReg(ctx, 6, n);
    setReg(ctx, 5, o + 0x18u);
    for (uint32_t k = 0; k < 0x41; ++k)
        for (uint32_t p = g.ld32(o + 0x18u + k * 4u); p != 0; p = g.ld32(p))
            ;
    if (static_cast<int32_t>(n) > 0)
    {
        const uint32_t t = g.ld32(o + 0x10u);
        setReg(ctx, 5, n);
        for (uint32_t k = 0; static_cast<int32_t>(k) < static_cast<int32_t>(n); ++k)
            for (uint32_t p = g.ld32(t + k * 4u); p != 0; p = g.ld32(p))
                ;
    }
    setReg(ctx, 4, o + 0x120u);
    call(rdram, ctx, runtime, 0x21BFD8u);
    setReg(ctx, 4, o + 0x120u);
    call(rdram, ctx, runtime, 0x21BFA8u);
    retVoid(ctx);
}
