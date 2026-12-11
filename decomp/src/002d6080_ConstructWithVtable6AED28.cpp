// 0x2D6080 ConstructWithVtable6AED28 (obj, value): base constructor 0x2AA1C8(obj, 0x6AED28), clears obj->+0x40, then
// 0x2D60D0(obj, value); returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2D6080, ConstructWithVtable6AED28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    jal(rdram, ctx, runtime, 0x2AA1C8u, {obj, 0x6AED28u});
    g.st32(obj + 0x40, 0);
    jal(rdram, ctx, runtime, 0x2D60D0u, {obj, value});
    ret(ctx, obj);
}
