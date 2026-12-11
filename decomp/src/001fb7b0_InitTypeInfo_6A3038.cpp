// 0x1FB7B0 InitTypeInfo_6A3038(obj, name, a, b): when obj is not 0: {+0 name, +4 vtable 0x6A3038, +8 b, +0xC a}.
// v0 is left holding 0x6A3038 (0x6A0000 when obj is 0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FB7B0, InitTypeInfo_6A3038, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    if (obj == 0)
    {
        ret(ctx, 0x6A0000u);
        return;
    }
    st32(rdram, obj + 0xCu, arg(ctx, 2));
    st32(rdram, obj, arg(ctx, 1));
    st32(rdram, obj + 4u, 0x6A3038u);
    st32(rdram, obj + 8u, arg(ctx, 3));
    ret(ctx, 0x6A3038u);
}
