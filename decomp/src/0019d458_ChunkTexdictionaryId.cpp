// 0x19D458 ChunkTexdictionaryId(): the type id for "rwID_TEXDICTIONARY".
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19D458, ChunkTexdictionaryId, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 22u);
}
