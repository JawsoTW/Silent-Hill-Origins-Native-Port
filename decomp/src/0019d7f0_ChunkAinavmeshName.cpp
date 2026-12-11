// 0x19D7F0 ChunkAinavmeshName(): the type name "rwID_AINAVMESH" (0x69A428).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19D7F0, ChunkAinavmeshName, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x69A428u);
}
