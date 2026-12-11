// 0x1AB688 SumVec3s_1AB688(out, obj): sums the vec3s of obj's 16-byte entries (count at obj+0x80, from obj+0; obj+0x90
// is the cursor, left at the end) and writes x, y, z to out (8 bytes unaligned + a word). Returns out (whole
// register); f0 is left as the last z read.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1AB688, SumVec3s_1AB688, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), obj = arg(ctx, 1);
    const uint32_t end = obj + (g.ld32(obj + 0x80u) << 4);
    float x = 0.0f, y = 0.0f, z = 0.0f;
    g.st32(obj + 0x90u, obj);
    if (reg64(ctx, 5) != sext(end))
    {
        uint32_t p;
        do
        {
            p = g.ld32(obj + 0x90u);
            x = FPU_ADD_S(x, g.ldf(p));
            y = FPU_ADD_S(y, g.ldf(p + 4u));
            const float lz = g.ldf(p + 8u);
            z = FPU_ADD_S(z, lz);
            ctx->f[0] = lz;
            p += 0x10u;
            g.st32(obj + 0x90u, p);
        } while (p != end);
    }
    uint32_t bx, by, bz;
    std::memcpy(&bx, &x, 4);
    std::memcpy(&by, &y, 4);
    std::memcpy(&bz, &z, 4);
    g.stu64(out, (static_cast<uint64_t>(by) << 32) | bx);
    g.st32(out + 8u, bz);
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
