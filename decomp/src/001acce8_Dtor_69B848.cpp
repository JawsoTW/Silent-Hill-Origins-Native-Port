// 0x1ACCE8 Dtor_69B848(obj): obj's vtable (+0) = 0x69B848, then 0x1ACAA0(obj) (the base destructor).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1ACCE8, Dtor_69B848, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0), 0x69B848u);
    call(rdram, ctx, runtime, 0x1ACAA0u);
    retVoid(ctx);
}
