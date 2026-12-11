// 0x1E1760 UnpackKeyPair(a0, packedA, packedB, range): unpacks two compressed keys into full ones on the stack
// (key A at sp, key B at sp+0x30: word 0, time from +4, quaternion, position) and calls 0x251230(a0, &A, &B, 0).
// Packed key: +4 time (float), +8 a word holding the first three 12-bit quaternion parts (bits 20-31, 8-19, and
// bits 0-7 above the top 4 bits of the half at +0xC), +0xC's low 12 bits the fourth; each part p -> (p - 2048) /
// 2047. +0xE..+0x12: position halves h -> h / 65535 * range+0xC.. + range+0.. (x, y, z).
// 0xA0-byte frame: return address at +0x60, f20..f25 at +0x70..+0x98.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1E1760, UnpackKeyPair, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a0 = arg(ctx, 0), pa = arg(ctx, 1), pb = arg(ctx, 2), range = arg(ctx, 3);
    Frame f(ctx, 0xA0);
    g.st64(f.at(0x60), reg64(ctx, 31));
    for (int i = 0; i < 6; ++i)
        g.stf(f.at(0x70u + 8u * i), ctx->f[20 + i]);

    const float k65535 = fbits(0x477FFF00u), k2048 = fbits(0x45000000u), k2047 = fbits(0x44FFE000u);
    const auto half = [&](uint32_t a) { return static_cast<int32_t>(g.ld16(a)); };
    const uint32_t wa = g.ld32(pa + 8u), wb = g.ld32(pb + 8u);
    const uint32_t ca = g.ld16(pa + 0xCu), cb = g.ld16(pb + 0xCu);
    const uint32_t a1x = wa >> 20, a1y = (wa >> 8) & 0xFFFu, a1z = ((wa << 4) & 0xFFFu) | (ca >> 12), a1w = ca & 0xFFFu;
    const uint32_t b1x = wb >> 20, b1y = (wb >> 8) & 0xFFFu, b1z = ((wb << 4) & 0xFFFu) | (cb >> 12), b1w = cb & 0xFFFu;
    const auto part = [&](uint32_t p) { return div_s(sub_s(cvtsw(static_cast<int32_t>(p)), k2048), k2047); };
    const auto pos = [&](int32_t h, uint32_t o)
    { return add_s(mul_s(div_s(cvtsw(h), k65535), g.ldf(range + 0xCu + o)), g.ldf(range + o)); };

    const float timeA = g.ldf(pa + 4u), timeB = g.ldf(pb + 4u);
    const uint32_t A = f.at(0), B = f.at(0x30);
    g.stf(A + 4u, timeA);
    g.st32(A, 0u);
    const float qa[4] = {part(a1x), part(a1y), part(a1z), part(a1w)};
    const float qb[4] = {part(b1x), part(b1y), part(b1z), part(b1w)};
    for (uint32_t i = 0; i < 4; ++i)
    {
        g.stf(A + 8u + 4u * i, qa[i]);
        g.stf(B + 8u + 4u * i, qb[i]);
    }
    for (uint32_t i = 0; i < 3; ++i)
    {
        g.stf(B + 0x18u + 4u * i, pos(half(pb + 0xEu + 2u * i), 4u * i));
        g.stf(A + 0x18u + 4u * i, pos(half(pa + 0xEu + 2u * i), 4u * i));
    }
    g.stf(B + 4u, timeB);
    g.st32(B, 0u);

    // registers as the original leaves them at the call
    ctx->f[13] = qb[1];
    ctx->f[14] = qb[2];
    ctx->f[15] = qa[0];
    setReg(ctx, 8, a1y);
    setReg(ctx, 9, b1y);
    setReg(ctx, 10, a1w);
    setReg(ctx, 11, a1z);
    call(rdram, ctx, runtime, 0x251230u, {a0, A, B, 0u});
    for (int i = 0; i < 6; ++i)
        ctx->f[20 + i] = g.ldf(f.at(0x70u + 8u * i));
    setReg64(ctx, 31, g.ldu64(f.at(0x60)));
    retVoid(ctx);
}
