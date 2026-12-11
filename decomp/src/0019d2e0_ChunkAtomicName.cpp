// 0x19D2E0 ChunkAtomicName(): the type name "rwID_ATOMIC" (0x69A2D8).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19D2E0, ChunkAtomicName, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x69A2D8u);
}
