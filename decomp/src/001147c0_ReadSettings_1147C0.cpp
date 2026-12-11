// 0x1147C0 ReadSettings_1147C0(obj, x): func_111670 (0x111670)(obj, x); among the records func_1FC700 (0x1FC700)
// (&c, x, *0x701A68) finds, kind 1 copies the 0x40 bytes at (+0x40)->+0x10 to +0x90; among those of *0x6B4518: kind 0
// and 1 read a name (func_1FF380 (0x1FF380)(+0xD0 / +0xD8, r + 8, 0x68AB60)), kind 2 the float +0xE8 = r->+8, kind 3
// and 4 the flags +0xEC / +0xF4 = (r->+8 != 0); returns the cursor
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1147C0, ReadSettings_1147C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x70);
    const uint32_t first = frame.at(0), second = frame.at(0x10);
    call(rdram, ctx, runtime, 0x111670u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {first, x, g.ld32(0x701A68u)});
    while (g.ld32(g.ld32(first)) != 0)
    {
        if (g.ld32(g.ld32(first) + 4) == 1)
        {
            const uint32_t from = g.ld32(obj + 0x40) + 0x10;
            for (uint32_t i = 0; i < 0x40; i += 4)
                g.st32(obj + 0x90 + i, g.ld32(from + i));
            setReg64(ctx, 6, g.ld64(from + 0x38)); // left in a2 by the 64-bit copy
        }
        const uint32_t r = g.ld32(first);
        g.st32(first, r + g.ld32(r));
        call(rdram, ctx, runtime, 0x1FC320u, {first, 1});
    }
    call(rdram, ctx, runtime, 0x1FC700u, {second, x, g.ld32(0x6B4518u)});
    if (g.ld32(g.ld32(second)) == 0)
    {
        ret(ctx, 0);
        return;
    }
    do
    {
        const uint32_t r = g.ld32(second);
        switch (g.ld32(r + 4))
        {
        case 0:
            call(rdram, ctx, runtime, 0x1FF380u, {obj + 0xD0, r + 8, 0x68AB60u});
            break;
        case 1:
            call(rdram, ctx, runtime, 0x1FF380u, {obj + 0xD8, r + 8, 0x68AB60u});
            break;
        case 2:
            g.st32(obj + 0xE8, g.ld32(r + 8)); // lwc1 / swc1: the bits move unchanged
            ctx->f[0] = asFloat(g.ld32(r + 8));
            break;
        case 3:
            g.st32(obj + 0xEC, g.ld32(r + 8) != 0 ? 1u : 0u);
            break;
        case 4:
            g.st32(obj + 0xF4, g.ld32(r + 8) != 0 ? 1u : 0u);
            break;
        default:
            break;
        }
        const uint32_t cur = g.ld32(second);
        g.st32(second, cur + g.ld32(cur));
        call(rdram, ctx, runtime, 0x1FC320u, {second, 1});
    } while (g.ld32(g.ld32(second)) != 0);
    ret(ctx, g.ld32(second));
}
