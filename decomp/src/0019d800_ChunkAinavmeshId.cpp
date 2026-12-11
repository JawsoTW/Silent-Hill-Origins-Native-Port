// 0x19D800 ChunkAinavmeshId(): the type id for "rwID_AINAVMESH".
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19D800, ChunkAinavmeshId, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0xC08u);
}
