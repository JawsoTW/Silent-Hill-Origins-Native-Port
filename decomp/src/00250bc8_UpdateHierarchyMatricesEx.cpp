// 0x250BC8 UpdateHierarchyMatricesEx(hierarchy): the general form of 0x250738 (which it hands flag 2 to, returning
// its result). The hierarchy {flags +0, node count +4, output matrices +8 (0x40 each), nodes +0x10, the root
// frame +0x14, a matrix array +0x18 with an index +0x1C (flag 1), the interpolator +0x20}. The parent of the first
// node is: with flag 1 and an index, the array's matrix (+8 + index*0x40; with flags 0x6000 both set the base below
// is also built, from the array's frame +0x14); else with 0x4000 the identity at sp+0x40 (the base built only with
// 0x2000); else the base at sp+0 from the root frame. The base is the root frame's parent's world matrix
// (0x226528 when 0x226140 says it is clean, else its local matrix times each ancestor's, or the identity). Each
// node: its keyframe to a local matrix at sp+0x100 (inline for 0x251120, else the interpolator's function), output
// = local * parent (0x24B670); the frame gets the local matrix with flags 0x1000 (0x2264B8 unless 0x2000) and with
// 0x2000 its world matrix (+0x50: output * base with 0x4000, else the output; byte 3: clear 4, set 8; the root
// frame linked into the dirty list at 0x731084 once). The node's flags +8 & 3: 1 pops the parent pointer from the
// stack at sp+0x84, 2 pushes it and makes this output the parent, 0 makes this output the parent, 3 keeps it.
// Returns 1. Registers (128-bit moves included) are left as the original leaves them.
// 0x230-byte frame: base +0, identity +0x40, the parent stack +0x84, local +0x100, temporaries +0x140..+0x168,
// stride / maker / node index +0x170 / +0x174 / +0x178, ra +0x180, fp +0x190, s7..s0 +0x1A0..+0x210, f20 +0x220.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

