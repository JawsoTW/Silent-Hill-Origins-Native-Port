// 0x1F1078 SetCameraFov(obj, id, fov in f12, aspect in f13): drops the old entry (+0, when set: 0x190318(list, it) with
// the list in the word at 0x338B2C, then +0 = 0), +0 = id, +0x50 = 0x18C9A0(0x1902E0(list, id)), +0x58 = aspect; then
// h = 0x26C680(fov / 57.29578, degrees to radians) * 0.5 and 0x225158(+0x74, &{h, h / aspect}) (on the stack: 0x60-byte
// frame, return address at +0x10, s2..s0 at +0x20..+0x40, f20 at +0x50, f21 at +0x58), 0x2264B8(+0x78), +0x80 = 1.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1F1078, SetCameraFov, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), id = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    const float fov = ctx->f[12], aspect = ctx->f[13];
    Frame f(ctx, 0x60);
    uint64_t s[6];
    std::memcpy(s, &ctx->r[16], 48);
    g.st64(f.at(0x40), s[0]);
    g.st64(f.at(0x48), s[1]);
    g.st64(f.at(0x30), s[2]);
    g.st64(f.at(0x38), s[3]);
    g.st64(f.at(0x20), s[4]);
    g.st64(f.at(0x28), s[5]);
    const float f20 = ctx->f[20], f21 = ctx->f[21];
    g.stf(f.at(0x58), f21);
    g.stf(f.at(0x50), f20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    setReg64(ctx, 16, obj64);
    setReg(ctx, 17, 0x340000u);
    setReg64(ctx, 18, id);
    ctx->f[21] = fov;
    ctx->f[20] = aspect;
    const uint32_t old = g.ld32(obj);
    setReg(ctx, 5, old);
    if (old != 0)
    {
        setReg(ctx, 4, g.ld32(0x338B2Cu));
        call(rdram, ctx, runtime, 0x190318u);
        g.st32(obj, 0);
    }
    g.st32(obj, static_cast<uint32_t>(id));
    setReg64(ctx, 5, id);
    setReg(ctx, 4, g.ld32(0x338B2Cu));
    call(rdram, ctx, runtime, 0x1902E0u);
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x18C9A0u);
    g.stf(obj + 0x58u, aspect);
    ctx->f[12] = div_s(fov, fbits(0x42652EEDu));
    g.st32(obj + 0x50u, reg(ctx, 2));
    setReg(ctx, 1, 0x42652EEDu);
    call(rdram, ctx, runtime, 0x26C680u);
    const float half = mul_s(ctx->f[0], 0.5f);
    const float h = div_s(half, g.ldf(obj + 0x58u));
    ctx->f[0] = half;
    ctx->f[1] = h;
    ctx->f[2] = 0.5f;
    setReg(ctx, 1, 0x3F000000u);
    g.stf(f.at(0), half);
    g.stf(f.at(4), h);
    setReg(ctx, 4, g.ld32(obj + 0x74u));
    setReg(ctx, 5, f.at(0));
    call(rdram, ctx, runtime, 0x225158u);
    call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(obj + 0x78u)});
    setReg(ctx, 3, 1);
    g.st32(obj + 0x80u, 1);
    std::memcpy(&ctx->r[16], s, 48);
    ctx->f[20] = f20;
    ctx->f[21] = f21;
    retVoid(ctx);
}
