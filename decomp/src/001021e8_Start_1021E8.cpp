// 0x1021E8 Start_1021E8(obj): with m = obj->+0xF0->+0x20: func_275570 (0x275570)(m, the +0x24 of entry +0x1A8
// of the 0x60-byte table at +0xD8), func_276498 (0x276498)(m) with the float at obj->+0x190 +4; +0x1D4 = 1, +0x19C =
// m
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1021E8, Start_1021E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t entry = g.ld32(obj + 0x1A8) * 0x60 + g.ld32(obj + 0xD8);
    call(rdram, ctx, runtime, 0x275570u, {g.ld32(g.ld32(obj + 0xF0) + 0x20), g.ld32(entry + 0x24)});
    ctx->f[12] = g.ldf(g.ld32(obj + 0x190) + 4);
    call(rdram, ctx, runtime, 0x276498u, {g.ld32(g.ld32(obj + 0xF0) + 0x20)});
    g.st32(obj + 0x1D4, 1);
    const uint32_t m = g.ld32(g.ld32(obj + 0xF0) + 0x20);
    g.st32(obj + 0x19C, m);
    setReg(ctx, 3, 1);
    ret(ctx, m);
}
