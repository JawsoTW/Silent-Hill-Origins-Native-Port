// 0x1EC6B8 SetFlag10AndRestart_2(obj, ...): obj+0x10 = 1, then 0x1EAE50(obj, ...) and 0x1EAC28(obj). The same code as 0x1EC668.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EC6B8, SetFlag10AndRestart_2, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    setReg(ctx, 2, 1);
    g.st32(static_cast<uint32_t>(obj) + 0x10u, 1);
    call(rdram, ctx, runtime, 0x1EAE50u);
    setReg64(ctx, 4, obj);
    call(rdram, ctx, runtime, 0x1EAC28u);
    retVoid(ctx);
}
