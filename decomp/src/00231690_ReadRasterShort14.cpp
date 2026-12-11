// 0x231690 ReadRasterShort14(stream, length, raster): plugin read callback. Only for length 4 and a non-NULL
// pointer whose raster (*raster) is set: reads one word from the stream (0x249EF8 read(stream, buffer, 4)) and stores
// its low halfword at +0x14 of the raster's plugin data (offset at 0x6B416C). Returns stream, or NULL.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x231690, ReadRasterShort14, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40);
    const uint64_t stream = reg64(ctx, 4);
    const uint32_t ref = arg(ctx, 2);
    if (reg64(ctx, 5) != 4 || ref == 0 || g.ld32(ref) == 0)
        return ret(ctx, 0);
    const uint32_t buffer = stackFrame.at(0);
    call(rdram, ctx, runtime, 0x249EF8u, {static_cast<uint32_t>(stream), buffer, 4});
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    const uint32_t value = g.ld16(buffer);
    const uint32_t ext = g.ld32(ref) + g.ld32(0x6B416Cu);
    g.st16(ext + 0x14, static_cast<uint16_t>(value));
    setReg(ctx, 4, g.ld32(0x6B416Cu));
    setReg(ctx, 5, value);
    setReg(ctx, 3, ext);
    setReg64(ctx, 2, stream);
    ctx->pc = reg(ctx, 31);
}

// port 5547: the game's own entry for this callback is 0x231698 (the pointer RegisterPlugins2385A0 hands over; the two
// instructions at 0x231690 only belong to the function list's split, "move v0, 0; nop", and run on into it). The
// census (5546b) found the game going in at 0x231698, which had no hand-written function: recompiled code ran.
PS2X_DECOMP(0x231698, ReadRasterShort14_231698, ps2x_decomp::Calls)
{
    ps2xDecomp_ReadRasterShort14(rdram, ctx, runtime);
}
