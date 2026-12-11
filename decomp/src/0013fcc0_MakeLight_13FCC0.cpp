// 0x13FCC0 MakeLight_13FCC0(obj): l = func_257830 (0x257830)(obj->+0x48) replaces +0x44 (the old one released with
// func_1DAB38 (0x1DAB38) when set and different); when +0x44 is set and func_226248 (0x226248)() gives a frame f:
// func_226810 (0x226810)(f), func_22B5A8 (0x22B5A8)(l, f), func_257550 (0x257550)(l) with pi / 4 and the 16 bytes at
// 0x6909E0 copied to the stack, func_2570E8 (0x2570E8)(l) with 1000.0f, func_257128 (0x257128)(l, &copy), +0x4C = 3
// (its low byte also to byte 2 of l), func_17BAA8 (0x17BAA8)(*0x33870C, l, obj->+0xC) when +0x48 is set; then
// func_1410C0 (0x1410C0)(+0x44)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13FCC0, MakeLight_13FCC0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    const uint32_t light = call(rdram, ctx, runtime, 0x257830u, {g.ld32(obj + 0x48)});
    const uint32_t old = g.ld32(obj + 0x44);
    setReg(ctx, 4, old);
    if (old != light)
    {
        if (old != 0)
            call(rdram, ctx, runtime, 0x1DAB38u, {old});
        g.st32(obj + 0x44, light);
    }
    if (g.ld32(obj + 0x44) == 0)
    {
        setReg(ctx, 2, 0);
        retVoid(ctx);
        return;
    }
    const uint32_t frm = call(rdram, ctx, runtime, 0x226248u);
    if (frm != 0)
    {
        call(rdram, ctx, runtime, 0x226810u, {frm});
        call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(obj + 0x44), frm});
        ctx->f[12] = 0.785398185f; // 0x3F490FDB, pi / 4
        g.stu64(frame.at(0), g.ldu64(0x6909E0u));
        g.stu64(frame.at(8), g.ldu64(0x6909E8u));
        setReg64(ctx, 3, g.ldu64(0x6909E0u));
        setReg64(ctx, 5, g.ldu64(0x6909E8u));
        setReg(ctx, 7, 0x6909E0u);
        call(rdram, ctx, runtime, 0x257550u, {g.ld32(obj + 0x44)});
        ctx->f[12] = 1000.0f;
        call(rdram, ctx, runtime, 0x2570E8u, {g.ld32(obj + 0x44)});
        call(rdram, ctx, runtime, 0x257128u, {g.ld32(obj + 0x44), frame.at(0)});
        g.st32(obj + 0x4C, 3);
        g.st8(g.ld32(obj + 0x44) + 2, g.ld8(obj + 0x4C));
        if (g.ld32(obj + 0x48) != 0)
            call(rdram, ctx, runtime, 0x17BAA8u, {g.ld32(0x33870Cu), g.ld32(obj + 0x44), g.ld32(obj + 0xC)});
    }
    call(rdram, ctx, runtime, 0x1410C0u, {g.ld32(obj + 0x44)});
    retVoid(ctx);
}
