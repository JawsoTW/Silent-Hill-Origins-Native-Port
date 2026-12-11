// 0x19D608 ChunkCmaId(): the type id for "CMA".
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19D608, ChunkCmaId, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0xA04u);
}
