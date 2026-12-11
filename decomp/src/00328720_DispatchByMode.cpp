// 0x328720 DispatchByMode (): when 0x321780() returns 0x2000000, returns 0x328760(); else returns 0x321790() (registers passed through)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x328720, DispatchByMode, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    jal(rdram, ctx, runtime, 0x321780u);
    const uint32_t next = reg64(ctx, 2) == 0x2000000u ? 0x328760u : 0x321790u;
    (static_cast<void>(jal(rdram, ctx, runtime, next)), retVoid(ctx));
}
