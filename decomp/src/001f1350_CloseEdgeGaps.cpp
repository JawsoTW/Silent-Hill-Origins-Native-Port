// 0x1F1350 CloseEdgeGaps(poly): walks the polygon's edge ids (+4 count, list at +0xC) as a ring; wherever an edge's
// end (+8) is not the next edge's start (+4), a new edge 0x1F2558(owner +0x4C, end, start) is inserted after it (the
// rest of the list moves up one, the count grows; the new edge's +0xC = 0). Returns how many were inserted.
// 0x50-byte frame: ra at +0, s3..s0 at +0x10..+0x40.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F1350, CloseEdgeGaps, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t poly = arg(ctx, 0);
    Frame f(ctx, 0x50);
    uint64_t s[8];
    std::memcpy(s, &ctx->r[16], sizeof s);
    for (int i = 0; i < 4; ++i)
    {
        g.st64(f.at(0x40u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x48u - 0x10u * i), s[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0), ra);
    setReg(ctx, 17, poly);
    setReg(ctx, 8, 0);
    int32_t count = static_cast<int32_t>(g.ld32(poly + 4u));
    setReg(ctx, 6, static_cast<uint32_t>(count));
    uint32_t added = 0;
    if (count > 0)
    {
        const uint32_t list = poly + 0xCu;
        setReg(ctx, 16, list);
        int32_t i = 0;
        do
        {
            const int32_t next = i + 1;
            const int32_t j = next % count;
            const uint32_t edge = g.ld32(list + static_cast<uint32_t>(i) * 4u);
            const uint32_t end = g.ld32(edge + 8u);
            const uint32_t nextEdge = g.ld32(list + static_cast<uint32_t>(j) * 4u);
            const uint32_t start = g.ld32(nextEdge + 4u);
            setReg(ctx, 18, static_cast<uint32_t>(next));
            setReg(ctx, 9, static_cast<uint32_t>(j));
            setReg(ctx, 10, static_cast<uint32_t>(i) * 4u);
            int32_t top = count - 1;
            if (end != start)
            {
                ++added;
                setReg(ctx, 19, added);
                // make room after i: entries top..i+1 move up one
                uint32_t p = list + static_cast<uint32_t>(top) * 4u;
                bool more = i < top;
                setReg(ctx, 2, more ? 1u : 0u);
                while (more)
                {
                    const uint32_t v = g.ld32(p);
                    --top;
                    more = i < top;
                    g.st32(p + 4u, v);
                    setReg(ctx, 2, v);
                    p -= 4u;
                    setReg(ctx, 4, p);
                }
                setReg(ctx, 3, more ? 1u : 0u);
                const uint32_t jNow = i < j ? static_cast<uint32_t>(j) + 1u : static_cast<uint32_t>(j);
                setReg(ctx, 7, i < j ? 1u : 0u);
                g.st32(poly + 4u, g.ld32(poly + 4u) + 1u);
                const uint32_t a = g.ld32(list + static_cast<uint32_t>(i) * 4u);
                const uint32_t b = g.ld32(list + jNow * 4u);
                setReg(ctx, 3, b);
                setReg(ctx, 2, a);
                setReg(ctx, 6, g.ld32(b + 4u));
                setReg(ctx, 5, g.ld32(a + 8u));
                setReg(ctx, 4, g.ld32(poly + 0x4Cu));
                call(rdram, ctx, runtime, 0x1F2558u);
                const uint32_t made = reg(ctx, 2);
                setReg(ctx, 3, list + static_cast<uint32_t>(next) * 4u);
                g.st32(list + static_cast<uint32_t>(next) * 4u, made);
                g.st32(made + 0xCu, 0);
            }
            else
            {
                setReg(ctx, 2, nextEdge + 0u); // overwritten below
                setReg(ctx, 3, nextEdge);
                setReg(ctx, 4, start);
                setReg(ctx, 5, end);
                setReg(ctx, 7, static_cast<uint32_t>(j));
                setReg(ctx, 6, static_cast<uint32_t>(top));
            }
            count = static_cast<int32_t>(g.ld32(poly + 4u));
            setReg(ctx, 6, static_cast<uint32_t>(count));
            i = next;
            setReg(ctx, 8, static_cast<uint32_t>(i));
            setReg(ctx, 2, static_cast<uint32_t>(i + 1));
        } while (i < count);
    }
    std::memcpy(&ctx->r[16], s, sizeof s);
    setReg64(ctx, 31, ra);
    ret(ctx, added);
}
