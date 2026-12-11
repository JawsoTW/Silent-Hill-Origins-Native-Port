// 0x1FB1F8 InitTypeInfo_6A2EC8(obj, name): type_info constructor: name at obj+0, vtable (+4) = 0x6A2EC8; returns
// obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FB1F8, InitTypeInfo_6A2EC8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    st32(rdram, obj, arg(ctx, 1));
    st32(rdram, obj + 4u, 0x6A2EC8u);
    setReg(ctx, 3, 0x6A2EC8u);
    ret(ctx, obj);
}
