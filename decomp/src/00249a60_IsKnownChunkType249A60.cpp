// 0x249A60 IsKnownChunkType249A60(header): 1 when header->type (+0) is one of 5-11, 14-16, 18, 20 or 26, else 0 (the
// game's switch over types 1-26 through the jump table at 0x6AB720).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x249A60, IsKnownChunkType249A60, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t index = g.ld32(arg(ctx, 0)) - 1u;
    setReg(ctx, 4, index);
    if (index >= 26u)
    {
        setReg(ctx, 3, 0);
        return ret(ctx, 0);
    }
    const uint32_t entry = 0x6AB720u + (index << 2), target = g.ld32(entry);
    setReg(ctx, 3, entry);
    setReg(ctx, 4, target);
    switch (index + 1u)
    {
    case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 14: case 15: case 16: case 18: case 20: case 26:
        return ret(ctx, 1);
    default:
        return ret(ctx, 0);
    }
}
