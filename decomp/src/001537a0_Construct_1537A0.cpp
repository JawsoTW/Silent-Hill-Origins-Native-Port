// 0x1537A0 Construct_1537A0(obj): a constructor: the base constructor func_13C168 (0x13C168)(obj),
// vtables +0x3C = 0x6926B8 and +0x34 = 0x6926D8, each member at 0x58, 0x60, 0x8C, 0x94 set up with func_1FEF98
// (0x1FEF98), then ResetState153808 (0x153808)(obj);
// returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1537A0, Construct_1537A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13C168u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x6926B8u);
    g.st32(o + 0x34, 0x6926D8u);
    for (uint32_t at : {0x58u, 0x60u, 0x8Cu, 0x94u})
        call(rdram, ctx, runtime, 0x1FEF98u, {o + at});
    call(rdram, ctx, runtime, 0x153808u, {o});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
