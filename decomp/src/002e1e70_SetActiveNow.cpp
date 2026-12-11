// 0x2E1E70 SetActiveNow (obj, on): on != 0: 0x2E01F0(obj + 0x40, 0) and obj->+0x6C = the time word at gp-0x73DC (v0 = that time);
// on == 0: 0x2E01F0(obj + 0x40, 1) (v0 = its v0)
#include "decomp_d.h"

PS2X_DECOMP(0x2E1E70, SetActiveNow, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (reg64(ctx, 5) != 0)
    {
        jal(rdram, ctx, runtime, 0x2E01F0u, {obj + 0x40, 0u});
        const uint32_t now = g.ld32(reg(ctx, 28) - 0x73DC);
        g.st32(obj + 0x6C, now);
        ret(ctx, now);
        return;
    }
    jal(rdram, ctx, runtime, 0x2E01F0u, {obj + 0x40, 1u});
    retVoid(ctx);
}
