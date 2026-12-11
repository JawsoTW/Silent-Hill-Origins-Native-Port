// 0x153A00 Register3_153A00(obj): func_1FEC30 (0x1FEC30)(obj + 0x38, x) for x = 0x6F8880, 0x6F8898, 0x6F8918
#include "ps2x_decomp.h"

PS2X_DECOMP(0x153A00, Register3_153A00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t list = arg(ctx, 0) + 0x38;
    call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6F8880u});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6F8898u});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6F8918u});
    retVoid(ctx);
}
