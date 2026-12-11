// 0x2F9010 MpegGetPicture_2F9010(mpeg): libmpeg's sceMpegGetPicture: decodes until a picture is done. The
// decoder state is mpeg +0x40 (d): d +0 (done) = 0. An image buffer (d +0xEC) not 64-byte aligned is reported
// (ReportFormatted_2FDDC8, "image buffer needs to be aligned to 64byte boundary(0x%08x)") and -1 returned; a
// decoder left aborted (d +0x878) prints "Need to re-setup libipu since sceMpegGetPicture was aborted" and returns
// -1. Then, with d +0x834 = 0, it steps the stream (0x302808: below 0 returns -1; repeated while it reports more
// than 0, d +0x184 differs from d +0xE8 and d +0x858 is set) and acts on the answer: 0 finishes the picture
// (FinishDecode_2FA698, done = 1); 1 starts the counters d +0xB4/+0xB8/+0xBC at 0 and resets the first part
// (ResetByMode_2F9A98 with 0 and d +0xA8, then +0xB4 + 1); 2 and 3/4 reset the next parts (+0xB8 with +0xAC, +0xBC
// with +0xB0). A reset that answers -1 skips the next step. An abort met on the way prints "sceMpegGetPicture is
// aborted" and returns -1; d +0x834 or done ends it with 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2F9010, MpegGetPicture_2F9010, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mpeg = arg(ctx, 0);
    const uint32_t d = g.ld32(mpeg + 0x40);
    g.st32(d, 0);
    const uint32_t image = g.ld32(d + 0xEC);
    if (image & 0x3F)
    {
        call(rdram, ctx, runtime, 0x2FDDC8u, {d, 0x6B05C0u, image});
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    if (g.ld32(d + 0x878) != 0)
    {
        setReg(ctx, 6, image); // (a2 as the game leaves it)
        call(rdram, ctx, runtime, 0x323AF0u, {0x6B0600u});
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    g.st32(d + 0x834, 0);
    setReg(ctx, 6, image); // (a2 as the game leaves it for the first step)
    int32_t step = 1;
    uint32_t reset = 0;
    do
    {
        if (reset != 0xFFFFFFFFu)
        {
            do
            {
                call(rdram, ctx, runtime, 0x302808u, {d});
                step = static_cast<int32_t>(reg(ctx, 2));
                if (step < 0)
                {
                    ret(ctx, 0xFFFFFFFFu);
                    return;
                }
            } while (step != 0 && g.ld32(d + 0x184) != g.ld32(d + 0xE8) && g.ld32(d + 0x858) != 0);
        }
        switch (step)
        {
        case 0:
            call(rdram, ctx, runtime, 0x2FA698u, {mpeg});
            g.st32(d, 1);
            break;
        case 1:
            g.st32(d + 0xBC, 0);
            g.st32(d + 0xB8, 0);
            g.st32(d + 0xB4, 0);
            call(rdram, ctx, runtime, 0x2F9A98u, {mpeg, 0, g.ld32(d + 0xA8)});
            reset = reg(ctx, 2);
            g.st32(d + 0xB4, g.ld32(d + 0xB4) + 1);
            break;
        case 2:
            call(rdram, ctx, runtime, 0x2F9A98u, {mpeg, g.ld32(d + 0xB8), g.ld32(d + 0xAC)});
            reset = reg(ctx, 2);
            g.st32(d + 0xB8, g.ld32(d + 0xB8) + 1);
            break;
        case 3:
        case 4:
            call(rdram, ctx, runtime, 0x2F9A98u, {mpeg, g.ld32(d + 0xBC), g.ld32(d + 0xB0)});
            reset = reg(ctx, 2);
            g.st32(d + 0xBC, g.ld32(d + 0xBC) + 1);
            break;
        default:
            break;
        }
        if (g.ld32(d + 0x878) != 0)
        {
            call(rdram, ctx, runtime, 0x323AF0u, {0x6B0640u});
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        if (g.ld32(d + 0x834) != 0)
            break;
    } while (g.ld32(d) == 0);
    ret(ctx, 1);
}
