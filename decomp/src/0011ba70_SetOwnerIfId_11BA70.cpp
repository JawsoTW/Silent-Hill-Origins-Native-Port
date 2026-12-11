// 0x11BA70 SetOwnerIfId_11BA70(obj, p): DoNothing_13C2F0 (0x13C2F0) with the arguments as they came; then
// p->+4 = obj when *p == obj->+0x44; returns *p
#include "ps2x_decomp.h"

PS2X_DECOMP(0x11BA70, SetOwnerIfId_11BA70, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C2F0u);
    const uint32_t id = g.ld32(obj + 0x44), cur = g.ld32(p);
    if (cur == id)
        g.st32(p + 4, obj);
    ret(ctx, cur);
}
