// 0x19D520 ChunkPolyareaName(): the type name "rwID_POLYAREA" (0x69A388).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19D520, ChunkPolyareaName, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x69A388u);
}
