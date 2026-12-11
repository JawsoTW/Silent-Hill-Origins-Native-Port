// 0x2AB5D0 ConstructWithVtable6AE578 (obj, a, b): base constructor 0x2AA1C8(obj, 0x6AE578), then obj->+0x40 = a, +0x44 = b and +0x48 =
// 0x2AB2A0 (a callback); returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2AB5D0, ConstructWithVtable6AE578, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    jal(rdram, ctx, runtime, 0x2AA1C8u, {obj, 0x6AE578u});
    g.st32(obj + 0x40, a);
    g.st32(obj + 0x44, b);
    g.st32(obj + 0x48, 0x2AB2A0u);
    ret(ctx, obj);
}
