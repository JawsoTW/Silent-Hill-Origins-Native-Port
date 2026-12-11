// 0x19D7A8 ChunkRwsName(): the type name "rwID_RWS" (0x69A418).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19D7A8, ChunkRwsName, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x69A418u);
}
