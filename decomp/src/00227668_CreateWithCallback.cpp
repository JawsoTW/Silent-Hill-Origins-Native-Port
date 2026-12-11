// 0x227668 CreateWithCallback(obj, info {fn, result}): returns obj when 0x273488(obj, info) gives 0; else
// info->result = info->fn(obj) and returns obj when that is non-zero, else NULL.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x227668, CreateWithCallback, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0), info = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x273488u);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, obj);
    const uint32_t fn = g.ld32(info);
    setReg(ctx, 2, fn);
    setReg(ctx, 4, obj);
    call(rdram, ctx, runtime, fn);
    const uint64_t got = reg64(ctx, 2);
    setReg64(ctx, 3, got);
    g.st32(info + 4u, static_cast<uint32_t>(got));
    return ret(ctx, got != 0 ? obj : 0u);
}
