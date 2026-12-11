// 0x250738 UpdateHierarchyMatrices(hierarchy): rebuilds the frame matrices of an animated hierarchy {flags +0,
// node count +4, nodes +0x10 (0x10 each: flags +8, frame +0xC), the root frame +0x14, the interpolator +0x20}.
// The parent matrix (sp+0x800) is the root frame's parent's world matrix: 0x226528(parent) when 0x226140(parent)
// says it is clean, else its local matrix times each ancestor's (0x24B670), or the identity without a parent. Each
// node's keyframe (from interpolator+0x4C, stride interpolator+0x24) becomes a local matrix at sp+0x840: inline
// for the standard quaternion keyframe (interpolator+0x3C == 0x251120), else through that function; then
// world = local * parent (sp+0x880). The node's frame gets the local matrix (flags 0x1000; 0x2264B8(frame) unless
// flags 0x2000) and, with flags 0x2000, the world matrix too (+0x50, frame byte 3: clear 4, set 8; the root frame
// linked once into the dirty list at 0x731084). Node flags +8 & 3 drive the matrix stack at sp+0x40: 1 pops into
// the parent, 2 pushes the parent then makes the world matrix the parent, 0 makes it the parent, 3 keeps it.
// Returns 1. Registers (128-bit moves included) are left as the original leaves them.
// 0x9B0-byte frame: the matrix stack +0x40, parent +0x800, local +0x840, world +0x880, temporaries +0x8C0..+0x8E8,
// stride +0x8F0, ra +0x900, fp +0x910, s7..s0 +0x920..+0x990, f20 +0x9A0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

