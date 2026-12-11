// 0x1A6148 ExpandPathPolygon_1A6148(search, node): one step of the polygon path search (the mesh at search +0x14;
// polygons are 0x30 bytes from mesh +8, count at mesh +4; each polygon has three corners at +4/+0x10/+0x1C and
// neighbour indices at +0x28/+0x2A/+0x2C, flags +0x2E: 0x8000 blocked, the low 15 bits a cost). node = {+0 polygon,
// +4 parent node, +8 cost so far, +0x1C the edge it was entered by (-1 at the start), +0x14 closed}.
// For each neighbour polygon (mesh virtual +0x28 count, +0x30 nth) that is not blocked and not the parent's
// polygon: the step length is, from the start node, the distance from the middle of the shared edge to the goal
// (search +0x60), else the distance between the middles of the entry edge and the shared edge; the cost is node's
// cost + step + flags cost * search +0x84. The record for the neighbour (virtual +0x30 of the vtable at search
// +0x50) is updated when it is new or cheaper: edge back (which of the neighbour's three sides leads here), parent,
// cost, estimate (cost + SumParts_1A9368(search +0x2C, polygon, search +0xC)); it is pushed into the open queue
// (search +0x18: virtual +0x20, then marked open) or re-sorted there (virtual +0x28) when already open. Finally node
// is closed (+0x14 = 1); returns 1.
// The game's own quirks are kept: the shared side in node's polygon is found by comparing neighbour indices, and
// when none matches it uses whatever s4 held (the caller's s4 the first time); all vectors go through 12-byte
// stack copies that leave their words in registers, set here the same way.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x1A6148, ExpandPathPolygon_1A6148, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    float *const f = ctx->f;
    const uint32_t search = arg(ctx, 0);
    const uint32_t node = arg(ctx, 1);
    uint32_t side = static_cast<uint32_t>(reg64(ctx, 20)); // s4: kept from one neighbour to the next
    const Frame frame(ctx, 0x1E0);
    const auto sp = [&](uint32_t off) { return frame.at(off); };
    const auto R = [&](int r, uint32_t v) { setReg(ctx, r, v); };
    enum { V0 = 2, V1 = 3, A0 = 4, A1 = 5, A2 = 6, A3 = 7, T0 = 8, T1 = 9, T2 = 10, T3 = 11, T4 = 12 };
    // a 12-byte copy (ldl/ldr + lw, sdl/sdr + sw) whose words are left in registers lo64 and hi32
    const auto copy12 = [&](uint32_t dst, uint32_t src, int lo64, int hi32) {
        const uint64_t xy = g.ldu64(src);
        const uint32_t z = g.ld32(src + 8u);
        setReg64(ctx, lo64, xy);
        setReg(ctx, hi32, z);
        g.stu64(dst, xy);
        g.st32(dst + 8u, z);
    };
    const auto setF = [&](uint32_t at, float v) { g.stf(at, v); };
    const auto mult12 = [&](uint32_t x) { // mult rd, x, 12: rd = lo = low word, hi = high word
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(x)) * 12;
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };
    const auto virtualCall = [&](uint32_t obj, uint32_t slot) { // obj's vtable (at obj +0) function at slot
        const uint32_t vtable = g.ld32(obj);
        const uint32_t fn = g.ld32(vtable + slot + 4u);
        R(V1, vtable);
        R(V0, fn);
        R(A0, obj + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vtable + slot))));
        return call(rdram, ctx, runtime, fn, {});
    };
    const auto next = [](uint32_t corner) { return corner + 1u > 2u ? 0u : corner + 1u; };
    // PS2RECOMP-QUIRK: add.s, sub.s, mul.s, sqrt.s, cvt.s.w and c.le.s go through the PS2 float helpers
    // (the divu by 0x30 below can't divide by zero: the game's break for that is never reached)

    // polygon's index in the mesh (0xFFFF when it is 0, the mesh has no polygons or it is out of range); lo/hi as divu
    const uint32_t mesh = g.ld32(search + 0x14u);
    const auto indexOf = [&](uint32_t polygon, int out) {
        uint32_t index = 0xFFFFu;
        if (polygon != 0u)
        {
            const uint32_t base = g.ld32(mesh + 8u);
            R(V0, polygon - base);
            if (base != 0u)
            {
                const uint32_t offset = polygon - base;
                ctx->lo = sext(offset / 0x30u);
                ctx->hi = sext(offset % 0x30u);
                const uint32_t q = offset / 0x30u;
                // bltz looks at the low word; sltu compares the sign-extended words
                if (static_cast<int32_t>(q) >= 0 && static_cast<uint64_t>(sext(q)) < static_cast<uint64_t>(sext(g.ld32(mesh + 4u))))
                    index = q;
            }
        }
        R(out, index);
        return index;
    };

    R(A1, g.ld32(node));
    const uint32_t count = virtualCall(mesh, 0x28u); // mesh->virtual +0x28(polygon): neighbour count
    g.st32(sp(0x110u), count);
    if (count != 0u)
    {
        const float half = 0.5f;
        g.st32(sp(0x114u), sp(0x30u));
        g.st32(sp(0x118u), search + 0x60u);
        g.st32(sp(0x11Cu), sp(0x90u));
        g.st32(sp(0x120u), sp(0xD0u));
        for (uint32_t i = 0; i < count; ++i)
        {
            const uint32_t mesh2 = g.ld32(search + 0x14u);
            R(A3, mesh2);
            R(A2, i);
            R(A1, g.ld32(node));
            const uint32_t neighbour = virtualCall(mesh2, 0x30u); // mesh->virtual +0x30(polygon, i): nth neighbour
            R(T1, neighbour);
            R(T3, count);
            if (neighbour == 0u)
                continue;
            R(V0, g.ld16(neighbour + 0x2Eu) & 0x8000u);
            if ((g.ld16(neighbour + 0x2Eu) & 0x8000u) != 0u)
                continue; // blocked
            const uint32_t parent = g.ld32(node + 4u);
            R(V0, parent);
            if (parent != 0u)
            {
                R(V0, g.ld32(parent));
                if (g.ld32(parent) == neighbour)
                    continue; // back where we came from
            }
            const uint32_t polygon = g.ld32(node);
            R(V1, polygon);
            g.st32(sp(0u), neighbour);
            g.st32(sp(4u), node);

            // which of the neighbour's sides leads back to node's polygon (+0x28 when neither of the others does)
            const uint32_t here = indexOf(polygon, A1) & 0xFFFFu;
            R(A1, here);
            const uint32_t back1 = g.ld16(neighbour + 0x2Au) ^ here, back2 = g.ld16(neighbour + 0x2Cu) ^ here;
            R(V0, back1);
            R(A0, back2);
            R(A3, 2u);
            setReg64(ctx, V1, ~0ull);
            const uint32_t backSide = back2 == 0u ? 2u : back1 == 0u ? 1u : 0u;
            const uint32_t entryEdge = g.ld32(node + 0x1Cu);
            R(A1, entryEdge);

            if (entryEdge == 0xFFFFFFFFu)
            {
                // from the start: the middle of the shared edge (corners i and the next) to the goal
                const uint32_t corner2 = next(i);
                R(A2, i + 1u);
                R(A0, 2u < i + 1u ? 1u : 0u);
                const uint32_t off1 = mult12(i);
                R(V1, off1);
                R(V0, corner2);
                R(A1, polygon);
                const uint32_t off2 = mult12(corner2);
                R(A0, off2);
                R(V1, off1 + polygon);
                R(V0, off2 + polygon);
                copy12(sp(0x30u), off1 + polygon + 4u, A1, A3);
                copy12(sp(0x40u), off2 + polygon + 4u, T3, V1);
                f[1] = g.ldf(sp(0x30u));
                f[0] = g.ldf(sp(0x40u));
                R(A3, sp(0x30u));
                f[1] = add_s(f[1], f[0]);
                f[2] = g.ldf(sp(0x44u));
                f[3] = g.ldf(sp(0x48u));
                setF(sp(0x60u), f[1]);
                f[0] = add_s(g.ldf(sp(0x34u)), f[2]);
                setF(sp(0x64u), f[0]);
                f[1] = add_s(g.ldf(sp(0x38u)), f[3]);
                setF(sp(0x68u), f[1]);
                copy12(sp(0x50u), sp(0x60u), T0, T2);
                f[1] = mul_s(g.ldf(sp(0x50u)), half);
                f[2] = mul_s(g.ldf(sp(0x54u)), half);
                f[0] = mul_s(g.ldf(sp(0x58u)), half);
                setF(sp(0x60u), f[1]);
                setF(sp(0x64u), f[2]);
                setF(sp(0x68u), f[0]);
                copy12(sp(0x20u), sp(0x60u), V1, A0);
                const uint32_t goal = search + 0x60u;
                f[1] = g.ldf(goal);
                f[0] = g.ldf(sp(0x20u));
                R(T0, goal);
                f[1] = sub_s(f[1], f[0]);
                f[2] = g.ldf(sp(0x24u));
                f[3] = g.ldf(sp(0x28u));
                setF(sp(0x40u), f[1]);
                f[0] = sub_s(g.ldf(goal + 4u), f[2]);
                setF(sp(0x44u), f[0]);
                f[1] = sub_s(g.ldf(goal + 8u), f[3]);
                setF(sp(0x48u), f[1]);
                copy12(sp(0x30u), sp(0x40u), T2, T3);
            }
            else
            {
                // entered by an edge: from the middle of that edge to the middle of the shared one
                R(T4, polygon);
                R(T0, polygon);
                const uint32_t there = indexOf(neighbour, A0);
                const uint32_t edgeOff = mult12(entryEdge);
                R(V0, edgeOff);
                const uint32_t edge2 = next(entryEdge);
                R(V1, 2u);
                const uint32_t mine = there & 0xFFFFu;
                R(A0, mine);
                const uint32_t mine2 = g.ld16(polygon + 0x2Cu) ^ mine;
                R(A1, mine2);
                R(A3, edgeOff + polygon);
                R(V0, 2u < entryEdge + 1u ? 1u : 0u);
                R(A2, edge2);
                const uint32_t mine0 = g.ld16(polygon + 0x28u) ^ mine;
                const uint32_t edge2Off = mult12(edge2);
                R(V0, edge2Off);
                R(V1, mine0);
                if (mine0 == 0u)
                    side = 0u;
                R(A2, edge2Off + polygon);
                const uint32_t mine1 = g.ld16(polygon + 0x2Au) ^ mine;
                R(V0, mine1);
                copy12(sp(0x90u), edgeOff + polygon + 4u, V1, T0);
                R(V1, 1u);
                copy12(sp(0xA0u), edge2Off + polygon + 4u, A0, A3);
                if (mine1 == 0u)
                    side = 1u;
                R(T3, 2u);
                if (mine2 == 0u)
                    side = 2u;
                // the middle of the entry edge, to sp +0x80
                f[1] = g.ldf(sp(0x90u));
                f[0] = g.ldf(sp(0xA0u));
                R(V0, sp(0x90u));
                f[1] = add_s(f[1], f[0]);
                f[2] = g.ldf(sp(0xA4u));
                f[3] = g.ldf(sp(0xA8u));
                setF(sp(0xC0u), f[1]);
                f[0] = add_s(g.ldf(sp(0x94u)), f[2]);
                setF(sp(0xC4u), f[0]);
                f[1] = add_s(g.ldf(sp(0x98u)), f[3]);
                setF(sp(0xC8u), f[1]);
                copy12(sp(0xB0u), sp(0xC0u), V1, A0);
                f[1] = mul_s(g.ldf(sp(0xB0u)), half);
                f[2] = mul_s(g.ldf(sp(0xB4u)), half);
                f[0] = mul_s(g.ldf(sp(0xB8u)), half);
                setF(sp(0xC0u), f[1]);
                setF(sp(0xC4u), f[2]);
                setF(sp(0xC8u), f[0]);
                copy12(sp(0x80u), sp(0xC0u), A3, T0);
                // the middle of the shared edge (corners side and the next), to sp +0x90
                R(A1, 2u);
                const uint32_t sideOff = mult12(side);
                R(V0, sideOff);
                const uint32_t sideNext = static_cast<uint64_t>(sext(side + 1u)) > 2u ? 0u : side + 1u;
                R(A0, sideOff + polygon);
                R(V0, static_cast<uint64_t>(sext(side + 1u)) > 2u ? 1u : 0u);
                R(V1, sideNext);
                copy12(sp(0xD0u), sideOff + polygon + 4u, A1, A2);
                const uint32_t sideNextOff = mult12(sideNext);
                R(V0, sideNextOff);
                R(V1, sideNextOff + polygon);
                copy12(sp(0xE0u), sideNextOff + polygon + 4u, T2, T3);
                f[1] = g.ldf(sp(0xD0u));
                f[0] = g.ldf(sp(0xE0u));
                R(A1, sp(0xD0u));
                f[1] = add_s(f[1], f[0]);
                f[2] = g.ldf(sp(0xE4u));
                f[3] = g.ldf(sp(0xE8u));
                setF(sp(0x100u), f[1]);
                f[0] = add_s(g.ldf(sp(0xD4u)), f[2]);
                setF(sp(0x104u), f[0]);
                f[1] = add_s(g.ldf(sp(0xD8u)), f[3]);
                setF(sp(0x108u), f[1]);
                copy12(sp(0xF0u), sp(0x100u), A2, A3);
                f[1] = mul_s(g.ldf(sp(0xF0u)), half);
                f[2] = mul_s(g.ldf(sp(0xF4u)), half);
                f[0] = mul_s(g.ldf(sp(0xF8u)), half);
                setF(sp(0x100u), f[1]);
                setF(sp(0x104u), f[2]);
                setF(sp(0x108u), f[0]);
                copy12(sp(0x90u), sp(0x100u), T3, V0);
                // their difference, to sp +0x70
                f[1] = g.ldf(sp(0x80u));
                f[3] = g.ldf(sp(0x90u));
                f[2] = g.ldf(sp(0x84u));
                f[1] = sub_s(f[1], f[3]);
                f[4] = g.ldf(sp(0x94u));
                f[0] = g.ldf(sp(0x88u));
                f[3] = g.ldf(sp(0x98u));
                f[2] = sub_s(f[2], f[4]);
                setF(sp(0xA0u), f[1]);
                f[0] = sub_s(f[0], f[3]);
                setF(sp(0xA4u), f[2]);
                setF(sp(0xA8u), f[0]);
                copy12(sp(0x70u), sp(0xA0u), A1, A2);
            }
            // the step length
            const uint32_t step = entryEdge == 0xFFFFFFFFu ? sp(0x30u) : sp(0x70u);
            f[0] = mul_s(g.ldf(step), g.ldf(step));
            f[2] = mul_s(g.ldf(step + 4u), g.ldf(step + 4u));
            f[1] = mul_s(g.ldf(step + 8u), g.ldf(step + 8u));
            f[0] = add_s(f[0], f[2]);
            f[0] = add_s(f[0], f[1]);
            f[4] = sqrt_s(f[0]);

            // the cost through node: node's cost + step + the neighbour's own cost * search +0x84
            const uint32_t own = g.ld16(neighbour + 0x2Eu) & 0x7FFFu;
            R(V0, own);
            R(A1, neighbour);
            R(A2, node);
            f[3] = g.ldf(search + 0x84u);
            f[2] = g.ldf(node + 8u);
            f[0] = cvtsw(static_cast<int32_t>(own));
            f[1] = 0.0f;
            f[0] = mul_s(f[0], f[3]);
            f[4] = add_s(f[4], f[0]);
            f[2] = add_s(f[2], f[4]);
            f[1] = add_s(f[2], f[1]);
            setF(sp(8u), f[2]);
            setF(sp(0xCu), f[1]);
            // search's virtual +0x30 (vtable at search +0x50)(neighbour, node): the neighbour's record
            const uint32_t records = g.ld32(search + 0x50u);
            R(V1, records);
            const uint32_t findFn = g.ld32(records + 0x34u);
            R(V0, findFn);
            R(A0, search + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(records + 0x30u))));
            const uint32_t record = call(rdram, ctx, runtime, findFn, {});
            R(T3, count);
            if (record == 0u)
                continue;
            const bool open = g.ld32(record + 0x10u) != 0u;
            if (open || g.ld32(record + 0x14u) != 0u)
            {
                f[1] = g.ldf(record + 8u);
                f[0] = g.ldf(sp(8u));
                if (le_s(f[1], f[0]))
                    continue; // no cheaper
            }
            g.st32(record + 0x1Cu, backSide);
            g.st32(record + 4u, node);
            f[0] = g.ldf(sp(8u));
            g.stf(record + 8u, f[0]);
            call(rdram, ctx, runtime, 0x1A9368u, {search + 0x2Cu, g.ld32(sp(0u)), g.ld32(search + 0xCu)}); // SumParts
            f[1] = add_s(g.ldf(record + 8u), f[0]);
            g.stf(record + 0xCu, f[1]);
            if (g.ld32(record + 0x14u) != 0u)
                g.st32(record + 0x14u, 0u); // not closed any more
            R(V0, g.ld32(record + 0x10u));
            R(A1, record);
            const uint32_t queue = g.ld32(search + 0x18u);
            R(A2, queue);
            if (g.ld32(record + 0x10u) != 0u)
                virtualCall(queue, 0x28u); // already open: re-sort
            else
            {
                virtualCall(queue, 0x20u); // push
                R(T2, 1u);
                g.st32(record + 0x10u, 1u);
            }
            R(T3, count);
        }
    }
    R(V0, 1u);
    g.st32(node + 0x14u, 1u); // closed
    retVoid(ctx);
}
