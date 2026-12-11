// 0x303D30 SortNodeVisit (sorter, index): the node at index (sorter +0 -> +8, 0x28 bytes each) is moved to the next sorted place (sorter +4):
// unless it is already there the two nodes trade their 32 link words, link arrays (+8), 12-byte records (+0x1C) and then
// their whole 0x28 bytes, and every link (in all sorter +0 -> +4 nodes) to one of them is turned to the other; the place
// counts up; each node linked from it (-1: none) counts one more visit (+0x1C -> +4) and is visited in turn (this
// function) once that reaches its link count (+0); returns 0
#include "decomp_d.h"

PS2X_DECOMP(0x303D30, SortNodeVisit, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xA0);
    const uint32_t sorter = arg(ctx, 0);
    const uint64_t index = reg64(ctx, 5);
    const uint32_t at = g.ld32(sorter + 4);
    auto nodes = [&]() { return g.ld32(g.ld32(sorter) + 8); };
    auto ld64u = [&](uint32_t p) {
        uint64_t v = 0;
        for (int b = 7; b >= 0; --b)
            v = v << 8 | g.ld8(p + b);
        return v;
    };
    auto st64u = [&](uint32_t p, uint64_t v) {
        for (int b = 0; b < 8; ++b)
            g.st8(p + b, static_cast<uint8_t>(v >> (b * 8)));
    };
    if (sext(at) != index)
    {
        const uint32_t offA = at * 0x28, offB = static_cast<uint32_t>(index) * 0x28;
        const uint32_t linksA = g.ld32(nodes() + offA + 8), linksB = g.ld32(nodes() + offB + 8);
        for (uint32_t i = 0; i < 0x20; ++i)
        {
            const uint32_t b = g.ld32(linksB + i * 4), a = g.ld32(linksA + i * 4);
            g.st32(linksA + i * 4, b);
            g.st32(linksB + i * 4, a);
        }
        g.st32(nodes() + offA + 8, linksB);
        g.st32(nodes() + offB + 8, linksA);
        const uint32_t recA = g.ld32(nodes() + offA + 0x1C), recB = g.ld32(nodes() + offB + 0x1C);
        const uint64_t tmpLo = ld64u(recA);
        const uint32_t tmpHi = g.ld32(recA + 8);
        st64u(frame.at(0), tmpLo);
        g.st32(frame.at(8), tmpHi);
        st64u(recA, ld64u(recB));
        g.st32(recA + 8, g.ld32(recB + 8));
        st64u(recB, ld64u(frame.at(0)));
        g.st32(recB + 8, g.ld32(frame.at(8)));
        g.st32(nodes() + offA + 0x1C, recB);
        g.st32(nodes() + offB + 0x1C, recA);
        // the whole 0x28 bytes trade places through the stack
        uint32_t nodeA = nodes() + offA;
        uint64_t save[5];
        for (int i = 0; i < 4; ++i)
            save[i] = ld64u(nodeA + i * 8);
        for (int i = 0; i < 4; ++i)
            st64u(frame.at(0x10 + i * 8), save[i]);
        st64u(frame.at(0x30), ld64u(nodeA + 0x20));
        const uint32_t base = g.ld32(g.ld32(sorter) + 8);
        nodeA = offA + base;
        const uint32_t nodeB0 = offB + base;
        uint64_t copy[4];
        for (int i = 0; i < 4; ++i)
            copy[i] = ld64u(nodeB0 + i * 8);
        for (int i = 0; i < 4; ++i)
            st64u(nodeA + i * 8, copy[i]);
        st64u(nodeA + 0x20, ld64u(nodeB0 + 0x20));
        const uint32_t nodeB = offB + nodes();
        for (int i = 0; i < 4; ++i)
            copy[i] = ld64u(frame.at(0x10 + i * 8));
        for (int i = 0; i < 4; ++i)
            st64u(nodeB + i * 8, copy[i]);
        st64u(nodeB + 0x20, ld64u(frame.at(0x30)));
        // links to either node now name the other
        for (uint32_t n = 0; n < g.ld32(g.ld32(sorter) + 4); ++n)
        {
            const uint32_t node = g.ld32(g.ld32(sorter) + 8) + n * 0x28;
            for (uint32_t k = 0; k < g.ld32(node + 4); ++k)
            {
                const uint32_t linkAt = g.ld32(node + 8) + k * 4;
                const uint64_t link = sext(g.ld32(linkAt));
                if (link == sext(at))
                    g.st32(linkAt, static_cast<uint32_t>(index));
                else if (link == index)
                    g.st32(linkAt, at);
            }
        }
    }
    const uint32_t place = g.ld32(sorter + 4);
    g.st32(sorter + 4, place + 1);
    const uint32_t node = g.ld32(g.ld32(sorter) + 8) + place * 0x28;
    for (uint32_t k = 0; k < g.ld32(node + 4); ++k)
    {
        const uint32_t link = g.ld32(g.ld32(node + 8) + k * 4);
        if (link == 0xFFFFFFFFu)
            continue;
        const uint32_t other = g.ld32(g.ld32(sorter) + 8) + link * 0x28;
        const uint32_t visits = g.ld32(other + 0x1C);
        g.st32(visits + 4, g.ld32(visits + 4) + 1);
        const uint32_t rec = g.ld32(other + 0x1C);
        if (g.ld32(rec) == g.ld32(rec + 4))
            jal(rdram, ctx, runtime, 0x303D30u, {sorter, link});
    }
    ret(ctx, 0);
}
