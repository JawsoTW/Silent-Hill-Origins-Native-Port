// 0x2734D0 GetField10Int(object): the word at object + 0x10 as a sign-extended int (the game loads the doubleword
// and keeps its low half).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2734D0, GetField10Int, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, static_cast<uint32_t>(g.ld64(arg(ctx, 0) + 0x10u)));
}
