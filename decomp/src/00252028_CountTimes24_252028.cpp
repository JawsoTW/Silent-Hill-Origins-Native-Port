// 0x252028 CountTimes24_252028(obj): returns obj+4 (a count) * 0x24 (R5900 three-operand mult: lo/hi set too).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x252028, CountTimes24_252028, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t n = g.ld32(arg(ctx, 0) + 4u);
    setReg(ctx, 3, n);
    const int64_t product = static_cast<int64_t>(static_cast<int32_t>(n)) * 0x24;
    ctx->lo = sext(static_cast<uint32_t>(product));
    ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
    setReg64(ctx, 2, ctx->lo);
    retVoid(ctx);
}
