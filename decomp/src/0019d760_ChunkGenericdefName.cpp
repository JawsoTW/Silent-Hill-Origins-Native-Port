// 0x19D760 ChunkGenericdefName(): the type name "rwpID_GENERICDEF" (0x69A400).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19D760, ChunkGenericdefName, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x69A400u);
}
