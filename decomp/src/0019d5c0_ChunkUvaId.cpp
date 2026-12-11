// 0x19D5C0 ChunkUvaId(): the type id for "UVA".
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19D5C0, ChunkUvaId, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 43u);
}
