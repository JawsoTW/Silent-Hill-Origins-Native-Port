// 0x2ED7E8 Check70E840With2DDFC8 (...): 1 if 0x2DDFC8(0x70E840) (a static object, other arguments unchanged) returns non-zero, else 0
#include "decomp_d.h"

PS2X_DECOMP(0x2ED7E8, Check70E840With2DDFC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, jal(rdram, ctx, runtime, 0x2DDFC8u, {0x70E840u}) != 0 ? 1u : 0u);
}
