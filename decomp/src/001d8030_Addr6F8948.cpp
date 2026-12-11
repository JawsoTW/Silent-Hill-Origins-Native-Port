// 0x1D8030 Addr6F8948(): returns the address 0x6F8948 (a global table).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D8030, Addr6F8948, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x6F8948u);
}
