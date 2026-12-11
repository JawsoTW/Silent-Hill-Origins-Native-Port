// 0x2F7DE8 IsChannelNotState3 (i): 1 unless 0x2F8550(the word at 0x7214C8 + i * 0x24 + 4) returns 3
#include "decomp_d.h"

PS2X_DECOMP(0x2F7DE8, IsChannelNotState3, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t entry = 0x7214C8u + arg(ctx, 0) * 0x24;
    ret(ctx, jal(rdram, ctx, runtime, 0x2F8550u, {g.ld32(entry + 4)}) != 3 ? 1u : 0u);
}
