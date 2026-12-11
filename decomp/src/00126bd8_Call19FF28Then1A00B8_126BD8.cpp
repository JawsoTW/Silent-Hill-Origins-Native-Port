// 0x126BD8 Call19FF28Then1A00B8_126BD8(obj): 0x19FF28(obj + 0x320, obj + 0xD2C, obj->+0x1C8 == 0 ? 1 : 0), then f12 =
// obj->+0xB30 (float), then 0x1A00B8(obj + 0x320, obj + 0xD4C), then GetFloatOf198 (0x102530)(obj), then f12 = call
// 3's float result, then 0x1A00B8(obj + 0x320, obj + 0xD54); returns what the last call returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x126BD8, Call19FF28Then1A00B8_126BD8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t objWhole = reg64(ctx, 4); // a0, all 64 bits
    call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x320, obj + 0xD2C, g.ld32(obj + 0x1C8) == 0 ? 1u : 0u});
    const float t1 = g.ldf(obj + 0xB30);
    ctx->f[12] = t1;
    call(rdram, ctx, runtime, 0x1A00B8u, {obj + 0x320, obj + 0xD4C});
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x102530u);
    const float fres3 = ctx->f[0];
    ctx->f[12] = fres3;
    call(rdram, ctx, runtime, 0x1A00B8u, {obj + 0x320, obj + 0xD54});
    retVoid(ctx);
}
