// 0x101D38 StartMotion_101D38(obj, motion, a2, a3, t0, t1, t2): func_1015B8 (0x1015B8) first when +0x29C is set;
// the two motion slots obj + 0x100 / + 0x140 swap (+0xDC flips; +0x184 = the old one, +0x180 = the new one), +0x1A0 =
// motion, +0x1A4 = -1, +0x1B4 = 0, +0x198 = the new slot's +0x28 when +0x1D0 was 0; the new slot is cleared
// (+0x0..+0x24)
// with +0x2C = a3, +0x30 = t0, +0x34 = t2; with t2 set, the 0x40 bytes at (+0x40)->+0x10 are copied to +0x2C0; then
// func_275570 (0x275570)(+0xEC->+0x20, the +0x24 of entry motion (0x60 bytes each) in +0xD8) and func_276498
// (0x276498)
// (the same, f12 = 0); +0x1D0 = +0x2A8 = +0x1C8 = 1, +0x1E0 = a2, +0x198 = +0xEC->+0x20, +0x2A4 = 0 unless t1;
// returns 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x101D38, StartMotion_101D38, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), motion = arg(ctx, 1), a2 = arg(ctx, 2), a3 = arg(ctx, 3);
    const uint32_t t0 = arg(ctx, 4), t1 = arg(ctx, 5), t2 = arg(ctx, 6);
    if (g.ld32(obj + 0x29C) != 0)
        call(rdram, ctx, runtime, 0x1015B8u); // the arguments as they came
    const uint32_t was = g.ld32(obj + 0xDC), now = was ^ 1;
    const uint32_t started = g.ld32(obj + 0x1D0);
    g.st32(obj + 0x1A0, motion);
    g.st32(obj + 0x1A4, 0xFFFFFFFFu);
    g.st32(obj + 0x184, obj + 0x100 + (was << 6));
    g.st32(obj + 0x1B4, 0);
    g.st32(obj + 0xDC, now);
    const uint32_t slot = obj + 0x100 + (now << 6);
    g.st32(obj + 0x180, slot);
    if (started == 0)
        g.st32(obj + 0x198, g.ld32(slot + 0x28));
    g.st32(g.ld32(obj + 0x180) + 0x2C, a3);
    for (const uint32_t off : {0x0u, 0x8u, 0x4u, 0x14u, 0x18u, 0x10u, 0x20u, 0x24u})
        g.st32(g.ld32(obj + 0x180) + off, 0);
    g.st32(g.ld32(obj + 0x180) + 0x30, t0);
    g.st32(g.ld32(obj + 0x180) + 0x34, t2);
    setReg(ctx, 6, started);
    if (t2 != 0)
    {
        const uint32_t from = g.ld32(obj + 0x40) + 0x10;
        for (uint32_t i = 0; i < 0x40; i += 4)
            g.st32(obj + 0x2C0 + i, g.ld32(from + i));
        setReg64(ctx, 6, g.ld64(from + 0x38)); // left in a2 by the 64-bit copy
    }
    const uint32_t entry = g.ld32(obj + 0xD8) + g.ld32(obj + 0x1A0) * 0x60;
    call(rdram, ctx, runtime, 0x275570u, {g.ld32(g.ld32(obj + 0xEC) + 0x20), g.ld32(entry + 0x24)});
    ctx->f[12] = 0.0f;
    call(rdram, ctx, runtime, 0x276498u, {g.ld32(g.ld32(obj + 0xEC) + 0x20)});
    g.st32(obj + 0x1D0, 1);
    g.st32(obj + 0x1E0, a2);
    g.st32(obj + 0x198, g.ld32(g.ld32(obj + 0xEC) + 0x20));
    g.st32(obj + 0x2A8, 1);
    g.st32(obj + 0x1C8, 1);
    if (t1 == 0)
        g.st32(obj + 0x2A4, 0);
    ret(ctx, 1);
}
