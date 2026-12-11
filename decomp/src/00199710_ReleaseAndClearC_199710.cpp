// 0x199710 ReleaseAndClearC_199710(obj, item): func_198A58 (0x198A58)(item, 3) when item is set; then
// obj->+0xC = 0; returns what the call returned (v0 is left as it was when item is 0)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x199710, ReleaseAndClearC_199710, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t item = reg64(ctx, 5);
    setReg64(ctx, 4, item);
    if (item != 0)
    {
        setReg(ctx, 5, 3);
        call(rdram, ctx, runtime, 0x198A58u);
    }
    g.st32(obj + 0xC, 0);
    retVoid(ctx);
}
