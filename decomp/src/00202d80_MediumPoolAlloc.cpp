// 0x202D80 MediumPoolAlloc(pool, size): a block of 1-1024 bytes (rounded up to 16) from the medium pool, else 0.
// Each allocation gets a 12-byte record {next, size, block} from the pool's free records +0xC (refilled by 0x203300
// when empty). The block is the first free one in the size's bucket (pool + 0x18 + size / 4), else a new one from
// the pool's arena +0x120 (0x21BDA8; when that fails and over 100 chunks exist (+0x11C), 0x203360 frees some and it
// is tried again; failing, the record goes back). The record goes into the hash table +0x10 by the block's 8 KB page
// from the pool's base +0, and the bytes in use *0x5C0284 go up by the size.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x202D80, MediumPoolAlloc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t pool = arg(ctx, 0);
    const int32_t size = static_cast<int32_t>(arg(ctx, 1));
    constexpr uint32_t kInUse = 0x5C0284u;
    if (size <= 0 || !(size < 0x401))
        return ret(ctx, 0);
    const uint32_t rounded = static_cast<uint32_t>(size + 15) & ~15u;
    const uint32_t bucket = pool + static_cast<uint32_t>(static_cast<int32_t>(rounded) >> 2) + 0x18u;
    uint32_t record = g.ld32(pool + 0xCu);
    if (record == 0)
    {
        call(rdram, ctx, runtime, 0x203300u, {pool}); // more records
        record = g.ld32(pool + 0xCu);
        if (record == 0)
            return ret(ctx, 0);
    }
    g.st32(pool + 0xCu, g.ld32(record));
    // files the record in the hash table by the block's page
    auto file = [&](uint32_t block) {
        const int32_t offset = static_cast<int32_t>(block - g.ld32(pool));
        const uint32_t slot = g.ld32(pool + 0x10u) + static_cast<uint32_t>(offset / 0x2000) * 4u;
        g.st32(record, g.ld32(slot));
        g.st32(slot, record);
        g.st32(kInUse, g.ld32(kInUse) + rounded);
    };
    if (const uint32_t block = g.ld32(bucket))
    {
        g.st32(bucket, g.ld32(block));
        g.st32(record + 8u, block);
        g.st32(record + 4u, rounded);
        file(block);
        return ret(ctx, g.ld32(record + 8u));
    }
    setReg(ctx, 7, 0); // a3: the empty bucket's 0, as the game leaves it (the arena call sees it)
    const uint32_t arena = pool + 0x120u;
    uint32_t block = call(rdram, ctx, runtime, 0x21BDA8u, {arena, rounded});
    if (block == 0 && !(static_cast<int32_t>(g.ld32(pool + 0x11Cu)) < 0x65))
    {
        call(rdram, ctx, runtime, 0x203360u, {pool}); // free some chunks
        block = call(rdram, ctx, runtime, 0x21BDA8u, {arena, rounded});
    }
    if (block == 0)
    {
        g.st32(record, g.ld32(pool + 0xCu)); // the record goes back
        g.st32(pool + 0xCu, record);
        return ret(ctx, 0);
    }
    g.st32(record + 8u, block);
    g.st32(record + 4u, rounded);
    file(block);
    ret(ctx, block);
}
