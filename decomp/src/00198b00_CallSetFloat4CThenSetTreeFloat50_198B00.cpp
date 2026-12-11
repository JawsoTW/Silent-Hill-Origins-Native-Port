// 0x198B00 CallSetFloat4CThenSetTreeFloat50_198B00(obj): f12 = 0.01f, then SetFloat4C_2A9C68 (0x2A9C68)(value), then
// f12 = obj->+4 (float), then SetTreeFloat54 (0x2A9D58)(value), then f12 = *obj (float), then SetTreeFloat50
// (0x2A9DE8)(value); returns what the last call returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x198B00, CallSetFloat4CThenSetTreeFloat50_198B00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 2);
    const uint64_t valueWhole = reg64(ctx, 5); // a1, all 64 bits
    setReg64(ctx, 4, valueWhole);
    ctx->f[12] = 0.01f;
    call(rdram, ctx, runtime, 0x2A9C68u);
    const float t1 = g.ldf(obj + 4);
    setReg64(ctx, 4, valueWhole);
    ctx->f[12] = t1;
    call(rdram, ctx, runtime, 0x2A9D58u);
    const float t2 = g.ldf(obj);
    setReg64(ctx, 4, valueWhole);
    ctx->f[12] = t2;
    call(rdram, ctx, runtime, 0x2A9DE8u);
    retVoid(ctx);
}
