// 0x19D728 ChunkSplineId(): the type id for "rwID_SPLINE".
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19D728, ChunkSplineId, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 12u);
}
