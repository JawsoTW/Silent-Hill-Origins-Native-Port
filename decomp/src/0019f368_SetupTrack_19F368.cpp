// 0x19F368 SetupTrack_19F368(track, data): binds an animation track to its data (track+0x804 = data; ResetTrack
// 0x19FEB8 first) and builds its lookups. data = {name count, entry count, names (0x98 bytes each, the name at +4),
// entries (0x3C bytes each: bucket +0x20, key count +0x34, keys +0x38 of 0x24 bytes)}. Clears track+0 (0x800 bytes)
// and +0x800, makes the bucket table +0x844 (one word per name, func_202490 (0x202490)(size, 2) and memset) and
// appends each entry to its bucket's chain (8-byte nodes {entry, next} from func_2023C0 (0x2023C0)(8, 2)); makes the
// name-hash table +0x808 (IdHash 0x197100 (name, -1)); stores IdHash(key, 0x14) at key+0x14 for every key; replaces
// the table +0x84C (OperatorDeleteArray 0x202350, then a new cleared one) and allocates +0x848 (func_202220
// (0x202220)(size)), whose answer it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19F368, SetupTrack_19F368, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t track = arg(ctx, 0);
    const uint32_t data = arg(ctx, 1);
    const Frame frame(ctx, 0x90);
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        return static_cast<uint32_t>(product);
    };
    const auto info = [&]() { return g.ld32(track + 0x804); };
    const auto nameCount = [&]() { return int32_t(g.ld32(info())); };
    const auto entryCount = [&]() { return int32_t(g.ld32(info() + 4)); };
    const auto newTable = [&]() { return call(rdram, ctx, runtime, 0x202490u, {uint32_t(nameCount()) << 2, 2}); };

    g.st32(track + 0x804, data);
    call(rdram, ctx, runtime, 0x19FEB8u); // ResetTrack(track, data): a0 / a1 still hold them
    g.st32(track + 0x800, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {track, 0, 0x800});

    // the bucket chains
    const uint32_t buckets = newTable();
    g.st32(track + 0x844, buckets);
    call(rdram, ctx, runtime, 0x3124F4u, {buckets, 0, uint32_t(nameCount()) << 2});
    for (int32_t i = 0; i < entryCount();)
    {
        const uint32_t entry = mult(uint32_t(i), 0x3C) + g.ld32(info() + 0xC);
        const uint32_t head = g.ld32(track + 0x844) + (g.ld32(entry + 0x20) << 2);
        uint32_t node = g.ld32(head);
        if (node == 0)
        {
            node = call(rdram, ctx, runtime, 0x2023C0u, {8, 2});
            ++i;
            g.st32(head, node);
        }
        else
        {
            ++i;
            while (g.ld32(node + 4) != 0)
                node = g.ld32(node + 4);
            const uint32_t added = call(rdram, ctx, runtime, 0x2023C0u, {8, 2});
            g.st32(node + 4, added);
            node = added;
        }
        g.st32(node, entry);
        g.st32(node + 4, 0);
    }

    // the name hashes
    g.st32(track + 0x808, newTable());
    for (int32_t i = 0; i < nameCount(); ++i)
    {
        const uint32_t name = g.ld32(info() + 8) + uint32_t(i) * 0x98 + 4;
        const uint32_t hash = call(rdram, ctx, runtime, 0x197100u, {name, 0xFFFFFFFFu});
        g.st32(g.ld32(track + 0x808) + uint32_t(i) * 4, hash);
    }

    // the key hashes
    if (entryCount() > 0)
    {
        mult(0, 0x3C);
        for (int32_t j = 0; j < entryCount();)
        {
            const uint32_t at = uint32_t(j) * 0x3C;
            setReg(ctx, 6, uint32_t(j));
            if (int32_t(g.ld32(g.ld32(info() + 0xC) + at + 0x34)) > 0)
            {
                mult(uint32_t(j), 0x3C);
                for (int32_t k = 0; k < int32_t(g.ld32(g.ld32(info() + 0xC) + at + 0x34));)
                {
                    const uint32_t key = g.ld32(g.ld32(info() + 0xC) + at + 0x38) + uint32_t(k) * 0x24;
                    ++k;
                    g.st32(key + 0x14, call(rdram, ctx, runtime, 0x197100u, {key, 0x14}));
                }
            }
            ++j;
            mult(uint32_t(j), 0x3C); // in the loop's delay slot: runs on the way out too
        }
    }

    const uint32_t old = g.ld32(track + 0x84C);
    if (old != 0)
        call(rdram, ctx, runtime, 0x202350u, {old});
    const uint32_t table = newTable();
    g.st32(track + 0x84C, table);
    call(rdram, ctx, runtime, 0x3124F4u, {table, 0, uint32_t(nameCount()) << 2});
    const uint32_t answer = call(rdram, ctx, runtime, 0x202220u, {uint32_t(nameCount()) << 2});
    g.st32(track + 0x848, answer);
    ret(ctx, answer);
}
