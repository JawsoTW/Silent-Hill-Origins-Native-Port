// 0x1391C0 LookupIndex_1391C0(name): with two stack words 0: r = func_1F48D0 (0x1F48D0)(name), then
// func_1F4F58 (0x1F4F58)(r, 0x68E8D8, 0) and func_1F4D48 (0x1F4D48)(that, *0x68EA90, &second word) while each is
// nonzero; returns the word of the table at 0x68E908 indexed by the second word (also stored to the first)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1391C0, LookupIndex_1391C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t key = g.ld32(0x68EA90u);
    g.st32(frame.at(0), 0);
    g.st32(frame.at(4), 0);
    const uint32_t r = call(rdram, ctx, runtime, 0x1F48D0u, {arg(ctx, 0)});
    if (r != 0)
    {
        const uint32_t r2 = call(rdram, ctx, runtime, 0x1F4F58u, {r, 0x68E8D8u, 0});
        if (r2 != 0)
            call(rdram, ctx, runtime, 0x1F4D48u, {r2, key, frame.at(4)});
    }
    g.st32(frame.at(0), g.ld32(frame.at(4)));
    setReg(ctx, 4, g.ld32(frame.at(4)));
    const uint32_t at = (g.ld32(frame.at(0)) << 2) + 0x68E908u;
    setReg(ctx, 3, at);
    ret(ctx, g.ld32(at));
}
