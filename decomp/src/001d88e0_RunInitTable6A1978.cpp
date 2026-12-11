// 0x1D88E0 RunInitTable6A1978(): returns 0 if 0x275CC0() gives 0. Else 0x265038(7), 0x1F63B0(), then calls each of the
// 22 functions listed at 0x6A1978; 0x1F6508(). Returns 1 if every one of them returned non-zero, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D88E0, RunInitTable6A1978, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x275CC0u);
    setReg(ctx, 4, 7);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x265038u);
    call(rdram, ctx, runtime, 0x1F63B0u);
    uint32_t allOk = 1;
    for (uint32_t i = 0; i < 22; ++i)
    {
        const uint32_t fn = g.ld32(0x6A1978u + i * 4u);
        setReg(ctx, 2, fn);
        call(rdram, ctx, runtime, fn);
        if (reg64(ctx, 2) == 0)
            allOk = 0;
    }
    call(rdram, ctx, runtime, 0x1F6508u);
    ret(ctx, allOk);
}
