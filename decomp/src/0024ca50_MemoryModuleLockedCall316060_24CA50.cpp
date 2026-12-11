// 0x24CA50 MemoryModuleLockedCall316060_24CA50(a0, a1, ...): the memory module's wrapper: calls 0x316060 with the arguments as they came
// and returns its result.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24CA50, MemoryModuleLockedCall316060_24CA50, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame frame(ctx, 0x10);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    call(rdram, ctx, runtime, 0x316060u, {});
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    ctx->pc = reg(ctx, 31);
}
