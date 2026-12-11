// 0x25EFE8 Address5C12D0(): returns 0x5C12D0 (the address of a game table).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25EFE8, Address5C12D0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x5C12D0u);
}
