// 0x196A88 AddressOfField4(value): p + 4 (the address of its second word).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x196A88, AddressOfField4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t value = arg(ctx, 0);
    ret(ctx, value + 4);
}
