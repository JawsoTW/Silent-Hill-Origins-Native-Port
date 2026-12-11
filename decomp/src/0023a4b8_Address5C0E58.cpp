// 0x23A4B8 Address5C0E58(): returns 0x5C0E58 (the address of a game table).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x23A4B8, Address5C0E58, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x5C0E58u);
}
