// 0x192030 InitOnceF0(obj, x): obj->+0xF0 set: returns it; else 0x134DB0(x, obj), obj->+0xF0 = 1 and
// returns 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x192030, InitOnceF0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const uint32_t done = g.ld32(obj + 0xF0);
    if (done != 0)
    {
        ret(ctx, done);
        return;
    }
    call(rdram, ctx, runtime, 0x134DB0u, {x, obj});
    g.st32(obj + 0xF0, 1);
    ret(ctx, 1);
}
