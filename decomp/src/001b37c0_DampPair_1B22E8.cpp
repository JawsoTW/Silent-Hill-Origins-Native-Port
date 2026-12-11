// 0x1B37C0 DampPair_1B22E8(pair): pair = two floats in one 64-bit register (kept on the stack). x = pair.lo *
// 0.5626 (0x3F100901) when 0x1B22E8(pair) is non-zero, else (pair.lo - 114.0) * 0.7507 (0x3F40300C); y = pair.hi *
// 0.875; returns {x, y} packed the same way. (0x40-byte frame: pair at +0, return address +0x30.)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1B37C0, DampPair_1B22E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x40);
    g.st64(f.at(0x30), reg64(ctx, 31));
    g.st64(f.at(0), reg64(ctx, 4));
    call(rdram, ctx, runtime, 0x1B22E8u);
    float x = g.ldf(f.at(0));
    auto bitsf = [](uint32_t b) { float v; std::memcpy(&v, &b, 4); return v; };
    if (reg64(ctx, 2) != 0)
    {
        ctx->f[1] = bitsf(0x3F100901u);
        x = FPU_MUL_S(x, ctx->f[1]);
    }
    else
    {
        ctx->f[1] = 114.0f;
        ctx->f[2] = bitsf(0x3F40300Cu);
        x = FPU_MUL_S(FPU_SUB_S(x, ctx->f[1]), ctx->f[2]);
    }
    g.stf(f.at(0x10), x);
    ctx->f[1] = 0.875f;
    const float y = FPU_MUL_S(g.ldf(f.at(4)), 0.875f);
    ctx->f[0] = y;
    g.stf(f.at(0x14), y);
    uint8_t b[8];
    for (uint32_t i = 0; i < 8; ++i)
        b[i] = g.ld8(f.at(0x10) + i);
    for (uint32_t i = 0; i < 8; ++i)
        g.st8(f.at(0x20) + i, b[i]);
    const uint64_t lo = g.ld32(f.at(0x20)), hi = g.ld32(f.at(0x24));
    setReg64(ctx, 2, (hi << 32) | lo);
    retVoid(ctx);
}
