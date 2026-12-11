// 0x19D328 ChunkClumpName(): the type name "rwID_CLUMP" (0x69A2E8).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19D328, ChunkClumpName, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x69A2E8u);
}
