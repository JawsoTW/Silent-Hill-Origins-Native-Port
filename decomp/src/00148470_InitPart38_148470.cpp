// 0x148470 InitPart38_148470(obj): func_1FEC30 (0x1FEC30)(obj + 0x38, 0x6F8880), then obj->+0xD8 = 0;
// returns what the call returned
#include "ps2x_decomp.h"

PS2X_DECOMP(0x148470, InitPart38_148470, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8880u});
    g.st32(obj + 0xD8, 0);
    retVoid(ctx);
}
