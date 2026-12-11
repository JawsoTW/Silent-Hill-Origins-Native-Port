// 0x1E2BB8 QuatToMatrix(out, key): builds a rotation matrix on the stack from the quaternion (x, y, z, w) at
// key+8..+0x14 (rows at sp+0x40, +0x50, +0x60, the w column untouched, int 3 at +0x4C, the products kept at
// sp+0x80..+0xA8), makes a second matrix at sp with 0x24BA90(sp, key+0x24, 0), multiplies them into out with
// 0x24B670(out, sp, sp+0x40), copies the 12 bytes at key+0x18 (maybe unaligned) to out+0x30 and clears bit 17 of
// out+0xC. Returns that word. 0xE0-byte frame: return address at +0xB0, s1 at +0xC0, s0 at +0xD0.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1E2BB8, QuatToMatrix, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), key = arg(ctx, 1);
    Frame f(ctx, 0xE0);
    uint64_t s[4];
    std::memcpy(s, &ctx->r[16], 32);
    g.st64(f.at(0xD0), s[0]);
    g.st64(f.at(0xD8), s[1]);
    g.st64(f.at(0xC0), s[2]);
    g.st64(f.at(0xC8), s[3]);
    g.st64(f.at(0xB0), reg64(ctx, 31));
    setReg64(ctx, 16, key);
    setReg64(ctx, 17, out);

    const float x = g.ldf(key + 8u), y = g.ldf(key + 0xCu), z = g.ldf(key + 0x10u), w = g.ldf(key + 0x14u);
    const float xx = mul_s(x, x), yy = mul_s(y, y), zz = mul_s(z, z);
    const float wz = mul_s(w, z), yz = mul_s(y, z), wx = mul_s(w, x), zx = mul_s(z, x);
    const float wy = mul_s(w, y), xy = mul_s(x, y);
    g.stf(f.at(0x80), xx);
    g.st32(f.at(0x4C), 3u);
    g.stf(f.at(0x84), yy);
    g.stf(f.at(0x88), zz);
    g.stf(f.at(0xA8), wz);
    g.stf(f.at(0x90), yz);
    g.stf(f.at(0xA0), wx);
    g.stf(f.at(0x94), zx);
    g.st32(f.at(0x70), 0u);
    g.stf(f.at(0xA4), wy);
    g.stf(f.at(0x98), xy);
    g.st32(f.at(0x74), 0u);
    g.st32(f.at(0x78), 0u);
    const float one = fbits(0x3F800000u);
    const float xxyy = add_s(xx, yy), yyzz = add_s(yy, zz), xxzz = add_s(xx, zz);
    const float m22 = sub_s(one, add_s(xxyy, xxyy));
    const float m00 = sub_s(one, add_s(yyzz, yyzz));
    const float m11 = sub_s(one, add_s(xxzz, xxzz));
    const float a = add_s(xy, wz), b = sub_s(zx, wy), c = sub_s(xy, wz);
    const float d = add_s(yz, wx), e = add_s(zx, wy), h = sub_s(yz, wx);
    g.stf(f.at(0x68), m22);
    g.stf(f.at(0x40), m00);
    g.stf(f.at(0x44), add_s(a, a));
    g.stf(f.at(0x48), add_s(b, b));
    g.stf(f.at(0x50), add_s(c, c));
    g.stf(f.at(0x54), m11);
    g.stf(f.at(0x58), add_s(d, d));
    g.stf(f.at(0x60), add_s(e, e));
    g.stf(f.at(0x64), add_s(h, h));

    // Registers as the original leaves them at the first call.
    ctx->f[12] = m11;
    setReg(ctx, 2, 3u);
    call(rdram, ctx, runtime, 0x24BA90u, {f.at(0), key + 0x24u, 0u});
    call(rdram, ctx, runtime, 0x24B670u, {out, f.at(0), f.at(0x40)});

    // ldl/ldr + sdl/sdr: 8 bytes that may be unaligned, then one word.
    uint8_t bytes[8];
    for (uint32_t i = 0; i < 8; ++i)
        bytes[i] = g.ld8(key + 0x18u + i);
    const uint32_t tail = g.ld32(key + 0x20u);
    for (uint32_t i = 0; i < 8; ++i)
        g.st8(out + 0x30u + i, bytes[i]);
    g.st32(out + 0x38u, tail);
    const uint32_t flags = g.ld32(out + 0xCu) & 0xFFFDFFFFu;
    g.st32(out + 0xCu, flags);
    std::memcpy(&ctx->r[16], s, 32);
    ret(ctx, flags);
}
