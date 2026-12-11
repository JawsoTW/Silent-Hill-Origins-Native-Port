// 0x325000 LockedEntry72CFC0 (i): 0x324E10() (makes the semaphores), 0x321360(the one at 0x6875E8) (WaitSema), then 0x321340(it)
// (SignalSema); returns entry i (16 bytes each) of the table at 0x72CFC0 for i < 32, else 0
#include "decomp_d.h"

PS2X_DECOMP(0x325000, LockedEntry72CFC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t i = reg64(ctx, 4);
    jal(rdram, ctx, runtime, 0x324E10u);
    jal(rdram, ctx, runtime, 0x321360u, {g.ld32(0x6875E8u)});
    const uint32_t entry = (static_cast<uint32_t>(i) << 4) + 0x72CFC0u;
    jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x6875E8u)});
    ret(ctx, i < 0x20 ? entry : 0u);
}
