// 0x24D348 SetStreamPosition(stream, mode, pos): mode 1: +0xC = 0, +0x10 = pos[1], +0x14 = pos[0]; mode 2: clears
// +0xC/+0x10/+0x14; mode 3: +0xC = +0x10 = pos[1], +0x14 = pos[0]. Returns stream; any other mode reports error
// {1, 0x24A120(0xD)} with 0x24A068 and returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24D348, SetStreamPosition, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    const uint64_t stream = reg64(ctx, 4), mode = reg64(ctx, 5);
    const uint32_t s = static_cast<uint32_t>(stream), pos = arg(ctx, 2);
    if (mode == 2)
    {
        g.st32(s + 0xC, 0);
        g.st32(s + 0x10, 0);
        g.st32(s + 0x14, 0);
    }
    else if (mode == 1)
    {
        g.st32(s + 0xC, 0);
        const uint32_t hi = g.ld32(pos + 4);
        g.st32(s + 0x10, hi);
        const uint32_t lo = g.ld32(pos);
        g.st32(s + 0x14, lo);
        setReg(ctx, 3, lo);
        setReg(ctx, 2, hi);
    }
    else if (mode == 3)
    {
        g.st32(s + 0xC, g.ld32(pos + 4));
        const uint32_t hi = g.ld32(pos + 4);
        g.st32(s + 0x10, hi);
        setReg(ctx, 3, hi);
        const uint32_t lo = g.ld32(pos);
        g.st32(s + 0x14, lo);
        setReg(ctx, 2, lo);
    }
    else
    {
        const uint32_t error = stackFrame.at(0);
        g.st32(error, 1);
        setReg(ctx, 2, 1);
        g.st32(error + 4, call(rdram, ctx, runtime, 0x24A120u, {0xD}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    }
    setReg64(ctx, 2, stream);
    ctx->pc = reg(ctx, 31);
}
