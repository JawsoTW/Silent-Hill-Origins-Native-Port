// 0x29C2A0 AddressOfField34(object) (C++ library): object + 0x34 (only reached through a vtable).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C2A0, AddressOfField34, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    return ret(ctx, arg(ctx, 0) + 0x34u);
}
