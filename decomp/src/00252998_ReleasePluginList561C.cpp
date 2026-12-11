// 0x252998 ReleasePluginList561C(obj): when obj's plugin data (obj + the offset at 0x73561C) is active (+4), runs
// 0x2531B0(entry + 0xC) over its list at +0x24 (next at +0x58), then 0x253150(the list head) and clears +4.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x252998, ReleasePluginList561C, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t offset = g.ld32(0x73561Cu);
    const uint32_t data = arg(ctx, 0) + offset;
    const uint32_t active = g.ld32(data + 4u);
    setReg(ctx, 3, offset);
    setReg(ctx, 2, active);
    if (active == 0)
    {
        ctx->pc = reg(ctx, 31);
        return;
    }
    for (uint32_t entry = g.ld32(data + 0x24u); entry != 0; entry = g.ld32(entry + 0x58u))
        call(rdram, ctx, runtime, 0x2531B0u, {entry + 0xCu});
    call(rdram, ctx, runtime, 0x253150u, {data + 0x24u});
    g.st32(data + 4u, 0);
    ctx->pc = reg(ctx, 31);
}
