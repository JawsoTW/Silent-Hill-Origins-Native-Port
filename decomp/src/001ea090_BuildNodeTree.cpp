// 0x1EA090 BuildNodeTree(model, index, link): builds the runtime tree for node `index` of the model's node table
// (+8; each node: type +0, child list key +8). link = {index, parent link} on the caller's stack (this frame's own is
// at sp+0 / +4), so the chain of indices up to the root can be searched.
// A type-5 node under a parent gets a 0x20-byte record from the allocator (0x24CB50()'s first function):
// {model, parent's index, index, first child +0xC, next +0x10, parent +0x14, count +0x18, table +0x1C} (zeroed).
// For each child index (count 0x1E3B20(key, 1), list 0x1E3B50(key, 1), kept at sp+0x10) the child is built
// recursively; under such a record each built child chain is hooked under it (each one's parent = record, the last
// one's next = the record's first child, first child = chain) and each child that built nothing is counted (s7).
// Otherwise the built children are chained together (+0x10, the newest first), except that a type-4 node whose index
// is already on the link chain is not hooked. Returns the record or the chain head.
// A record with uncounted children gets a table of count*8 bytes (allocated, zeroed by 0x3124F4) of {position,
// child node} for each child of its own node of type 6 or more (up to count entries).
// 0xC0-byte frame: link at +0, the child list at +0x10, ra at +0x20, fp at +0x30, s7..s0 at +0x40..+0xB0.
#include "ps2x_decomp.h"

