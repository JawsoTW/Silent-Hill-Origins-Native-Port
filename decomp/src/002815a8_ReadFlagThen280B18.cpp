// 0x2815A8 ReadFlagThen280B18(stream, unused, obj): reads a 4-byte word with 0x249EF8(stream, &word, 4); NULL when
// that fails; when the word is non-zero runs 0x280B18 InitPluginFlag77E0(obj); returns stream.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2815A8, ReadFlagThen280B18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0), obj = arg(ctx, 2);
    const uint32_t word = stackFrame.at(0);
    setReg(ctx, 5, word);
    setReg(ctx, 6, 4);
    call(rdram, ctx, runtime, 0x249EF8u);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    const uint32_t value = g.ld32(word);
    setReg(ctx, 2, value);
    if (value != 0)
        call(rdram, ctx, runtime, 0x280B18u, {obj});
    return ret(ctx, stream);
}
