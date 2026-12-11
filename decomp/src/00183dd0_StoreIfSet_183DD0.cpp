// 0x183DD0 StoreIfSet_183DD0(value, out): *out = value when value isn't 0; returns value
#include "ps2x_decomp.h"

PS2X_DECOMP(0x183DD0, StoreIfSet_183DD0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t value = reg64(ctx, 4);
    if (value != 0)
        g.st32(arg(ctx, 1), static_cast<uint32_t>(value));
    setReg64(ctx, 2, value);
    retVoid(ctx);
}
