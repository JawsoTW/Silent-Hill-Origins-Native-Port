// 0x260F58 InstanceMorphStripVertices(instance): the morph-target form of InstanceStripVertices (0x262880): writes
// an instance's vertex data into its DMA batches (a leaf; returns 1). The atomic is *(+8): its geometry G at +0x18
// (flags +8, morph target count +0x18, prelight +0x30, texture coordinates +0x34 / +0x38, morph targets of 0x1C
// bytes at +0x5C, each with vertices +0x14 and normals +0x18) and its interpolator at +0x4C (start target +4, end
// target +6). The strip pattern and batches are as in 0x262880; with two morph targets or more each stream's
// first qword, vertex count and stride come from the second set of fields (+4, +4, +2). From the start target:
// positions (0x10, 12 bytes), the same as 16 bytes with w = 0, normals (0x20) packed to bytes as n * 127
// truncated (three, or with the descriptor's 0x2000 clear four; zeroes without geometry flag 0x10). The batch
// block then gets the start / end target and the target count (+0x24 / +0x28 / +0x2C), and with two targets or
// more the end target's positions (+0x18C..) and packed normals (+0x1A4.., descriptor +0x78) are written too.
// Then texture coordinates (0x180, with geometry flags 0x84: one set, or two with the second from +0x38 when
// 0x80) and prelight colours (0x40, assembled from bytes with geometry flag 8, else opaque black).
// 0xB0-byte frame: the interpolator +0, the stream flags +4 / +8 / +0xC, the target's vertices +0x10, fp +0x20,
// s7..s0 +0x30..+0xA0 (16 bytes each).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

