// 0x19D5B0 ChunkUvaName(): the type name "UVA" (0x69A3A8).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19D5B0, ChunkUvaName, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x69A3A8u);
}
