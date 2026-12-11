// 0x19D2F0 ChunkAtomicId(): the type id for "rwID_ATOMIC".
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19D2F0, ChunkAtomicId, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 20u);
}
