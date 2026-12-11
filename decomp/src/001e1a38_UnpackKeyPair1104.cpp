// 0x1E1A38 UnpackKeyPair1104(a0, packedA, packedB, range): the 0x1104-type sibling of UnpackKeyPair (0x1E1760):
// unpacks two packed keys into full ones on the stack (A at sp, B at sp+0x30: word 0, time from +4, quaternion,
// six position / scale floats) and calls the function at 0x6F8D00 with (a0, &A, &B, 0).
// Packed key: +4 time, +8..+0xE four signed halves h -> h / 16383 (quaternion), +0x10..+0x1A six halves
// h -> h / 65535 * scale + offset, where range holds offsets at +0..+8 and +0x18..+0x20 and scales at +0xC..+0x14
// and +0x24..+0x2C. 0xA0-byte frame: return address at +0x60, f20..f25 at +0x70..+0x98.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1E1A38, UnpackKeyPair1104, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a0 = arg(ctx, 0), pa = arg(ctx, 1), pb = arg(ctx, 2), range = arg(ctx, 3);
    Frame f(ctx, 0xA0);
    g.st64(f.at(0x60), reg64(ctx, 31));
    for (int i = 0; i < 6; ++i)
        g.stf(f.at(0x70u + 8u * i), ctx->f[20 + i]);

    const float k65535 = fbits(0x477FFF00u), k16383 = fbits(0x467FFC00u);
    const uint32_t scaleOff[6] = {0xCu, 0x10u, 0x14u, 0x24u, 0x28u, 0x2Cu};
    const uint32_t baseOff[6] = {0x0u, 0x4u, 0x8u, 0x18u, 0x1Cu, 0x20u};
    const auto unpack = [&](uint32_t p, uint32_t out)
    {
        for (uint32_t i = 0; i < 4; ++i)
        {
            const int32_t h = static_cast<int16_t>(g.ld16(p + 8u + 2u * i));
            g.stf(out + 8u + 4u * i, div_s(cvtsw(h), k16383));
        }
        for (uint32_t i = 0; i < 6; ++i)
        {
            const int32_t h = g.ld16(p + 0x10u + 2u * i);
            const float v = mul_s(div_s(cvtsw(h), k65535), g.ldf(range + scaleOff[i]));
            g.stf(out + 0x18u + 4u * i, add_s(v, g.ldf(range + baseOff[i])));
        }
        g.stf(out + 4u, g.ldf(p + 4u));
        g.st32(out, 0u);
    };
    const uint32_t A = f.at(0), B = f.at(0x30);
    unpack(pa, A);
    const uint32_t bx = static_cast<uint32_t>(static_cast<int16_t>(g.ld16(pb + 8u)));
    const uint32_t by = static_cast<uint32_t>(static_cast<int16_t>(g.ld16(pb + 0xAu)));
    unpack(pb, B);
    const uint32_t fn = g.ld32(0x6F8D00u);

    // registers as the original leaves them at the call
    ctx->f[13] = g.ldf(pa + 4u);
    ctx->f[14] = g.ldf(range + 0x18u);
    ctx->f[15] = g.ldf(range + 0x1Cu);
    setReg(ctx, 8, bx);
    setReg(ctx, 9, by);
    setReg(ctx, 10, fn);
    setReg(ctx, 11, 0x700000u);
    call(rdram, ctx, runtime, fn, {a0, A, B, 0u});
    for (int i = 0; i < 6; ++i)
        ctx->f[20 + i] = g.ldf(f.at(0x70u + 8u * i));
    setReg64(ctx, 31, g.ldu64(f.at(0x60)));
    retVoid(ctx);
}
