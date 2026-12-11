// 0x1F6088 Call205B10_5BEB14(): for the object p at (word at 0x5BEB14), when there is one:
// 0x205B10(p + 0x18, word at 0x5BEB10, p+0x14, 1). v0 is left as 0x5C0000 otherwise.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F6088, Call205B10_5BEB14, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(0x5BEB14u);
    setReg(ctx, 4, p);
    if (p == 0)
    {
        ret(ctx, 0x5C0000u);
        return;
    }
    const uint32_t c = g.ld32(p + 0x14u);
    call(rdram, ctx, runtime, 0x205B10u, {p + 0x18u, g.ld32(0x5BEB10u), c, 1u});
    retVoid(ctx);
}
