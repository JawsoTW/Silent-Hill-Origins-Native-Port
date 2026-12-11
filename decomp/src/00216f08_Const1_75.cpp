// 0x216F08 Const1_75(): returns the float 1.75 (0x3FE00000).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x216F08, Const1_75, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    fret(ctx, asFloat(0x3FE00000u));
}
