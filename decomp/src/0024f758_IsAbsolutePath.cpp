// 0x24F758 IsAbsolutePath(path): 1 when path starts with '\' or with a letter and ':' (the ctype table at
// 0x6B11D0, letter bits 3); 0 otherwise or for NULL.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24F758, IsAbsolutePath, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t path = arg(ctx, 0);
    setReg(ctx, 5, 0);
    if (reg64(ctx, 4) == 0)
        return ret(ctx, 0);
    const int32_t first = static_cast<int8_t>(g.ld8(path));
    setReg(ctx, 3, static_cast<uint32_t>(first));
    if (first == 0x5C)
    {
        setReg(ctx, 5, 1);
        return ret(ctx, 1);
    }
    const uint32_t kind = g.ld8(0x6B11D1u + static_cast<uint32_t>(first)) & 3u;
    setReg(ctx, 3, kind);
    if (kind == 0)
        return ret(ctx, 0);
    const int32_t second = static_cast<int8_t>(g.ld8(path + 1u));
    setReg(ctx, 3, static_cast<uint32_t>(second));
    if (second != 0x3A)
        return ret(ctx, 0);
    setReg(ctx, 5, 1);
    return ret(ctx, 1);
}
