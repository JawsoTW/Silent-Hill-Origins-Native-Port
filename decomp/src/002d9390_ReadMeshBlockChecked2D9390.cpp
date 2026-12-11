// 0x2D9390 ReadMeshBlockChecked2D9390 (stream, out): the same reader as ReadMeshBlock2D80F8 for a block set up by 0x2D9088(block) (the two leading u16s
// are read but not used), where each u16 pair read into +0x1C must also equal the pair at the same index of the table at
// 0x6AEF38; the tear-down on failure is 0x2D9658. Returns 1 with the block stored at out, else 0
#include "decomp_d.h"

PS2X_DECOMP(0x2D9390, ReadMeshBlockChecked2D9390, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 0), out = arg(ctx, 1);
    const Frame frame(ctx, 0xA0);
    // every reader answers 0 on failure (the game tests the whole 64-bit v0)
    auto read = [&](uint32_t fn, std::initializer_list<uint32_t> args) {
        jal(rdram, ctx, runtime, fn, args);
        return reg64(ctx, 2) != 0; };
    if (!read(0x30D130u, {frame.at(0), stream}) || !read(0x30D130u, {frame.at(0) | 2, stream}))
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t block = jal(rdram, ctx, runtime, g.ld32(0x7310D0u), {0x30, 0x30900u});
    jal(rdram, ctx, runtime, 0x2D9088u, {block});
    if (block == 0)
    {
        ret(ctx, 0);
        return;
    }
    auto fail = [&]() {
        jal(rdram, ctx, runtime, 0x2D9658u, {block});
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
        const uint32_t pair = g.ld32(block + 0x1C) + i * 4, expected = 0x6AEF38u + i * 4;
        if (g.ld16(pair + 0) != g.ld16(expected + 0) || g.ld16(pair + 2) != g.ld16(expected + 2))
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
