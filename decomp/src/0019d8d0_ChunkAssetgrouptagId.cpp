// 0x19D8D0 ChunkAssetgrouptagId(): the type id for "rwID_ASSETGROUPTAG".
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19D8D0, ChunkAssetgrouptagId, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0xF00u);
}
