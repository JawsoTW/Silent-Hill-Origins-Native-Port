// 0x24CA30 MemoryModuleMalloc_24CA30(a0, a1, ...): the memory module's wrapper: calls 0x3151C8 with the arguments as they came
// and returns its result.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24CA30, MemoryModuleMalloc_24CA30, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame frame(ctx, 0x10);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    call(rdram, ctx, runtime, 0x3151C8u, {});
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    ctx->pc = reg(ctx, 31);
}
