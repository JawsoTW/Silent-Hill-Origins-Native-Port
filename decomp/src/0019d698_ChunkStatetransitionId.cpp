// 0x19D698 ChunkStatetransitionId(): the type id for "rwID_STATETRANSITION".
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19D698, ChunkStatetransitionId, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0xC01u);
}
