// 0x11D950 UpdateAndMarkIfMatch_11D950(obj, key): func_111A68 (0x111A68)(obj, key); then when key->+0 is
// obj->+0x60, obj->+0x134 = 1 and returns 1; else returns obj->+0x60
#include "ps2x_decomp.h"

PS2X_DECOMP(0x11D950, UpdateAndMarkIfMatch_11D950, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), key = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x111A68u);
    const uint32_t want = g.ld32(key), have = g.ld32(obj + 0x60);
    setReg(ctx, 3, want);
    setReg(ctx, 2, have);
    if (want == have)
    {
        setReg(ctx, 2, 1);
        g.st32(obj + 0x134, 1);
    }
    retVoid(ctx);
}
