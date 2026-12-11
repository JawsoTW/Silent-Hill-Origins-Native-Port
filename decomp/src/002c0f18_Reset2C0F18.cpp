// 0x2C0F18 Reset2C0F18 (obj, rec): obj->+0x11C = obj->+0x110 = 0, 0x2BDD88(obj, rec), then rec's +0x10 +0x40 +0x4C +0x34 +4 = 0;
// returns what 0x2BDD88 returns
#include "decomp_d.h"

PS2X_DECOMP(0x2C0F18, Reset2C0F18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), rec = arg(ctx, 1);
    g.st32(obj + 0x11C, 0);
    g.st32(obj + 0x110, 0);
    jal(rdram, ctx, runtime, 0x2BDD88u);
    for (uint32_t o : {0x10u, 0x40u, 0x4Cu, 0x34u, 4u})
        g.st32(rec + o, 0);
    retVoid(ctx);
}
