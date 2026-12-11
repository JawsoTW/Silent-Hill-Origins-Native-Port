// 0x19D5F8 ChunkCmaName(): the type name "CMA" (0x69A3B0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19D5F8, ChunkCmaName, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x69A3B0u);
}
