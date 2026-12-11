// 0x15A778 ResetPose_15A778(obj): resets the transform block at obj+0x220 (rows 1,0,0 / 0,1,0 / 0,0,1, the rest 0),
// sets flags 0x20003 in +0x22C, copies the 12 bytes at +0x1D0 to +0x250, then for each of the +0x280 entries at +0x35C
// (0x38 bytes each): with +0x30 set, ModuleHook8 (0x24EBA8)(entry + 0x18, entry + 0xC, obj + 0x220); otherwise it
// clears +0x24..+0x2C and calls ModuleHook8(entry + 0x18, entry, obj + 0x1A0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x15A778, ResetPose_15A778, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    const uint32_t m = obj + 0x220;
    g.stf(m + 0x28, 1.0f);
    g.stf(m + 0x14, 1.0f);
    g.stf(m + 0x00, 1.0f);
    for (uint32_t off : {0x10u, 0x08u, 0x04u, 0x24u, 0x20u, 0x18u, 0x34u, 0x38u, 0x30u})
        g.stf(m + off, 0.0f);
    g.st32(obj + 0x22C, g.ld32(obj + 0x22C) | 0x20003u);
    g.stu64(obj + 0x250, g.ldu64(obj + 0x1D0));
    const uint32_t lastWord = g.ld32(obj + 0x1D8);
    g.st32(obj + 0x258, lastWord);
    ctx->f[0] = 0.0f;
    ctx->f[1] = 1.0f;
    setReg(ctx, 3, lastWord);
    const int32_t count = static_cast<int32_t>(g.ld32(obj + 0x280));
    if (count <= 0)
        return ret(ctx, static_cast<uint32_t>(count));
    uint32_t entry = g.ld32(obj + 0x35C);
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(obj + 0x280)); ++i, entry += 0x38)
    {
        if (g.ld32(entry + 0x30) != 0)
            call(rdram, ctx, runtime, 0x24EBA8u, {entry + 0x18, entry + 0xC, m});
        else
        {
            g.st32(entry + 0x24, 0);
            g.st32(entry + 0x28, 0);
            g.st32(entry + 0x2C, 0);
            call(rdram, ctx, runtime, 0x24EBA8u, {entry + 0x18, entry, obj + 0x1A0});
        }
    }
    ret(ctx, 0u);
}
