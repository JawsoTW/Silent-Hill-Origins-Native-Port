// 0x19D640 ChunkPxaName(): the type name "PXA" (0x69A3B8).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19D640, ChunkPxaName, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x69A3B8u);
}
