// 0x1371C8 Table338380Or126838(a, p, i): with bit 8 of p->+4 set: the word i of the table at 0x338380;
// else returns 0x126838(the arguments as they came)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1371C8, Table338380Or126838, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 1), i = arg(ctx, 2);
    if ((g.ld32(p + 4) & 8) == 0)
    {
        call(rdram, ctx, runtime, 0x126838u);
        retVoid(ctx);
        return;
    }
    ret(ctx, g.ld32(0x338380u + (i << 2)));
}
