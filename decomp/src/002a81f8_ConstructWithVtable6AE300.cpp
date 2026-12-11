// 0x2A81F8 ConstructWithVtable6AE300 (obj, value): base constructor 0x2AA1C8(obj, 0x6AE300), then
// 0x2A8260(obj, value); returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2A81F8, ConstructWithVtable6AE300, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    jal(rdram, ctx, runtime, 0x2AA1C8u, {obj, 0x6AE300u});

    jal(rdram, ctx, runtime, 0x2A8260u, {obj, value});
    ret(ctx, obj);
}
