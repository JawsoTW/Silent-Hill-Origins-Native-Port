// 0x2A9A38 TransformConvexFace (face, m): moves a face by the 4x4 matrix m (rows of 16 bytes, translation +0x30): each of its +0x54 points (16 bytes
// each at +0x50) becomes point times m plus the translation, the plane normal (+0) is turned by m's rotation and the plane
// distance (+0xC) becomes normal . first point (or . the translation when there are no points). Returns face (f0 = distance)
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2A9A38, TransformConvexFace, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t face64 = reg64(ctx, 4);
    const uint32_t face = static_cast<uint32_t>(face64), m = arg(ctx, 1);
    const auto ld = [&](uint32_t at) { return fbits(g.ld32(at)); };
    const auto st = [&](uint32_t at, float v) { uint32_t b; std::memcpy(&b, &v, 4); g.st32(at, b); };
    const auto row = [&](float x, float y, float z, uint32_t col) { // x * m[0][col] + y * m[1][col] + z * m[2][col]
        return add_s(add_s(mul_s(x, ld(m + col)), mul_s(y, ld(m + 0x10 + col))), mul_s(z, ld(m + 0x20 + col)));
    };
    const uint32_t count = g.ld16(face + 0x54);
    uint32_t point = g.ld32(face + 0x50);
    for (uint32_t i = 0; i < count; ++i, point += 0x10)
    {
        const float px = ld(point), py = ld(point + 4), pz = ld(point + 8);
        const float x = row(px, py, pz, 0), y = row(px, py, pz, 4), z = row(px, py, pz, 8);
        st(point, add_s(x, ld(m + 0x30)));
        st(point + 4, add_s(y, ld(m + 0x34)));
        st(point + 8, add_s(z, ld(m + 0x38)));
    }
    const float nx = ld(face), ny = ld(face + 4), nz = ld(face + 8);
    const float x = row(nx, ny, nz, 0);
    st(face, x);
    const float y = row(nx, ny, nz, 4);
    st(face + 4, y);
    const float z = row(nx, ny, nz, 8);
    st(face + 8, z);
    uint32_t on = m + 0x30; // a point on the plane: the first point, or the translation
    if (g.ld16(face + 0x54) != 0)
        on = g.ld32(face + 0x50);
    ctx->f[0] = add_s(add_s(mul_s(x, ld(on)), mul_s(y, ld(on + 4))), mul_s(z, ld(on + 8)));
    st(face + 0xC, ctx->f[0]);
    setReg64(ctx, 2, face64);
    retVoid(ctx);
}
