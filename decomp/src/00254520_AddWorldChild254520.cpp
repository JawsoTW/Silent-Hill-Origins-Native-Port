// 0x254520 AddWorldChild254520(parent, info): child = 0x255558(parent, info). With no child: clears info +8 and
// returns 0. If the parent has nothing at +4: destroys the child (0x2554D0), reports error {2, 0x24A120(5)} with
// 0x24A068 and returns 0. Otherwise calls 0x255FC0(child) and 0x255888(info +4, child) and returns parent.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x254520, AddWorldChild254520, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50);
    const uint64_t parent = reg64(ctx, 4);
    const uint32_t info = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x255558u);
    const uint64_t childv = reg64(ctx, 2);
    const uint32_t child = static_cast<uint32_t>(childv);
    if (childv == 0)
    {
        g.st32(info + 8, 0);
        return ret(ctx, 0);
    }
    const uint32_t world = g.ld32(static_cast<uint32_t>(parent) + 4);
    if (world == 0)
    {
        call(rdram, ctx, runtime, 0x2554D0u, {child});
        const uint32_t error = stackFrame.at(0);
        setReg(ctx, 3, 2);
        g.st32(error, 2);
        g.st32(error + 4, call(rdram, ctx, runtime, 0x24A120u, {5}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    }
    call(rdram, ctx, runtime, 0x255FC0u, {child, g.ld32(world + 0xA0)});
    call(rdram, ctx, runtime, 0x255888u, {g.ld32(info + 4), child});
    setReg64(ctx, 2, parent);
    ctx->pc = reg(ctx, 31);
}
