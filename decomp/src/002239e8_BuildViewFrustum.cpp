// 0x2239E8 BuildViewFrustum(cam): from the camera's matrix (*(cam+4) + 0x50: right +0, up +0x10, at +0x20, pos
// +0x30), view window (+0x68 / +0x6C), view offset (+0x78 / +0x7C) and near / far (+0x80 / +0x84): the 4 near and
// 4 far corners (12 bytes each) at cam+0x124 and cam+0x154, and 6 planes (20 bytes each: normal, d, one byte per
// axis = 1 when that normal component's sign bit is clear) at cam+0x94: far (the at vector), near (minus it), then
// four sides from corner cross products, normalized as 0x24EA20 Vec3Normalize does. In the original's order of
// loads and stores. v0 = the last plane's z byte, f0 = its normal x.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include <array>

PS2X_DECOMP(0x2239E8, BuildViewFrustum, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    struct V3
    {
        float x, y, z;
    };
    const uint32_t cam = arg(ctx, 0), pl = cam + 0x94, cn = cam + 0x124;
    const uint32_t m = g.ld32(cam + 4) + 0x50;
    auto ld3 = [&](uint32_t a) { return V3{g.ldf(a), g.ldf(a + 4), g.ldf(a + 8)}; };
    auto st3 = [&](uint32_t a, V3 v)
    {
        g.stf(a, v.x);
        g.stf(a + 4, v.y);
        g.stf(a + 8, v.z);
    };
    auto signBytes = [&](uint32_t n) // 1 per axis when the sign bit is clear, else 0
    {
        std::array<uint32_t, 3> b;
        for (uint32_t i = 0; i < 3; ++i)
            b[i] = static_cast<uint32_t>((static_cast<int32_t>(g.ld32(n + i * 4)) >> 31) + 1);
        return b;
    };
    auto dot = [&](uint32_t p, V3 n) // p . n
    { return add_s(add_s(mul_s(g.ldf(p), n.x), mul_s(g.ldf(p + 4), n.y)), mul_s(g.ldf(p + 8), n.z)); };

    // view offset o = right * -offX + up * offY
    const float nx = neg_s(g.ldf(cam + 0x78));
    V3 o{mul_s(g.ldf(m), nx), mul_s(g.ldf(m + 4), nx), mul_s(g.ldf(m + 8), nx)};
    const float oy = g.ldf(cam + 0x7C);
    o.x = add_s(o.x, mul_s(g.ldf(m + 0x10), oy));
    o.y = add_s(o.y, mul_s(g.ldf(m + 0x14), oy));
    o.z = add_s(o.z, mul_s(g.ldf(m + 0x18), oy));
    // the 4 corner directions at + (+-wx) right + (+-wy) up
    const float wx = g.ldf(cam + 0x68);
    V3 r{mul_s(g.ldf(m), wx), mul_s(g.ldf(m + 4), wx), mul_s(g.ldf(m + 8), wx)};
    V3 c{add_s(g.ldf(m + 0x20), r.x), add_s(g.ldf(m + 0x24), r.y), add_s(g.ldf(m + 0x28), r.z)};
    const float wy = g.ldf(cam + 0x6C);
    V3 u{mul_s(g.ldf(m + 0x10), wy), mul_s(g.ldf(m + 0x14), wy), mul_s(g.ldf(m + 0x18), wy)};
    c = {add_s(c.x, u.x), add_s(c.y, u.y), add_s(c.z, u.z)};
    r = {add_s(r.x, r.x), add_s(r.y, r.y), add_s(r.z, r.z)};
    u = {add_s(u.x, u.x), add_s(u.y, u.y), add_s(u.z, u.z)};
    st3(cn, c);
    c = {sub_s(c.x, r.x), sub_s(c.y, r.y), sub_s(c.z, r.z)};
    st3(cn + 0xC, c);
    c = {sub_s(c.x, u.x), sub_s(c.y, u.y), sub_s(c.z, u.z)};
    st3(cn + 0x18, c);
    c = {add_s(c.x, r.x), add_s(c.y, r.y), add_s(c.z, r.z)};
    st3(cn + 0x24, c);
    // corners: (o + pos) + (dir - o) * near / far; the near one replaces the direction
    for (uint32_t i = 0; i < 4; ++i)
    {
        const uint32_t d = cn + i * 0xC, f = cn + 0x30 + i * 0xC;
        V3 s;
        s.x = sub_s(g.ldf(d), o.x);
        s.y = sub_s(g.ldf(d + 4), o.y);
        s.z = sub_s(g.ldf(d + 8), o.z);
        V3 p;
        p.x = add_s(o.x, g.ldf(m + 0x30));
        g.stf(d, p.x);
        p.y = add_s(o.y, g.ldf(m + 0x34));
        g.stf(d + 4, p.y);
        p.z = add_s(o.z, g.ldf(m + 0x38));
        g.stf(d + 8, p.z);
        p.x = add_s(p.x, mul_s(s.x, g.ldf(cam + 0x80)));
        g.stf(d, p.x);
        p.y = add_s(p.y, mul_s(s.y, g.ldf(cam + 0x80)));
        g.stf(d + 4, p.y);
        p.z = add_s(p.z, mul_s(s.z, g.ldf(cam + 0x80)));
        g.stf(d + 8, p.z);
        p.x = add_s(o.x, g.ldf(m + 0x30));
        g.stf(f, p.x);
        p.y = add_s(o.y, g.ldf(m + 0x34));
        g.stf(f + 4, p.y);
        p.z = add_s(o.z, g.ldf(m + 0x38));
        g.stf(f + 8, p.z);
        p.x = add_s(p.x, mul_s(s.x, g.ldf(cam + 0x84)));
        g.stf(f, p.x);
        p.y = add_s(p.y, mul_s(s.y, g.ldf(cam + 0x84)));
        g.stf(f + 4, p.y);
        p.z = add_s(p.z, mul_s(s.z, g.ldf(cam + 0x84)));
        g.stf(f + 8, p.z);
    }
    // plane 0 (far): normal = at, through far corner 0
    g.stu64(pl, g.ldu64(m + 0x20));
    g.st32(pl + 8, g.ld32(m + 0x28));
    {
        const V3 at = ld3(m + 0x20);
        const float d = dot(cn + 0x30, at);
        const auto b = signBytes(pl);
        g.st8(pl + 0x10, static_cast<uint8_t>(b[0]));
        g.st8(pl + 0x11, static_cast<uint8_t>(b[1]));
        g.stf(pl + 0xC, d);
        g.st8(pl + 0x12, static_cast<uint8_t>(b[2]));
    }
    // plane 1 (near): minus that normal, through near corner 0
    {
        const V3 n0 = ld3(pl);
        const V3 n{neg_s(n0.x), neg_s(n0.y), neg_s(n0.z)};
        st3(pl + 0x14, n);
        const float d = dot(cn, n);
        const auto b = signBytes(pl + 0x14);
        g.st8(pl + 0x24, static_cast<uint8_t>(b[0]));
        g.st8(pl + 0x25, static_cast<uint8_t>(b[1]));
        g.st8(pl + 0x26, static_cast<uint8_t>(b[2]));
        g.stf(pl + 0x20, d);
    }
    // the four sides: n = e1 x e2 (planes 2, 4) or e2 x e1 (planes 3, 5), stored and normalized, d = n . a near
    // corner
    uint32_t lastZ = 0;
    auto side = [&](uint32_t at, V3 e1, V3 e2, bool e2xe1, uint32_t nearCorner, bool lastOrder)
    {
        V3 n;
        if (!e2xe1)
        {
            n.x = sub_s(mul_s(e1.y, e2.z), mul_s(e1.z, e2.y));
            n.y = sub_s(mul_s(e1.z, e2.x), mul_s(e1.x, e2.z));
            n.z = sub_s(mul_s(e1.x, e2.y), mul_s(e1.y, e2.x));
            g.stf(at + 8, n.z);
            g.stf(at + 4, n.y);
            g.stf(at, n.x);
        }
        else
        {
            n.x = sub_s(mul_s(e2.y, e1.z), mul_s(e2.z, e1.y));
            n.y = sub_s(mul_s(e2.z, e1.x), mul_s(e2.x, e1.z));
            n.z = sub_s(mul_s(e2.x, e1.y), mul_s(e2.y, e1.x));
            g.stf(at + 4, n.y);
            g.stf(at + 8, n.z);
            g.stf(at, n.x);
        }
        const float len = sqrt_s(add_s(add_s(mul_s(n.x, n.x), mul_s(n.y, n.y)), mul_s(n.z, n.z)));
        const float k = lt_s(0.0f, len) ? div_s(1.0f, len) : len;
        const V3 s = ld3(at);
        n = {mul_s(s.x, k), mul_s(s.y, k), mul_s(s.z, k)};
        st3(at, n);
        const float d = dot(nearCorner, n);
        const auto b = signBytes(at);
        if (lastOrder)
        {
            g.st8(at + 0x12, static_cast<uint8_t>(b[2]));
            g.st8(at + 0x10, static_cast<uint8_t>(b[0]));
            g.st8(at + 0x11, static_cast<uint8_t>(b[1]));
        }
        else
        {
            g.st8(at + 0x10, static_cast<uint8_t>(b[0]));
            g.st8(at + 0x11, static_cast<uint8_t>(b[1]));
            g.st8(at + 0x12, static_cast<uint8_t>(b[2]));
        }
        g.stf(at + 0xC, d);
        lastZ = b[2];
        ctx->f[0] = n.x;
    };
    auto diff = [&](uint32_t a, uint32_t b)
    {
        const V3 va = ld3(a), vb = ld3(b);
        return V3{sub_s(va.x, vb.x), sub_s(va.y, vb.y), sub_s(va.z, vb.z)};
    };
    const V3 e1 = diff(cn + 0xC, cn + 0x3C);                                 // near 1 - far 1
    side(pl + 0x28, e1, diff(cn + 0x48, cn + 0x3C), false, cn + 0xC, false);  // far 2 - far 1
    side(pl + 0x3C, e1, diff(cn + 0x30, cn + 0x3C), true, cn + 0xC, false);   // far 0 - far 1
    const V3 e3 = diff(cn + 0x24, cn + 0x54);                                // near 3 - far 3
    side(pl + 0x50, e3, diff(cn + 0x30, cn + 0x54), false, cn + 0x24, false); // far 0 - far 3
    side(pl + 0x64, e3, diff(cn + 0x48, cn + 0x54), true, cn + 0x24, true);   // far 2 - far 3
    setReg64(ctx, 2, sext(lastZ));
    ctx->pc = reg(ctx, 31);
}
