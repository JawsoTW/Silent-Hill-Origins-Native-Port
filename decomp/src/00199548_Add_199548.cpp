// 0x199548 Add_199548(unused, a, b, c, d): counts a call in the word at 0x338BCC and returns func_2AC5E0
// (0x2AC5E0)(func_2AD8A8 (0x2AD8A8)(a), b, c, d)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x199548, Add_199548, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t b = reg64(ctx, 6), c = reg64(ctx, 7), d = reg64(ctx, 8);
    setReg64(ctx, 4, reg64(ctx, 5));
    const uint32_t r = call(rdram, ctx, runtime, 0x2AD8A8u);
    g.st32(0x338BCCu, g.ld32(0x338BCCu) + 1);
    setReg(ctx, 4, r);
    setReg64(ctx, 5, b);
    setReg64(ctx, 6, c);
    setReg64(ctx, 7, d);
    call(rdram, ctx, runtime, 0x2AC5E0u);
    retVoid(ctx);
}
