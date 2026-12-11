// 0x19D7B8 ChunkRwsId(): the type id for "rwID_RWS".
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19D7B8, ChunkRwsId, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0xC04u);
}
