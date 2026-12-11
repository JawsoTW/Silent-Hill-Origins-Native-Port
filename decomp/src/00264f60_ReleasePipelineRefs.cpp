// 0x264F60 ReleasePipelineRefs(x): counts down the user count at 0x5C1420 (0x5C1418 + 8); at 0 frees the entry array
// at 0x5C1424 (0x2677B0); returns x.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x264F60, ReleasePipelineRefs, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kBase = 0x5C1418u;
    const uint32_t x = arg(ctx, 0);
    const uint32_t count = g.ld32(kBase + 8u) - 1u;
    g.st32(kBase + 8u, count);
    setReg(ctx, 3, kBase);
    setReg(ctx, 2, count);
    if (count == 0)
        call(rdram, ctx, runtime, 0x2677B0u, {kBase + 0xCu});
    return ret(ctx, x);
}
