// 0x19D400 ChunkKfontName(): the type name "rwID_KFONT" (0x69A338).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19D400, ChunkKfontName, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x69A338u);
}
