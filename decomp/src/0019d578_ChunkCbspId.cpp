// 0x19D578 ChunkCbspId(): the type id for "rwID_CBSP".
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19D578, ChunkCbspId, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x1100u);
}
