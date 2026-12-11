// 0x262880 InstanceStripVertices(instance): writes an instance's vertex data into its DMA batches (a leaf; returns
// 1). The vertices are walked in strip order: a pattern from the tables at 0x6AB838 (the tristrip set when bit 2
// of the flags *(+0xC) is set) gives, per step, two shifts and an advance for the running base, and each vertex's
// index is the index list's halfword (*(+0x2C), or the table itself with flags bit 0x100) at base << shift plus
// base << the other shift. Each batch block B (**(+0x30) + 0x18) has per stream its first qword (+X), the vertex
// count per batch (+X-8), the stride between batches (+X+8) and the last batch's (+X+0xC); a batch overlaps the
// last by the strip's restart count (2 for flags bit 1, 1 for bit 8). Streams (each when the pipeline's
// instance flags +0x34 have the bit and the geometry stream's descriptor (+4)+0x20.. is used, bit 0, and not
// bit 8): positions (0x10, 12 bytes from geometry+8), the same as 16-byte normals with w = 0, texture coordinates
// (0x180, with the engine's (0x730FCC) flags 0x84: one set from +0x10, or two, the second +0x14 with 0x80),
// prelight colours (0x40, words from +0x30, or opaque black without engine flag 8) and packed normals (0x20,
// bytes from +0xC, three or with the descriptor's 0x2000 clear four, zeroes without engine flag 0x10).
// 0xA0-byte frame: the engine block +0, fp +0x10, s7..s0 +0x20..+0x90.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x262880, InstanceStripVertices, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t inst = reg(ctx, 4); // s0
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const uint32_t sp = reg(ctx, 29) - 0xA0u;
    const int slotOf[9] = {0x90, 0x80, 0x70, 0x60, 0x50, 0x40, 0x30, 0x20, 0x10}; // s0..s7, fp
    for (int i = 0; i < 9; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st32(sp, g.ld32(0x730FCCu));
    const auto engineFlags = [&]() { return g.ld32(g.ld32(sp) + 8u); };
    const uint32_t geo = g.ld32(inst + 8u); // s7
    const uint32_t B = g.ld32(g.ld32(inst + 0x30u)) + 0x18u; // t7
    const uint32_t vertices = g.ld32(B + 0xCu); // fp
    // the strip pattern
    const uint32_t T = 0x6AB838u;
    uint32_t next, advance, shiftA, shiftB, base0; // t9, s5, s3, s2, s6
    if (g.ld32(g.ld32(inst + 0xCu)) & 2u)
    {
        next = g.ld8(T + 7u), base0 = g.ld8(T + 8u), advance = T + 0xFu, shiftA = T + 9u, shiftB = T + 0xCu;
    }
    else
    {
        next = g.ld8(T + 2u), base0 = g.ld8(T + 3u), advance = T + 6u, shiftA = T + 4u, shiftB = T + 5u;
    }
    const uint32_t flags = g.ld32(g.ld32(inst + 0xCu));
    const uint32_t restart = (flags & 1u) ? 2u : (flags & 8u) ? 1u : 0u; // s4
    uint32_t indices = T; // t8
    if ((g.ld32(g.ld32(inst + 0xCu)) & 0x100u) == 0)
    {
        std::swap(shiftA, shiftB);
        indices = g.ld32(g.ld32(inst + 0x2Cu));
    }
    // one stream: the batches, the strip state (t5, t2) restarting with each stream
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
    const auto stream = [&](uint32_t X, const auto &batch) { // batch(out, count) writes count vertices
        state = 0;
        stripBase = base0;
        uint32_t block = g.ld32(B + 8u) + (g.ld32(B + X) << 4), left = vertices, out = block;
        while (static_cast<int32_t>(left) > 0)
        {
            uint32_t count;
            if (static_cast<int32_t>(g.ld32(B + 0x18u)) < static_cast<int32_t>(left))
            {
                count = g.ld32(B + X - 8u);
                left -= count - restart;
            }
            else // the last batch
            {
                count = left;
                left = 0;
                block -= static_cast<uint32_t>(static_cast<int16_t>(g.ld16(B + X + 0xCu))) << 4;
                out = block;
            }
            batch(out, count);
            stripBase -= restart;
            block += static_cast<uint32_t>(static_cast<int16_t>(g.ld16(B + X + 8u))) << 4;
            out = block;
        }
    };
    const auto used = [&](uint32_t descOff) {
        const uint32_t d = g.ld32(g.ld32(inst + 4u) + descOff);
        return (d & 1u) != 0 && (d & 8u) == 0;
    };
    const auto copyFloat = [&](uint32_t &out, uint32_t from) {
        ctx->f[0] = g.ldf(from);
        g.stf(out, ctx->f[0]);
        out += 4u;
    };
    if (g.ld32(inst + 0x34u) & 0x10u)
    {
        if (used(0x20u)) // positions
            stream(0x98u, [&](uint32_t &out, uint32_t count) {
                const uint32_t src = g.ld32(geo + 8u);
                for (; count != 0; --count)
                {
                    const uint32_t v = src + vertexIndex(true) * 0xCu;
                    for (uint32_t k = 0; k < 3; ++k)
                        copyFloat(out, v + k * 4u);
                }
            });
        if (g.ld32(inst + 0x34u) & 0x10u && used(0x28u)) // the same, 16 bytes with w = 0
            stream(0xB0u, [&](uint32_t &out, uint32_t count) {
                const uint32_t src = g.ld32(geo + 8u);
                for (; count != 0; --count)
                {
                    const uint32_t v = src + vertexIndex(true) * 0xCu;
                    for (uint32_t k = 0; k < 3; ++k)
                        copyFloat(out, v + k * 4u);
                    g.st32(out, 0);
                    out += 4u;
                }
            });
    }
    if (g.ld32(inst + 0x34u) & 0x180u)
    {
        if (used(0x30u) && (engineFlags() & 0x84u)) // texture coordinates
            stream(0xC8u, [&](uint32_t &out, uint32_t count) {
                const uint32_t src = g.ld32(geo + 0x10u);
                for (; count != 0; --count)
                {
                    const uint32_t v = src + (vertexIndex(true) << 3);
                    copyFloat(out, v);
                    copyFloat(out, v + 4u);
                }
            });
        if (g.ld32(inst + 0x34u) & 0x180u && used(0x38u) && (engineFlags() & 0x84u)) // both sets
        {
            const bool second = (engineFlags() & 0x80u) != 0;
            const uint32_t first = g.ld32(geo + 0x10u), other = second ? g.ld32(geo + 0x14u) : first;
            stream(0xE0u, [&](uint32_t &out, uint32_t count) {
                for (; count != 0; --count)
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
    if (g.ld32(inst + 0x34u) & 0x40u && used(0x40u)) // prelight colours
        stream(0xF8u, [&](uint32_t &out, uint32_t count) {
            const uint32_t src = g.ld32(geo + 0x30u);
            if (engineFlags() & 8u)
                for (; count != 0; --count)
                {
                    g.st32(out, g.ld32(src + (vertexIndex(true) << 2)));
                    out += 4u;
                }
            else
                for (; count != 0; --count)
                {
                    g.st32(out, 0xFF000000u); // opaque black
                    out += 4u;
                }
        });
    if (g.ld32(inst + 0x34u) & 0x20u && used(0x48u)) // packed normals
        stream(0x110u, [&](uint32_t &out, uint32_t count) {
            const uint32_t src = g.ld32(geo + 0xCu);
            const bool indexed = (engineFlags() & 0x10u) != 0;
            const bool three = (g.ld32(g.ld32(inst + 4u) + 0x48u) & 0x2000u) != 0;
            for (; count != 0; --count)
            {
                const uint32_t v = indexed ? src + (vertexIndex(false) << 2) : 0;
                for (uint32_t k = 0; k < (three ? 3u : 4u); ++k)
                {
                    g.st8(out, indexed && k < 3 ? g.ld8(v + k) : 0);
                    out += 1u;
                }
            }
        });
    std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
    std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
    setReg64(ctx, 2, 1);
    retVoid(ctx);
}
