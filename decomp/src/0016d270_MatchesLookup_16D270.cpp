// 0x16D270 MatchesLookup_16D270(obj): 1 when obj->+0xC8 is 0; else looks it up: a = func_1F48D0 (0x1F48D0)(obj),
// b = func_1F4F58 (0x1F4F58)(a, the word 0x3386C4, 0), func_1F4D20 (0x1F4D20)(b, obj->+0xC8, &out); returns whether
// all three gave something and out equals obj->+0xCC
#include "ps2x_decomp.h"

PS2X_DECOMP(0x16D270, MatchesLookup_16D270, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    const uint32_t key = g.ld32(obj + 0xC8);
    if (key == 0)
        return ret(ctx, 1);
    const uint32_t table = g.ld32(0x3386C4u);
    call(rdram, ctx, runtime, 0x1F48D0u);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg(ctx, 5, table);
    setReg(ctx, 6, 0);
    call(rdram, ctx, runtime, 0x1F4F58u);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg(ctx, 5, key);
    setReg(ctx, 6, frame.at(0));
    call(rdram, ctx, runtime, 0x1F4D20u);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    ret(ctx, g.ld32(frame.at(0)) == g.ld32(obj + 0xCC) ? 1u : 0u);
}
