// 0x201CB0 Realloc_201CB0(ptr, size, file, -, line): realloc over the game's two pools and the C heap. A block of
// the small pool (*0x5C0270, block size 0x202C30, free 0x202B60) or else of the medium pool (*0x5C0274, 0x203278 /
// free 0x203170): size 0 frees it and returns 0; a size that fits the block (not bigger, signed) returns the block;
// otherwise a new block is taken - the small pool for up to 0x40 bytes, the medium pool for up to 0x400, else
// malloc 0x3151C8(size + header 0x2020E8(), after 0x201F90()), which prints the out-of-memory message 0x6A3C18 with
// size, file, line when it fails - and the old bytes are copied (memcpy 0x1D7F70, the smaller of the two sizes) and
// the old block freed. When no new block can be had the old block is returned as it is. A pointer in neither pool
// goes to the C realloc 0x316060 (with the header added to a size that is not 0).
// The no-argument calls (0x201F90, 0x2020E8) see a0 as the game leaves it, so the pool loads go through a0 too.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x201CB0, Realloc_201CB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint32_t ptr = arg(ctx, 0), size = arg(ctx, 1), file = arg(ctx, 2), line = reg(ctx, 8);
    constexpr uint32_t kSmallPool = 0x5C0270u, kMediumPool = 0x5C0274u, kOutOfMemory = 0x6A3C18u;
    auto loadA0 = [&](uint32_t global) {
        const uint32_t v = g.ld32(global);
        setReg(ctx, 4, v);
        return v;
    };
    // a new block of size bytes, or 0
    auto allocate = [&]() -> uint32_t {
        const uint32_t small = loadA0(kSmallPool);
        if (small != 0 && size < 0x41u)
            if (const uint32_t block = call(rdram, ctx, runtime, 0x202AB0u, {small, size}))
                return block;
        const uint32_t medium = loadA0(kMediumPool);
        if (medium != 0 && size < 0x401u)
            if (const uint32_t block = call(rdram, ctx, runtime, 0x202D80u, {medium, size}))
                return block;
        call(rdram, ctx, runtime, 0x201F90u, {});
        const uint32_t header = call(rdram, ctx, runtime, 0x2020E8u, {});
        const uint32_t block = call(rdram, ctx, runtime, 0x3151C8u, {size + header});
        if (block == 0)
            call(rdram, ctx, runtime, 0x313C28u, {kOutOfMemory, size, file, line});
        return block;
    };
    // the block is in this pool (its size known): resize it there
    auto resize = [&](uint32_t pool, uint32_t blockSize, uint32_t freeFn) -> uint32_t {
        if (size == 0)
        {
            call(rdram, ctx, runtime, freeFn, {g.ld32(pool), ptr});
            return 0;
        }
        if (!(static_cast<int32_t>(blockSize) < static_cast<int32_t>(size)))
            return ptr;
        const uint32_t block = allocate();
        if (block == 0)
            return ptr;
        call(rdram, ctx, runtime, 0x1D7F70u,
             {block, ptr, static_cast<int32_t>(size) < static_cast<int32_t>(blockSize) ? size : blockSize});
        call(rdram, ctx, runtime, freeFn, {g.ld32(pool), ptr});
        return block;
    };

    if (const uint32_t small = loadA0(kSmallPool))
        if (const uint32_t blockSize = call(rdram, ctx, runtime, 0x202C30u, {small, ptr}))
            return ret(ctx, resize(kSmallPool, blockSize, 0x202B60u));
    if (const uint32_t medium = loadA0(kMediumPool))
        if (const uint32_t blockSize = call(rdram, ctx, runtime, 0x203278u, {medium, ptr}))
            return ret(ctx, resize(kMediumPool, blockSize, 0x203170u));
    if (size == 0)
        return (static_cast<void>(call(rdram, ctx, runtime, 0x316060u, {ptr, 0u})), retVoid(ctx));
    call(rdram, ctx, runtime, 0x201F90u, {ptr});
    const uint32_t header = call(rdram, ctx, runtime, 0x2020E8u, {});
    (static_cast<void>(call(rdram, ctx, runtime, 0x316060u, {ptr, size + header})), retVoid(ctx));
}
