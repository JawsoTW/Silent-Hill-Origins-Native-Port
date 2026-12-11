// 0x231600 SetRasterLodBias(ref, bias): for the raster *ref, stores bias * 16 (cvt.w.s, clamped to -0x800..0x7FF)
// as a 12-bit field in the low bits of halfword +0x14 of its plugin data (offset at 0x6B416C), keeping the top 4
// bits. Returns ref, or 0 when ref or *ref is NULL.
#include <cstring>
#include "ps2x_decomp.h"
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x231600, SetRasterLodBias, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ref = arg(ctx, 0);
    if (ref == 0 || g.ld32(ref) == 0)
        return ret(ctx, 0);
    const uint32_t raster = g.ld32(ref);
    const float scaled = mul_s(ctx->f[12], fbits(0x41800000u)); // 16.0
    ctx->f[0] = scaled;
    int32_t n = cvtws(scaled);
    std::memcpy(&ctx->f[1], &n, 4);
    if (n < -0x800)
        n = -0x800;
    else if (n >= 0x800)
        n = 0x7FF;
    const uint32_t field = static_cast<uint32_t>(n) & 0xFFF;
    const uint32_t ext = raster + g.ld32(0x6B416Cu);
    g.st16(ext + 0x14, static_cast<uint16_t>(g.ld16(ext + 0x14) & 0xF000));
    const uint32_t ext2 = g.ld32(ref) + g.ld32(0x6B416Cu);
    const uint32_t value = g.ld16(ext2 + 0x14) | field;
    g.st16(ext2 + 0x14, static_cast<uint16_t>(value));
    setReg(ctx, 3, value);
    setReg64(ctx, 2, reg64(ctx, 4));
    ctx->pc = reg(ctx, 31);
}
