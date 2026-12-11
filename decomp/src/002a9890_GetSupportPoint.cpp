// 0x2A9890 GetSupportPoint (shape, m, dir, out): the shape's support point along dir from its class (method +0x14 of the table at +0x5C:
// (shape, dir, out)); with a matrix m (4x4 rows, translation +0x30) dir is first turned into the shape's space (times m's
// rotation rows) and the point given back is moved out of it again (times the columns plus the translation). Returns the
// point (0 when the class gave none)
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2A9890, GetSupportPoint, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t sp = frame.at(0);
    const uint32_t shape = arg(ctx, 0), m = arg(ctx, 1);
    const bool hasM = reg64(ctx, 5) != 0;
    const uint32_t dir = arg(ctx, 2);
    const auto ld = [&](uint32_t at) { return fbits(g.ld32(at)); };
    const auto st = [&](uint32_t at, float v) { uint32_t b; std::memcpy(&b, &v, 4); g.st32(at, b); };
    if (hasM)
    {
        for (uint32_t row = 0; row < 3; ++row) // dir in the shape's space
        {
            const uint32_t r = m + 0x10 * row;
            st(sp + 4 * row, add_s(add_s(mul_s(ld(dir), ld(r)), mul_s(ld(dir + 4), ld(r + 4))), mul_s(ld(dir + 8), ld(r + 8))));
        }
    }
    const uint32_t method = g.ld32(g.ld32(shape + 0x5C) + 0x14);
    if (hasM)
        setReg(ctx, 5, sp);
    else
        setReg64(ctx, 5, reg64(ctx, 6)); // the caller's dir register as it is
    setReg64(ctx, 6, reg64(ctx, 7)); // out
    jal(rdram, ctx, runtime, method);
    const uint32_t point = static_cast<uint32_t>(reg64(ctx, 2));
    if (reg64(ctx, 2) != 0 && hasM)
    {
        const float px = ld(point), py = ld(point + 4), pz = ld(point + 8);
        float w[3];
        for (uint32_t col = 0; col < 3; ++col)
            w[col] = add_s(add_s(mul_s(px, ld(m + 4 * col)), mul_s(py, ld(m + 0x10 + 4 * col))), mul_s(pz, ld(m + 0x20 + 4 * col)));
        for (uint32_t col = 0; col < 3; ++col)
        {
            ctx->f[0] = add_s(w[col], ld(m + 0x30 + 4 * col));
            st(point + 4 * col, ctx->f[0]);
        }
    }
    retVoid(ctx);
}
