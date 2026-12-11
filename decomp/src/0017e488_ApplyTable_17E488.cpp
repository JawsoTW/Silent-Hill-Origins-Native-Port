// 0x17E488 ApplyTable_17E488(): for the 18 keys at 0x338870 and the value slots at 0x6BF9A0: a = FindOrCreate_6B4144
// (0x1F48D0)(), b = func_1F4F58 (0x1F4F58)(a, the word 0x338858, 0) and, when both are set, Call1F5340Kind5
// (0x1F4DA0)(b, key, &slot)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17E488, ApplyTable_17E488, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    for (uint32_t i = 0; i < 18; ++i)
    {
        const uint32_t key = g.ld32(0x338870u + 4 * i);
        const uint32_t table = g.ld32(0x338858u);
        call(rdram, ctx, runtime, 0x1F48D0u);
        setReg(ctx, 5, table);
        setReg(ctx, 6, 0);
        setReg64(ctx, 4, reg64(ctx, 2));
        if (reg64(ctx, 2) == 0)
            continue;
        call(rdram, ctx, runtime, 0x1F4F58u);
        setReg(ctx, 5, key);
        setReg(ctx, 6, 0x6BF9A0u + 4 * i);
        setReg64(ctx, 4, reg64(ctx, 2));
        if (reg64(ctx, 2) == 0)
            continue;
        call(rdram, ctx, runtime, 0x1F4DA0u);
    }
    retVoid(ctx);
}
