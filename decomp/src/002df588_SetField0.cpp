// 0x2DF588 SetField0 (obj, value): 0x2DF668(obj, value), then obj->+0 = value and clears bit 1 of obj->+8; returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2DF588, SetField0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    jal(rdram, ctx, runtime, 0x2DF668u, {obj, value});
    const uint32_t flags = g.ld32(obj + 8) & ~1u;
    g.st32(obj + 0, value);
    g.st32(obj + 8, flags);
    ret(ctx, obj);
}