// The body; the recursion calls it directly, as the game's jal does, with the return address 0x1EA1A8 (saved in the
// child's frame like the original's).
static void buildNodeTree(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t model64 = reg64(ctx, 4), index64 = reg64(ctx, 5), link64 = reg64(ctx, 6);
    const uint32_t model = static_cast<uint32_t>(model64), index = static_cast<uint32_t>(index64);
    const uint32_t link = static_cast<uint32_t>(link64);
    Frame f(ctx, 0xC0);
    const uint32_t sp = f.at(0);
    uint64_t s[18]; // s0-s7, then fp
    std::memcpy(s, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(s + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0xB0u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0xB8u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x30u), s[16]);
    g.st64(f.at(0x38u), s[17]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0x20u), ra);
    const auto finish = [&](uint64_t v0) {
        std::memcpy(&ctx->r[16], s, 16 * sizeof(uint64_t));
        std::memcpy(&ctx->r[30], s + 16, 2 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, v0);
        retVoid(ctx);
    };
    // the s registers the original keeps its state in (a callee sees them; set as it sets them)
    setReg64(ctx, 17, link64);
    setReg(ctx, 18, 0);
    setReg64(ctx, 19, model64);
    setReg64(ctx, 20, index64);
    g.st32(sp, index);
    g.st32(sp + 4u, link);
    setReg(ctx, 4, 5);
    const uint32_t slot = index << 2;
    const uint32_t type = g.ld32(g.ld32(g.ld32(model + 8u) + slot));
    setReg(ctx, 30, type);
    setReg(ctx, 23, 0);
    uint64_t rec64 = 0; // s2: the whole register (a callee's v0)
    uint32_t rec = 0, missing = 0;
    const bool underParent = type == 5u && link64 != 0;
    if (underParent)
    {
        const uint32_t parentIndex = g.ld32(link);
        setReg(ctx, 16, parentIndex);
        call(rdram, ctx, runtime, 0x24CB50u);
        const uint32_t alloc = g.ld32(reg(ctx, 2));
        call(rdram, ctx, runtime, alloc, {0x20u, 0u});
        rec64 = reg64(ctx, 2);
        rec = static_cast<uint32_t>(rec64);
        setReg64(ctx, 18, rec64);
        if (rec64 != 0)
        {
            g.st32(rec + 4u, parentIndex);
            g.st32(rec, model);
            g.st32(rec + 8u, index);
            for (const uint32_t off : {0x14u, 0x10u, 0xCu, 0x1Cu, 0x18u})
                g.st32(rec + off, 0);
        }
    }
    setReg(ctx, 22, slot);
    {
        const uint32_t node = g.ld32(g.ld32(model + 8u) + slot);
        setReg(ctx, 6, node);
        call(rdram, ctx, runtime, 0x1E3B20u, {g.ld32(node + 8u), 1u});
    }
    const int64_t count = static_cast<int64_t>(reg64(ctx, 2));
    setReg64(ctx, 21, static_cast<uint64_t>(count));
    setReg(ctx, 5, 1);
    if (count > 0)
    {
        setReg(ctx, 16, 0);
        call(rdram, ctx, runtime, 0x1E3B50u, {g.ld32(g.ld32(g.ld32(model + 8u) + slot) + 8u), 1u});
        g.st32(sp + 0x10u, reg(ctx, 2));
        int64_t i = 0;
        do
        {
            const uint32_t kids = g.ld32(sp + 0x10u);
            setReg(ctx, 3, kids);
            setReg64(ctx, 4, model64);
            setReg(ctx, 6, sp);
            setReg(ctx, 5, g.ld32(kids + static_cast<uint32_t>(i) * 4u));
            setReg(ctx, 31, 0x1EA1A8u);
            buildNodeTree(rdram, ctx, runtime);
            const uint64_t built64 = reg64(ctx, 2);
            const uint32_t built = static_cast<uint32_t>(built64);
            setReg64(ctx, 5, built64);
            setReg(ctx, 2, 5);
            const int64_t next = static_cast<int32_t>(static_cast<uint32_t>(i) + 1u);
            setReg(ctx, 4, static_cast<uint32_t>(next));
            if (underParent)
            {
                if (built64 == 0)
                    setReg(ctx, 23, ++missing);
                else
                {
                    // hook the built chain under the record
                    uint32_t last = built;
                    setReg(ctx, 3, last);
                    if (g.ld32(built + 0x10u) != 0)
                    {
                        g.st32(built + 0x14u, rec);
                        last = g.ld32(built + 0x10u);
                        while (g.ld32(last + 0x10u) != 0)
                        {
                            g.st32(last + 0x14u, rec);
                            last = g.ld32(last + 0x10u);
                        }
                        setReg(ctx, 3, last);
                    }
                    g.st32(last + 0x14u, rec);
                    const uint32_t first = g.ld32(rec + 0xCu);
                    setReg(ctx, 2, first);
                    g.st32(last + 0x10u, first);
                    g.st32(rec + 0xCu, built);
                }
            }
            else
            {
                const uint32_t node = g.ld32(g.ld32(model + 8u) + slot);
                setReg(ctx, 2, g.ld32(model + 8u) + slot);
                bool hook = true;
                if (g.ld32(node) != 4u)
                    setReg(ctx, 3, 4);
                else if (link64 == 0)
                    setReg(ctx, 3, 0);
                else
                {
                    // a type-4 node whose index is already on the link chain is not hooked
                    uint32_t l = link;
                    for (;;)
                    {
                        if (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(l)))) == index64)
                        {
                            hook = false;
                            break;
                        }
                        l = g.ld32(l + 4u);
                        if (l == 0)
                            break;
                    }
                    setReg(ctx, 3, l);
                }
                if (hook && built64 != 0)
                {
                    g.st32(built + 0x10u, rec);
                    rec64 = built64;
                    rec = built;
                    setReg64(ctx, 18, rec64);
                }
            }
            i = next;
            setReg(ctx, 16, static_cast<uint32_t>(i));
            setReg(ctx, 2, 0);
        } while (i < count);
    }
    if (!underParent || missing == 0)
    {
        if (underParent)
            g.st32(rec + 0x18u, 0);
        finish(rec64);
        return;
    }
    g.st32(rec + 0x18u, missing);
    const uint32_t bytes = missing << 3;
    setReg(ctx, 16, bytes);
    call(rdram, ctx, runtime, 0x24CB50u);
    const uint32_t alloc = g.ld32(reg(ctx, 2));
    setReg(ctx, 19, 0);
    call(rdram, ctx, runtime, alloc, {bytes, 0u});
    const uint64_t table = reg64(ctx, 2);
    setReg(ctx, 17, 0);
    g.st32(rec + 0x1Cu, static_cast<uint32_t>(table));
    setReg64(ctx, 4, table);
    setReg(ctx, 5, 0);
    setReg(ctx, 6, bytes);
    call(rdram, ctx, runtime, 0x3124F4u);
    const uint32_t recModel = g.ld32(rec);
    const uint32_t key = g.ld32(g.ld32(g.ld32(recModel + 8u) + (g.ld32(rec + 8u) << 2)) + 8u);
    setReg(ctx, 20, key);
    call(rdram, ctx, runtime, 0x1E3B20u, {key, 1u});
    const int64_t n = static_cast<int64_t>(reg64(ctx, 2));
    setReg64(ctx, 16, static_cast<uint64_t>(n));
    if (n > 0)
    {
        uint32_t k = 0, used = 0;
        do
        {
            call(rdram, ctx, runtime, 0x1E3B50u, {key, 1u});
            const uint32_t at = (k << 2) + reg(ctx, 2);
            const uint32_t m = g.ld32(rec);
            const uint32_t child = g.ld32(g.ld32(m + 8u) + (g.ld32(at) << 2));
            setReg(ctx, 5, child);
            setReg(ctx, 4, at);
            setReg(ctx, 3, g.ld32(m + 8u) + (g.ld32(at) << 2));
            if (static_cast<int32_t>(g.ld32(child)) >= 6)
            {
                const uint32_t off = used << 3;
                ++used;
                g.st32(off + g.ld32(rec + 0x1Cu), k);
                setReg(ctx, 3, g.ld32(rec + 0x1Cu));
                g.st32(off + g.ld32(rec + 0x1Cu) + 4u, child);
                setReg(ctx, 4, off + g.ld32(rec + 0x1Cu));
                setReg(ctx, 17, used);
            }
            ++k;
            setReg(ctx, 19, k);
            if (!(static_cast<int64_t>(static_cast<int32_t>(k)) < n))
                break;
            setReg(ctx, 4, key);
        } while (static_cast<int32_t>(used) < static_cast<int32_t>(missing));
    }
    finish(rec64);
}

PS2X_DECOMP(0x1EA090, BuildNodeTree, ps2x_decomp::Calls)
{
    buildNodeTree(rdram, ctx, runtime);
}
