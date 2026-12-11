// 0x2DAB50 GetTable707C20 (): returns the address of the table at 0x707C20
#include "decomp_d.h"

PS2X_DECOMP(0x2DAB50, GetTable707C20, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, 0x707C20u);
}
