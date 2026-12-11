// 0x2A3D30 GetMember8_2A3D30 (obj): returns &obj->+8 (an embedded member)
#include "decomp_d.h"

PS2X_DECOMP(0x2A3D30, GetMember8_2A3D30, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, arg(ctx, 0) + 8);
}
