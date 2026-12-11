// 0x1AC038 Dtor_69B760(obj): obj's vtable (+0) = 0x69B760, then 0x1AB8B0(obj) (the base destructor).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AC038, Dtor_69B760, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0), 0x69B760u);
    call(rdram, ctx, runtime, 0x1AB8B0u);
    retVoid(ctx);
}
