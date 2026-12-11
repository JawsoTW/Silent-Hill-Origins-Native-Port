// 0x178970 Shutdown_178970(obj): func_17B950 (0x17B950)(the object at 0x33870C, obj), func_177B88 (0x177B88)(obj),
// func_1AA078 (0x1AA078)(func_1A9F10 (0x1A9F10)()), func_1AA670 (0x1AA670)(func_1AA4A0 (0x1AA4A0)()), func_1A8850
// (0x1A8850)(0x6F81B0), func_2049A0 (0x2049A0)(obj->+8)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x178970, Shutdown_178970, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x17B950u, {g.ld32(0x33870Cu), obj});
    call(rdram, ctx, runtime, 0x177B88u, {obj});
    call(rdram, ctx, runtime, 0x1AA078u, {call(rdram, ctx, runtime, 0x1A9F10u)});
    call(rdram, ctx, runtime, 0x1AA670u, {call(rdram, ctx, runtime, 0x1AA4A0u)});
    call(rdram, ctx, runtime, 0x1A8850u, {0x6F81B0u});
    call(rdram, ctx, runtime, 0x2049A0u, {g.ld32(obj + 8)});
    retVoid(ctx);
}
