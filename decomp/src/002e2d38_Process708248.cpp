// 0x2E2D38 Process708248 (): when the word at gp-0x73C0 is set it first calls 0x2E89C8 (an init); if that returns 0 this returns 0,
// else the word is cleared. Then returns 0x2E37C0(0x708248)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x2E2D38, Process708248, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t flag = reg(ctx, 28) - 0x73C0;
    if (g.ld32(flag) != 0)
    {
        if (jal(rdram, ctx, runtime, 0x2E89C8u) == 0)
        {
            ret(ctx, 0);
            return;
        }
        g.st32(flag, 0);
    }
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2E37C0u, {0x708248u})), retVoid(ctx));
}
