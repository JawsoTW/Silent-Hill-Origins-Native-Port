// 0x2EB768 Run2E8E00Mode2A (): 1 when the word at gp-0x7358 is already set; else r = 0x321210(), 0x2E8E00(0, 0, 0, 0x2A, t0 = 0,
// t1 = r, t2 = &that word, t3 = 0), 0x321240(), and returns whether the word is set now
#include "decomp_d.h"

PS2X_DECOMP(0x2EB768, Run2E8E00Mode2A, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t word = reg(ctx, 28) - 0x7358;
    if (g.ld32(word) != 0)
    {
        ret(ctx, 1);
        return;
    }
    jal(rdram, ctx, runtime, 0x321210u);
    const uint64_t r = reg64(ctx, 2);
    setReg64(ctx, 8, 0);
    setReg64(ctx, 9, r);
    setReg(ctx, 10, word);
    setReg64(ctx, 11, 0);
    jal(rdram, ctx, runtime, 0x2E8E00u, {0u, 0u, 0u, 0x2Au});
    jal(rdram, ctx, runtime, 0x321240u);
    ret(ctx, g.ld32(word) != 0 ? 1u : 0u);
}
