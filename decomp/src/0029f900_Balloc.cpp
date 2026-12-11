// 0x29F900 Balloc(k) (C library, dtoa's big-integer allocator): k is at least 3; allocates 0x14 + 4 * (1 << k)
// bytes (0x3151C8 malloc) and sets k (+4), maxwds = 1 << k (+8), sign (+0xC) and the two halfwords / wds (+0xE,
// +0x10) to 0. No check that malloc worked, as in the game. Returns the block.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29F900, Balloc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint64_t requested = reg64(ctx, 4);
    const uint64_t k = 2 < static_cast<int64_t>(requested) ? requested : 3; // slt on the whole register
    const uint32_t maxWords = 1u << (static_cast<uint32_t>(k) & 31);
    call(rdram, ctx, runtime, 0x3151C8u, {(maxWords << 2) + 0x14u});
    const uint32_t block = reg(ctx, 2);
    g.st32(block + 4u, static_cast<uint32_t>(k));
    g.st32(block + 8u, maxWords);
    g.st32(block + 0x10u, 0);
    g.st16(block + 0xEu, 0);
    g.st16(block + 0xCu, 0);
    ctx->pc = reg(ctx, 31); // v0 (all 64 bits): the block
}
