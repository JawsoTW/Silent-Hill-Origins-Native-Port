// 0x19D978 Global339078_19D978(): the word at 0x339078.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19D978, Global339078_19D978, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x339078u));
}
