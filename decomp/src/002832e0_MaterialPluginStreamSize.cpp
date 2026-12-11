// 0x2832E0 MaterialPluginStreamSize(object): the stream size of the object's 0x67E6E8 plugin data (0 when none): with
// flag 0x1000000 in +8 it is 0x283948's answer; else 4 + 4 * n + 16 * n (n = object +0x14) + 64 * (data +0) + the
// data's +4 + 0x283D20(data, data +4, 4 * n).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2832E0, MaterialPluginStreamSize, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0);
    const uint32_t data = g.ld32(object + g.ld32(0x67E6E8u));
    if (data == 0)
        return ret(ctx, 0);
    if (g.ld32(object + 8u) & 0x1000000u)
    {
        setReg(ctx, 7, data);
        call(rdram, ctx, runtime, 0x283948u);
        ctx->pc = reg(ctx, 31);
        return;
    }
    const uint32_t n = g.ld32(object + 0x14u);
    const uint32_t extra = g.ld32(data + 4u);
    const uint32_t size = extra + 4u + (n << 2) + (n << 4) + (g.ld32(data) << 6);
    setReg(ctx, 7, data);
    const uint32_t more = call(rdram, ctx, runtime, 0x283D20u, {data, extra, n << 2});
    return ret(ctx, size + more);
}
