// 0x196780 InitTextures_196780(): when the data at 0x6CBF80 starts with 'CMI1' (0x31494D43) and it has not been done
// (the word 0x338B98 is 0): makes three textures with func_196470 (0x196470)(pixels, width, height, flag, palette):
// 0x338B98 = (0x6D8060, 512, 512, 1, 0x6CBFA0), 0x338B9C = (0x6D8060, 512, 512, 1, 0x6CBFE0) and 0x338BA0 =
// (0x6CC060, 128, 128, 0, 0x6CC020)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x196780, InitTextures_196780, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (g.ld32(0x6CBF80u) != 0x31494D43u)
        return ret(ctx, 0x6D0000u);
    if (const uint32_t made = g.ld32(0x338B98u); made != 0)
        return ret(ctx, made);
    call(rdram, ctx, runtime, 0x196470u, {0x6D8060u, 0x200, 0x200, 1, 0x6CBFA0u});
    g.st32(0x338B98u, reg(ctx, 2));
    call(rdram, ctx, runtime, 0x196470u, {0x6D8060u, 0x200, 0x200, 1, 0x6CBFE0u});
    g.st32(0x338B9Cu, reg(ctx, 2));
    call(rdram, ctx, runtime, 0x196470u, {0x6CC060u, 0x80, 0x80, 0, 0x6CC020u});
    g.st32(0x338BA0u, reg(ctx, 2));
    retVoid(ctx);
}
