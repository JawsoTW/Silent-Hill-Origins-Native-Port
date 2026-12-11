// 0x303250 LoadObjectFromStream (stream): reads a chunk header (0x249C28(stream, 1, &size, &version)); a version outside 0x35000 .. 0x37002 posts
// error 0x80000004 (0x24A120 / 0x24A068) and gives 0; else reads size bytes into a cleared 0x20-byte record, makes an object
// (0x225270), lets 0x24DC20(0x5C02D0, stream, obj) load it, and sets it from the record: 0x225158 (+0), 0x224EA8 (+8),
// 0x224EF0 (f12 = +0x10), 0x224F30 (f12 = +0x14), obj+0x88 = +0x18, 0x2250D8 (+0x1C); returns the object (0 on failure)
#include "decomp_d.h"

PS2X_DECOMP(0x303250, LoadObjectFromStream, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t sp = reg(ctx, 29), stream = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x249C28u, {stream, 1, sp + 0x30, sp + 0x34});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (g.ld32(sp + 0x34) - 0x35000u >= 0x2003)
    {
        g.st32(sp + 0x20, 1);
        g.st32(sp + 0x24, jal(rdram, ctx, runtime, 0x24A120u, {0x80000004u}));
        jal(rdram, ctx, runtime, 0x24A068u, {sp + 0x20});
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x3124F4u, {sp, 0, 0x20});
    jal(rdram, ctx, runtime, 0x24D518u, {stream, sp, g.ld32(sp + 0x30)});
    if (reg64(ctx, 2) != sext(g.ld32(sp + 0x30)))
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t obj = jal(rdram, ctx, runtime, 0x225270u);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint64_t obj64 = reg64(ctx, 2);
    jal(rdram, ctx, runtime, 0x24DC20u, {0x5C02D0u, stream, obj});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x225158u, {obj, sp});
    jal(rdram, ctx, runtime, 0x224EA8u, {obj, sp | 8});
    ctx->f[12] = g.ldf(sp + 0x10);
    jal(rdram, ctx, runtime, 0x224EF0u, {obj});
    ctx->f[12] = g.ldf(sp + 0x14);
    jal(rdram, ctx, runtime, 0x224F30u, {obj});
    ctx->f[0] = g.ldf(sp + 0x18);
    g.stf(obj + 0x88, ctx->f[0]);
    jal(rdram, ctx, runtime, 0x2250D8u, {obj, g.ld32(sp + 0x1C)});
    setReg64(ctx, 2, obj64);
    retVoid(ctx);
}
