// 0x1FCB50 ResetPool_701A58(): pool = {+0 block, +4 count} at 0x701A58. When the count is set: 0x1FE238(pool, word block+4), then
// the block is emptied (block+8 = block, block+4 = 0, block+0xC = block; each with block read again) and the count
// cleared. Then block+0 = the list head at 0x338298 and the head = block. Returns 0x338290.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FCB50, ResetPool_701A58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t pool = 0x701A58u;
    const uint32_t count = g.ld32(pool + 4u);
    setReg(ctx, 2, g.ld32(pool));
    if (count != 0)
    {
        call(rdram, ctx, runtime, 0x1FE238u, {pool, g.ld32(g.ld32(pool) + 4u)});
        uint32_t block = g.ld32(pool);
        g.st32(block + 8u, block);
        g.st32(g.ld32(pool) + 4u, 0);
        block = g.ld32(pool);
        g.st32(block + 0xCu, block);
        g.st32(pool + 4u, 0);
    }
    const uint32_t block = g.ld32(pool);
    const uint32_t head = g.ld32(0x338298u);
    g.st32(block, head);
    g.st32(0x338298u, block);
    setReg(ctx, 3, head);
    setReg(ctx, 4, block);
    ret(ctx, 0x338290u);
}
