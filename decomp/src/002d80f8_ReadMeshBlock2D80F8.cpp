// 0x2D80F8 ReadMeshBlock2D80F8 (stream, out): reads two u16s (0x30D130) into the stack, allocates a 0x30-byte block through the allocator hook
// at 0x7310D0 (0x30, 0x30900) and sets it up with them (0x2D7D88(block, first, second)). Then reads the block's two u16
// counts +8 / +0xA, +8 records of 0x4C bytes at +0x14 (0x30C0A8), +0xA records of 0xB4 bytes at +0x18 (0x30C888), +0xA
// pairs of u16s at +0x1C, refreshes +0xC (0x2B4A18) and reads it (0x30CD58), which must hold the +8 count twice, then +0x20
// (0x30D090) and +8 entries into +0x24 (0x30D1D0). Every reader answers 0 on failure. On success stores the block at
// out and returns 1; on a failure after the allocation it tears the block down (0x2D8380) and, when its +0 is then 0,
// gives it back through the hook at 0x7310D4. Returns 0
#include "decomp_d.h"

PS2X_DECOMP(0x2D80F8, ReadMeshBlock2D80F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 0), out = arg(ctx, 1);
    const Frame frame(ctx, 0x80);
    // every reader answers 0 on failure (the game tests the whole 64-bit v0)
    auto read = [&](uint32_t fn, std::initializer_list<uint32_t> args) {
        jal(rdram, ctx, runtime, fn, args);
        return reg64(ctx, 2) != 0; };
    if (!read(0x30D130u, {frame.at(0), stream}) || !read(0x30D130u, {frame.at(0) | 2, stream}))
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t first = g.ld16(frame.at(0)), second = g.ld16(frame.at(2));
    const uint32_t block = jal(rdram, ctx, runtime, g.ld32(0x7310D0u), {0x30, 0x30900u});
    jal(rdram, ctx, runtime, 0x2D7D88u, {block, first, second});
    if (block == 0)
    {
        ret(ctx, 0);
        return;
    }
    auto fail = [&]() {
        jal(rdram, ctx, runtime, 0x2D8380u, {block});
        if (g.ld32(block + 0) == 0)
            jal(rdram, ctx, runtime, g.ld32(0x7310D4u), {block});
        ret(ctx, 0); };
    if (!read(0x30D130u, {block + 8, stream}) || !read(0x30D130u, {block + 0xA, stream}))
        return fail();
    for (uint32_t i = 0; i < g.ld16(block + 8); ++i)
        if (!read(0x30C0A8u, {g.ld32(block + 0x14) + i * 0x4C, stream}))
            return fail();
    for (uint32_t i = 0; i < g.ld16(block + 0xA); ++i)
        if (!read(0x30C888u, {g.ld32(block + 0x18) + i * 0xB4, stream}))
            return fail();
    for (uint32_t i = 0; i < g.ld16(block + 0xA); ++i)
    {
        if (!read(0x30D130u, {g.ld32(block + 0x1C) + i * 4, stream}))
        {
            setReg(ctx, 5, stream); // the game's delay slot sets a1 for the next read
            return fail();
        }
        if (!read(0x30D130u, {g.ld32(block + 0x1C) + i * 4 + 2, stream}))
            return fail();
    }
    jal(rdram, ctx, runtime, 0x2B4A18u, {g.ld32(block + 0xC)});
    if (!read(0x30CD58u, {block + 0xC, stream}))
        return fail();
    const uint32_t header = g.ld32(block + 0xC), count = g.ld16(block + 8);
    if (g.ld32(header + 0) != count || g.ld32(header + 4) != count)
        return fail();
    if (!read(0x30D090u, {block + 0x20, stream}))
    {
        setReg(ctx, 6, stream); // the game's delay slot sets a2 for the next read
        return fail();
    }
    if (!read(0x30D1D0u, {g.ld32(block + 0x24), g.ld16(block + 8), stream}))
        return fail();
    g.st32(out, block);
    ret(ctx, 1);
}
