// 0x189500 MatchesLookup_189500(obj): like MatchesLookup_16D270 (0x16D270) with the key at +0xB0, the table word
// 0x338AC4 and the value at +0xB4: 1 when there is no key, else whether func_1F48D0 (0x1F48D0) / func_1F4F58
// (0x1F4F58) / func_1F4D20 (0x1F4D20) find it and the result equals obj->+0xB4
#include "ps2x_decomp.h"

PS2X_DECOMP(0x189500, MatchesLookup_189500, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    const uint32_t key = g.ld32(obj + 0xB0);
    if (key == 0)
        return ret(ctx, 1);
    const uint32_t table = g.ld32(0x338AC4u);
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
    ret(ctx, g.ld32(frame.at(0)) == g.ld32(obj + 0xB4) ? 1u : 0u);
}
