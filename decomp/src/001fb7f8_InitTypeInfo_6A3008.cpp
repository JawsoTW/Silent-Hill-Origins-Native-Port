// 0x1FB7F8 InitTypeInfo_6A3008(obj, name): when obj is not 0: name at obj+0, vtable (+4) = 0x6A3008. v0 is left holding
// 0x6A3008 (0x6A0000 when obj is 0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FB7F8, InitTypeInfo_6A3008, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    if (obj == 0)
    {
        ret(ctx, 0x6A0000u);
        return;
    }
    st32(rdram, obj, arg(ctx, 1));
    st32(rdram, obj + 4u, 0x6A3008u);
    ret(ctx, 0x6A3008u);
}
