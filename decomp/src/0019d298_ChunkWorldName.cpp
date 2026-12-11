// 0x19D298 ChunkWorldName(): the type name "rwID_WORLD" (0x69A2C8).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19D298, ChunkWorldName, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x69A2C8u);
}
