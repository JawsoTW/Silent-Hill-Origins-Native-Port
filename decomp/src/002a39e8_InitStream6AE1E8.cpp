// 0x2A39E8 InitStream6AE1E8 (obj, x): obj->+0x50 = 0x6AE1E8 (its method table), 0x2A2E98(obj, start, end - start) with start / end
// at +0x10 / +0x14, then returns 0x29F158(obj, x)
#include "decomp_d.h"

PS2X_DECOMP(0x2A39E8, InitStream6AE1E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    g.st32(obj + 0x50, 0x6AE1E8u);
    const uint32_t start = g.ld32(obj + 0x10);
    jal(rdram, ctx, runtime, 0x2A2E98u, {obj, start, g.ld32(obj + 0x14) - start});
    jal(rdram, ctx, runtime, 0x29F158u, {obj, x});
    retVoid(ctx);
}
