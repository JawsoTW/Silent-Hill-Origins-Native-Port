// 0x19D4A0 ChunkBodydefId(): the type id for "rwpID_BODYDEF".
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19D4A0, ChunkBodydefId, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x907u);
}
