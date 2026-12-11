// 0x19D338 ChunkClumpId(): the type id for "rwID_CLUMP".
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19D338, ChunkClumpId, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 16u);
}
