// 0x102148 Apply_102148(obj): with the model m = obj->+0xEC->+0x20: func_275570 (0x275570)(m, the word +0x24
// of entry obj->+0x1A0 of the 0x60-byte table at obj->+0xD8), func_276498 (0x276498)(m) with the float at
// obj->+0x180->
// +0x28->+4, +0x1D0 = 1, +0x198 = m, and when obj->+0x180->+0x2C is set the words +0x18, +0x1C, +0x20 of slot
// obj->+0x210 (m->+0x24 bytes each, from m + 0x4C) = 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x102148, Apply_102148, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t entry = g.ld32(obj + 0xD8) + g.ld32(obj + 0x1A0) * 0x60;
    call(rdram, ctx, runtime, 0x275570u, {g.ld32(g.ld32(obj + 0xEC) + 0x20), g.ld32(entry + 0x24)});
    const uint32_t info = g.ld32(g.ld32(obj + 0x180) + 0x28);
    ctx->f[12] = g.ldf(info + 4);
    call(rdram, ctx, runtime, 0x276498u, {g.ld32(g.ld32(obj + 0xEC) + 0x20), info});
    g.st32(obj + 0x1D0, 1);
    const uint32_t m = g.ld32(g.ld32(obj + 0xEC) + 0x20);
    g.st32(obj + 0x198, m);
    setReg(ctx, 2, g.ld32(g.ld32(obj + 0x180) + 0x2C));
    if (g.ld32(g.ld32(obj + 0x180) + 0x2C) == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t slot = m + g.ld32(obj + 0x210) * g.ld32(m + 0x24) + 0x4C;
    g.st32(slot + 0x20, 0);
    g.st32(slot + 0x18, 0);
    g.st32(slot + 0x1C, 0);
    ret(ctx, slot);
}
