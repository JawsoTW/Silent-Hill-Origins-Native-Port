// 0x2B4B40 FreeAlignedBlock (p): frees an AllocAligned block: the free hook (0x7310D4) with p - (the pad byte at p - 1); the hook
// also sees a1 = its own address, as the game leaves it
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x2B4B40, FreeAlignedBlock, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0);
    const uint32_t hook = g.ld32(0x7310D4u);
    (static_cast<void>(jal(rdram, ctx, runtime, hook, {p - g.ld8(p - 1), hook})), retVoid(ctx));
}
