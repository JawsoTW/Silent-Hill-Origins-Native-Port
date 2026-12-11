// 0x1F1C98 CutByPlane(mesh, plane): cuts a mesh's polygons by a plane and rebuilds the cap polygons from the cut
// edges. mesh+0x2720 == 0: -1. Counts calls in 0x33E964, then 0x1F1A90(mesh, plane): 1 -> 0; -1 -> every polygon
// on mesh+0x2718 (next +0, owner +0x4C) goes back to its owner's free list +0x1D10, 0x1F1768(mesh), -2. Otherwise
// each edge on mesh+0x271C is clipped (0x1F11D8(edge, plane)) and each polygon split (0x1F1478(poly, plane); below
// -99 returns -100), 0x1F1768(mesh); edge use counts +0x10 are rebuilt from the polygons' edge lists (+4 count,
// +0xC ids), and the edges used once (their ends +4 / +8 swapped) are chained into new polygons: a polygon comes
// from the free list or the pool at mesh+0x1D14 (0x50 bytes, count mesh+0x2714), is pushed on mesh+0x2718 with
// capacity 0x10, and collects edge ids from 0x1F2558(owner, a, b) (the largest count kept in 0x33E960) until the
// chain closes; closed polygons under 3 edges are released (a polygon still open at the end too). Returns 0.
// 0xC0-byte frame: the once-used edges at +0 (up to 16), ra at +0x40, s6..s0 at +0x50..+0xB0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F1C98, CutByPlane, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mesh = arg(ctx, 0), plane = arg(ctx, 1);
    Frame f(ctx, 0xC0);
    const uint32_t sp = f.at(0);
    uint64_t s[14];
    std::memcpy(s, &ctx->r[16], sizeof s);
    for (int i = 0; i < 7; ++i)
    {
        g.st64(f.at(0xB0u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0xB8u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x40u), reg64(ctx, 31));
    const auto finish = [&](uint32_t v0) {
        std::memcpy(&ctx->r[16], s, sizeof s);
        setReg64(ctx, 31, g.ldu64(f.at(0x40u)));
        ret(ctx, v0);
    };
    // unlink a polygon from its owner's list and push it on the owner's free list; true when it was not the head
    const auto release = [&](uint32_t poly) {
        const uint32_t owner = g.ld32(poly + 0x4Cu);
        const uint32_t head = g.ld32(owner + 0x2718u);
        bool walked = false;
        if (head == poly)
            g.st32(owner + 0x2718u, g.ld32(poly));
        else
        {
            uint32_t p = head;
            while (g.ld32(p) != poly)
                p = g.ld32(p);
            g.st32(p, g.ld32(poly));
            walked = true;
        }
        g.st32(poly, g.ld32(g.ld32(poly + 0x4Cu) + 0x1D10u));
        g.st32(g.ld32(poly + 0x4Cu) + 0x1D10u, poly);
        return walked;
    };
    if (g.ld32(mesh + 0x2720u) == 0)
    {
        finish(0xFFFFFFFFu);
        return;
    }
    g.st32(0x33E964u, g.ld32(0x33E964u) + 1u);
    call(rdram, ctx, runtime, 0x1F1A90u, {mesh, plane});
    const int32_t split = static_cast<int32_t>(static_cast<uint32_t>(reg64(ctx, 2)));
    if (split == 1)
    {
        finish(0);
        return;
    }
    if (split == -1)
    {
        while (g.ld32(mesh + 0x2718u) != 0)
        {
            const uint32_t poly = g.ld32(mesh + 0x2718u);
            const uint32_t next = g.ld32(poly);
            if (release(poly))
                setReg(ctx, 5, next);
        }
        call(rdram, ctx, runtime, 0x1F1768u, {mesh});
        finish(0xFFFFFFFEu);
        return;
    }
    for (uint32_t e = g.ld32(mesh + 0x271Cu); e != 0; e = g.ld32(e))
        call(rdram, ctx, runtime, 0x1F11D8u, {e, plane});
    for (uint32_t poly = g.ld32(mesh + 0x2718u); poly != 0;)
    {
        const uint32_t next = g.ld32(poly);
        call(rdram, ctx, runtime, 0x1F1478u, {poly, plane});
        if (static_cast<int32_t>(static_cast<uint32_t>(reg64(ctx, 2))) < -0x63)
        {
            finish(0xFFFFFF9Cu);
            return;
        }
        poly = next;
    }
    call(rdram, ctx, runtime, 0x1F1768u, {mesh});
    for (uint32_t e = g.ld32(mesh + 0x271Cu); e != 0; e = g.ld32(e))
        g.st32(e + 0x10u, 0);
    for (uint32_t poly = g.ld32(mesh + 0x2718u); poly != 0; poly = g.ld32(poly))
        for (int32_t k = 0; k < static_cast<int32_t>(g.ld32(poly + 4u)); ++k)
        {
            const uint32_t e = g.ld32(poly + 0xCu + static_cast<uint32_t>(k) * 4u);
            g.st32(e + 0x10u, g.ld32(e + 0x10u) + 1u);
        }
    int32_t once = 0;
    for (uint32_t e = g.ld32(mesh + 0x271Cu); e != 0; e = g.ld32(e))
        if (g.ld32(e + 0x10u) == 1u)
            ++once;
    if (once == 0)
    {
        finish(0);
        return;
    }
    once = 0;
    for (uint32_t e = g.ld32(mesh + 0x271Cu); e != 0; e = g.ld32(e))
        if (g.ld32(e + 0x10u) == 1u)
        {
            g.st32(sp + static_cast<uint32_t>(once) * 4u, e);
            ++once;
            const uint32_t a = g.ld32(e + 4u), b = g.ld32(e + 8u);
            g.st32(e + 8u, a);
            g.st32(e + 4u, b);
        }

    uint32_t poly = 0, start = 0, end = 0;
    const auto addEdge = [&](uint32_t a, uint32_t b) {
        setReg(ctx, 7, end);
        call(rdram, ctx, runtime, 0x1F2558u, {g.ld32(poly + 0x4Cu), a, b});
        const uint32_t id = static_cast<uint32_t>(reg64(ctx, 2));
        const uint32_t n = g.ld32(poly + 4u);
        if (static_cast<int32_t>(g.ld32(0x33E960u)) < static_cast<int32_t>(n))
            g.st32(0x33E960u, n);
        const uint32_t list = poly + 0xCu;
        g.st32(list + (g.ld32(poly + 4u) << 2), id);
        uint32_t at = 0;
        for (uint32_t p = list; g.ld32(p) != id; p += 4u)
            ++at;
        if (at == g.ld32(poly + 4u))
            g.st32(poly + 4u, at + 1u);
    };
    bool changed;
    do
    {
        changed = false;
        for (int32_t i = 0; i < once; ++i)
        {
            const uint32_t slot = sp + static_cast<uint32_t>(i) * 4u;
            const uint32_t e = g.ld32(slot);
            if (e == 0)
                continue;
            if (poly == 0)
            {
                uint32_t fresh = g.ld32(mesh + 0x1D10u);
                if (fresh != 0)
                    g.st32(mesh + 0x1D10u, g.ld32(fresh));
                else
                {
                    const uint32_t used = g.ld32(mesh + 0x2714u);
                    fresh = mesh + used * 0x50u + 0x1D14u;
                    g.st32(mesh + 0x2714u, used + 1u);
                }
                g.st32(fresh + 0x4Cu, mesh);
                g.st32(fresh, g.ld32(mesh + 0x2718u));
                g.st32(mesh + 0x2718u, fresh);
                g.st32(fresh + 8u, 0x10u);
                g.st32(fresh + 4u, 0);
                poly = fresh;
                if (g.ld32(e + 4u) != g.ld32(e + 8u))
                    addEdge(g.ld32(e + 4u), g.ld32(e + 8u));
                g.st32(slot, 0);
                changed = true;
                end = g.ld32(e + 8u);
                start = g.ld32(e + 4u);
                continue;
            }
            const uint32_t a = g.ld32(e + 4u);
            if (a == end)
            {
                if (end != g.ld32(e + 8u))
                    addEdge(end, g.ld32(e + 8u));
                g.st32(slot, 0);
                changed = true;
                end = g.ld32(e + 8u);
            }
            else if (g.ld32(e + 8u) == end)
            {
                addEdge(a, end);
                g.st32(slot, 0);
                changed = true;
                end = g.ld32(e + 4u);
            }
            // the closing test runs after every step on an open polygon, joined or not
            if (end != start)
                continue;
            changed = true;
            if (static_cast<int32_t>(g.ld32(poly + 4u)) >= 3)
            {
                poly = 0;
                continue;
            }
            release(poly); // the polygon pointer is kept, as the original does
        }
    } while (changed);
    if (poly != 0)
        release(poly);
    finish(0);
}
