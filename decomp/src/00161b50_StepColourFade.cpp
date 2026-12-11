// 0x161B50 StepColourFade(fade, dt f12): fade = {+8 length, +0xC time, +0x10 start RGBA bytes, +0x14
// current, +0x18 end}: nothing while the length is not above 0 (returns 0); time += dt; past the length: current =
// end, time and length = 0 (returns those 4 bytes as a word); else each current byte = start + (int)(time / length *
// (end - start)), returning the first of those steps (f0 = the last float it worked out)
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x161B50, StepColourFade, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fade = arg(ctx, 0);
    const float len = g.ldf(fade + 8);
    if (!setCC(ctx, FPU_C_LT_S(0.0f, len)))
    {
        ret(ctx, 0);
        return;
    }
    const float time = FPU_ADD_S(g.ldf(fade + 0xC), farg(ctx, 0));
    const bool done = setCC(ctx, FPU_C_LT_S(len, time));
    g.stf(fade + 0xC, time);
    if (done)
    {
        const uint32_t end = g.ldu32(fade + 0x18);
        g.stu32(fade + 0x14, end);
        g.stf(fade + 0xC, 0.0f);
        g.stf(fade + 8, 0.0f);
        ctx->f[0] = time;
        ret(ctx, end);
        return;
    }
    const float t = FPU_DIV_S(time, len);
    auto byteF = [&](uint32_t off) { return FPU_CVT_S_W(static_cast<uint32_t>(g.ld8(fade + off))); };
    const float dr = FPU_SUB_S(byteF(0x18), byteF(0x10)), dg = FPU_SUB_S(byteF(0x19), byteF(0x11));
    const float da = FPU_SUB_S(byteF(0x1B), byteF(0x13)), db = FPU_SUB_S(byteF(0x1A), byteF(0x12));
    const float sr = FPU_MUL_S(t, dr), sg = FPU_MUL_S(t, dg), sa = FPU_MUL_S(t, da), sb = FPU_MUL_S(t, db);
    const int32_t ir = cvtWS(sr), ig = cvtWS(sg), ib = cvtWS(sb), ia = cvtWS(sa);
    const uint8_t r0 = g.ld8(fade + 0x10), g0 = g.ld8(fade + 0x11), b0 = g.ld8(fade + 0x12), a0 = g.ld8(fade + 0x13);
    g.st8(fade + 0x14, static_cast<uint8_t>(r0 + ir));
    g.st8(fade + 0x15, static_cast<uint8_t>(g0 + ig));
    g.st8(fade + 0x16, static_cast<uint8_t>(b0 + ib));
    g.st8(fade + 0x17, static_cast<uint8_t>(a0 + ia));
    ctx->f[0] = sa;
    ret(ctx, static_cast<uint32_t>(ir));
}
