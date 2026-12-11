// 0x19D838 ChunkAudiocuesName(): the type name "rwID_AUDIOCUES" (0x69A438).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19D838, ChunkAudiocuesName, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x69A438u);
}
