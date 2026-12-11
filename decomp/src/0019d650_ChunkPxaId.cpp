// 0x19D650 ChunkPxaId(): the type id for "PXA".
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19D650, ChunkPxaId, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0xA0Au);
}
