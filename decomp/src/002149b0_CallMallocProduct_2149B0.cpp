// 0x2149B0 CallMallocProduct_2149B0(x, n, size): 0x3151C8 (Malloc) with a0 = n * size (R5900 three-operand mult, lo/hi set too), a1/a2 as they are; returns what it returns. 0x10-byte frame: ra +0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2149B0, CallMallocProduct_2149B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    g.st64(sp, reg64(ctx, 31));
    const int64_t product = static_cast<int64_t>(static_cast<int32_t>(arg(ctx, 1))) * static_cast<int32_t>(arg(ctx, 2));
    ctx->lo = sext(static_cast<uint32_t>(product));
    ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
    setReg64(ctx, 4, ctx->lo);
    call(rdram, ctx, runtime, 0x3151C8u);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
