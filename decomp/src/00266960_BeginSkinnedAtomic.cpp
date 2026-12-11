// 0x266960 BeginSkinnedAtomic(inst, camera): sets up a skinned atomic for drawing. a = inst+8 (a+4 the frame,
// a+0x18 the geometry geo, a+0x4C flags, a+0x50 / +0x52 two shorts, a+0x58 / +0x5C two floats, a+0x62 the light
// mask, a+0x64 the sector list); the skin s = *(geo + *(0x67E6E0+8)) with s+0 the bone count n. Then:
// - inst+0xC = mesh header m (geo+0x54); inst+0x10 = *the cached instance record (at a or geo, by geo+0x18 == 1,
//   plus 0x6B41B8 / 0x6B41B0) when its first word is m's +4 short, else of 0x264E90(record, that short).
// - no meshes (m+4 is 0): returns 0. inst+0x20 = geo+0x18 and (2 and up) inst+0x1C = a+0x58 * a+0x5C.
// - unless geo+8 has 0x1000000: inst+0x18 = m+6 | (geo+8 & 0x9F) << 16 | geo+0x18 byte << 24 and inst+0x14
//   loses bit 0; with an instance (record+4): | 8 when byte 2 or 3 of the instance's +0x28 differ, else | 4 when
//   it differs at all; geo+0xC: 1 -> | 8, other non-zero -> | 2 | geo+0xC << 3; with a+0x4C bit 0, | 4 when the
//   instance's +0x40 / +0x3C differ from a+0x52 / a+0x50. Then geo+0xC = 0 and a+0x4C loses bit 0.
// - 0x24B670(*camera, 0x226528(a+4), *0x730FC8 + 0x20); the bounding sphere 0x254CF0(a) is tested against the
//   6 planes (0x14 bytes from *0x730FC8 + 0x6B4170 + 0x60, last first): 1 when one has it partly outside, else 2.
// - inst+0x29 / +0x28 (from 0x6B3550's byte) by m+0's flags: 1 or none or 2 -> 3 / |4; 0x10 -> 4 / -; 8 -> 2 /
//   |0x10; 0x20 -> 6 / |0x14; else 1 / |0x14; +0x28 | 2 when culled 1. inst+0x2A = bit 6 of geo+8.
// - with a hook at 0x67E6E0+0x24: hook(1, inst+8). Otherwise, for geo+8 bit 0x20 (lit): the light stamp
//   0x730FC8+0xA += 1; the frame matrix (0x24B9F0 into frame +0x10) gives the scale +0x50 (its length, or 1
//   with frame+0xC & 3 == 3) and +0x54 (its inverse, or the same when not over 0); frame+0 = the mesh data
//   (*(m2+0xC + m2 + 0x18) + 0xC, m2 = geo+0x54) for 0x25C0F0(0x25FCC0, frame, m2); then each light of each
//   sector (not yet stamped, sharing a mask bit) is stamped and, when the sphere reaches it (light+0x14 added
//   to the radius), passed to 0x25FD40(light, frame) (the offset at frame +0x60).
// - the bone matrices b = 0x267228(a, s) go to the packet at 0x6B412C after 0x22EF58(0, n*4 | 2): the tag
//   {n*4 | 0x10000000, 0x01000101 | (0x6C0002BC | (n*4 & 0xFF) << 16) << 32}, then n matrices of 0x40 bytes.
//   Returns 1.
// 0x120-byte frame: the 0x25C0F0 data +0..+0x5F, the light offset +0x60, culled +0x70, s +0x74, n +0x78, ra +0x80,
// fp, s7..s0 +0x90..+0x110.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE, as PS2Recomp's FPU macros do; the
// real EE FPU rounds toward zero (chops) and has no NaN/Inf/denormals (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
#include "mpeg_mmi.h"

