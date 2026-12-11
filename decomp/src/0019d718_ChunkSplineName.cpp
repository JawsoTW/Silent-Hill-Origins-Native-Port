// 0x19D718 ChunkSplineName(): the type name "rwID_SPLINE" (0x69A3F0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19D718, ChunkSplineName, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x69A3F0u);
}
