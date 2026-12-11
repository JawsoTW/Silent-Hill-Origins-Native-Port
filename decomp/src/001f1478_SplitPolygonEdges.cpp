// 0x1F1478 SplitPolygonEdges(poly): tidies a polygon after a plane cut. Its edges (+4 count, ids at +0xC) carry a
// side flag at +0xC (1, 2 or -1). Under 3 edges, or no edge flagged 1 or 2: the polygon is unlinked from its owner's
// list (+0x4C owner, list at owner+0x2718, next +0) and pushed on the owner's free list (+0x1D10): -1. Edges flagged 1
// but none 2 or -1: 0. Otherwise each edge whose end (+8) meets neither end of the next edge is turned round (+4 / +8
// swapped); each edge is replaced by its cut twin (+0x14: none -> dropped; a twin whose start differs from the edge's
// start and whose end differs too is turned round as well); the list is compacted. Under 2 edges left: released as
// above (-1), else 0x1F1350(poly) closes the gaps: 0.
// The original keeps everything in registers (no frame but ra); the values it leaves are mirrored.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F1478, SplitPolygonEdges, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const uint64_t poly64 = reg64(ctx, 4);
    const uint32_t poly = static_cast<uint32_t>(poly64);
    Frame f(ctx, 0x10);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0), ra);
    // the registers the original works in, from their values on entry
    uint64_t v0 = reg64(ctx, 2), v1 = reg64(ctx, 3), a0 = poly64, a1 = reg64(ctx, 5), a2 = reg64(ctx, 6),
             a3 = reg64(ctx, 7), t1 = reg64(ctx, 9), t2 = reg64(ctx, 10);
    uint64_t t3 = 0, t4 = 0, t5 = 0; // edges flagged 2, -1, 1
    const auto leave = [&](uint64_t result) {
        setReg64(ctx, 3, v1);
        setReg64(ctx, 4, a0);
        setReg64(ctx, 5, a1);
        setReg64(ctx, 6, a2);
        setReg64(ctx, 7, a3);
        setReg64(ctx, 8, poly64);
        setReg64(ctx, 9, t1);
        setReg64(ctx, 10, t2);
        setReg64(ctx, 11, t3);
        setReg64(ctx, 12, t4);
        setReg64(ctx, 13, t5);
        setReg64(ctx, 2, result);
        setReg64(ctx, 31, ra);
        retVoid(ctx);
    };
    // unlink from the owner's list, push on its free list; -1
    const auto release = [&]() {
        const uint32_t owner = g.ld32(poly + 0x4Cu);
        const uint32_t head = g.ld32(owner + 0x2718u);
        if (head == poly)
            g.st32(owner + 0x2718u, g.ld32(poly));
        else
        {
            uint32_t p = head;
            while (g.ld32(p) != poly)
                p = g.ld32(p);
            g.st32(p, g.ld32(poly));
        }
        const uint32_t own = g.ld32(poly + 0x4Cu);
        const uint32_t freeHead = g.ld32(own + 0x1D10u);
        g.st32(poly, freeHead);
        g.st32(own + 0x1D10u, poly);
        v1 = sx(freeHead);
        a0 = sx(own);
        leave(~0ull);
    };
    const uint32_t list = poly + 0xCu;
    // count the side flags
    int64_t n = static_cast<int64_t>(sx(g.ld32(poly + 4u)));
    if (n > 0)
    {
        t2 = static_cast<uint64_t>(n);
        t1 = sx(list);
        do
        {
            const uint64_t flag = sx(g.ld32(g.ld32(static_cast<uint32_t>(t1)) + 0xCu));
            a1 = sx(static_cast<uint32_t>(t3) + 1u);
            a2 = sx(static_cast<uint32_t>(t4) + 1u);
            a3 = sx(static_cast<uint32_t>(t5) + 1u);
            t1 = sx(static_cast<uint32_t>(t1) + 4u);
            t2 = sx(static_cast<uint32_t>(t2) - 1u);
            a0 = flag ^ 1u;
            v1 = flag ^ 2u;
            v0 = ~flag;
            if (v1 == 0)
                t3 = a1;
            if (v0 == 0)
                t4 = a2;
            if (a0 == 0)
                t5 = a3;
        } while (t2 != 0);
    }
    const int32_t count = static_cast<int32_t>(g.ld32(poly + 4u));
    v1 = sx(static_cast<uint32_t>(count));
    if (count < 3 || (t5 == 0 && t3 == 0))
    {
        release();
        return;
    }
    if (t5 != 0 && t4 == 0 && t3 == 0)
    {
        leave(0);
        return;
    }
    // turn round each edge that does not meet the next one
    a1 = v1;
    if (count > 0)
    {
        a0 = 0;
        t1 = sx(list);
        do
        {
            const uint32_t i = static_cast<uint32_t>(a0), next = i + 1u;
            const uint32_t j = static_cast<uint32_t>(static_cast<int32_t>(next) % static_cast<int32_t>(a1));
            a0 = sx(list + i * 4u);
            a3 = sx(next);
            const uint32_t edge = g.ld32(static_cast<uint32_t>(a0));
            const uint32_t end = g.ld32(edge + 8u);
            a1 = sx(edge);
            a2 = sx(end);
            const uint32_t nextEdge = g.ld32(list + j * 4u);
            v1 = sx(nextEdge);
            v0 = sx(g.ld32(nextEdge + 4u));
            if (end != static_cast<uint32_t>(v0))
            {
                v0 = sx(g.ld32(nextEdge + 8u));
                if (end != static_cast<uint32_t>(v0))
                {
                    v0 = sx(g.ld32(edge + 4u));
                    g.st32(edge + 8u, static_cast<uint32_t>(v0));
                    v1 = sx(g.ld32(static_cast<uint32_t>(a0)));
                    g.st32(static_cast<uint32_t>(v1) + 4u, end);
                }
            }
            a1 = sx(g.ld32(poly + 4u));
            a0 = a3;
            v0 = static_cast<int32_t>(a0) < static_cast<int32_t>(a1) ? 1u : 0u;
            v1 = a1;
        } while (v0 != 0);
    }
    // each edge becomes its cut twin (+0x14), or is dropped
    t2 = 0;
    if (static_cast<int64_t>(v1) > 0)
    {
        a3 = sx(list);
        do
        {
            a0 = sx(g.ld32(static_cast<uint32_t>(a3)));
            const uint32_t edge = static_cast<uint32_t>(a0);
            v1 = sx(g.ld32(edge + 0x14u));
            const uint32_t twin = static_cast<uint32_t>(v1);
            v0 = 0;
            if (v1 != 0)
            {
                if (v1 == a0)
                    v0 = a0;
                else
                {
                    v0 = sx(g.ld32(edge + 4u));
                    a2 = sx(g.ld32(twin + 4u));
                    if (v0 == a2)
                        v0 = v1;
                    else
                    {
                        v0 = sx(g.ld32(edge + 8u));
                        a1 = sx(g.ld32(twin + 8u));
                        if (v0 == a1)
                            v0 = v1;
                        else
                        {
                            g.st32(twin + 4u, static_cast<uint32_t>(a1));
                            g.st32(g.ld32(edge + 0x14u) + 8u, static_cast<uint32_t>(a2));
                            v0 = sx(g.ld32(edge + 0x14u));
                        }
                    }
                }
            }
            g.st32(static_cast<uint32_t>(a3), static_cast<uint32_t>(v0));
            t2 = sx(static_cast<uint32_t>(t2) + 1u);
            v0 = static_cast<int32_t>(t2) < static_cast<int32_t>(g.ld32(poly + 4u)) ? 1u : 0u;
            a3 = sx(static_cast<uint32_t>(a3) + 4u);
        } while (v0 != 0);
    }
    // compact the list (drop the zeros)
    a3 = 0;
    a1 = 0;
    if (static_cast<int32_t>(g.ld32(poly + 4u)) > 0)
    {
        a2 = sx(list);
        t1 = a2;
        do
        {
            a0 = sx(g.ld32(static_cast<uint32_t>(a2)));
            g.st32(list + static_cast<uint32_t>(a1) * 4u, static_cast<uint32_t>(a0));
            v1 = sx(static_cast<uint32_t>(a1) + 1u);
            a3 = sx(static_cast<uint32_t>(a3) + 1u);
            if (a0 != 0)
                a1 = v1;
            a2 = sx(static_cast<uint32_t>(a2) + 4u);
        } while (static_cast<int32_t>(a3) < static_cast<int32_t>(g.ld32(poly + 4u)));
    }
    g.st32(poly + 4u, static_cast<uint32_t>(a1));
    if (static_cast<int64_t>(a1) < 2)
    {
        release();
        return;
    }
    // the callee sees what the loops left in the registers
    setReg64(ctx, 2, static_cast<int64_t>(a1) < 2 ? 1u : 0u);
    setReg64(ctx, 3, v1);
    setReg64(ctx, 5, a1);
    setReg64(ctx, 6, a2);
    setReg64(ctx, 7, a3);
    setReg64(ctx, 8, poly64);
    setReg64(ctx, 9, t1);
    setReg64(ctx, 10, t2);
    setReg64(ctx, 11, t3);
    setReg64(ctx, 12, t4);
    setReg64(ctx, 13, t5);
    setReg64(ctx, 4, poly64);
    call(rdram, ctx, runtime, 0x1F1350u);
    setReg64(ctx, 31, ra);
    ret(ctx, 0);
}
