// 0x1ECB90 InitBlockPool33E7A8(): takes 0x29400 bytes from the allocator returned by 0x24CB50() (its first function,
// fn(0x29400, 0)) and clears them (0x3124F4(m, 0, 0x29400)); they become 320 blocks of 0x210 bytes pushed on the free
// list at 0x33E7A8 (next at +0). In each block the words at +0x4C, +0x8C, ... +0x1CC point 4 bytes on (at the next
// 0x40-byte item) and +0x20C is 0. Returns the head before the last push.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1ECB90, InitBlockPool33E7A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x24CB50u);
    const uint32_t fn = g.ld32(reg(ctx, 2));
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {0x29400u, 0u});
    uint32_t block = reg(ctx, 2);
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 0x29400u);
    call(rdram, ctx, runtime, 0x3124F4u);
    uint32_t head = 0;
    for (uint32_t i = 0; i < 320; ++i)
    {
        const uint32_t next = block + 0x210u;
        for (uint32_t k = 0; k < 8; ++k)
            g.st32(block + 0x20Cu - k * 0x40u, next - k * 0x40u);
        g.st32(block + 0x20Cu, 0);
        head = g.ld32(0x33E7A8u);
        g.st32(block, head);
        g.st32(0x33E7A8u, block);
        block = next;
    }
    ret(ctx, head);
}