PS2X_DECOMP(0x250BC8, UpdateHierarchyMatricesEx, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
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
    Frame f(ctx, 0x230);
    const uint32_t sp = f.at(0);
    uint64_t s[16], fpSave[2]; // s0-s7, fp
    std::memcpy(s, &ctx->r[16], sizeof s);
    std::memcpy(fpSave, &ctx->r[30], sizeof fpSave);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0x210u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x218u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x190u), fpSave[0]);
    g.st64(f.at(0x198u), fpSave[1]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0x180u), ra);
    g.stf(sp + 0x220u, ctx->f[20]);
    const auto finish = [&]() {
        std::memcpy(&ctx->r[16], s, sizeof s);
        std::memcpy(&ctx->r[30], fpSave, sizeof fpSave);
        ctx->f[20] = g.ldf(sp + 0x220u);
        setReg64(ctx, 31, ra);
        retVoid(ctx);
    };
    setReg(ctx, 8, 0);
    const uint32_t flags = g.ld32(hier);
    setReg(ctx, 6, 0);
    if (flags & 2u)
    {
        call(rdram, ctx, runtime, 0x250738u); // returns its result
        return finish();
    }
    const auto identity = [&](uint32_t m) { // flags +0xC |= 0x20003 (v1 holds the old word)
        const uint32_t w = static_cast<uint32_t>(reg64(ctx, 3)) | 0x20003u;
        setReg(ctx, 2, 0x20003u);
        setReg(ctx, 1, 0x3F800000u);
        ctx->f[0] = 0.0f;
        ctx->f[1] = 1.0f;
        setReg(ctx, 3, w);
        g.stf(m + 0x30u, 0.0f);
        g.stf(m, 1.0f);
        g.st32(m + 0xCu, w);
        g.stf(m + 0x28u, 1.0f);
        g.stf(m + 0x14u, 1.0f);
        for (const uint32_t o : {0x10u, 0x8u, 0x4u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u})
            g.stf(m + o, 0.0f);
    };
    const uint32_t keepWorld = flags & 0x2000u; // fp
    uint32_t parent = 0;                        // s6
    bool buildBase = false;                     // t0
    uint32_t root = 0;                          // a2
    bool parentDone = false;
    if (flags & 1u)
    {
        const uint32_t index = g.ld32(hier + 0x1Cu);
        setReg(ctx, 2, 0xFFFFFFFFu);
        setReg(ctx, 4, index << 6);
        if (index != 0xFFFFFFFFu)
        {
            const uint32_t array = g.ld32(hier + 0x18u);
            setReg(ctx, 7, array);
            setReg(ctx, 5, flags & 0x6000u);
            setReg(ctx, 3, 0x6000);
            setReg(ctx, 2, g.ld32(array + 8u));
            parent = g.ld32(array + 8u) + (index << 6);
            if ((flags & 0x6000u) == 0x6000u)
            {
                root = g.ld32(array + 0x14u);
                setReg(ctx, 6, root);
                buildBase = true;
                setReg(ctx, 8, 1);
            }
            parentDone = true;
        }
    }
    else
        setReg(ctx, 2, 0xFFFFFFFFu);
    if (!parentDone)
    {
        setReg(ctx, 2, flags & 0x4000u);
        setReg(ctx, 3, g.ld32(sp + 0x4Cu));
        if (flags & 0x4000u)
        {
            identity(sp + 0x40u);
            parent = sp + 0x40u;
            if (keepWorld)
            {
                buildBase = true;
                setReg(ctx, 8, 1);
                root = g.ld32(hier + 0x14u);
                setReg(ctx, 6, root);
            }
        }
        else
        {
            root = g.ld32(hier + 0x14u);
            setReg(ctx, 6, root);
            buildBase = true;
            setReg(ctx, 8, 1);
            parent = sp;
        }
    }
    // the base: the root frame's parent's world matrix
    if (buildBase)
    {
        setReg(ctx, 3, g.ld32(sp + 0xCu));
        uint32_t anc = root != 0 ? g.ld32(root + 4u) : 0u;
        if (root != 0)
        {
            setReg(ctx, 4, anc);
            setReg(ctx, 2, 0x20000u);
        }
        if (anc == 0)
        {
            setReg(ctx, 2, 0x20000u);
            identity(sp);
        }
        else
        {
            call(rdram, ctx, runtime, 0x226140u);
            if (reg64(ctx, 2) == 0)
            {
                setReg(ctx, 4, anc);
                call(rdram, ctx, runtime, 0x226528u);
                const uint32_t w = reg(ctx, 2);
                lq(3, w);
                sq(3, sp);
                lq(4, w + 0x10u);
                sq(4, sp + 0x10u);
                lq(3, w + 0x20u);
                sq(3, sp + 0x20u);
                lq(4, w + 0x30u);
                sq(4, sp + 0x30u);
            }
            else
            {
                lq(3, anc + 0x10u);
                sq(3, sp);
                lq(2, anc + 0x20u);
                sq(2, sp + 0x10u);
                lq(3, anc + 0x30u);
                sq(3, sp + 0x20u);
                lq(2, anc + 0x40u);
                sq(2, sp + 0x30u);
                for (anc = g.ld32(anc + 4u); anc != 0;)
                {
                    lq(8, sp);
                    setReg(ctx, 6, anc + 0x10u);
                    lq(7, sp + 0x10u);
                    setReg(ctx, 4, sp);
                    lq(3, sp + 0x20u);
                    setReg(ctx, 5, sp + 0x100u);
                    lq(2, sp + 0x30u);
                    sq(8, sp + 0x100u);
                    sq(7, sp + 0x110u);
                    sq(3, sp + 0x120u);
                    sq(2, sp + 0x130u);
                    call(rdram, ctx, runtime, 0x24B670u);
                    anc = g.ld32(anc + 4u);
                    lq(8, sp);
                }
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
            g.st32(frame + 8u, g.ld32(head));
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
    uint32_t stack = sp + 0x84u; // s3
    const int32_t count = static_cast<int32_t>(g.ld32(hier + 4u));
    setReg64(ctx, 3, sx(static_cast<uint32_t>(count)));
    g.st32(sp + 0x178u, 0);
    uint32_t key = interp + 0x4Cu;
    setReg(ctx, 4, g.ld32(interp + 0x3Cu));
    g.st32(sp + 0x174u, g.ld32(interp + 0x3Cu));
    setReg(ctx, 2, g.ld32(interp + 0x24u));
    g.st32(sp + 0x170u, g.ld32(interp + 0x24u));
    uint32_t node = g.ld32(hier + 0x10u);
    uint32_t out = g.ld32(hier + 8u); // s2
    const uint32_t localM = sp + 0x100u;
    if (count > 0)
    {
        setReg(ctx, 1, 0x3F800000u);
        const float one = fbits(0x3F800000u);
        ctx->f[20] = one;
        do
        {
            const uint32_t make = g.ld32(sp + 0x174u);
            setReg(ctx, 3, 0x251120u);
            setReg(ctx, 2, make);
            setReg(ctx, 5, key);
            if (make != 0x251120u)
            {
                setReg(ctx, 4, localM);
                call(rdram, ctx, runtime, make);
            }
            else
            {
                const float y = g.ldf(key + 0xCu), x = g.ldf(key + 8u), z = g.ldf(key + 0x10u), w = g.ldf(key + 0x14u);
                setReg(ctx, 2, 3);
                const float yy = mul_s(y, y), xx = mul_s(x, x), zz = mul_s(z, z);
                g.st32(localM + 0xCu, 3);
                const float wz = mul_s(w, z), yz = mul_s(y, z), wx = mul_s(w, x), zx = mul_s(z, x), wy = mul_s(w, y);
                g.stf(sp + 0x144u, yy);
                g.stf(sp + 0x140u, xx);
                g.stf(sp + 0x148u, zz);
                g.stf(sp + 0x168u, wz);
                g.stf(sp + 0x150u, yz);
                const float xxyy = add_s(xx, yy);
                g.st32(localM + 0x30u, 0);
                const float xy = mul_s(x, y);
                g.stf(sp + 0x154u, zx);
                const float xxzz = add_s(xx, zz);
                g.stf(sp + 0x160u, wx);
                const float yyzz = add_s(yy, zz);
                g.stf(sp + 0x164u, wy);
                const float zxwy = add_s(zx, wy);
                g.stf(sp + 0x158u, xy);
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
            // output = local * parent
            setReg(ctx, 5, localM);
            setReg(ctx, 4, out);
            setReg(ctx, 6, parent);
            call(rdram, ctx, runtime, 0x24B670u);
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
                    setReg(ctx, 2, flags & 0x4000u);
                    setReg(ctx, 4, frame + 0x50u);
                    if (flags & 0x4000u)
                    {
                        setReg(ctx, 5, out);
                        setReg(ctx, 6, sp);
                        call(rdram, ctx, runtime, 0x24B670u);
                    }
                    else
                    {
                        lq(2, out);
                        sq(2, frame + 0x50u);
                        lq(3, out + 0x10u);
                        sq(3, frame + 0x60u);
                        lq(2, out + 0x20u);
                        sq(2, frame + 0x70u);
                        lq(3, out + 0x30u);
                        sq(3, frame + 0x80u);
                    }
                    const uint32_t b = (g.ld8(frame + 3u) & 0xFBu) | 8u;
                    setReg(ctx, 2, b);
                    g.st8(frame + 3u, static_cast<uint8_t>(b));
                }
            }
            // the parent stack
            const uint32_t op = g.ld32(node + 8u) & 3u;
            setReg(ctx, 3, 1);
            setReg(ctx, 4, op);
            if (op == 1)
            {
                setReg(ctx, 2, 1);
                stack -= 4u;
                parent = g.ld32(stack);
            }
            else if (op == 0)
            {
                setReg(ctx, 2, 1);
                parent = out;
            }
            else
            {
                setReg(ctx, 2, 2);
                if (op == 2)
                {
                    g.st32(stack, parent);
                    stack += 4u;
                    parent = out;
                }
            }
            out += 0x40u;
            const uint32_t k = g.ld32(sp + 0x178u) + 1u;
            node += 0x10u;
            setReg(ctx, 4, g.ld32(sp + 0x170u));
            setReg(ctx, 3, k);
            g.st32(sp + 0x178u, k);
            key += g.ld32(sp + 0x170u);
            setReg(ctx, 2, static_cast<int32_t>(k) < static_cast<int32_t>(g.ld32(hier + 4u)) ? 1u : 0u);
        } while (static_cast<int32_t>(g.ld32(sp + 0x178u)) < static_cast<int32_t>(g.ld32(hier + 4u)));
    }
    setReg(ctx, 2, 1);
    finish();
}
