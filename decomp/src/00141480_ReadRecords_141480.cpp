// 0x141480 ReadRecords_141480(obj, x): the base reader ReadRecords_13BF68 (0x13BF68), then two record walks
// (func_1FC700 (0x1FC700)(&cursor, x, key), func_1FC320 (0x1FC320)(&cursor, 1) to step). With the key at 0x701A68 the
// first record of kind 1 sets the point +0x4C..+0x54 from func_13C330 (0x13C330)(obj). With the key at 0x6B4850 the
// kinds
// (a jump table at 0x690B60) set: 0 +0x44, 1 +0xA0, 2 +0xA4, 3 +0xA8, 5 +0xD8 (floats), 4 +0xD4 and 6 +0xD0 (flags),
// 7 / 8 /
// 9 the references +0xB8 / +0xC0 / +0xC8 (func_1FF3D0 (0x1FF3D0)). Then +0x48 = +0x44 squared, +0xAC = +0xA0 + +0xA4
// +
// +0xA8, and the counter at 0x338470 goes up by one (returned).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x141480, ReadRecords_141480, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x80);
    const uint32_t cursor = frame.at(0), cursor2 = frame.at(0x10);
    call(rdram, ctx, runtime, 0x13BF68u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x701A68u)});
    while (g.ld32(g.ld32(cursor)) != 0)
    {
        const uint32_t r = g.ld32(cursor);
        if (g.ld32(r + 4) == 1)
        {
            const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {obj});
            for (uint32_t i = 0; i < 0xC; i += 4)
                g.st32(obj + 0x4C + i, g.ld32(pos + i));
            break;
        }
        g.st32(cursor, r + g.ld32(r));
        call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
    }
    call(rdram, ctx, runtime, 0x1FC700u, {cursor2, x, g.ld32(0x6B4850u)});
    while (g.ld32(g.ld32(cursor2)) != 0)
    {
        const uint32_t r = g.ld32(cursor2);
        switch (g.ld32(r + 4)) // the jump table at 0x690B60
        {
        case 0:
            g.stf(obj + 0x44, ctx->f[0] = g.ldf(r + 8));
            break;
        case 1:
            g.stf(obj + 0xA0, ctx->f[0] = g.ldf(r + 8));
            break;
        case 2:
            g.stf(obj + 0xA4, ctx->f[0] = g.ldf(r + 8));
            break;
        case 3:
            g.stf(obj + 0xA8, ctx->f[0] = g.ldf(r + 8));
            break;
        case 4:
            g.st32(obj + 0xD4, g.ld32(r + 8) != 0 ? 1u : 0u);
            break;
        case 5:
            g.stf(obj + 0xD8, ctx->f[0] = g.ldf(r + 8));
            break;
        case 6:
            g.st32(obj + 0xD0, g.ld32(r + 8) != 0 ? 1u : 0u);
            break;
        case 7:
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0xB8, r + 8, 0});
            break;
        case 8:
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0xC0, r + 8, 0});
            break;
        case 9:
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0xC8, r + 8, 0});
            break;
        default:
            break;
        }
        const uint32_t at = g.ld32(cursor2);
        g.st32(cursor2, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {cursor2, 1});
    }
    const float sum = FPU_ADD_S(FPU_ADD_S(g.ldf(obj + 0xA0), g.ldf(obj + 0xA4)), g.ldf(obj + 0xA8));
    ctx->f[0] = FPU_MUL_S(g.ldf(obj + 0x44), g.ldf(obj + 0x44));
    g.stf(obj + 0x48, ctx->f[0]);
    g.stf(obj + 0xAC, sum);
    const uint32_t count = g.ld32(0x338470u) + 1;
    g.st32(0x338470u, count);
    ret(ctx, count);
}
