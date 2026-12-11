// 0x2E9080 InstallStreamHandler (): 0x323C48(), then with interrupts off when the state at gp-0x726C is 2 (0x326E90): 0x323F00(0x7085C0, 0x80) and
// 0x323F18(1, 0x2E91A0 (PostStreamMessage), 0); interrupts back on (0x326EE0) when they were; returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x2E9080, InstallStreamHandler, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    uint64_t wasOn = reg64(ctx, 16); // s0 as the caller left it, when the off step is skipped
    jal(rdram, ctx, runtime, 0x323C48u);
    if (g.ld32(gp - 0x726C) == 2)
    {
        jal(rdram, ctx, runtime, 0x326E90u);
        wasOn = reg64(ctx, 2);
    }
    jal(rdram, ctx, runtime, 0x323F00u, {0x7085C0u, 0x80u});
    jal(rdram, ctx, runtime, 0x323F18u, {1u, 0x2E91A0u, 0u});
    if (g.ld32(gp - 0x726C) == 2 && wasOn == 1)
    {
        jal(rdram, ctx, runtime, 0x326EE0u);
        retVoid(ctx);
        return;
    }
    ret(ctx, 1);
}
