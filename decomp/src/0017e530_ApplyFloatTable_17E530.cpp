// 0x17E530 ApplyFloatTable_17E530(): for the 18 keys at 0x338870 and the floats at 0x6BF9A0: a = FindOrCreate_6B4144
// (0x1F48D0)(), b = func_1F4F58 (0x1F4F58)(a, the word 0x338858, 1) and, when both are set, Call1F5080Mode5Float
// (0x1F4C30)(b, key, value)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17E530, ApplyFloatTable_17E530, ps2x_decomp::Calls)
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
        setReg(ctx, 6, 1);
        setReg64(ctx, 4, reg64(ctx, 2));
        if (reg64(ctx, 2) == 0)
            continue;
        call(rdram, ctx, runtime, 0x1F4F58u);
        setReg(ctx, 5, key);
        setReg64(ctx, 4, reg64(ctx, 2));
        if (reg64(ctx, 2) == 0)
            continue;
        ctx->f[12] = g.ldf(0x6BF9A0u + 4 * i);
        call(rdram, ctx, runtime, 0x1F4C30u);
    }
    retVoid(ctx);
}
