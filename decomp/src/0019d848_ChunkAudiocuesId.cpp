// 0x19D848 ChunkAudiocuesId(): the type id for "rwID_AUDIOCUES".
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19D848, ChunkAudiocuesId, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0xF00u);
}
