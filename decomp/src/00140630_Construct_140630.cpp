// 0x140630 Construct_140630(obj): a constructor: the base constructor func_140110 (0x140110)(obj),
// vtables +0x3C = 0x690AB8 and +0x34 = 0x690AD8, each member at 0x54, 0x5C, 0x64 set up with func_1FEF98 (0x1FEF98);
// returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x140630, Construct_140630, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x140110u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x690AB8u);
    g.st32(o + 0x34, 0x690AD8u);
    for (uint32_t at : {0x54u, 0x5Cu, 0x64u})
        call(rdram, ctx, runtime, 0x1FEF98u, {o + at});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
