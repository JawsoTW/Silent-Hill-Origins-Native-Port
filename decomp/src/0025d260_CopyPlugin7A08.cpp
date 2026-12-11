// 0x25D260 CopyPlugin7A08(obj, src): clears the first three words of obj's plugin data (obj + the offset at
// gp - 0x7A08); when src's plugin data has a word at +0xC, 0x25E440(it, obj); returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25D260, CopyPlugin7A08, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t offset = g.ld32(reg(ctx, 28) - 0x7A08u);
    const uint32_t data = obj + offset, srcData = arg(ctx, 1) + offset;
    g.st32(data + 8u, 0);
    g.st32(data, 0);
    g.st32(data + 4u, 0);
    const uint32_t word = g.ld32(srcData + 0xCu);
    setReg(ctx, 3, data);
    setReg(ctx, 5, srcData);
    setReg(ctx, 4, word);
    setReg(ctx, 2, obj);
    if (word != 0)
        call(rdram, ctx, runtime, 0x25E440u, {word, obj});
    return ret(ctx, obj);
}
