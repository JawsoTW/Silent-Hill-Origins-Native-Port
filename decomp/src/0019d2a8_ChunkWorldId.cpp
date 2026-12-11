// 0x19D2A8 ChunkWorldId(): the type id for "rwID_WORLD".
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19D2A8, ChunkWorldId, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 11u);
}
