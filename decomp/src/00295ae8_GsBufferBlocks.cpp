// 0x295AE8 GsBufferBlocks(flags, width, height) (all three 16-bit): the size of a width x height buffer in GS
// blocks: width in 64-pixel pages times height in pages (64 lines with flag 2, else 32), doubled unless the current
// GS mode (0x2945E0's first word pair, 48 bits) is 1; returned as a 16-bit number.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x295AE8, GsBufferBlocks, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const int32_t flags = static_cast<int16_t>(arg(ctx, 0));
    const int32_t width = static_cast<int16_t>(arg(ctx, 1));
    const int32_t height = static_cast<int16_t>(arg(ctx, 2));
    setReg(ctx, 6, static_cast<uint32_t>(height) << 16); // the game's a2 at the call
    const uint32_t mode = call(rdram, ctx, runtime, 0x2945E0u);
    const int32_t pagesWide = (width + 63) / 64;
    const int32_t pagesHigh = (flags & 2) ? (height + 63) / 64 : (height + 31) / 32;
    const uint32_t blocks = static_cast<uint32_t>(pagesWide * pagesHigh);
    const bool single = (g.ld64(mode) & 0x0000FFFF0000FFFFull) == 1;
    return ret(ctx, static_cast<uint32_t>(static_cast<int16_t>(single ? blocks : blocks << 1)));
}
