// 0x19D568 ChunkCbspName(): the type name "rwID_CBSP" (0x69A398).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19D568, ChunkCbspName, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x69A398u);
}
