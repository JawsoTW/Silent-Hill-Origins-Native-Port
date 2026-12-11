// 0x2D44A8 GetMember30 (obj): returns &obj->+0x30 (an embedded member)
#include "decomp_d.h"

PS2X_DECOMP(0x2D44A8, GetMember30, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, arg(ctx, 0) + 0x30);
}
