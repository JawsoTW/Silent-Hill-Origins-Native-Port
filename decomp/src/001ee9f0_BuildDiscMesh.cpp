// 0x1EE9F0 BuildDiscMesh(): fills the static disc mesh: 25 vertices at 0x6FFD40 (x, y, z floats; the centre at 0,
// then three rings of 8 at radius (ring + 1) / 3, x = sin, y = cos of 2π k / 8 via 0x26C590 / 0x26C3A0, z = 0),
// their uv at 0x6FFE70 (u = 0x100, 0 on the outer ring; v = ring / 3 as a float; the centre 0x100, 0) and the
// triangle list at 0x6FFF38 (three halves each): the 8-triangle fan around the centre, then two triangles per
// segment between rings 1-2 and 2-3. The triangle count is kept at sp+0 (8: the ring triangles are not counted).
// v0 = 0, f0 = the last vertex's y. 0xF0-byte frame: count at +0, return address +0x10, fp +0x20, s7 +0x30,
// s6..s4 +0x40..+0x60, s3..s0 +0x70..+0xA0, f20..f26 at +0xB0..+0xE0.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1EE9F0, BuildDiscMesh, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kVtx = 0x6FFD40u, kUv = 0x6FFE70u, kTri = 0x6FFF38u;
    Frame f(ctx, 0xF0);
    uint64_t s[18];
    std::memcpy(s, &ctx->r[16], 16 * 8);
    std::memcpy(s + 16, &ctx->r[30], 16);
    const uint32_t slotOff[8] = {0xA0u, 0x90u, 0x80u, 0x70u, 0x60u, 0x50u, 0x40u, 0x30u};
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(slotOff[i]), s[2 * i]);
        g.st64(f.at(slotOff[i] + 8u), s[2 * i + 1]);
    }
    g.st64(f.at(0x20), s[16]);
    g.st64(f.at(0x28), s[17]);
    g.st64(f.at(0x10), reg64(ctx, 31));
    for (int i = 0; i < 7; ++i)
        g.stf(f.at(0xB0u + 8u * i), ctx->f[20 + i]);

    g.st32(kVtx, 0u);
    g.st32(kUv, 0x100u);
    g.st32(f.at(0), 0u);
    g.st32(kVtx + 4u, 0u);
    g.st32(kVtx + 8u, 0u);
    g.st32(kUv + 4u, 0u);
    const float three = fbits(0x40400000u), eighth = fbits(0x3E000000u), pi = fbits(0x40490FDAu);
    const float one = fbits(0x3F800000u);
    setReg(ctx, 5, 0x700000u);
    setReg(ctx, 6, kUv);
    uint32_t vert = 1;
    for (int32_t ring = 0; ring < 3; ++ring)
    {
        const float fr = cvtsw(ring);
        const float radius = div_s(add_s(fr, one), three);
        setReg(ctx, 4, kUv);
        for (int32_t k = 0; k < 8; ++k, ++vert)
        {
            float angle = mul_s(mul_s(cvtsw(k), eighth), pi);
            angle = add_s(angle, angle);
            const uint32_t v = kVtx + vert * 0xCu, uv = kUv + vert * 8u;
            ctx->f[12] = angle;
            call(rdram, ctx, runtime, 0x26C590u);
            g.stf(v, mul_s(ctx->f[0], radius));
            ctx->f[12] = angle;
            call(rdram, ctx, runtime, 0x26C3A0u);
            const float vcoord = div_s(fr, three);
            g.st32(v + 8u, 0u);
            const float y = mul_s(ctx->f[0], radius);
            ctx->f[0] = y;
            setReg(ctx, 4, 2u);
            g.stf(v + 4u, y);
            g.stf(uv + 4u, vcoord);
            g.st32(uv, ring == 2 ? 0u : 0x100u);
        }
    }

    // the fan around the centre
    for (uint32_t k = 0; k < 8; ++k)
    {
        const uint32_t t = kTri + g.ld32(f.at(0)) * 6u;
        g.st16(t + 2u, static_cast<uint16_t>(((k + 1u) & 7u) + 1u));
        g.st16(t, 0u);
        g.st16(t + 4u, static_cast<uint16_t>((k & 7u) + 1u));
        g.st32(f.at(0), g.ld32(f.at(0)) + 1u);
    }
    // two triangles per segment between neighbouring rings (not added to the count)
    uint32_t off = g.ld32(f.at(0)) * 6u;
    uint32_t base = 1;
    for (int32_t ring = 1; ring < 3; ++ring, base += 8u)
    {
        uint32_t t = off + kTri;
        for (uint32_t k = 0; k < 8; ++k)
        {
            const uint32_t b = ((k + 1u) & 7u) + base, a = (k & 7u) + base;
            g.st16(t + 4u, static_cast<uint16_t>(b));
            g.st16(t, static_cast<uint16_t>(a));
            g.st16(t + 2u, static_cast<uint16_t>(b + 8u));
            off += 0xCu;
            t += 6u;
            g.st16(t + 2u, static_cast<uint16_t>(a + 8u));
            g.st16(t + 4u, static_cast<uint16_t>(b + 8u));
            g.st16(t, static_cast<uint16_t>(a));
            t += 6u;
        }
    }
    std::memcpy(&ctx->r[16], s, 16 * 8);
    std::memcpy(&ctx->r[30], s + 16, 16);
    for (int i = 0; i < 7; ++i)
        ctx->f[20 + i] = g.ldf(f.at(0xB0u + 8u * i));
    setReg64(ctx, 31, g.ldu64(f.at(0x10)));
    ret(ctx, 0u);
}
