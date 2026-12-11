// 0x3151C8 Malloc (x): newlib's _malloc_r with the lock: 0x3155B0(reent), 0x31D0D8(reent, x), 0x315610(reent)
// (reent = the word at 0x686CCC); returns the pointer
#include "decomp_d.h"

PS2X_DECOMP(0x3151C8, Malloc, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t x = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x3155B0u, {g.ld32(0x686CCCu)});
    const uint32_t r = jal(rdram, ctx, runtime, 0x31D0D8u, {g.ld32(0x686CCCu), x});
    jal(rdram, ctx, runtime, 0x315610u, {g.ld32(0x686CCCu)});
    ret(ctx, r);
}
