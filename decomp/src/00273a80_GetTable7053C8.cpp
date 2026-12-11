// 0x273A80 GetTable7053C8(): the address of the game table at 0x7053C8.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x273A80, GetTable7053C8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    return ret(ctx, 0x7053C8u);
}
