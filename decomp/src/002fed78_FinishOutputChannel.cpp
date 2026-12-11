// 0x2FED78 FinishOutputChannel (dec, ch): for the channel's 0x140-byte block at dec + ch * 0x140: when active (+0x6D8) runs each of its +0x6CC parts'
// two hooks (+0x5C8 / +0x5D8 tables) on the part's records (+0x5A0 + i * 0x1C, +0x48 and +0xB8); warns with 0x2FDD70(dec,
// 0x6B0838) when both +0x6D0 and +0x6DC are set; then hands the output +0x6C8 on: 0x300888(out, +0x5A4) when +0x6D0 is set,
// 0x300888(out, dec+0x830) when +0x6DC is, else 0x300798(out, dec+0x830, +0x5A4) (tail jumps)
#include "decomp_d.h"

PS2X_DECOMP(0x2FED78, FinishOutputChannel, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xB0);
    const uint32_t dec = arg(ctx, 0), ch = arg(ctx, 1), off = ch * 0x140;
    setReg(ctx, 5, off); // a1 = ch * 0x140, as the game leaves it for the first hook
    if (g.ld32(dec + off + 0x6D8) != 0 && static_cast<int32_t>(g.ld32(dec + 0x6CC + off)) > 0)
    {
        for (int32_t i = 0;;)
        {
            const uint32_t rec = dec + 0x5A0 + off + static_cast<uint32_t>(i) * 0x1C;
            const uint32_t hookA = g.ld32(dec + 0x5C8 + off + static_cast<uint32_t>(i) * 4);
            setReg(ctx, 4, rec + 0x48);
            jal(rdram, ctx, runtime, hookA);
            const uint32_t hookB = g.ld32(dec + 0x5D8 + off + static_cast<uint32_t>(i) * 4);
            setReg(ctx, 4, rec + 0xB8);
            jal(rdram, ctx, runtime, hookB);
            i++;
            if (i >= static_cast<int32_t>(g.ld32(dec + 0x6CC + off)))
                break;
        }
    }
    if (g.ld32(dec + 0x6D0 + off) != 0 && g.ld32(dec + off + 0x6DC) != 0)
        jal(rdram, ctx, runtime, 0x2FDD70u, {dec, 0x6B0838u});
    if (g.ld32(dec + 0x6D0 + off) != 0)
    {
        setReg(ctx, 4, g.ld32(dec + 0x6C8 + off));
        setReg(ctx, 5, g.ld32(dec + off + 0x5A4));
        tailJump(ctx, 0x300888u);
    }
    else if (g.ld32(dec + off + 0x6DC) != 0)
    {
        setReg(ctx, 5, g.ld32(dec + 0x830));
        setReg(ctx, 4, g.ld32(dec + 0x6C8 + off));
        tailJump(ctx, 0x300888u);
    }
    else
    {
        setReg(ctx, 5, g.ld32(dec + 0x830));
        setReg(ctx, 4, g.ld32(dec + 0x6C8 + off));
        setReg(ctx, 6, g.ld32(dec + off + 0x5A4));
        tailJump(ctx, 0x300798u);
    }
}
