// 0x3268C8 Tag4Differs72D6A8 (): 1 when the 4 bytes at 0x72D6A8 differ from those at 0x68753C, from those at the pointer
// in 0x6875FC, and 0x68753C's from that pointer's (memcmp each, stopping at the first that matches); else 0
#include "decomp_d.h"

PS2X_DECOMP(0x3268C8, Tag4Differs72D6A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    if (jal(rdram, ctx, runtime, 0x312364u, {0x72D6A8u, 0x68753Cu, 4u}) == 0 ||
        jal(rdram, ctx, runtime, 0x312364u, {0x72D6A8u, g.ld32(0x6875FCu), 4u}) == 0)
    {
        ret(ctx, 0);
        return;
    }
    ret(ctx, jal(rdram, ctx, runtime, 0x312364u, {0x68753Cu, g.ld32(0x6875FCu), 4u}) != 0 ? 1u : 0u);
}
