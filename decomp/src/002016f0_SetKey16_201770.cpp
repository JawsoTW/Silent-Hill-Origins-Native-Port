// 0x2016F0 SetKey16_201770(obj, key): 0x201798(obj, key); copies the 16 bytes at key to obj+0x28; obj+0xC = (sum
// of the four words) & 0x3F; returns 0x201770(obj, word3, word1, word2).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2016F0, SetKey16_201770, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t a0 = reg64(ctx, 4);
    const uint32_t o = arg(ctx, 0);
    const uint32_t k = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x201798u);
    uint8_t b[16];
    for (uint32_t i = 0; i < 16; ++i)
        b[i] = g.ld8(k + i);
    for (uint32_t i = 0; i < 16; ++i)
        g.st8(o + 0x28u + i, b[i]);
    const uint32_t w1 = g.ld32(o + 0x2Cu);
    const uint32_t w0 = g.ld32(o + 0x28u);
    const uint32_t w2 = g.ld32(o + 0x30u);
    const uint32_t w3 = g.ld32(o + 0x34u);
    g.st32(o + 0xCu, (w0 + w1 + w2 + w3) & 0x3Fu);
    setReg64(ctx, 4, a0);
    setReg(ctx, 5, w3);
    setReg(ctx, 6, w1);
    setReg(ctx, 7, w2);
    call(rdram, ctx, runtime, 0x201770u);
    retVoid(ctx);
}
