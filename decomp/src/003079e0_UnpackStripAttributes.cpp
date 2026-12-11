// 0x3079E0 UnpackStripAttributes (job): copies the strip's vertices (0x24 bytes each, from the mesh +0xC) into the packet rows of the
// unpack plan at [[job +0x30]] + 0x18: positions (12 bytes, when job +0x34 has 0x10 and the mesh flags 8), texture coordinates (+0x1C,
// 8 bytes; 0x80 and 1) and colours (+0xC, a word; 0x40 and 0x10); each pass walks the strips in rows (row start +0x98/+0xC8/+0xF8, a
// row holds the +0x90/+0xC0/+0xF0 count while more than the +0x18 limit is left, else the rest moved back by the +0xA4/+0xD4/+0x104
// step; next row +0xA0/+0xD0/+0x100), picking each vertex through the index list (job +0x2C, or the built-in table at 0x6B0B08 with
// flag 0x100) with the triangle-order bytes at 0x6B0B08 (a list or, with flag 2, strips); returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x3079E0, UnpackStripAttributes, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t job = arg(ctx, 0);
    const uint32_t mesh = g.ld32(job + 8);
    const uint32_t plan = g.ld32(g.ld32(job + 0x30)) + 0x18;
    const uint32_t flags = g.ld32(g.ld32(job + 0xC));
    const int32_t total = static_cast<int32_t>(g.ld32(plan + 0xC));
    const uint32_t kOrder = 0x6B0B08u;
    // the triangle-order table: a shift pattern, the first index, and three byte lists
    uint32_t pattern, first, shiftA, shiftB, advance;
    if (flags & 2)
    {
        pattern = g.ld8(kOrder + 7);
        first = g.ld8(kOrder + 8);
        shiftA = kOrder + 9;
        shiftB = kOrder + 0xC;
        advance = kOrder + 0xF;
    }
    else
    {
        pattern = g.ld8(kOrder + 2);
        first = g.ld8(kOrder + 3);
        shiftA = kOrder + 4;
        shiftB = kOrder + 5;
        advance = kOrder + 6;
    }
    const uint32_t overlap = (flags & 1) ? 2u : (flags & 8) ? 1u : 0u; // vertices shared between rows
    uint32_t indices = kOrder;
    if (!(g.ld32(g.ld32(job + 0xC)) & 0x100))
    {
        const uint32_t t = shiftA;
        shiftA = shiftB;
        shiftB = t;
        indices = g.ld32(g.ld32(job + 0x2C));
    }

    uint32_t lastFloat = 0;
    bool anyFloat = false;
    // one pass: rows of the plan (start +rowAt, count +countAt, back step +backAt, next step +stepAt), each vertex copied by copy()
    const auto pass = [&](uint32_t rowAt, uint32_t countAt, uint32_t backAt, uint32_t stepAt, uint32_t base, auto copy) {
        uint32_t at = first, phase = 0;
        uint32_t row = g.ld32(plan + 8) + (g.ld32(plan + rowAt) << 4);
        int32_t left = total;
        while (left > 0)
        {
            uint32_t cursor = row;
            uint32_t n;
            if (static_cast<int32_t>(g.ld32(plan + 0x18)) < left)
            {
                n = g.ld32(plan + countAt);
                left -= static_cast<int32_t>(n - overlap);
            }
            else
            {
                n = static_cast<uint32_t>(left);
                left = 0;
                row -= static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(plan + backAt)))) << 4;
                cursor = row;
            }
            for (; n != 0; n--)
            {
                const uint32_t hi = at << (g.ld8(shiftA + phase) & 31), lo = at << (g.ld8(shiftB + phase) & 31);
                const uint32_t index = (g.ld16(indices + (hi << 1)) + lo) & 0xFFFF;
                cursor = copy(base + index * 0x24, cursor);
                at += g.ld8(advance + phase);
                phase = (pattern >> (phase * 2 & 31)) & 3;
            }
            at -= overlap;
            row += static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(plan + stepAt)))) << 4;
        }
    };
    const uint32_t what = g.ld32(job + 0x34), has = g.ld32(mesh);
    if ((what & 0x10) && (has & 8))
        pass(0x98, 0x90, 0xA4, 0xA0, g.ld32(mesh + 0xC), [&](uint32_t v, uint32_t to) {
            for (uint32_t k = 0; k < 12; k += 4)
                g.st32(to + k, g.ld32(v + k));
            lastFloat = g.ld32(v + 8);
            anyFloat = true;
            return to + 12;
        });
    if ((what & 0x80) && (has & 1))
        pass(0xC8, 0xC0, 0xD4, 0xD0, g.ld32(mesh + 0xC), [&](uint32_t v, uint32_t to) {
            g.st32(to, g.ld32(v + 0x1C));
            g.st32(to + 4, g.ld32(v + 0x20));
            lastFloat = g.ld32(v + 0x20);
            anyFloat = true;
            return to + 8;
        });
    if ((what & 0x40) && (has & 0x10))
        pass(0xF8, 0xF0, 0x104, 0x100, g.ld32(mesh + 0xC), [&](uint32_t v, uint32_t to) {
            g.st32(to, g.ld32(v + 0xC));
            return to + 4;
        });
    if (anyFloat)
        std::memcpy(&ctx->f[0], &lastFloat, 4); // f0 is left holding the last coordinate copied
    ret(ctx, 1);
}
