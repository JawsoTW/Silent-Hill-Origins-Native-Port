// 0x1FF700 FreeTracked(p): nothing for 0; otherwise the count at 0x5C0138 goes down by 1 and the free function at
// 0x7310E4 is called with (word at 0x5C0140, p).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FF700, FreeTracked, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t p = arg(ctx, 0);
    setReg(ctx, 5, p);
    if (p == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t count = ld32(rdram, 0x5C0138u) - 1u;
    const uint32_t freeFn = ld32(rdram, 0x7310E4u);
    st32(rdram, 0x5C0138u, count);
    setReg(ctx, 2, freeFn);
    setReg(ctx, 3, count);
    call(rdram, ctx, runtime, freeFn, {ld32(rdram, 0x5C0140u), p, 0x5C0000u, 0x5C0000u});
    retVoid(ctx);
}
