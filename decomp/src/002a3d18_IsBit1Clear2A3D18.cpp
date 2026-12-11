// 0x2A3D18 IsBit1Clear2A3D18 (obj): 1 if bit 1 of obj->+0x8 is clear, else 0
#include "decomp_d.h"

PS2X_DECOMP(0x2A3D18, IsBit1Clear2A3D18, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, ((static_cast<int32_t>(g.ld32(arg(ctx, 0) + 0x8)) >> 1) ^ 1) & 1);
}
