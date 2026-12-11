// 0x299888 ReturnSelf(object): returns its first argument unchanged (the whole 64-bit register, as daddu copies it).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x299888, ReturnSelf_299888, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg64(ctx, 2, reg64(ctx, 4));
    return retVoid(ctx);
}
