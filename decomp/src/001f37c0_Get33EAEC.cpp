// 0x1F37C0 Get33EAEC(): the word at 0x33EAEC.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F37C0, Get33EAEC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x33EAECu));
}
