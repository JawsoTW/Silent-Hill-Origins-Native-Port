// 0x280AB8 EnsurePipelineSelected(obj): if obj's plugin flag (offset at gp-0x77E4) is still 0, picks obj's pipeline
// (0x281840 SelectPipeline6C) and sets the flag to 1 when that returned nonzero, else 0. Returns obj (the whole
// register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x280AB8, EnsurePipelineSelected, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t flag = static_cast<uint32_t>(obj) + g.ld32(reg(ctx, 28) - 0x77E4u);
    if (g.ld32(flag) == 0)
    {
        call(rdram, ctx, runtime, 0x281840u);
        g.st32(flag, reg64(ctx, 2) != 0 ? 1u : 0u);
    }
    setReg64(ctx, 2, obj);
    ctx->pc = reg(ctx, 31);
}
