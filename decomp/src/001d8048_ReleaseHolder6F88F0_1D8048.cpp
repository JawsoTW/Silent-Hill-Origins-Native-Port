// 0x1D8048 ReleaseHolder6F88F0_1D8048(): when the flag at 0x339D8C is set, lets go of the holder at 0x6F88F0: unless
// it is the shared one at 0x701A70 or empty, NotifyAndRelease(&{holder, 0}).
// (Its funcs2 start 0x1D8040 is the previous function's last stack fixup.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D8048, ReleaseHolder6F88F0_1D8048, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[31], 8);
    const uint32_t sp = frame.at(0u);
    setReg(ctx, 2, 0x340000u);
    const uint32_t on = g.ld32(0x339D8Cu);
    setReg(ctx, 3, on);
    if (on != 0)
    {
        setReg(ctx, 2, 0x700000u);
        setReg(ctx, 4, 0x700000u);
        const uint32_t holder = g.ld32(0x6F88F0u);
        const uint32_t shared = g.ld32(0x701A70u);
        setReg(ctx, 5, holder);
        setReg(ctx, 3, shared);
        if (holder != shared)
        {
            setReg(ctx, 2, g.ld32(holder));
            setReg(ctx, 4, sp);
            if (g.ld32(holder) != 0)
            {
                g.st32(sp, holder);
                g.st32(sp + 4u, 0u);
                call(rdram, ctx, runtime, 0x1FF460u, {}); // NotifyAndRelease(&{holder, 0})
            }
        }
    }
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x10u)), 8);
    retVoid(ctx);
}
