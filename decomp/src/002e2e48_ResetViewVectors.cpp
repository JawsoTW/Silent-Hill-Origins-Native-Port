// 0x2E2E48 ResetViewVectors(view): clears a vector on the frame (0x3124F4(&v, 0, 12)) and copies it to view+0x40
// and +0x4C (flags +0x88 = 0, then bits 0 and 1), sets +0x58 = (0, 1, 0) and +0x64 = (0, 0, 1) and their cross
// product (+0x5C * +0x6C - +0x60 * +0x68, +0x60 * +0x64 - +0x58 * +0x6C, +0x58 * +0x68 - +0x5C * +0x64) at +0x70,
// +0x7C = 10, +0x80 / +0x84 = 1, flags bits 3-6. Returns view (all of a0); f0 = 10.
// 0x30-byte frame: the vector +0, ra +0x10, s0 +0x20. Reached only through a pointer; its funcs2 entry 0x2E2E30
// starts with six dead instructions of the functions before.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

PS2X_DECOMP(0x2E2E48, ResetViewVectors, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t view64 = reg64(ctx, 4);
    const uint32_t view = static_cast<uint32_t>(view64);
    Frame f(ctx, 0x30);
    const uint32_t sp = f.at(0);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], sizeof s0);
    g.st64(sp + 0x20u, s0[0]);
    g.st64(sp + 0x28u, s0[1]);
    g.st64(sp + 0x10u, reg64(ctx, 31));
    setReg64(ctx, 16, view64);
    setReg64(ctx, 4, reg64(ctx, 29));
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 0xC);
    call(rdram, ctx, runtime, 0x3124F4u);
    const auto copy = [&](uint32_t to) {
        for (uint32_t c = 0; c < 3; ++c)
            g.st32(to + c * 4u, g.ld32(sp + c * 4u));
    };
    g.st32(view + 0x88u, 0);
    copy(view + 0x40u);
    g.st32(view + 0x88u, g.ld32(view + 0x88u) | 1u);
    copy(view + 0x4Cu);
    g.st32(view + 0x88u, g.ld32(view + 0x88u) | 2u);
    g.st32(view + 0x64u, 0);
    g.st32(sp, 0);
    g.stf(sp + 4u, 1.0f);
    g.st32(sp + 8u, 0);
    g.st32(view + 0x68u, 0);
    g.stf(view + 0x6Cu, 1.0f);
    copy(view + 0x58u);
    const float ux = g.ldf(view + 0x58u), uy = g.ldf(view + 0x5Cu), uz = g.ldf(view + 0x60u);
    const float fx = g.ldf(view + 0x64u), fy = g.ldf(view + 0x68u), fz = g.ldf(view + 0x6Cu);
    g.stf(view + 0x70u, sub_s(mul_s(uy, fz), mul_s(uz, fy)));
    g.stf(view + 0x78u, sub_s(mul_s(ux, fy), mul_s(uy, fx)));
    g.stf(view + 0x74u, sub_s(mul_s(uz, fx), mul_s(ux, fz)));
    const uint32_t flags = g.ld32(view + 0x88u);
    g.stf(view + 0x80u, 1.0f);
    g.stf(view + 0x84u, 1.0f);
    g.stf(view + 0x7Cu, 10.0f);
    g.st32(view + 0x88u, flags | 0x78u);
    ctx->f[0] = 10.0f;
    setReg64(ctx, 2, view64);
    s0[0] = g.ld64(sp + 0x20u);
    s0[1] = g.ld64(sp + 0x28u);
    std::memcpy(&ctx->r[16], s0, sizeof s0);
    setReg64(ctx, 31, g.ld64(sp + 0x10u));
    retVoid(ctx);
}
