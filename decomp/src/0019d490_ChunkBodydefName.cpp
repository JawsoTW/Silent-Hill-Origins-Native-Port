// 0x19D490 ChunkBodydefName(): the type name "rwpID_BODYDEF" (0x69A360).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19D490, ChunkBodydefName, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x69A360u);
}
