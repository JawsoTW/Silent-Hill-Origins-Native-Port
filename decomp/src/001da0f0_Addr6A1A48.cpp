// 0x1DA0F0 Addr6A1A48(): returns the address 0x6A1A48 (a global).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DA0F0, Addr6A1A48, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x6A1A48u);
}
