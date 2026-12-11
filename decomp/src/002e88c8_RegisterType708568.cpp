// 0x2E88C8 RegisterType708568 (): sets up the type record at 0x708568 once: 0 when 0x2DB188(it) says it is done already; else
// 0x2DB148(it, 0x6AFB90, 0) and 0x2DB3F0(it, 0x6856B0, 14, 0x6857C8, t0 = 15) (its method tables) and returns it
#include "decomp_d.h"

PS2X_DECOMP(0x2E88C8, RegisterType708568, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t type = 0x708568u;
    jal(rdram, ctx, runtime, 0x2DB188u, {type});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x2DB148u, {type, 0x6AFB90u, 0u});
    setReg(ctx, 8, 15u);
    jal(rdram, ctx, runtime, 0x2DB3F0u, {type, 0x6856B0u, 14u, 0x6857C8u});
    ret(ctx, type);
}
