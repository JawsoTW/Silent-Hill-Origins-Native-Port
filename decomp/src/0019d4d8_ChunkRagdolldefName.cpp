// 0x19D4D8 ChunkRagdolldefName(): the type name "rwpID_RAGDOLLDEF" (0x69A370).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19D4D8, ChunkRagdolldefName, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x69A370u);
}