PS2X_DECOMP(0x260F58, InstanceMorphStripVertices, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t inst = reg(ctx, 4); // s1
    Frame f(ctx, 0xB0);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const int slotOf[9] = {0xA0, 0x90, 0x80, 0x70, 0x60, 0x50, 0x40, 0x30, 0x20}; // s0..s7, fp
    for (int i = 0; i < 9; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint32_t atomic = g.ld32(inst + 8u);
    const uint32_t G = g.ld32(atomic + 0x18u); // t9
    g.st32(sp, atomic + 0x4Cu);
    const uint32_t B = g.ld32(g.ld32(inst + 0x30u)) + 0x18u; // t6
    const uint32_t vertices = g.ld32(B + 0xCu); // fp
    const auto targets = [&]() { return static_cast<int32_t>(g.ld32(G + 0x18u)); };
    const auto interp = [&]() { return g.ld32(sp); };
    // the strip pattern
    const uint32_t T = 0x6AB820u;
    uint32_t next, advance, shiftA, shiftB, base0; // s0, s6, s4, s3, s7
    if (g.ld32(g.ld32(inst + 0xCu)) & 2u)
        next = g.ld8(T + 7u), base0 = g.ld8(T + 8u), advance = T + 0xFu, shiftA = T + 9u, shiftB = T + 0xCu;
    else
        next = g.ld8(T + 2u), base0 = g.ld8(T + 3u), advance = T + 6u, shiftA = T + 4u, shiftB = T + 5u;
    const uint32_t flags = g.ld32(g.ld32(inst + 0xCu));
    const uint32_t restart = (flags & 1u) ? 2u : (flags & 8u) ? 1u : 0u; // s5
    uint32_t indices = T; // t8
    if ((g.ld32(g.ld32(inst + 0xCu)) & 0x100u) == 0)
    {
        std::swap(shiftA, shiftB);
        indices = g.ld32(g.ld32(inst + 0x2Cu));
    }
    // which of the start target's streams are written
    const auto used = [&](uint32_t descOff) {
        const uint32_t d = g.ld32(g.ld32(inst + 4u) + descOff);
        return (d & 1u) != 0 && (d & 8u) == 0 ? 1u : 0u;
    };
    const uint32_t streams = g.ld32(inst + 0x34u);
    g.st32(sp + 4u, 0);
    if (streams & 0x10u)
        g.st32(sp + 4u, used(0x20u));
    g.st32(sp + 8u, 0);
    if (streams & 0x10u)
        g.st32(sp + 8u, used(0x28u));
    g.st32(sp + 0xCu, 0);
    if (streams & 0x20u)
        g.st32(sp + 0xCu, used(0x48u));
    const auto morphTarget = [&](uint32_t which) { // +4 start, +6 end
        return g.ld32(G + 0x5Cu) + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(interp() + which))) * 0x1C);
    };
    uint32_t target = morphTarget(4u); // s2
    // one stream: the strip state (t5, t2) restarting with each stream
    uint32_t state = 0, stripBase = 0;
    const auto vertexIndex = [&](bool mask) {
        const uint32_t step = state;
        const uint32_t a = g.ld16(indices + ((stripBase << (g.ld8(shiftA + step) & 31u)) << 1));
        uint32_t index = a + (stripBase << (g.ld8(shiftB + step) & 31u));
        if (mask)
            index &= 0xFFFFu;
        state = (next >> ((step << 1) & 31u)) & 3u;
        stripBase += g.ld8(advance + step);
        return index;
    };
    const auto sh16 = [&](uint32_t at) { return static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(at)))) << 4; };
    // a stream at X: with one target its first qword +X, count X-8 and stride X+8, with more +X+4, X-4, X+0xA;
    // the last batch's offset X+0xC
    const auto run = [&](uint32_t base, const auto &count, const auto &stride, uint32_t last, const auto &batch) {
        state = 0;
        stripBase = base0;
        uint32_t block = g.ld32(B + 8u) + (g.ld32(B + base) << 4), left = vertices, out = block;
        while (static_cast<int32_t>(left) > 0)
        {
            uint32_t n;
            if (static_cast<int32_t>(g.ld32(B + 0x18u)) < static_cast<int32_t>(left))
            {
                n = count();
                left -= n - restart;
            }
            else // the last batch
            {
                n = left;
                left = 0;
                block -= sh16(B + last);
                out = block;
            }
            batch(out, n);
            stripBase -= restart;
            block += stride();
            out = block;
        }
    };
    const auto stream = [&](uint32_t X, const auto &batch) {
        const uint32_t base = targets() < 2 ? X : X + 4u;
        run(base, [&] { return g.ld32(B + (targets() < 2 ? X - 8u : X - 4u)); },
            [&] { return sh16(B + (targets() < 2 ? X + 8u : X + 0xAu)); }, X + 0xCu, batch);
    };
    const auto copyFloat = [&](uint32_t &out, uint32_t from) {
        ctx->f[0] = g.ldf(from);
        g.stf(out, ctx->f[0]);
        out += 4u;
    };
    const auto positions = [&](bool w) {
        return [&, w](uint32_t &out, uint32_t n) {
            for (; n != 0; --n)
            {
                const uint32_t v = g.ld32(sp + 0x10u) + vertexIndex(true) * 0xCu;
                for (uint32_t k = 0; k < 3; ++k)
                    copyFloat(out, v + k * 4u);
                if (w)
                {
                    g.st32(out, 0);
                    out += 4u;
                }
            }
        };
    };
    const auto normals = [&](uint32_t src, uint32_t descOff) { // packed to bytes, n * 127 truncated
        return [&, src, descOff](uint32_t &out, uint32_t n) {
            const bool three = (g.ld32(g.ld32(inst + 4u) + descOff) & 0x2000u) != 0;
            if (g.ld32(G + 8u) & 0x10u)
            {
                ctx->f[1] = 127.0f;
                for (; n != 0; --n)
                {
                    const uint32_t v = src + vertexIndex(false) * 0xCu;
                    for (uint32_t k = 0; k < 3; ++k)
                    {
                        ctx->f[0] = mul_s(g.ldf(v + k * 4u), ctx->f[1]);
                        const int32_t b = cvtws(ctx->f[0]);
                        std::memcpy(&ctx->f[2], &b, 4);
                        g.st8(out, static_cast<uint8_t>(b));
                        out += 1u;
                    }
                    if (!three)
                    {
                        g.st8(out, 0);
                        out += 1u;
                    }
                }
            }
            else
                for (; n != 0; --n)
                    for (uint32_t k = 0; k < (three ? 3u : 4u); ++k)
                    {
                        g.st8(out, 0);
                        out += 1u;
                    }
        };
    };
    // the start target
    if (g.ld32(sp + 4u))
    {
        g.st32(sp + 0x10u, g.ld32(target + 0x14u));
        stream(0x98u, positions(false));
    }
    if (g.ld32(sp + 8u))
    {
        g.st32(sp + 0x10u, g.ld32(target + 0x14u));
        stream(0xB0u, positions(true));
    }
    if (g.ld32(sp + 0xCu))
    {
        target = g.ld32(target + 0x18u);
        stream(0x110u, normals(target, 0x48u));
    }
    g.st32(B + 0x24u, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(interp() + 4u)))));
    g.st32(B + 0x28u, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(interp() + 6u)))));
    g.st32(B + 0x2Cu, g.ld32(G + 0x18u));
    // the end target (its own fields: count X-8, stride X+6, last X+8)
    if (targets() >= 2)
    {
        target = morphTarget(6u);
        if (g.ld32(sp + 4u))
        {
            g.st32(sp + 0x10u, g.ld32(target + 0x14u));
            run(0x18Cu, [&] { return g.ld32(B + 0x184u); }, [&] { return sh16(B + 0x192u); }, 0x194u, positions(false));
        }
        if (g.ld32(sp + 0xCu))
        {
            target = g.ld32(target + 0x18u);
            run(0x1A4u, [&] { return g.ld32(B + 0x19Cu); }, [&] { return sh16(B + 0x1AAu); }, 0x1ACu, normals(target, 0x78u));
        }
    }
    // texture coordinates
    if (g.ld32(inst + 0x34u) & 0x180u)
    {
        if (used(0x30u) && (g.ld32(G + 8u) & 0x84u))
        {
            const uint32_t src = g.ld32(G + 0x34u);
            stream(0xC8u, [&](uint32_t &out, uint32_t n) {
                for (; n != 0; --n)
                {
                    const uint32_t v = src + (vertexIndex(true) << 3);
                    copyFloat(out, v);
                    copyFloat(out, v + 4u);
                }
            });
        }
        if (g.ld32(inst + 0x34u) & 0x180u && used(0x38u) && (g.ld32(G + 8u) & 0x84u)) // both sets
        {
            const uint32_t first = g.ld32(G + 0x34u);
            const uint32_t other = (g.ld32(G + 8u) & 0x80u) ? g.ld32(G + 0x38u) : first;
            stream(0xE0u, [&](uint32_t &out, uint32_t n) {
                for (; n != 0; --n)
                {
                    const uint32_t off = vertexIndex(true) << 3;
                    copyFloat(out, first + off);
                    copyFloat(out, first + off + 4u);
                    copyFloat(out, other + off);
                    copyFloat(out, other + off + 4u);
                }
            });
        }
    }
    // prelight colours
    if (g.ld32(inst + 0x34u) & 0x40u && used(0x40u))
    {
        const uint32_t src = g.ld32(G + 0x30u);
        stream(0xF8u, [&](uint32_t &out, uint32_t n) {
            if (g.ld32(G + 8u) & 8u)
                for (; n != 0; --n)
                {
                    const uint32_t c = src + (vertexIndex(true) << 2);
                    g.st32(out, g.ld8(c) | g.ld8(c + 1u) << 8 | g.ld8(c + 2u) << 16 | static_cast<uint32_t>(g.ld8(c + 3u)) << 24);
                    out += 4u;
                }
            else
                for (; n != 0; --n)
                {
                    g.st32(out, 0xFF000000u); // opaque black
                    out += 4u;
                }
        });
    }
    std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
    std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
    setReg64(ctx, 2, 1);
    retVoid(ctx);
}
