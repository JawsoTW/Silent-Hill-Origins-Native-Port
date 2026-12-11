// 0x2F70E8 Call321350OnHandleThenEi (): 0x321350(the word at 0x7214C0), then sync and ei (interrupts on again)
#include "decomp_d.h"

PS2X_DECOMP(0x2F70E8, Call321350OnHandleThenEi, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x10);
    jal(rdram, ctx, runtime, 0x321350u, {g.ld32(0x7214C0u)});
    ctx->cop0_status |= 0x10000; // ei
    retVoid(ctx);
}
