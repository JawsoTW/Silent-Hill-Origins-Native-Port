// 0x1EE0F0 DrawBillboards(state): draws an emitter's particles as camera-facing textured quads.
// emitter = state+0, frame set = (state+4)+8[state+0xC] (+0x14 local flag, +0x1C columns, +0x20 / +0x24 tile
// v / u size, +0x28 tiles, +0x2C frames, +0x34 frame table). Camera = (device [0x730FC8])+4: its right / up rows
// (+0x10 / +0x20) as they are, or, with the local flag, turned by 0x24EC28 into the state+0x24 matrix (nothing is
// drawn and 0 returned when that matrix's +0x50 is 0; v0 = 0x1EC080(state) then). Per particle (emitter+0x14, next
// +0x3C, emitter+8 of them): frame = table[(int)+0x24] (the last when out of range), skipped when its alpha byte
// +3 < 8; cell = (int)(frame+0x10 + p+0x28) % tiles, u = (cell % columns) * tile u, v = (cell / columns) * tile v;
// half sizes p+0xC * frame+8 / +0xC rotated by p+0x2C + frame+4 degrees (sine table 0x339E30) give four corners
// p + right * a + up * b, 0x24-byte vertices at sp+0x20 (xyz, colour bytes = the frame's, uv at +0x1C).
// Then texture 0x1EC0B8(state) (+0 -> +0 handle), states 0xC = 1, 1 = texture, 0x14 = 1, 9 = 2, blend from the
// table at 0x33E818 [0x1E0450(texture) when below 3] (else states 0xA = 5, 0xB = 2), 0x247FA8(vertices, 4n,
// local, 0x19) and, when it succeeds, quad indices at sp+0x2440, 0x2480A8(3, them, 6n) and 0x248058(); a blend
// that returned non-zero is undone with 0x2312A8(2, 0x44). 0x27F0-byte frame: ra at +0x2750, fp +0x2760,
// s7..s0 at +0x2770..+0x27E0.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1EE0F0, DrawBillboards, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kTable = 0x730FD8u, kSin = 0x339E30u;
    const uint32_t state = arg(ctx, 0);
    Frame f(ctx, 0x27F0);
    const uint32_t sp = f.at(0);
    uint64_t s[16], fpSave[2];
    std::memcpy(s, &ctx->r[16], sizeof s);
    std::memcpy(fpSave, &ctx->r[30], sizeof fpSave);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0x27E0u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x27E8u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x2760u), fpSave[0]);
    g.st64(f.at(0x2768u), fpSave[1]);
    g.st64(f.at(0x2750u), reg64(ctx, 31));
    const auto finish = [&]() {
        std::memcpy(&ctx->r[16], s, sizeof s);
        std::memcpy(&ctx->r[30], fpSave, sizeof fpSave);
        setReg64(ctx, 31, g.ldu64(f.at(0x2750u)));
        retVoid(ctx);
    };
    const uint32_t anims = g.ld32(g.ld32(state + 4u) + 8u);
    const uint32_t emitter = g.ld32(state);
    const uint32_t set = g.ld32((g.ld32(state + 0xCu) << 2) + anims);
    const uint32_t cam = g.ld32(g.ld32(0x730FC8u) + 4u);
    setReg64(ctx, 19, state);
    uint32_t local = 0;
    if (g.ld32(set + 0x14u) != 0)
    {
        call(rdram, ctx, runtime, 0x1EC080u, {state, 0x730000u});
        local = static_cast<uint32_t>(reg64(ctx, 2));
        const uint32_t m = g.ld32(state + 0x24u);
        if (g.ld32(m + 0x50u) == 0)
        {
            setReg(ctx, 2, 0);
            setReg(ctx, 6, m + 0x10u);
            finish();
            return;
        }
        call(rdram, ctx, runtime, 0x24EC28u, {sp, cam + 0x10u, m + 0x10u});
        call(rdram, ctx, runtime, 0x24EC28u, {f.at(0x10u), cam + 0x20u, g.ld32(state + 0x24u) + 0x10u});
    }
    else
    {
        setReg64(ctx, 2, g.ldu64(cam + 0x10u));
        g.st64(sp, g.ldu64(cam + 0x10u));
        g.st32(sp + 8u, g.ld32(cam + 0x18u));
        g.st64(f.at(0x10u), g.ldu64(cam + 0x20u));
        g.st32(f.at(0x18u), g.ld32(cam + 0x28u));
    }
    const int32_t count = static_cast<int32_t>(g.ld32(emitter + 8u));
    uint32_t p = g.ld32(emitter + 0x14u);
    const int32_t columns = static_cast<int32_t>(g.ld32(set + 0x1Cu)), tiles = static_cast<int32_t>(g.ld32(set + 0x28u));
    const float tileV = g.ldf(set + 0x20u), tileU = g.ldf(set + 0x24u);
    ctx->f[15] = tileU;
    int32_t quads = 0;
    uint32_t vtx = f.at(0x20u);
    if (count > 0)
    {
        const float rad = fbits(0x3C8E8A72u), toIndex = fbits(0x4222F983u);
        const uint32_t pos = f.at(0x2420u), colour = f.at(0x2430u), tmp = f.at(0x2740u);
        for (int32_t left = count; left != 0; --left, p = g.ld32(p + 0x3Cu))
        {
            ctx->f[0] = g.ldf(p + 0x24u);
            int32_t index = cvtws(ctx->f[0]);
            const int32_t frames = static_cast<int32_t>(g.ld32(set + 0x2Cu));
            if (index < 0 || frames - 1 < index)
                index = frames - 1;
            const uint32_t frame = g.ld32((static_cast<uint32_t>(index) << 2) + g.ld32(set + 0x34u));
            for (uint32_t b = 0; b < 4u; ++b)
                g.st8(colour + b, g.ld8(frame + b));
            if (g.ld8(colour + 3u) < 8u)
            {
                setReg(ctx, 2, 1);
                continue;
            }
            ++quads;
            const int32_t tile = cvtws(add_s(g.ldf(frame + 0x10u), g.ldf(p + 0x28u)));
            const float angle = add_s(g.ldf(p + 0x2Cu), mul_s(g.ldf(frame + 4u), rad));
            const float w = mul_s(g.ldf(p + 0xCu), g.ldf(frame + 8u));
            const float h = mul_s(g.ldf(p + 0xCu), g.ldf(frame + 0xCu));
            const int32_t a = cvtws(mul_s(abs_s(angle), toIndex));
            const float sn = g.ldf(kSin + (static_cast<uint32_t>(a) & 0xFFu) * 4u);
            const float cs = g.ldf(kSin + (static_cast<uint32_t>(a + 0xC0) & 0xFFu) * 4u);
            const float sh = mul_s(sn, h), cw = mul_s(cs, w), sw = mul_s(sn, w), ch = mul_s(cs, h);
            const float k11 = sub_s(cw, sh), k8 = add_s(cw, sh), k10 = add_s(sw, ch), k7 = sub_s(sw, ch);
            const int32_t cell = tile % tiles;
            const float u0 = mul_s(cvtsw(cell % columns), tileU), v0 = mul_s(cvtsw(cell / columns), tileV);
            const float u1 = add_s(u0, tileU), v1 = add_s(v0, tileV);
            const auto corner = [&](float ka, float kb, float u, float v) {
                g.st64(pos, g.ldu64(p));
                g.st32(pos + 8u, g.ld32(p + 8u));
                for (uint32_t c = 0; c < 3u; ++c)
                {
                    const float x = add_s(add_s(g.ldf(pos + 4u * c), mul_s(g.ldf(sp + 4u * c), ka)),
                                          mul_s(g.ldf(f.at(0x10u) + 4u * c), kb));
                    g.stf(pos + 4u * c, x);
                    g.stf(tmp + 4u * c, x);
                }
                g.st64(vtx, g.ldu64(tmp));
                g.st32(vtx + 8u, g.ld32(tmp + 8u));
                g.stf(vtx + 0x1Cu, u);
                g.stf(vtx + 0x20u, v);
                for (uint32_t b = 0; b < 4u; ++b)
                    g.st8(vtx + 0xCu + b, g.ld8(colour + b));
                vtx += 0x24u;
            };
            corner(neg_s(k10), neg_s(k11), u0, v0);
            corner(k7, k8, u1, v0);
            corner(k10, k11, u1, v1);
            corner(neg_s(k7), neg_s(k8), u0, v1);
            ctx->f[0] = mul_s(g.ldf(f.at(0x10u)), neg_s(k8));
            ctx->f[12] = u0;
            ctx->f[13] = u1;
            ctx->f[14] = v1;
            setReg(ctx, 2, g.ld8(colour + 2u));
        }
    }
    if (quads <= 0)
    {
        finish();
        return;
    }
    setReg(ctx, 5, vtx + 0xCu);
    setReg(ctx, 6, p);
    setReg(ctx, 7, static_cast<uint32_t>(columns));
    setReg(ctx, 8, static_cast<uint32_t>(tiles));
    setReg(ctx, 9, 0);
    setReg(ctx, 10, 0);
    setReg(ctx, 11, kSin);
    call(rdram, ctx, runtime, 0x1EC0B8u, {state});
    const uint64_t texture64 = reg64(ctx, 2);
    const uint32_t texture = static_cast<uint32_t>(texture64);
    // the texture pointer can be anything here; read it as lw does, wrapping at the end of the 32 MB of RAM
    const auto lw = [&](uint32_t a) {
        if (PS2Runtime::isSpecialAddress(a))
            return g.ld32(a);
        uint32_t v = 0;
        for (uint32_t b = 0; b < 4u; ++b)
            v |= static_cast<uint32_t>(g.ld8((ps2xRamOff9711(a)) + b)) << (8u * b);
        return v;
    };
    uint32_t handle = 0;
    if (texture64 != 0 && lw(texture) != 0)
        handle = lw(lw(texture));
    const auto stateFn = [&](uint32_t which, uint32_t value) {
        const uint32_t fn = g.ld32(kTable + 0x10u);
        setReg(ctx, 2, fn);
        call(rdram, ctx, runtime, fn, {which, value});
    };
    setReg64(ctx, 16, texture64);
    setReg64(ctx, 17, kTable);
    stateFn(0xCu, 1u);
    stateFn(1u, handle);
    stateFn(0x14u, 1u);
    stateFn(9u, 2u);
    uint32_t undo = 0;
    if (texture64 != 0)
    {
        setReg64(ctx, 4, texture64);
        call(rdram, ctx, runtime, 0x1E0450u, {});
        uint32_t blend = static_cast<uint32_t>(reg64(ctx, 2));
        const bool known = blend < 3u;
        if (!known)
            blend = 0;
        setReg(ctx, 3, 0x33E818u);
        const uint32_t fn = g.ld32(0x33E818u + blend * 4u);
        setReg(ctx, 2, fn);
        call(rdram, ctx, runtime, fn, {known ? 1u : 0u});
        undo = static_cast<uint32_t>(reg64(ctx, 2));
    }
    else
    {
        stateFn(0xAu, 5u);
        stateFn(0xBu, 2u);
    }
    call(rdram, ctx, runtime, 0x247FA8u, {f.at(0x20u), static_cast<uint32_t>(quads) * 4u, local, 0x19u});
    if (reg64(ctx, 2) != 0)
    {
        const uint32_t idx = f.at(0x2440u), n = static_cast<uint32_t>(quads) * 6u;
        uint32_t base = 0, out = idx, done = 0;
        while (true)
        {
            g.st16(out + 2u, static_cast<uint16_t>(base + 1u));
            g.st16(out, static_cast<uint16_t>(base));
            done += 6u;
            g.st16(out + 0xAu, static_cast<uint16_t>(base));
            g.st16(out + 6u, static_cast<uint16_t>(base + 2u));
            g.st16(out + 8u, static_cast<uint16_t>(base + 3u));
            g.st16(out + 4u, static_cast<uint16_t>(base + 2u));
            base += 4u;
            out += 0xCu;
            if (!(static_cast<int32_t>(done) < static_cast<int32_t>(n)))
                break;
        }
        setReg(ctx, 7, out);
        setReg(ctx, 8, base);
        setReg(ctx, 9, done);
        call(rdram, ctx, runtime, 0x2480A8u, {3u, idx, n});
        call(rdram, ctx, runtime, 0x248058u, {});
    }
    else
        setReg(ctx, 2, 6u);
    if (undo != 0)
        call(rdram, ctx, runtime, 0x2312A8u, {2u, 0x44u});
    finish();
}
