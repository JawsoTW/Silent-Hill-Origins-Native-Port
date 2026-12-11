// 0x17B700 ResetScene_17B700(obj, state): 0 while the fader is busy (HasNonZero10_6B4120 (0x1EF8E0)(), only asked when
// obj->+0x24 is 0); else Shutdown_5C0270 (0x202730)(0x19), ResetMatrix_18B320 (0x18B320)(the word 0x338ACC),
// Reset_190260 (0x190260)(the word 0x338B2C), func_1B2430 (0x1B2430)(the world 0x339168, 0), func_10D908
// (0x10D908)(the word 0x3382F0, 0, 0, 1) and, when state->+0xC is 0, func_1B0930 (0x1B0930)(world, 0, 0, 1, 1);
// returns 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17B700, ResetScene_17B700, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), state = arg(ctx, 1);
    if (g.ld32(obj + 0x24) == 0)
    {
        call(rdram, ctx, runtime, 0x1EF8E0u);
        if (reg64(ctx, 2) != 0)
            return ret(ctx, 0);
    }
    call(rdram, ctx, runtime, 0x202730u, {0x19});
    call(rdram, ctx, runtime, 0x18B320u, {g.ld32(0x338ACCu)});
    call(rdram, ctx, runtime, 0x190260u, {g.ld32(0x338B2Cu)});
    call(rdram, ctx, runtime, 0x1B2430u, {g.ld32(0x339168u), 0});
    call(rdram, ctx, runtime, 0x10D908u, {g.ld32(0x3382F0u), 0, 0, 1});
    if (g.ld32(state + 0xC) == 0)
        call(rdram, ctx, runtime, 0x1B0930u, {g.ld32(0x339168u), 0, 0, 1, 1});
    ret(ctx, 1);
}
