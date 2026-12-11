// 0x2F9A98 ResetByMode (obj, ...): 0x2F9480(obj) when obj->+0x40->+0x184 is 3, else 0x2F95F0(obj) (a1, a2 passed through, a3 = obj)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x2F9A98, ResetByMode, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t mode = g.ld32(g.ld32(static_cast<uint32_t>(obj) + 0x40) + 0x184);
    setReg64(ctx, 7, obj);
    (static_cast<void>(jal(rdram, ctx, runtime, mode == 3 ? 0x2F9480u : 0x2F95F0u)), retVoid(ctx));
}
