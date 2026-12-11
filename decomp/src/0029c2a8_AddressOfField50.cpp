// 0x29C2A8 AddressOfField50(object) (C++ library): object + 0x50 (only reached through a vtable).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C2A8, AddressOfField50, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    return ret(ctx, arg(ctx, 0) + 0x50u);
}
