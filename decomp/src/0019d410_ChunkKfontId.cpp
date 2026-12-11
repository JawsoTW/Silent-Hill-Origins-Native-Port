// 0x19D410 ChunkKfontId(): the type id for "rwID_KFONT".
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19D410, ChunkKfontId, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x1000u);
}
