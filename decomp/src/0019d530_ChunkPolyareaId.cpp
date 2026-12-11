// 0x19D530 ChunkPolyareaId(): the type id for "rwID_POLYAREA".
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19D530, ChunkPolyareaId, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0xC00u);
}
