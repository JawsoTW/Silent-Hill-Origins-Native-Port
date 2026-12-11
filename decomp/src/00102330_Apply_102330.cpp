// 0x102330 Apply_102330(obj): with the model m = obj->+0x190: func_275570 (0x275570)(m, the word +0x24 of
// entry obj->+0x1A8 of the 0x60-byte table at obj->+0xD8), func_276498 (0x276498)(m) with 0.0f; then when obj->+0x2A4
// is set func_276460 (0x276460)(m, obj->+0xF0->+0x20), otherwise with s = obj->+0xEC->+0x20 func_1D7F70 (0x1D7F70)(m
// +
// 0x4C, s + 0x4C + m->+0x34 * s->+0x24, m->+0x24 * m->+0x2C); then +0x1D4 = 0 and +0x19C = m
#include "ps2x_decomp.h"

PS2X_DECOMP(0x102330, Apply_102330, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t entry = g.ld32(obj + 0xD8) + g.ld32(obj + 0x1A8) * 0x60;
    call(rdram, ctx, runtime, 0x275570u, {g.ld32(obj + 0x190), g.ld32(entry + 0x24)});
    ctx->f[12] = 0.0f;
    call(rdram, ctx, runtime, 0x276498u, {g.ld32(obj + 0x190)});
    if (g.ld32(obj + 0x2A4) != 0)
        call(rdram, ctx, runtime, 0x276460u, {g.ld32(obj + 0x190), g.ld32(g.ld32(obj + 0xF0) + 0x20)});
    else
    {
        const uint32_t m = g.ld32(obj + 0x190), src = g.ld32(g.ld32(obj + 0xEC) + 0x20);
        const uint32_t from = src + g.ld32(m + 0x34) * g.ld32(src + 0x24) + 0x4C;
        const uint32_t bytes = g.ld32(m + 0x24) * g.ld32(m + 0x2C);
        call(rdram, ctx, runtime, 0x1D7F70u, {m + 0x4C, from, bytes, g.ld32(m + 0x24), src});
    }
    g.st32(obj + 0x1D4, 0);
    g.st32(obj + 0x19C, g.ld32(obj + 0x190));
    ret(ctx, g.ld32(obj + 0x190));
}
