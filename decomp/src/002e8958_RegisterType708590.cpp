// 0x2E8958 RegisterType708590 (): sets up the type record at 0x708590 once: 0 when 0x2DB188(it) says it is done already; else
// 0x2DB148(it, 0x6AFBE0, 0) and 0x2DB3F0(it, 0x6858F8, 8, 0x685998, t0 = 9) (its method tables) and returns it
#include "decomp_d.h"

PS2X_DECOMP(0x2E8958, RegisterType708590, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t type = 0x708590u;
    jal(rdram, ctx, runtime, 0x2DB188u, {type});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x2DB148u, {type, 0x6AFBE0u, 0u});
    setReg(ctx, 8, 9u);
    jal(rdram, ctx, runtime, 0x2DB3F0u, {type, 0x6858F8u, 8u, 0x685998u});
    ret(ctx, type);
}
