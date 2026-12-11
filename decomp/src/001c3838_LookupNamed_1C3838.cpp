// 0x1C3838 LookupNamed_1C3838(obj, i): the name sprintf(fmt 0x69E088, obj+0x260, i + 1) in a 64-byte buffer, and
// obj + i*0x34 + 0x29C = 0x1F3648(name, 0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C3838, LookupNamed_1C3838, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), i = arg(ctx, 1);
    Frame f(ctx, 0x70);
    const uint32_t buf = f.at(0);
    call(rdram, ctx, runtime, 0x3124F4u, {buf, 0, 0x40u});
    call(rdram, ctx, runtime, 0x313F10u, {buf, 0x69E088u, g.ld32(obj + 0x260u), i + 1u});
    const uint32_t r = call(rdram, ctx, runtime, 0x1F3648u, {buf, 0});
    g.st32(i * 0x34u + obj + 0x29Cu, r);
    setReg(ctx, 3, 0x34);
    setReg(ctx, 4, i * 0x34u);
    retVoid(ctx);
}
