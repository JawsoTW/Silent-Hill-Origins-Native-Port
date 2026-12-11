// 0x2ECC70 InitIfNeeded2ECC70 (): while the word at gp-0x734C is set, asks 0x2ED328 (its own arguments passed through); a 0 answer is
// returned as is. Otherwise (or once it answers non-zero, which also clears the word) it calls 0x2E37C0 on 0x70E7A0
// and returns that
#include "decomp_d.h"

PS2X_DECOMP(0x2ECC70, InitIfNeeded2ECC70, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t flag = reg(ctx, 28) - 0x734C;
    if (g.ld32(flag) != 0)
    {
        jal(rdram, ctx, runtime, 0x2ED328u);
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
        g.st32(flag, 0);
    }
    jal(rdram, ctx, runtime, 0x2E37C0u, {0x70E7A0u});
    retVoid(ctx); // its v0
}
