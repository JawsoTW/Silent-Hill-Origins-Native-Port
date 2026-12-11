// 0x19D4E8 ChunkRagdolldefId(): the type id for "rwpID_RAGDOLLDEF".
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19D4E8, ChunkRagdolldefId, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x909u);
}
