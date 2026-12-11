// 0x15F030 HandleMessage_15F030(obj, msg): msg = {id, data}. After DoNothing_13C2F0 (0x13C2F0): the id +0x90 sets
// the state +0x4C from the mode +0x80 (0 -> 3, 1 -> 4, 2 -> 5), the id +0x98 from the mode +0x88 (0 -> 2, 1 -> 6,
// 2 -> 7), and the id at 0x6F8880 steps it (func_15E9A8 (0x15E9A8)(obj) with data->+8 as
// f12).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x15F030, HandleMessage_15F030, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    call(rdram, ctx, runtime, 0x13C2F0u);
    if (g.ld32(msg) == g.ld32(obj + 0x90))
    {
        switch (static_cast<int32_t>(g.ld32(obj + 0x80)))
        {
        case 0: g.st32(obj + 0x4C, 3); break;
        case 1: g.st32(obj + 0x4C, 4); break;
        case 2: g.st32(obj + 0x4C, 5); break;
        default: break;
        }
    }
    if (g.ld32(msg) == g.ld32(obj + 0x98))
    {
        switch (static_cast<int32_t>(g.ld32(obj + 0x88)))
        {
        case 0: g.st32(obj + 0x4C, 2); break;
        case 1: g.st32(obj + 0x4C, 6); break;
        case 2: g.st32(obj + 0x4C, 7); break;
        default: break;
        }
    }
    if (g.ld32(msg) != g.ld32(0x6F8880u))
        return ret(ctx, 0x700000u);
    const uint32_t data = g.ld32(msg + 4);
    setReg(ctx, 2, data);
    ctx->f[12] = g.ldf(data + 8);
    setReg(ctx, 4, obj);
    // a1 is left as DoNothing_13C2F0 left it
    call(rdram, ctx, runtime, 0x15E9A8u);
    retVoid(ctx);
}
