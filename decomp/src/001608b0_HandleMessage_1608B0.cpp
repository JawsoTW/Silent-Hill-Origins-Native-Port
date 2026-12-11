// 0x1608B0 HandleMessage_1608B0(obj, msg): the base class (func_13C2F0 (0x13C2F0)(obj, msg)); then when msg->+0
// is the word at 0x6F8880, func_15F4E0 (0x15F4E0)(obj, msg->+4)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1608B0, HandleMessage_1608B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t msg = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C2F0u);
    setReg(ctx, 2, 0x700000u);
    if (g.ld32(msg) == g.ld32(0x6F8880u))
    {
        setReg64(ctx, 4, obj);
        call(rdram, ctx, runtime, 0x15F4E0u, {static_cast<uint32_t>(obj), g.ld32(msg + 4)});
    }
    retVoid(ctx);
}
