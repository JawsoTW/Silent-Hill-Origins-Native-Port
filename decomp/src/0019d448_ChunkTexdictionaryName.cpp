// 0x19D448 ChunkTexdictionaryName(): the type name "rwID_TEXDICTIONARY" (0x69A348).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19D448, ChunkTexdictionaryName, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x69A348u);
}
