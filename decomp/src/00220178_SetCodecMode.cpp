// 0x220178 SetCodecMode(codec, mode): mode 0 picks the handler at +4 of codec's state (+0x1A8): 0x21FCA8 after
// 0x21FA08(codec) when the info at +0x1C4 has +8 set (and clears state +0x40/+0x44/+0x4C), else 0x220220; either
// way clears state +0x30/+0x34. Mode 2 picks 0x2202D8. Any other mode reports error 4 (codec->err +0x14) and calls
// the error handler codec->err->fn(codec). v0 is left as the game leaves it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x220178, SetCodecMode, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint32_t codec = arg(ctx, 0);
    const uint64_t mode = reg64(ctx, 5);
    const uint32_t state = g.ld32(codec + 0x1A8);
    setReg(ctx, 6, codec);
    if (mode == 0)
    {
        const uint32_t info = g.ld32(codec + 0x1C4);
        const uint32_t flag = g.ld32(info + 8);
        setReg(ctx, 3, flag);
        if (flag != 0)
        {
            g.st32(state + 4, 0x21FCA8u);
            setReg(ctx, 2, 0x21FCA8u);
            call(rdram, ctx, runtime, 0x21FA08u, {codec});
            g.st32(state + 0x40, 0);
            g.st32(state + 0x44, 0);
            g.st32(state + 0x4C, 0);
        }
        else
        {
            g.st32(state + 4, 0x220220u);
            setReg(ctx, 2, 0x220220u);
        }
        g.st32(state + 0x34, 0);
        g.st32(state + 0x30, 0);
    }
    else if (mode == 2)
    {
        g.st32(state + 4, 0x2202D8u);
        setReg(ctx, 2, 0x2202D8u);
    }
    else
    {
        const uint32_t err = g.ld32(codec);
        g.st32(err + 0x14, 4);
        setReg(ctx, 3, 4);
        const uint32_t fn = g.ld32(g.ld32(codec));
        setReg(ctx, 2, g.ld32(codec));
        call(rdram, ctx, runtime, fn, {codec, err});
    }
    ctx->pc = reg(ctx, 31);
}
