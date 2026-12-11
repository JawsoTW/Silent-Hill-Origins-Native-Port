// 0x1F9A58 SetVtable_6A2CE0(obj): constructor body: the vtable (word at obj) = 0x6A2CE0; returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F9A58, SetVtable_6A2CE0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    st32(rdram, obj, 0x6A2CE0u);
    setReg(ctx, 3, 0x6A2CE0u);
    ret(ctx, obj);
}
