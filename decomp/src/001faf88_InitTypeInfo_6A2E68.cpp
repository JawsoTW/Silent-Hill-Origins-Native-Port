// 0x1FAF88 InitTypeInfo_6A2E68(obj, name, base): {+0 name, +4 vtable 0x6A2E68, +8 base}; returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FAF88, InitTypeInfo_6A2E68, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    st32(rdram, obj, arg(ctx, 1));
    st32(rdram, obj + 8u, arg(ctx, 2));
    st32(rdram, obj + 4u, 0x6A2E68u);
    ret(ctx, obj);
}
