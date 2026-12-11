// 0x106598 SplitName_106598(owner, rec): for a record of kind rec->+0x68 = 4, its name "a.b..." is split at
// the dots with the string helpers in the table at 0x73108C (strchr at +0x1C, strncpy at +0xC): the part before the
// first dot is copied to rec + 0x34, rec->+0x64 = func_197100 (0x197100)(that, its length), rec->+0x68 =
// func_195310 (0x195310)(the part after it, its length up to the next dot); then (every kind) rec->+0x6C =
// func_195160 (0x195160)(owner->+0x4C4, rec->+0x68)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x106598, SplitName_106598, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x90u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0), rec = arg(ctx, 1);
    if (g.ld32(rec + 0x68) == 4)
    {
        const uint32_t dot = call(rdram, ctx, runtime, g.ld32(0x7310A8u), {rec, '.'});
        const uint32_t rest = dot + 1;
        const uint32_t dot2 = call(rdram, ctx, runtime, g.ld32(0x7310A8u), {rest, '.'});
        const uint32_t len = dot - rec;
        const uint32_t len2 = dot2 - 1 - dot;
        call(rdram, ctx, runtime, g.ld32(0x731098u), {rec + 0x34, rec, len});
        g.st8(rec + 0x34 + len, 0);
        g.st32(rec + 0x64, call(rdram, ctx, runtime, 0x197100u, {rec + 0x34, len, len}));
        g.st32(rec + 0x68, call(rdram, ctx, runtime, 0x195310u, {rest, len2}));
    }
    g.st32(rec + 0x6C, call(rdram, ctx, runtime, 0x195160u, {g.ld32(owner + 0x4C4), g.ld32(rec + 0x68)}));
    retVoid(ctx);
}
