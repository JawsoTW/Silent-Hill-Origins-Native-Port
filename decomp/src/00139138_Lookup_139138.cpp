// 0x139138 Lookup_139138(p): with the word *p on the stack: r = func_1F48D0 (0x1F48D0)(*p), then
// func_1F4F58 (0x1F4F58)(r, 0x68E8D8, 0) and func_1F4D48 (0x1F4D48)(that, *0x68EA90, the stack word) while each is
// nonzero; *p = the stack word; returns 1 when the last one returned nonzero, else 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x139138, Lookup_139138, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    const uint32_t key = g.ld32(0x68EA90u);
    g.st32(frame.at(0), g.ld32(p));
    uint32_t ok = 0;
    const uint32_t r = call(rdram, ctx, runtime, 0x1F48D0u, {g.ld32(p)});
    if (r != 0)
    {
        const uint32_t r2 = call(rdram, ctx, runtime, 0x1F4F58u, {r, 0x68E8D8u, 0});
        if (r2 != 0)
            ok = call(rdram, ctx, runtime, 0x1F4D48u, {r2, key, frame.at(0)}) != 0 ? 1u : 0u;
    }
    setReg(ctx, 3, g.ld32(frame.at(0)));
    g.st32(p, g.ld32(frame.at(0)));
    ret(ctx, ok);
}
