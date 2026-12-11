// 0x1ECD58 Release1ECDA0AndVcall(obj, ...): 0x1ECDA0(obj, ...); the count at 0x33E7B4 -= 1; t = 0x24CB50 (with the
// registers as the first call left them); then the function at t+4 is called with obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1ECD58, Release1ECDA0AndVcall, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x1ECDA0u);
    const uint32_t n = g.ld32(0x33E7B4u) - 1u;
    setReg(ctx, 3, 0x340000u);
    setReg(ctx, 2, n);
    g.st32(0x33E7B4u, n);
    const uint32_t t = call(rdram, ctx, runtime, 0x24CB50u);
    const uint32_t fn = g.ld32(t + 4u);
    setReg(ctx, 3, fn);
    setReg64(ctx, 4, obj);
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
