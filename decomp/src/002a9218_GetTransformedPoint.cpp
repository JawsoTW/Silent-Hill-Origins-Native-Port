// 0x2A9218 GetTransformedPoint (obj, matrix, arg): asks obj's class ([obj+0x5C], method +8) for a point (obj, arg), then moves it by matrix:
// when the class (+0x40 & 2) or obj (+0xC & 0x20000) says so, matrix as given; otherwise matrix combined with obj's own one
// (0x24B670 into a stack matrix), or obj's own (obj starts with its matrix) when matrix is 0. The point (x, y, z floats) is
// transformed in place by the 4x3 part (rows 0x10 apart, translation +0x30). Returns the point (0: none)
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2A9218, GetTransformedPoint, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint32_t sp = frame.at(0);
    const uint32_t obj = arg(ctx, 0), arg2 = arg(ctx, 2);
    uint32_t matrix = arg(ctx, 1);
    if ((g.ld32(g.ld32(obj + 0x5C) + 0x40) & 2) == 0 && (g.ld32(obj + 0xC) & 0x20000) == 0)
    {
        if (matrix != 0)
            matrix = jal(rdram, ctx, runtime, 0x24B670u, {sp, obj, matrix}); // the product, on the stack
        else
        {
            setReg(ctx, 6, 0); // a2: the method sees the 0 matrix
            matrix = obj;
        }
    }
    const uint32_t point = jal(rdram, ctx, runtime, g.ld32(g.ld32(obj + 0x5C) + 8), {obj, arg2});
    if (point != 0 && matrix != 0)
    {
        const auto m = [&](uint32_t i) { return fbits(g.ld32(matrix + i * 4)); };
        const auto p = [&](uint32_t i) { return fbits(g.ld32(point + i * 4)); };
        float x = add_s(add_s(mul_s(p(0), m(0)), mul_s(p(1), m(4))), mul_s(p(2), m(8)));
        float y = add_s(add_s(mul_s(p(0), m(1)), mul_s(p(1), m(5))), mul_s(p(2), m(9)));
        float z = add_s(add_s(mul_s(p(0), m(2)), mul_s(p(1), m(6))), mul_s(p(2), m(10)));
        uint32_t bits;
        std::memcpy(&bits, &y, 4);
        g.st32(sp + 0x44, bits);
        std::memcpy(&bits, &z, 4);
        g.st32(sp + 0x48, bits);
        const float results[3] = {add_s(x, m(12)), add_s(y, m(13)), add_s(z, m(14))};
        for (uint32_t i = 0; i < 3; ++i)
        {
            std::memcpy(&bits, &results[i], 4);
            g.st32(point + i * 4, bits);
        }
        ctx->f[0] = results[2];
    }
    ret(ctx, point);
}
