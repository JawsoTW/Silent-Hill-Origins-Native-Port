// 0x1D6100 OnEvent1D6100(obj, event): event 2 -> 0x1D6368(obj, 2) then 0x1D5578(obj, 0xE); event 3 -> 0x1D62E8(obj, 3);
// event 5 -> the virtual function in slot 0x68 of obj's table (word at obj+8): {s16 this-adjust, function at +0x6C},
// as fn(obj + adjust, 5); anything else does nothing (v0 = 5).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D6100, OnEvent1D6100, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), event = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    if (event == 2)
    {
        setReg(ctx, 2, 2);
        call(rdram, ctx, runtime, 0x1D6368u);
        setReg64(ctx, 4, obj64);
        call(rdram, ctx, runtime, 0x1D5578u, {obj, 0xEu});
    }
    else if (event == 3)
    {
        setReg(ctx, 2, 5);
        call(rdram, ctx, runtime, 0x1D62E8u);
    }
    else if (event == 5)
    {
        const uint32_t table = g.ld32(obj + 8u);
        setReg(ctx, 2, table);
        const int16_t adjust = static_cast<int16_t>(g.ld16(table + 0x68u));
        const uint32_t fn = g.ld32(table + 0x6Cu);
        setReg(ctx, 3, fn);
        setReg(ctx, 4, obj + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
        call(rdram, ctx, runtime, fn);
    }
    else
    {
        setReg(ctx, 2, 5);
    }
    retVoid(ctx);
}
