// 0x1EEDF0 DrawLensFlare(obj): draws a 25-vertex glow fan around obj while 0x1D7550(obj) is set and obj+0xC < 1.
// Device = [0x730FC8], render function table 0x730FD8 (+0x10 set state). States 0xA = 5, 0xB = 6. Matrix = the
// camera's (device+4)+0x10 rows, position replaced by (obj+8)+0x30, the three axes scaled by obj+0xC * obj+0x10;
// the 25 points at 0x6FFD40 go through it (0x24EBE8) into sp+0x390 and then through the device+0x20 matrix into
// sp+0x4C0. Per vertex (0x24 bytes at sp): xyz = the first transform, rgb = byte 0x33E830, a = (entry+0 *
// alpha) >> 8 with alpha = (int)(0x33E828 * fade), fade = 1 - (obj+0xC - 0.75) * 4 past 0.75; u / v = the centre's
// screen spot (both from its x, w / 1024 and h / 512) moved towards the vertex by 0x33E82C * entry+4, kept within
// 0.01 .. (size - 1) / 1024 / 512 (entries: 8 bytes at 0x6FFE70). Then texture 0x23AAD0, states 0xC = 1,
// 1 = texture, 0x14 = 1, 9 = 2; 0x247FA8(vertices, 25, 0, 25) and, when it returns non-zero, 0x2480A8(3,
// 0x6FFF38, 0x78) and 0x248058(). 0x740-byte frame: ra at +0x6C0, s3..s0 at +0x6D0..+0x700, f20..f24 +0x710..+0x730.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1EEDF0, DrawLensFlare, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kDevice = 0x730FC8u, kTable = 0x730FD8u;
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x740);
    const uint32_t sp = f.at(0);
    uint64_t s[8];
    std::memcpy(s, &ctx->r[16], sizeof s);
    for (int i = 0; i < 4; ++i)
    {
        g.st64(f.at(0x700u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x708u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x6C0u), reg64(ctx, 31));
    for (int i = 0; i < 5; ++i)
        g.stf(f.at(0x710u + 8u * i), ctx->f[20 + i]);
    setReg64(ctx, 19, obj);
    call(rdram, ctx, runtime, 0x1D7550u, {obj});
    const float one = fbits(0x3F800000u);
    if (reg64(ctx, 2) != 0)
        ctx->f[0] = g.ldf(obj + 0xCu);
    if (reg64(ctx, 2) != 0 && !le_s(one, ctx->f[0]))
    {
        const auto state = [&](uint32_t which, uint32_t value) {
            const uint32_t fn = g.ld32(kTable + 0x10u);
            setReg(ctx, 2, fn);
            call(rdram, ctx, runtime, fn, {which, value});
        };
        const uint32_t screen = g.ld32(g.ld32(kDevice) + 0x60u);
        const float h = cvtsw(static_cast<int32_t>(g.ld32(screen + 0x10u)));
        const float w = cvtsw(static_cast<int32_t>(g.ld32(screen + 0xCu)));
        const float k512 = fbits(0x3B000000u), k1024 = fbits(0x3A800000u);
        const float vScale = mul_s(h, k512), uScale = mul_s(w, k1024);
        const float uMax = mul_s(sub_s(w, one), k1024), vMax = mul_s(sub_s(h, one), k512);
        state(0xAu, 5u);
        state(0xBu, 6u);
        const uint32_t dev = g.ld32(kDevice);
        const uint32_t cam = g.ld32(dev + 4u), pos = g.ld32(obj + 8u);
        const float scale = mul_s(g.ldf(obj + 0xCu), g.ldf(obj + 0x10u));
        for (uint32_t o = 0; o < 0x40u; o += 8u)
            g.st64(f.at(0x5F0u + o), g.ldu64(cam + 0x10u + o));
        g.st64(f.at(0x620u), g.ldu64(pos + 0x30u));
        const uint32_t posZ = g.ld32(pos + 0x38u);
        g.st32(f.at(0x628u), posZ);
        for (uint32_t o = 0; o < 0x40u; o += 8u)
            g.st64(f.at(0x670u + o), g.ldu64(dev + 0x20u + o));
        for (uint32_t row : {0x610u, 0x600u, 0x5F0u})
            for (uint32_t c = 0; c < 3; ++c)
                g.stf(f.at(row + 4u * c), mul_s(g.ldf(f.at(row + 4u * c)), scale));
        const uint32_t world = f.at(0x390u), view = f.at(0x4C0u);
        setReg64(ctx, 8, g.ldu64(dev + 0x50u));
        setReg64(ctx, 10, g.ldu64(dev + 0x58u));
        setReg(ctx, 11, posZ);
        call(rdram, ctx, runtime, 0x24EBE8u, {world, 0x6FFD40u, 0x19u, f.at(0x5F0u)});
        call(rdram, ctx, runtime, 0x24EBE8u, {view, world, 0x19u, dev + 0x20u});

        const float inv = div_s(one, g.ldf(view + 8u));
        const float cx = mul_s(g.ldf(view), inv);
        const float fade0 = g.ldf(obj + 0xCu);
        const float three4 = fbits(0x3F400000u);
        const float cv = mul_s(cx, vScale), cu = mul_s(cx, uScale);
        float fade = one;
        if (lt_s(three4, fade0))
            fade = sub_s(one, mul_s(sub_s(fade0, three4), fbits(0x40800000u)));
        const float minUv = fbits(0x3C23D70Au);
        const int32_t alpha = cvtws(mul_s(cvtsw(static_cast<int32_t>(g.ld32(0x33E828u))), fade));
        uint32_t entry = 0x6FFE70u;
        for (uint32_t k = 0; k < 25u; ++k, entry += 8u)
        {
            const uint32_t vtx = sp + k * 0x24u, a = world + k * 0xCu, b = view + k * 0xCu;
            g.stf(f.at(0x6B0u), g.ldf(a));
            g.stf(f.at(0x6B4u), g.ldf(a + 4u));
            g.stf(f.at(0x6B8u), g.ldf(a + 8u));
            g.st64(vtx, g.ldu64(f.at(0x6B0u)));
            g.st32(vtx + 8u, g.ld32(f.at(0x6B8u)));
            const float bx = mul_s(g.ldf(b), inv), by = mul_s(g.ldf(b + 4u), inv);
            const float pull = mul_s(g.ldf(0x33E82Cu), g.ldf(entry + 4u));
            const float pu = mul_s(bx, uScale), pv = mul_s(by, vScale);
            float u = add_s(pu, mul_s(sub_s(cu, pu), pull));
            float v = add_s(pv, mul_s(sub_s(cv, pv), pull));
            if (lt_s(u, minUv))
                u = minUv;
            if (lt_s(v, minUv))
                v = minUv;
            if (lt_s(uMax, u))
                u = uMax;
            if (lt_s(vMax, v))
                v = vMax;
            g.stf(vtx + 0x1Cu, u);
            g.stf(vtx + 0x20u, v);
            const uint8_t grey = g.ld8(0x33E830u);
            const int32_t weight = static_cast<int32_t>(g.ld32(entry));
            g.st8(vtx + 0xEu, grey);
            g.st8(vtx + 0xCu, grey);
            g.st8(vtx + 0xDu, grey);
            g.st8(vtx + 0xFu, static_cast<uint8_t>(static_cast<int32_t>(static_cast<uint32_t>(weight) * static_cast<uint32_t>(alpha)) >> 8));
        }
        setReg(ctx, 6, static_cast<uint32_t>(alpha));
        setReg(ctx, 7, 0xFFFFFFFFu);
        setReg(ctx, 8, 0x340000u);
        setReg(ctx, 9, 0x340000u);
        call(rdram, ctx, runtime, 0x23AAD0u, {sp + 0x390u, 0x6FFF38u});
        const uint32_t texture = static_cast<uint32_t>(reg64(ctx, 2));
        setReg64(ctx, 16, kTable);
        setReg64(ctx, 17, reg64(ctx, 2));
        state(0xCu, 1u);
        state(1u, texture);
        state(0x14u, 1u);
        state(9u, 2u);
        call(rdram, ctx, runtime, 0x247FA8u, {sp, 0x19u, 0u, 0x19u});
        if (reg64(ctx, 2) != 0)
        {
            call(rdram, ctx, runtime, 0x2480A8u, {3u, 0x6FFF38u, 0x78u});
            call(rdram, ctx, runtime, 0x248058u, {});
        }
        else
            setReg(ctx, 5, 0x700000u);
    }
    std::memcpy(&ctx->r[16], s, sizeof s);
    setReg64(ctx, 31, g.ldu64(f.at(0x6C0u)));
    for (int i = 0; i < 5; ++i)
        ctx->f[20 + i] = g.ldf(f.at(0x710u + 8u * i));
    retVoid(ctx);
}
