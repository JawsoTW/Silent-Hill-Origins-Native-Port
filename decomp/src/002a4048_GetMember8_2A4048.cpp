// 0x2A4048 GetMember8_2A4048 (obj): returns &obj->+8 (an embedded member)
#include "decomp_d.h"

PS2X_DECOMP(0x2A4048, GetMember8_2A4048, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, arg(ctx, 0) + 8);
}
