// 0x1491E0 TakeTarget_1491E0(obj): asks the message +0xE0 for a target (func_1FF460 (0x1FF460), answer in the
// second word); with one: +0x124 = it, its frame's position (+0x40 -> +0x30..+0x3B) goes to +0x128, +0x134 = 0,
// +0x138 =
// +0x114 and the direction +0x184 = 1 or -1 (whether +0x114 is at least 0), its 0x40-byte matrix (+0x40 -> +0x10) to
// +0x140, func_1FF260 (0x1FF260)(obj + 0x38, 0x6F8880, 0, 0x8000) and +0x180 = 1; returns 1 (0 without a target).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1491E0, TakeTarget_1491E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    const uint32_t msg = frame.at(0);
    const uint32_t to = g.ld32(obj + 0xE0);
    g.st32(msg + 4, 0);
    g.st32(msg, to);
    if (to != g.ld32(0x701A70u) && g.ld32(to) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {msg});
    const uint32_t target = g.ld32(msg + 4);
    if (target == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(obj + 0x124, target);
    ctx->f[2] = -1.0f;
    const uint32_t pos = g.ld32(target + 0x40);
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(obj + 0x128 + i, g.ld32(pos + 0x30 + i));
    g.st32(obj + 0x134, 0);
    ctx->f[0] = g.ldf(obj + 0x114);
    ctx->f[1] = g.ldf(obj + 0x134);
    const bool ahead = setCC(ctx, FPU_C_OLE_S(ctx->f[1], ctx->f[0]));
    g.stf(obj + 0x138, ctx->f[0]);
    if (ahead)
        ctx->f[2] = 1.0f;
    g.stf(obj + 0x184, ctx->f[2]);
    const uint32_t from = g.ld32(obj + 0x40) + 0x10;
    for (uint32_t i = 0; i < 0x40; i += 4)
        g.st32(obj + 0x140 + i, g.ld32(from + i));
    setReg64(ctx, 8, g.ld64(from + 0x20)); // t0 / t1 / t2: left by the 64-bit copy
    setReg64(ctx, 9, g.ld64(from + 0x28));
    setReg64(ctx, 10, g.ld64(from + 0x30));
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
    g.st32(obj + 0x180, 1);
    ret(ctx, 1);
}
