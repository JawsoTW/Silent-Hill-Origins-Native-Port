// 0x1DA0B8 Dtor69AC60_2(obj, flags): destructor: obj+0x10 = 0x69AC60 (the base class's table); if flags bit 0 is set,
// 0x2022E0(obj, 1) (frees it). Returns 0x69AC60 when not freed. The same code as 0x1DA070.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DA0B8, Dtor69AC60_2, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t flags = reg64(ctx, 5) & 1u;
    setReg64(ctx, 5, flags);
    setReg(ctx, 2, 0x69AC60u);
    g.st32(arg(ctx, 0) + 0x10u, 0x69AC60u);
    if (flags != 0)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
