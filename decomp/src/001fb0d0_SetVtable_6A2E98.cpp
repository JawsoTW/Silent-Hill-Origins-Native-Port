// 0x1FB0D0 SetVtable_6A2E98(obj): constructor body: the vtable (word at obj) = 0x6A2E98; returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FB0D0, SetVtable_6A2E98, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    st32(rdram, obj, 0x6A2E98u);
    setReg(ctx, 3, 0x6A2E98u);
    ret(ctx, obj);
}