PS2X_DECOMP(0x250738, UpdateHierarchyMatrices, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    // 128-bit lq / sq on the GPRs
    const auto lq = [&](int r, uint32_t a) {
        a &= ~0xFu;
        const uint64_t w[2] = {g.ld64(a), g.ld64(a + 8u)};
        std::memcpy(&ctx->r[r], w, 16);
    };
    const auto sq = [&](int r, uint32_t a) {
        a &= ~0xFu;
        uint64_t w[2];
        std::memcpy(w, &ctx->r[r], 16);
        g.st64(a, w[0]);
        g.st64(a + 8u, w[1]);
    };
    const uint64_t hier64 = reg64(ctx, 4);
    const uint32_t hier = static_cast<uint32_t>(hier64);
    Frame f(ctx, 0x9B0);
    const uint32_t sp = f.at(0);
    uint64_t s[16], fpSave[2]; // s0-s7, fp
    std::memcpy(s, &ctx->r[16], sizeof s);
    std::memcpy(fpSave, &ctx->r[30], sizeof fpSave);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0x990u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x998u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x910u), fpSave[0]);
    g.st64(f.at(0x918u), fpSave[1]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0x900u), ra);
    const float f20 = ctx->f[20];
    g.stf(sp + 0x9A0u, f20);
    const uint32_t parentM = sp + 0x800u, localM = sp + 0x840u, worldM = sp + 0x880u;
    const uint32_t flags = g.ld32(hier);
    setReg64(ctx, 30, sx(flags));
    setReg64(ctx, 20, hier64);
    const uint32_t rootRec = g.ld32(hier + 0x14u);
    setReg(ctx, 2, rootRec);
    uint32_t anc = g.ld32(rootRec + 4u); // the root frame's parent
    const uint32_t keepWorld = flags & 0x2000u;
    if (anc == 0)
    {
        // no parent: the identity
        const uint32_t m = g.ld32(parentM + 0xCu) | 0x20003u;
        setReg(ctx, 3, m);
        setReg(ctx, 2, 0x20003u);
        setReg(ctx, 1, 0x3F800000u);
        ctx->f[0] = 0.0f;
        ctx->f[1] = 1.0f;
        g.stf(parentM + 0x30u, 0.0f);
        g.stf(parentM, 1.0f);
        g.st32(parentM + 0xCu, m);
        g.stf(parentM + 0x28u, 1.0f);
        g.stf(parentM + 0x14u, 1.0f);
        for (const uint32_t o : {0x10u, 0x8u, 0x4u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u})
            g.stf(parentM + o, 0.0f);
    }
    else
    {
        setReg(ctx, 4, anc);
        call(rdram, ctx, runtime, 0x226140u);
        if (reg64(ctx, 2) == 0)
        {
            // clean: its world matrix
            setReg(ctx, 4, anc);
            call(rdram, ctx, runtime, 0x226528u);
            const uint32_t w = reg(ctx, 2);
            lq(3, w);
            sq(3, parentM);
            lq(4, w + 0x10u);
            sq(4, parentM + 0x10u);
            lq(3, w + 0x20u);
            sq(3, parentM + 0x20u);
            lq(4, w + 0x30u);
            sq(4, parentM + 0x30u);
        }
        else
        {
            // its local matrix times each ancestor's
            lq(3, anc + 0x10u);
            sq(3, parentM);
            lq(2, anc + 0x20u);
            sq(2, parentM + 0x10u);
            lq(3, anc + 0x30u);
            sq(3, parentM + 0x20u);
            lq(2, anc + 0x40u);
            sq(2, parentM + 0x30u);
            for (anc = g.ld32(anc + 4u); anc != 0;)
            {
                lq(8, parentM);
                setReg(ctx, 6, anc + 0x10u);
                lq(7, parentM + 0x10u);
                setReg(ctx, 4, parentM);
                lq(3, parentM + 0x20u);
                setReg(ctx, 5, localM);
                lq(2, parentM + 0x30u);
                sq(8, localM);
                sq(7, localM + 0x10u);
                sq(3, localM + 0x20u);
                sq(2, localM + 0x30u);
                call(rdram, ctx, runtime, 0x24B670u);
                anc = g.ld32(anc + 4u);
                lq(8, parentM);
            }
        }
    }
    // the root frame goes on the dirty list once (world matrices kept)
    if (keepWorld != 0)
    {
        setReg(ctx, 3, g.ld32(hier + 0x14u));
        const uint32_t frame = g.ld32(g.ld32(hier + 0x14u) + 0xA0u);
        setReg(ctx, 4, frame);
        setReg(ctx, 2, g.ld8(frame + 3u) & 3u);
        if ((g.ld8(frame + 3u) & 3u) == 0)
        {
            const uint32_t head = 0x731084u;
            setReg(ctx, 5, 0x730000u);
            const uint32_t old = g.ld32(head);
            g.st32(frame + 8u, old);
            g.st32(g.ld32(g.ld32(hier + 0x14u) + 0xA0u) + 0xCu, head);
            setReg(ctx, 6, g.ld32(head));
            g.st32(g.ld32(head) + 4u, g.ld32(g.ld32(hier + 0x14u) + 0xA0u) + 8u);
            g.st32(head, g.ld32(g.ld32(hier + 0x14u) + 0xA0u) + 8u);
            setReg(ctx, 3, g.ld32(hier + 0x14u));
            const uint32_t fr = g.ld32(g.ld32(hier + 0x14u) + 0xA0u);
            setReg(ctx, 4, fr);
            const uint32_t b = g.ld8(fr + 3u) | 2u;
            setReg(ctx, 2, b);
            g.st8(fr + 3u, static_cast<uint8_t>(b));
        }
    }
    const uint32_t interp = g.ld32(hier + 0x20u);
    uint32_t stack = sp + 0x40u; // s2
    const int32_t count = static_cast<int32_t>(g.ld32(hier + 4u));
    setReg64(ctx, 3, sx(static_cast<uint32_t>(count)));
    const uint32_t make = g.ld32(interp + 0x3Cu);
    uint32_t key = interp + 0x4Cu;
    g.st32(sp + 0x8F0u, g.ld32(interp + 0x24u));
    setReg(ctx, 2, g.ld32(interp + 0x24u));
    uint32_t node = g.ld32(hier + 0x10u);
    if (count > 0)
    {
        setReg(ctx, 1, 0x3F800000u);
        const float one = fbits(0x3F800000u);
        ctx->f[20] = one;
        int32_t k = 0;
        do
        {
            setReg(ctx, 2, 0x251120u);
            setReg(ctx, 5, key);
            if (make != 0x251120u)
            {
                setReg(ctx, 4, localM);
                call(rdram, ctx, runtime, make);
            }
            else
            {
                // the quaternion {x +8, y +0xC, z +0x10, w +0x14} and the translation +0x18..
                const float y = g.ldf(key + 0xCu), x = g.ldf(key + 8u), z = g.ldf(key + 0x10u), w = g.ldf(key + 0x14u);
                setReg(ctx, 2, 3);
                const float yy = mul_s(y, y), xx = mul_s(x, x), zz = mul_s(z, z);
                g.st32(localM + 0xCu, 3);
                const float wz = mul_s(w, z), yz = mul_s(y, z), wx = mul_s(w, x), zx = mul_s(z, x), wy = mul_s(w, y);
                g.stf(sp + 0x8C4u, yy);
                g.stf(sp + 0x8C0u, xx);
                g.stf(sp + 0x8C8u, zz);
                g.stf(sp + 0x8E8u, wz);
                g.stf(sp + 0x8D0u, yz);
                const float xxyy = add_s(xx, yy);
                g.st32(localM + 0x30u, 0);
                const float xy = mul_s(x, y);
                g.stf(sp + 0x8D4u, zx);
                const float xxzz = add_s(xx, zz);
                g.stf(sp + 0x8E0u, wx);
                const float yyzz = add_s(yy, zz);
                g.stf(sp + 0x8E4u, wy);
                const float zxwy = add_s(zx, wy);
                g.stf(sp + 0x8D8u, xy);
                const float xywz = sub_s(xy, wz);
                g.st32(localM + 0x34u, 0);
                const float yzwx = sub_s(yz, wx);
                g.st32(localM + 0x38u, 0);
                const float a00 = sub_s(one, add_s(yyzz, yyzz)), a11 = sub_s(one, add_s(xxzz, xxzz));
                const float a22 = sub_s(one, add_s(xxyy, xxyy));
                const float a01 = add_s(xy, wz), a02 = sub_s(zx, wy), a12 = add_s(yz, wx);
                g.stf(localM, a00);
                g.stf(localM + 4u, add_s(a01, a01));
                g.stf(localM + 8u, add_s(a02, a02));
                g.stf(localM + 0x10u, add_s(xywz, xywz));
                g.stf(localM + 0x14u, a11);
                g.stf(localM + 0x18u, add_s(a12, a12));
                g.stf(localM + 0x20u, add_s(zxwy, zxwy));
                g.stf(localM + 0x24u, add_s(yzwx, yzwx));
                g.stf(localM + 0x28u, a22);
                ctx->f[0] = g.ldf(key + 0x18u);
                g.stf(localM + 0x30u, ctx->f[0]);
                ctx->f[1] = g.ldf(key + 0x1Cu);
                g.stf(localM + 0x34u, ctx->f[1]);
                ctx->f[0] = g.ldf(key + 0x20u);
                g.stf(localM + 0x38u, ctx->f[0]);
            }
            // world = local * parent
            setReg(ctx, 5, localM);
            setReg(ctx, 4, worldM);
            setReg(ctx, 6, parentM);
            call(rdram, ctx, runtime, 0x24B670u);
            // the node's frame: the local matrix, and the world matrix when kept
            const uint32_t frame = g.ld32(node + 0xCu);
            setReg(ctx, 2, flags & 0x1000u);
            if (frame != 0)
            {
                lq(2, localM);
                if (flags & 0x1000u)
                {
                    sq(2, frame + 0x10u);
                    lq(3, localM + 0x10u);
                    sq(3, frame + 0x20u);
                    lq(2, localM + 0x20u);
                    sq(2, frame + 0x30u);
                    lq(3, localM + 0x30u);
                    sq(3, frame + 0x40u);
                    if (keepWorld == 0)
                    {
                        setReg(ctx, 4, frame);
                        call(rdram, ctx, runtime, 0x2264B8u);
                    }
                }
                if (keepWorld != 0)
                {
                    lq(2, worldM);
                    uint32_t b = g.ld8(frame + 3u);
                    sq(2, frame + 0x50u);
                    b &= 0xFBu;
                    lq(3, worldM + 0x10u);
                    b |= 8u;
                    setReg(ctx, 4, b);
                    sq(3, frame + 0x60u);
                    lq(2, worldM + 0x20u);
                    sq(2, frame + 0x70u);
                    lq(3, worldM + 0x30u);
                    g.st8(frame + 3u, static_cast<uint8_t>(b));
                    sq(3, frame + 0x80u);
                }
            }
            // the matrix stack
            const uint32_t op = g.ld32(node + 8u) & 3u;
            setReg(ctx, 2, g.ld32(node + 8u));
            setReg(ctx, 3, 1);
            setReg(ctx, 4, op);
            bool newParent = false;
            if (op == 1)
            {
                // pop
                stack -= 0x40u;
                lq(2, stack);
                sq(2, parentM);
                lq(3, stack + 0x10u);
                sq(3, parentM + 0x10u);
                lq(2, stack + 0x20u);
                sq(2, parentM + 0x20u);
                lq(3, stack + 0x30u);
                sq(3, parentM + 0x30u);
            }
            else if (op >= 2)
            {
                lq(2, parentM);
                if (op == 2)
                {
                    // push
                    sq(2, stack);
                    lq(3, parentM + 0x10u);
                    sq(3, stack + 0x10u);
                    lq(2, parentM + 0x20u);
                    sq(2, stack + 0x20u);
                    lq(3, parentM + 0x30u);
                    sq(3, stack + 0x30u);
                    stack += 0x40u;
                    newParent = true;
                }
            }
            else
                newParent = true;
            if (newParent)
            {
                lq(2, worldM);
                lq(3, worldM + 0x10u);
                lq(4, worldM + 0x20u);
                lq(5, worldM + 0x30u);
                sq(2, parentM);
                sq(3, parentM + 0x10u);
                sq(4, parentM + 0x20u);
                sq(5, parentM + 0x30u);
            }
            ++k;
            setReg(ctx, 3, g.ld32(sp + 0x8F0u));
            node += 0x10u;
            key += g.ld32(sp + 0x8F0u);
            setReg(ctx, 2, k < static_cast<int32_t>(g.ld32(hier + 4u)) ? 1u : 0u);
        } while (k < static_cast<int32_t>(g.ld32(hier + 4u)));
    }
    setReg(ctx, 2, 1);
    std::memcpy(&ctx->r[16], s, sizeof s);
    std::memcpy(&ctx->r[30], fpSave, sizeof fpSave);
    ctx->f[20] = g.ldf(sp + 0x9A0u);
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}
