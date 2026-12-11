// 0x315168 WithMallocLock31E2B0 (a, b): newlib wrapper: 0x3155B0(reent) (__malloc_lock), r = 0x31E2B0(reent, a, b), 0x315610(reent)
// (unlock), reent = the word at 0x686CCC; returns r
#include "decomp_d.h"

PS2X_DECOMP(0x315168, WithMallocLock31E2B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    jal(rdram, ctx, runtime, 0x3155B0u, {g.ld32(0x686CCCu)});
    const uint32_t r = jal(rdram, ctx, runtime, 0x31E2B0u, {g.ld32(0x686CCCu), a, b});
    jal(rdram, ctx, runtime, 0x315610u, {g.ld32(0x686CCCu)});
    ret(ctx, r);
}
