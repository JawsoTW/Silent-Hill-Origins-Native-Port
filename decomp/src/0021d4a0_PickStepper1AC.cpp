// 0x21D4A0 PickStepper1AC(obj): with s = word obj+0x1AC: when s+0x10 is set, s+0xC = 0x21CA68 if obj+0x50 is set
// and 0x21C918(obj) says yes, else 0x21C6C8 (that address is returned). obj+0x9C = 0 either way.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21D4A0, PickStepper1AC, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    const uint32_t state = ld32(rdram, obj + 0x1ACu);
    if (ld32(rdram, state + 0x10u) == 0)
    {
        st32(rdram, obj + 0x9Cu, 0);
        ret(ctx, 0);
        return;
    }
    uint32_t stepper = 0x21C6C8u;
    if (ld32(rdram, obj + 0x50u) != 0 && call(rdram, ctx, runtime, 0x21C918u, {obj}) != 0)
        stepper = 0x21CA68u;
    st32(rdram, state + 0xCu, stepper);
    st32(rdram, obj + 0x9Cu, 0);
    ret(ctx, stepper);
}
