// 0x14CF08 AddNext_14CF08(obj, list): when both are set and list's count (+0) is below 8, func_255FC0
// (0x255FC0)(obj, entry count of the table at list->+8) and the count goes up; returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14CF08, AddNext_14CF08, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t list = arg(ctx, 1);
    if (obj != 0 && list != 0)
    {
        const int32_t n = static_cast<int32_t>(g.ld32(list));
        if (n < 8)
        {
            call(rdram, ctx, runtime, 0x255FC0u, {static_cast<uint32_t>(obj), g.ld32((n << 2) + g.ld32(list + 8))});
            g.st32(list, g.ld32(list) + 1);
        }
    }
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
