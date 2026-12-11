// 0x19D770 ChunkGenericdefId(): the type id for "rwpID_GENERICDEF".
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19D770, ChunkGenericdefId, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x90Bu);
}
