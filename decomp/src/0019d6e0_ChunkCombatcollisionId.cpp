// 0x19D6E0 ChunkCombatcollisionId(): the type id for "rwID_COMBATCOLLISION".
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19D6E0, ChunkCombatcollisionId, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0xC02u);
}
