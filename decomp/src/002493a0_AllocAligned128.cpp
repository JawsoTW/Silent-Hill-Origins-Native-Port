// 0x2493A0 AllocAligned128(size): block = RwMalloc(size + 0x8B, hint 0x01040409); if that worked, block->size (+4) =
// size, block->word_8 = 0 and block->aligned (+0) = (block + 0x8B) rounded down to 128 bytes. Returns block.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x2493A0, AllocAligned128, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t size = arg(ctx, 0);
    const uint32_t rwMalloc = g.ld32(rw_engine::kMalloc);
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 2, rwMalloc);
    call(rdram, ctx, runtime, rwMalloc, {size + 0x8Bu, 0x01040409u});
    const uint64_t block = reg64(ctx, 2);
    if (block != 0)
    {
        const uint32_t b = static_cast<uint32_t>(block);
        g.st32(b + 4u, size);
        g.st32(b + 8u, 0);
        g.st32(b, (b + 0x8Bu) & ~0x7Fu);
    }
    setReg64(ctx, 2, block);
    ctx->pc = reg(ctx, 31);
}
