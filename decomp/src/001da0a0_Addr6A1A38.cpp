// 0x1DA0A0 Addr6A1A38(): returns the address 0x6A1A38 (a global).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DA0A0, Addr6A1A38, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x6A1A38u);
}
