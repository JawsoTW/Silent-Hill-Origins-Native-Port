// 0x1C1988 Call1C07C0WithTag(obj, b, alt): 0x1C07C0(obj, b, obj+0x454, &tag) with a 4-byte tag copied to the stack
// from 0x69DC00 (alt 0) or 0x69DC08 (0x20-byte frame: the tag at +0, the return address at +0x10).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C1988, Call1C07C0WithTag, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t src = reg64(ctx, 6) == 0 ? 0x69DC00u : 0x69DC08u;
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    setReg(ctx, 8, src);
    for (uint32_t i = 0; i < 4; ++i)
        g.st8(f.at(i), g.ld8(src + i));
    setReg(ctx, 7, f.at(0));
    setReg(ctx, 6, g.ld32(obj + 0x454u));
    call(rdram, ctx, runtime, 0x1C07C0u);
    retVoid(ctx);
}
