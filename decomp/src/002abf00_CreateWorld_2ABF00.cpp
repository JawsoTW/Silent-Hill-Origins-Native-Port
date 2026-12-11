// 0x2ABF00 CreateWorld_2ABF00(arena, desc, gridArg, user, f12 scale): carves a collision world out of the arena
// (its bump pointer at arena +8) and returns it. desc: +8 body count, +0xC pair count, +0x10 a value kept at
// world +0x48, +0x14 / +0x18 counts of 0x2C- and 0x9C-byte objects, +0x1C a list size.
// The world (16-aligned, 0x93 bytes rounded up to 16): +0 the cell grid (CreateCellGrid_2B6850), +4 bit-set words
// ((bodies + 31) / 32), +8 user, +0xC scale, +0x10 LayoutTables_2ABC88(arena, desc +0x14), +0x54
// BuildIndexList_2B80A0(arena, bodies, desc +0x1C); five bit sets (+0x58, +0x5C, +0x64, +0x60, +0x68, cleared),
// two more (+0x70, +0x74); the 0x2C-byte objects (+0x24, cleared, +4 of each its index) with a stack of free
// pointers (+0x28, last object first; +0x2C / +0x30 the count); the same for the 0x9C-byte ones (+0x34 / +0x38,
// count +0x3C / +0x40; all 0 when there are none); for pairs: a bit set (+0x6C, cleared) and a linked free list of
// 2 * pairs - 1 eight-byte nodes (+0x18, next at +4, the last one's 0; +0x1C its head), +0x20 a body table
// (cleared), +0x14 the pair count (0 tables when there are none); +0x44 bodies, +0x48 desc +0x10, +0x4C 0, +0x50
// a cleared body table, +0x78 / +0x80 two more (halfword) tables.
// The compiler unrolled the fill loops four times; they are written the same way so that the registers they leave
// for the next call (the kit hashes those) come out the same.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x2ABF00, CreateWorld_2ABF00, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    enum { V0 = 2, V1 = 3, A0 = 4, A1 = 5, A2 = 6, A3 = 7, T0 = 8, T1 = 9, T2 = 10 };
    const auto R = [&](int r, uint32_t v) { setReg(ctx, r, v); };
    const auto rr = [&](int r) { return reg(ctx, r); };
    const uint32_t arena = arg(ctx, 0), desc = arg(ctx, 1), gridArg = arg(ctx, 2), user = arg(ctx, 3);
    const float scale = ctx->f[12];
    const Frame frame(ctx, 0x60);
    const auto top = [&] { return g.ld32(arena + 8u); };
    const auto setTop = [&](uint32_t v) { g.st32(arena + 8u, v); };
    const auto memset0 = [&](uint32_t at, uint32_t bytes) { // MemSet2B4A40(at, 0, bytes)
        R(A0, at);
        R(A1, 0u);
        R(A2, bytes);
        call(rdram, ctx, runtime, 0x2B4A40u, {});
    };
    const auto mult = [&](uint32_t a, uint32_t b) { // mult: lo / hi, the low word returned
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };

    // the world header
    R(A0, 0xFFFFFFF0u);
    const uint32_t world = (top() + 0xFu) & 0xFFFFFFF0u;
    const uint32_t words = (g.ld32(desc + 8u) + 0x1Fu) >> 5;
    R(V1, words);
    g.st32(world + 4u, words);
    g.st32(world + 8u, user);
    g.stf(world + 0xCu, scale);
    R(V0, (world + 0x93u) & 0xFFFFFFF0u);
    setTop((world + 0x93u) & 0xFFFFFFF0u);
    call(rdram, ctx, runtime, 0x2ABC88u, {arena, g.ld32(desc + 0x14u)}); // LayoutTables
    g.st32(world + 0x10u, rr(V0));
    call(rdram, ctx, runtime, 0x2B80A0u, {arena, g.ld32(desc + 8u), g.ld32(desc + 0x1Cu)}); // BuildIndexList
    const uint32_t list = rr(V0);
    g.st32(world + 0x54u, list);
    // PS2RECOMP-QUIRK: mul.s goes through the PS2 float helper
    ctx->f[12] = mul_s(scale, g.ldf(rr(28) - 0x7F08u));
    call(rdram, ctx, runtime, 0x2B6850u, {arena, list, g.ld32(desc + 8u), gridArg}); // CreateCellGrid
    const uint32_t grid = rr(V0);

    // five bit sets, each cleared
    const uint32_t sets = top();
    R(V1, sets);
    g.st32(world, grid);
    g.st32(world + 0x58u, sets);
    memset0(sets, g.ld32(world + 4u) << 2);
    static const uint32_t setFields[4] = {0x5Cu, 0x64u, 0x60u, 0x68u};
    for (uint32_t field : setFields)
    {
        const uint32_t bytes = g.ld32(world + 4u) << 2;
        const uint32_t at = top() + bytes;
        R(V0, at);
        setTop(at);
        g.st32(world + field, at);
        memset0(at, bytes);
    }
    {
        // and once more word by word
        const uint32_t n = g.ld32(world + 4u);
        R(A0, n);
        R(A3, 0u);
        R(V1, n << 2);
        R(V0, top() + (n << 2));
        setTop(top() + (n << 2));
        if (n != 0u)
        {
            uint32_t p0 = g.ld32(world + 0x58u), p1 = g.ld32(world + 0x5Cu), p2 = g.ld32(world + 0x64u);
            uint32_t p3 = g.ld32(world + 0x60u), p4 = g.ld32(world + 0x68u);
            uint32_t i = 0;
            do
            {
                g.st32(p0, 0u);
                ++i;
                g.st32(p1, 0u);
                p0 += 4u;
                g.st32(p2, 0u);
                p1 += 4u;
                g.st32(p3, 0u);
                p2 += 4u;
                g.st32(p4, 0u);
                p3 += 4u;
                R(V0, i < g.ld32(world + 4u) ? 1u : 0u);
                p4 += 4u;
            } while (i < g.ld32(world + 4u));
            R(T0, p0);
            R(A2, p1);
            R(A1, p2);
            R(A0, p3);
            R(V1, p4);
            R(A3, i);
        }
    }

    // a stack of pointers to `count` objects of `size` bytes at [world + objects], last object first, written at
    // `table` (the compiler's four-times unrolled loop, with its registers)
    const auto fillFreeStack = [&](uint32_t objects, uint32_t size, uint32_t count, uint32_t table, uint32_t totalSize) {
        R(T2, count);
        R(T0, totalSize);
        R(A0, count & 3u);
        uint32_t made = 0, off = 0, out = table;
        uint32_t v = 0;
        const auto entry = [&](uint32_t extra) { return g.ld32(world + objects) + totalSize - off - size - extra; };
        int start; // where the unrolled loop is entered
        if (static_cast<int32_t>(count) <= 0)
            start = 3;
        else if ((count & 3u) == 0u)
            start = 5;
        else if ((count & 3u) < 2u)
            start = 4;
        else if ((count & 3u) < 3u)
            start = 2;
        else
            start = 1;
        if (start == 1)
        {
            out = table + 4u;
            off = size;
            made = 1;
            g.st32(table, g.ld32(world + objects) + totalSize - size);
        }
        if (start <= 2)
        {
            ++made;
            v = entry(0);
            off += size;
            g.st32(out, v);
            out += 4u;
        }
        if (start <= 4)
        {
            ++made;
            v = entry(0);
            off += size;
            g.st32(out, v);
            out += 4u;
            if (!(made < count))
            {
                R(V0, v);
                R(T1, 0u);
                R(A1, out);
                R(A2, off);
                R(A3, made);
                return;
            }
        }
        for (;;)
        {
            const uint32_t at = out;
            R(A0, at);
            made += 4u;
            const bool more = made < count;
            R(V1, entry(0));
            g.st32(at, entry(0));
            g.st32(at + 4u, entry(size));
            g.st32(at + 8u, entry(2u * size));
            const uint32_t last = entry(3u * size);
            R(V1, entry(2u * size));
            R(V0, last);
            off += 4u * size;
            g.st32(at + 12u, last);
            out = at + 16u;
            if (!more)
            {
                R(A0, out);
                R(T1, 0u);
                R(A1, out);
                R(A2, off);
                R(A3, made);
                return;
            }
        }
    };

    // the 0x2C-byte objects, cleared, with their free stack and indices
    const uint32_t count1 = g.ld32(desc + 0x14u);
    {
        const uint32_t n = g.ld32(world + 4u);
        R(A1, 0u);
        const uint32_t set6 = top(), set7 = set6 + (n << 2), objects = set7 + (n << 2);
        R(V1, set7);
        g.st32(world + 0x70u, set6);
        g.st32(world + 0x74u, set7);
        setTop(objects);
        const uint32_t bytes = mult(count1, 0x2Cu);
        R(V0, objects);
        g.st32(world + 0x24u, objects);
        R(A0, objects);
        R(A2, bytes);
        call(rdram, ctx, runtime, 0x2B4A40u, {});
    }
    {
        const uint32_t n = g.ld32(desc + 0x14u);
        R(A0, n);
        R(A3, 0u);
        const uint32_t total = mult(n, 0x2Cu);
        R(A1, total);
        const uint32_t table = top() + total;
        R(V1, table);
        R(V0, table + (n << 2));
        g.st32(world + 0x28u, table);
        setTop(table + (n << 2));
        if (n != 0u)
            fillFreeStack(0x24u, 0x2Cu, n, table, total);
    }
    g.st32(world + 0x2Cu, g.ld32(desc + 0x14u));
    g.st32(world + 0x30u, g.ld32(desc + 0x14u));
    R(A3, 0u);
    if (g.ld32(desc + 0x14u) != 0u)
    {
        uint32_t at = g.ld32(world + 0x24u) + 4u, i = 0;
        do
        {
            g.st32(at, i);
            ++i;
            R(V0, i < g.ld32(desc + 0x14u) ? 1u : 0u);
            at += 0x2Cu;
        } while (i < g.ld32(desc + 0x14u));
        R(V1, at);
        R(A3, i);
    }

    // the 0x9C-byte objects, the same way
    const uint32_t count2 = g.ld32(desc + 0x18u);
    R(A2, count2);
    if (count2 != 0u)
    {
        const uint32_t objects = top();
        const uint32_t bytes = mult(count2, 0x9Cu);
        R(V0, objects);
        g.st32(world + 0x34u, objects);
        memset0(objects, bytes);
        const uint32_t n = g.ld32(desc + 0x18u);
        R(A0, n);
        R(A3, 0u);
        const uint32_t total = mult(n, 0x9Cu);
        R(A1, total);
        const uint32_t table = top() + total;
        R(V1, table);
        R(V0, table + (n << 2));
        g.st32(world + 0x38u, table);
        setTop(table + (n << 2));
        if (n != 0u)
            fillFreeStack(0x34u, 0x9Cu, n, table, total);
        R(V0, g.ld32(desc + 0x18u));
        g.st32(world + 0x3Cu, g.ld32(desc + 0x18u));
        R(V1, g.ld32(desc + 0x18u));
        g.st32(world + 0x40u, g.ld32(desc + 0x18u));
    }
    else
    {
        g.st32(world + 0x40u, 0u);
        g.st32(world + 0x3Cu, 0u);
        g.st32(world + 0x34u, 0u);
        g.st32(world + 0x38u, 0u);
    }

    // pairs: a bit set and a linked free list of 2 * pairs - 1 nodes
    const uint32_t pairs = g.ld32(desc + 0xCu);
    R(V0, pairs);
    g.st32(world + 0x14u, pairs);
    if (pairs != 0u)
    {
        const uint32_t bits = top();
        const uint32_t pairWords = (g.ld32(desc + 0xCu) + 0x1Fu) >> 5;
        R(A1, 0u);
        R(V1, bits);
        R(V0, g.ld32(desc + 0xCu) + 0x1Fu);
        R(A3, pairWords);
        g.st32(world + 0x6Cu, bits);
        R(A0, bits);
        R(A2, pairWords << 2);
        call(rdram, ctx, runtime, 0x2B4A40u, {});
        const uint32_t nodes = top() + (pairWords << 2);
        R(A0, nodes);
        R(A3, 0u);
        const uint32_t n = g.ld32(desc + 0xCu);
        g.st32(world + 0x18u, nodes);
        R(V1, nodes + (n << 4));
        const uint32_t links = (n << 1) - 1u;
        R(V0, links);
        setTop(nodes + (n << 4));
        uint32_t linked = 0;
        if (links != 0u)
        {
            // the unrolled loop: node i's next (+4) = node i + 1
            R(T2, links);
            R(T0, 0u);
            R(V1, links & 3u);
            uint32_t off = 0;
            int start;
            if (static_cast<int32_t>(links) <= 0)
                start = 3;
            else if ((links & 3u) == 0u)
                start = 5;
            else if ((links & 3u) < 2u)
                start = 4;
            else if ((links & 3u) < 3u)
                start = 2;
            else
                start = 1;
            const auto link1 = [&] {
                const uint32_t node = off + g.ld32(world + 0x18u);
                R(V0, node);
                R(V1, node + 8u);
                off += 8u;
                R(T0, off);
                g.st32(node + 4u, node + 8u);
            };
            bool done = false;
            if (start == 1)
            {
                R(V0, nodes + 8u);
                off = 8u;
                R(T0, off);
                g.st32(nodes + 4u, nodes + 8u);
                linked = 1;
            }
            if (start <= 2)
            {
                ++linked;
                link1();
            }
            if (start <= 4)
            {
                ++linked;
                R(T1, linked < links ? 1u : 0u);
                link1();
                done = !(linked < links);
            }
            while (!done)
            {
                R(A0, off + 8u);
                R(A1, off + 0x10u);
                R(A2, off + 0x18u);
                const uint32_t node = off + g.ld32(world + 0x18u);
                linked += 4u;
                off += 0x20u;
                R(T0, off);
                g.st32(node + 4u, node + 8u);
                R(T1, linked < links ? 1u : 0u);
                for (uint32_t k = 1; k < 4u; ++k)
                {
                    const uint32_t base = g.ld32(world + 0x18u);
                    const uint32_t nk = node - g.ld32(world + 0x18u) + 8u * k + base;
                    R(V0, base);
                    R(A0 + static_cast<int>(k) - 1, nk);
                    R(V1, nk + 8u);
                    g.st32(nk + 4u, nk + 8u);
                }
                done = !(linked < links);
            }
        }
        R(A3, linked);
        const uint32_t head = g.ld32(world + 0x18u);
        R(V1, head);
        g.st32((linked << 3) + head + 4u, 0u); // the last node ends the list
        const uint32_t bodies = top();
        g.st32(world + 0x20u, bodies);
        R(V0, head);
        g.st32(world + 0x1Cu, head);
        memset0(bodies, g.ld32(desc + 8u) << 2);
        R(V0, g.ld32(desc + 8u) << 2);
        R(V1, top() + (g.ld32(desc + 8u) << 2));
        setTop(top() + (g.ld32(desc + 8u) << 2));
    }
    else
    {
        g.st32(world + 0x6Cu, 0u);
        g.st32(world + 0x20u, 0u);
        g.st32(world + 0x18u, 0u);
    }

    // the body tables
    const uint32_t table = top();
    g.st32(world + 0x44u, g.ld32(desc + 8u));
    g.st32(world + 0x50u, table);
    g.st32(world + 0x4Cu, 0u);
    g.st32(world + 0x48u, g.ld32(desc + 0x10u));
    memset0(table, g.ld32(desc + 8u) << 2);
    const uint32_t bodies = g.ld32(desc + 8u);
    const uint32_t a = top() + (bodies << 2);
    const uint32_t b = a + (bodies << 1);
    R(A1, bodies << 2);
    R(A0, a);
    R(A2, b);
    R(V1, b + (bodies << 1));
    g.st32(world + 0x78u, a);
    g.st32(world + 0x80u, b);
    setTop(b + (bodies << 1));
    ret(ctx, world);
}
