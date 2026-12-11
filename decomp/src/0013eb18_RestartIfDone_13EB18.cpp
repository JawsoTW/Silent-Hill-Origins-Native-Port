// 0x13EB18 RestartIfDone_13EB18(obj): when GetField18_107C38 (0x107C38)(obj + 0x4C) is 1 and obj->+0x1C4 is
// set, func_13EBE0 (0x13EBE0)(obj); returns what the last call returned (or the value that failed the test)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13EB18, RestartIfDone_13EB18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x107C38u, {static_cast<uint32_t>(obj) + 0x4Cu});
    setReg(ctx, 3, 1);
    if (reg64(ctx, 2) == 1)
    {
        const uint32_t on = g.ld32(static_cast<uint32_t>(obj) + 0x1C4);
        setReg(ctx, 2, on);
        if (on != 0)
        {
            setReg64(ctx, 4, obj);
            call(rdram, ctx, runtime, 0x13EBE0u);
        }
    }
    retVoid(ctx);
}
