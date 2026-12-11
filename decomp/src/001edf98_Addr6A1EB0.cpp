// 0x1EDF98 Addr6A1EB0(): returns the address 0x6A1EB0 (a global).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EDF98, Addr6A1EB0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x6A1EB0u);
}
