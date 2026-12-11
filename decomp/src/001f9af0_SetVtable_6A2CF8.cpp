// 0x1F9AF0 SetVtable_6A2CF8(obj): constructor body: the vtable (word at obj) = 0x6A2CF8; returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F9AF0, SetVtable_6A2CF8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    st32(rdram, obj, 0x6A2CF8u);
    setReg(ctx, 3, 0x6A2CF8u);
    ret(ctx, obj);
}
