// 0x1743A8 Collect_1743A8(obj, out): when func_2506C8 (0x2506C8)(obj, out) is out->+4, out->+0 = obj; else
// the search goes on into obj's children: func_2266F0 (0x2266F0)(obj, Collect_1743A8, out); returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1743A8, Collect_1743A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t out = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x2506C8u);
    if (reg64(ctx, 2) == sext(g.ld32(out + 4)))
        g.st32(out, static_cast<uint32_t>(obj));
    else
        call(rdram, ctx, runtime, 0x2266F0u, {static_cast<uint32_t>(obj), 0x1743A8u, out});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