PS2X_DECOMP(0x266960, BeginSkinnedAtomic, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t inst = arg(ctx, 0), camera = arg(ctx, 1);
    Frame f(ctx, 0x120);
    const uint32_t sp = f.at(0);
    const int savedRegs[9] = {18, 19, 16, 17, 20, 22, 23, 30, 21};
    const uint32_t savedAt[9] = {0xF0u, 0xE0u, 0x110u, 0x100u, 0xD0u, 0xB0u, 0xA0u, 0x90u, 0xC0u};
    for (int i = 0; i < 9; ++i)
    {
        mpeg_mmi::Quad q;
        std::memcpy(q.b, &ctx->r[savedRegs[i]], 16);
        mpeg_mmi::sq(g, sp + savedAt[i], q);
    }
    g.st64(sp + 0x80u, reg64(ctx, 31));
    const auto finish = [&](uint32_t result) {
        setReg(ctx, 2, result);
        for (int i = 0; i < 9; ++i)
        {
            const mpeg_mmi::Quad q = mpeg_mmi::lq(g, sp + savedAt[i]);
            std::memcpy(&ctx->r[savedRegs[i]], q.b, 16);
        }
        setReg64(ctx, 31, g.ld64(sp + 0x80u));
        retVoid(ctx);
    };
    const uint32_t plugins = 0x67E6E0u;
    setReg(ctx, 18, inst);
    setReg(ctx, 19, camera);
    setReg(ctx, 20, 0x680000u);
    const uint32_t a = g.ld32(inst + 8u);
    setReg(ctx, 21, a);
    uint32_t geo = g.ld32(a + 0x18u);
    const uint32_t skin = g.ld32(geo + g.ld32(plugins + 8u));
    g.st32(sp + 0x74u, skin);
    g.st32(sp + 0x78u, g.ld32(skin));
    g.st32(inst + 0xCu, g.ld32(geo + 0x54u));

    // The instance record cached at a (or the geometry) for this mesh header.
    {
        const bool onGeo = g.ld32(geo + 0x18u) == 1u;
        const uint32_t off = g.ld32(onGeo ? 0x6B41B0u : 0x6B41B8u);
        const uint32_t mh = g.ld32(geo + 0x54u);
        const uint32_t record = (onGeo ? geo : a) + off;
        if (onGeo)
        {
            setReg(ctx, 6, geo);
            setReg(ctx, 7, off);
        }
        else
            setReg(ctx, 6, off);
        setReg(ctx, 4, mh);
        setReg(ctx, 5, record);
        uint32_t p = record;
        const uint32_t entry = g.ld32(record);
        if (entry == 0 || g.ld32(entry) != g.ld16(mh + 4u))
        {
            setReg(ctx, 4, record);
            setReg(ctx, 5, g.ld16(mh + 4u));
            call(rdram, ctx, runtime, 0x264E90u);
            p = reg(ctx, 2);
        }
        g.st32(inst + 0x10u, g.ld32(p));
    }
    if (g.ld16(g.ld32(inst + 0xCu) + 4u) == 0)
        return finish(0);

    const uint32_t lods = g.ld32(g.ld32(a + 0x18u) + 0x18u);
    g.st32(inst + 0x20u, lods);
    if (static_cast<int32_t>(lods) >= 2)
        g.stf(inst + 0x1Cu, mul_s(g.ldf(a + 0x58u), g.ldf(a + 0x5Cu)));

    // What changed since the instance was last drawn.
    geo = g.ld32(a + 0x18u);
    setReg(ctx, 8, geo);
    if (!(g.ld32(geo + 8u) & 0x1000000u))
    {
        const uint32_t m = g.ld32(inst + 0xCu);
        const uint32_t word = g.ld16(m + 6u) | (g.ld8(geo + 8u) & 0x9Fu) << 16 | g.ld8(geo + 0x18u) << 24;
        const uint32_t dirty = g.ld32(inst + 0x14u) & ~1u;
        const uint32_t rec = g.ld32(inst + 0x10u);
        g.st32(inst + 0x14u, dirty);
        g.st32(inst + 0x18u, word);
        setReg(ctx, 5, word);
        setReg(ctx, 6, dirty);
        setReg(ctx, 7, rec);
        const uint32_t instData = g.ld32(rec + 4u);
        setReg(ctx, 9, instData + 0x18u);
        if (instData != 0)
        {
            const uint32_t at = instData + 0x18u;
            const uint32_t last = g.ld32(at + 0x10u);
            setReg(ctx, 7, a + 0x4Cu);
            if (word != last)
            {
                const bool big = ((word >> 16) & 0xFFu) != ((last >> 16) & 0xFFu) || (word >> 24) != (last >> 24);
                g.st32(inst + 0x14u, dirty | (big ? 8u : 4u));
            }
            const uint32_t blend = g.ld16(geo + 0xCu);
            if (blend != 0)
            {
                if (blend & 1u)
                    g.st32(inst + 0x14u, g.ld32(inst + 0x14u) | 8u);
                else
                {
                    uint32_t v = g.ld32(inst + 0x14u) | 2u;
                    g.st32(inst + 0x14u, v);
                    v |= g.ld16(geo + 0xCu) << 3;
                    g.st32(inst + 0x14u, v);
                }
            }
            if (g.ld32(a + 0x4Cu) & 1u)
            {
                const auto sh = [&](uint32_t addr) { return static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(addr)))); };
                if (g.ld32(at + 0x28u) != sh(a + 0x52u) || g.ld32(at + 0x24u) != sh(a + 0x50u))
                    g.st32(inst + 0x14u, g.ld32(inst + 0x14u) | 4u);
            }
        }
    }
    g.st16(g.ld32(a + 0x18u) + 0xCu, 0);
    g.st32(a + 0x4Cu, g.ld32(a + 0x4Cu) & ~1u);

    // The camera, and the bounding sphere against the view planes.
    const uint32_t view = g.ld32(0x730FC8u) + 0x20u;
    setReg(ctx, 4, g.ld32(a + 4u));
    call(rdram, ctx, runtime, 0x226528u);
    const uint32_t frameMatrix = reg(ctx, 2);
    setReg(ctx, 4, g.ld32(camera));
    setReg(ctx, 5, frameMatrix);
    setReg(ctx, 6, view);
    call(rdram, ctx, runtime, 0x24B670u);
    g.st32(sp + 0x70u, 2);
    setReg(ctx, 4, a);
    call(rdram, ctx, runtime, 0x254CF0u);
    const uint32_t sphere = reg(ctx, 2);
    uint32_t plane = g.ld32(0x730FC8u) + g.ld32(0x6B4170u) + 0x60u;
    const uint32_t boneWords = g.ld32(sp + 0x78u) << 2;
    int32_t left = 6;
    while (--left != -1)
    {
        float d = mul_s(g.ldf(sphere), g.ldf(plane));
        d = add_s(d, mul_s(g.ldf(sphere + 4u), g.ldf(plane + 4u)));
        d = add_s(d, mul_s(g.ldf(sphere + 8u), g.ldf(plane + 8u)));
        d = sub_s(d, g.ldf(plane + 0xCu));
        if (lt_s(neg_s(g.ldf(sphere + 0xCu)), d))
        {
            g.st32(sp + 0x70u, 1);
            break;
        }
        plane += 0x14u;
    }
    setReg(ctx, 5, static_cast<uint32_t>(left));

    // The draw mode.
    const uint32_t flags = g.ld32(g.ld32(inst + 0xCu));
    const uint32_t culled = g.ld32(sp + 0x70u);
    const auto mode = [&](uint32_t kind, uint32_t extra, bool withBase) {
        g.st8(inst + 0x29u, static_cast<uint8_t>(kind));
        g.st8(inst + 0x28u, static_cast<uint8_t>(withBase ? g.ld8(0x6B3550u) | extra : g.ld8(0x6B3550u)));
    };
    if (flags & 1u)
        mode(4, 0, false);
    else if ((flags & 0xFFu) == 0 || (flags & 2u))
        mode(3, 4, true);
    else if (flags & 0x10u)
        mode(4, 0, false);
    else if (flags & 8u)
        mode(2, 0x10, true);
    else
        mode((flags & 0x20u) ? 6u : 1u, 0x14, true);
    if (culled != 2)
        g.st8(inst + 0x28u, static_cast<uint8_t>(g.ld8(inst + 0x28u) | 2u));
    g.st8(inst + 0x2Au, static_cast<uint8_t>((g.ld32(g.ld32(a + 0x18u) + 8u) >> 6) & 1u));

    // Lighting.
    if (const uint32_t hook = g.ld32(plugins + 0x24u); hook != 0)
    {
        setReg(ctx, 4, 1);
        setReg(ctx, 5, g.ld32(inst + 8u));
        call(rdram, ctx, runtime, hook);
    }
    else
    {
        const uint32_t atom = g.ld32(inst + 8u);
        setReg(ctx, 19, atom);
        const uint32_t lgeo = g.ld32(atom + 0x18u);
        setReg(ctx, 18, lgeo);
        if (g.ld32(lgeo + 8u) & 0x20u)
        {
            const uint32_t stampAt = 0x730FC8u + 0xAu;
            g.st16(stampAt, static_cast<uint16_t>(g.ld16(stampAt) + 1u));
            setReg(ctx, 4, g.ld32(atom + 4u));
            call(rdram, ctx, runtime, 0x226528u);
            const uint32_t frame = reg(ctx, 2);
            setReg(ctx, 16, frame);
            setReg(ctx, 4, sp + 0x10u);
            setReg(ctx, 5, frame);
            call(rdram, ctx, runtime, 0x24B9F0u);
            if ((g.ld32(frame + 0xCu) & 3u) == 3u)
            {
                ctx->f[0] = 1.0f;
                g.stf(sp + 0x54u, 1.0f);
                g.stf(sp + 0x50u, 1.0f);
            }
            else
            {
                const float x = g.ldf(sp + 0x30u), y = g.ldf(sp + 0x34u), z = g.ldf(sp + 0x38u);
                const float len = sqrt_s(add_s(add_s(mul_s(x, x), mul_s(y, y)), mul_s(z, z)));
                g.stf(sp + 0x50u, len);
                if (lt_s(0.0f, len))
                {
                    ctx->f[0] = div_s(1.0f, len);
                    g.stf(sp + 0x54u, ctx->f[0]);
                }
                else
                    g.stf(sp + 0x54u, len);
            }
            const uint32_t m2 = g.ld32(lgeo + 0x54u);
            g.st32(sp, g.ld32(g.ld32(m2 + 0xCu) + m2 + 0x18u) + 0xCu);
            setReg(ctx, 4, 0x25FCC0u);
            setReg(ctx, 5, sp);
            setReg(ctx, 6, m2);
            call(rdram, ctx, runtime, 0x25C0F0u);
            const uint32_t sectors = atom + 0x64u;
            for (uint32_t node = g.ld32(atom + 0x64u); node != sectors; node = g.ld32(node))
            {
                const uint32_t sector = g.ld32(node + 8u);
                const uint32_t lights = sector + 0x40u;
                for (uint32_t link = g.ld32(sector + 0x40u); link != lights; link = g.ld32(link))
                {
                    const uint32_t light = g.ld32(link + 8u);
                    if (light == 0)
                        continue;
                    const uint32_t stamp = g.ld16(stampAt);
                    if (g.ld16(light + 0x3Cu) == stamp)
                        continue;
                    if ((g.ld8(light + 2u) & g.ld8(atom + 0x62u)) == 0)
                        continue;
                    g.st16(light + 0x3Cu, static_cast<uint16_t>(stamp));
                    setReg(ctx, 4, g.ld32(g.ld32(link + 8u) + 4u));
                    setReg(ctx, 5, stamp);
                    call(rdram, ctx, runtime, 0x226528u);
                    const uint32_t lightFrame = reg(ctx, 2);
                    setReg(ctx, 4, atom);
                    call(rdram, ctx, runtime, 0x254CF0u);
                    const uint32_t sph = reg(ctx, 2);
                    const float dx = sub_s(g.ldf(sph), g.ldf(lightFrame + 0x30u));
                    g.stf(sp + 0x60u, dx);
                    const float dy = sub_s(g.ldf(sph + 4u), g.ldf(lightFrame + 0x34u));
                    g.stf(sp + 0x64u, dy);
                    const float dz = sub_s(g.ldf(sph + 8u), g.ldf(lightFrame + 0x38u));
                    g.stf(sp + 0x68u, dz);
                    const uint32_t light2 = g.ld32(link + 8u);
                    const float dist2 = add_s(add_s(mul_s(dx, dx), mul_s(dy, dy)), mul_s(dz, dz));
                    float reach = add_s(g.ldf(sph + 0xCu), g.ldf(light2 + 0x14u));
                    reach = mul_s(reach, reach);
                    if (lt_s(dist2, reach))
                    {
                        setReg(ctx, 4, light2);
                        setReg(ctx, 5, sp);
                        call(rdram, ctx, runtime, 0x25FD40u);
                    }
                }
            }
        }
    }

    // The bone matrices.
    setReg(ctx, 4, a);
    setReg(ctx, 5, g.ld32(sp + 0x74u));
    call(rdram, ctx, runtime, 0x267228u);
    uint32_t bones = reg(ctx, 2);
    setReg(ctx, 4, 0);
    setReg(ctx, 5, boneWords | 2u);
    call(rdram, ctx, runtime, 0x22EF58u);
    uint32_t at = g.ld32(0x6B412Cu);
    const uint32_t unpack = 0x6C0002BCu | (boneWords & 0xFFu) << 16;
    g.st64(at, boneWords | 0x10000000u);
    g.st64(at + 8u, 0x01000101u | static_cast<uint64_t>(unpack) << 32);
    at += 0x10u;
    for (uint32_t i = 0; i < g.ld32(sp + 0x78u); ++i, bones += 0x40u)
    {
        uint64_t q[8];
        for (int w = 0; w < 8; ++w)
            q[w] = g.ld64(bones + w * 8u);
        for (int w = 0; w < 8; ++w)
            g.st64(at + w * 8u, q[w]);
        at += 0x40u;
    }
    g.st32(0x6B412Cu, at);
    finish(1);
}
