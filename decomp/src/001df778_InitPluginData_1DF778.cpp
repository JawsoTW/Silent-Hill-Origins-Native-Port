// 0x1DF778 InitPluginData_1DF778(obj): sets up the plugin data at obj + [0x33E6C8] (when that offset is above 0):
// word +0 = 0, the 12 bytes at +4 copied from 0x6A1C60 and float +0x10 = 1. Returns obj. The offset is read again
// before each part, as the game does.
// (Its funcs2 start 0x1DF770 is the previous function's last stack fixup.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DF778, InitPluginData_1DF778, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t base = static_cast<uint32_t>(obj);
    setReg(ctx, 3, 0x340000u);
    const uint32_t offset = g.ld32(0x33E6C8u);
    setReg64(ctx, 5, obj);
    if (static_cast<int32_t>(offset) > 0)
    {
        g.st32(base + offset, 0u);
        setReg(ctx, 4, 0x6A0000u);
        setReg(ctx, 1, 0x3F800000u);
        ctx->f[0] = 1.0f;
        const uint32_t data = base + g.ld32(0x33E6C8u);
        setReg(ctx, 9, 0x6A1C60u);
        const uint64_t first = g.ldu64(0x6A1C60u);
        const uint32_t last = g.ld32(0x6A1C68u);
        setReg64(ctx, 6, first);
        setReg(ctx, 7, last);
        g.stu64(data + 4u, first);
        g.st32(data + 0xCu, last);
        const uint32_t at = base + g.ld32(0x33E6C8u);
        setReg(ctx, 3, at);
        g.stf(at + 0x10u, 1.0f);
    }
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
