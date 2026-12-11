// 0x1FF620 Free_5C0134(p): when p is not 0: the count at 0x5C012C goes down by 1 and the function pointer at
// 0x7310E4 is called with (word at 0x5C0134, p).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FF620, Free_5C0134, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg64(ctx, 5, reg64(ctx, 4));
    if (reg64(ctx, 4) != 0)
    {
        const uint32_t count = g.ld32(0x5C012Cu);
        const uint32_t fn = g.ld32(0x7310E4u);
        setReg(ctx, 4, g.ld32(0x5C0134u));
        g.st32(0x5C012Cu, count - 1u);
        setReg(ctx, 2, fn);
        setReg(ctx, 6, 0x5C0000u);
        setReg(ctx, 7, 0x5C0000u);
        call(rdram, ctx, runtime, fn);
    }
    retVoid(ctx);
}
