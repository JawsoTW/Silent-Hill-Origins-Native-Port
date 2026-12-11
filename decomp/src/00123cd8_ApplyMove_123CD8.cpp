// 0x123CD8 ApplyMove_123CD8(obj, move): for a move with a speed (+0x24 at least 0.001), the flags word (0x10,
// plus 2, 1, 4, 8 and 0x40 from the move's +0x48 bits) gets 0x10 when the body (+0x44) is not in its method
// +0x48/+0x70
// state and, when +0x48/+0x68 says yes, the move has bit 1; then obj's method +0x34/+0xD0 (0, move, &flags, 0; f12 =
// speed) runs, and the body's method +0x48/+0x100 gets its position (+0x48/+0x20) and the offset from the move's
// target
// (+0..+8), with "not grounded" = the 0x10 test failed.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x123CD8, ApplyMove_123CD8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), move = arg(ctx, 1);
    const Frame frame(ctx, 0x90);
    const uint32_t flags = frame.at(0), pos = frame.at(0x10), offset = frame.at(0x20);
    ctx->f[1] = asFloat(0x3A83126Fu); // 0.001
    ctx->f[0] = g.ldf(move + 0x24);
    if (setCC(ctx, FPU_C_OLT_S(ctx->f[0], ctx->f[1])))
    {
        retVoid(ctx);
        return;
    }
    const uint32_t bits = g.ld32(move + 0x48);
    g.st32(flags + 0, 0);
    uint32_t word = (bits >> 1 & 1) != 0 ? 0x12u : 0x10u;
    word = (bits & 1) != 0 ? word | 1 : word & ~1u;
    word = (bits >> 2 & 1) != 0 ? word | 4 : word & ~4u;
    word = (bits >> 3 & 1) != 0 ? word | 8 : word & ~8u;
    word = (bits & 0x16) != 0 ? word | 0x40 : word & ~0x40u;
    const uint32_t body = obj + 0x44;
    uint32_t ground = 1;
    const uint32_t vtable = g.ld32(body + 0x4);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x70));
    const uint32_t method = g.ld32(vtable + 0x74);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, method);
    call(rdram, ctx, runtime, method, {body + delta, body});
    if (reg(ctx, 2) != 0)
        ground = 0;
    else
    {
        const uint32_t vtable2 = g.ld32(body + 0x4);
        const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 0x68));
        const uint32_t method2 = g.ld32(vtable2 + 0x6C);
        setReg(ctx, 3, vtable2);
        setReg(ctx, 2, method2);
        call(rdram, ctx, runtime, method2, {body + delta2});
        if (reg(ctx, 2) != 0 && (g.ld32(move + 0x48) & 1) == 0)
            ground = 0;
    }
    word = ground != 0 ? word | 0x10 : word & ~0x10u;
    g.st32(flags + 4, word);
    ctx->f[12] = g.ldf(move + 0x24);
    const uint32_t vtable3 = g.ld32(obj + 0x34);
    const int32_t delta3 = static_cast<int16_t>(g.ld16(vtable3 + 0xD0));
    const uint32_t method3 = g.ld32(vtable3 + 0xD4);
    setReg(ctx, 3, vtable3);
    setReg(ctx, 2, method3);
    call(rdram, ctx, runtime, method3, {obj + delta3, 0, move, flags, 0});
    const uint32_t vtable4 = g.ld32(body + 0x4);
    const int32_t delta4 = static_cast<int16_t>(g.ld16(vtable4 + 0x20));
    const uint32_t method4 = g.ld32(vtable4 + 0x24);
    setReg(ctx, 3, vtable4);
    setReg(ctx, 2, method4);
    call(rdram, ctx, runtime, method4, {body + delta4, pos});
    ctx->f[2] = FPU_SUB_S(g.ldf(pos + 0), g.ldf(move + 0));
    ctx->f[5] = g.ldf(move + 8);
    ctx->f[3] = g.ldf(move + 0);
    ctx->f[4] = g.ldf(move + 4);
    ctx->f[1] = FPU_SUB_S(g.ldf(pos + 4), ctx->f[4]);
    ctx->f[0] = FPU_SUB_S(g.ldf(pos + 8), ctx->f[5]);
    g.stf(offset + 0, ctx->f[2]);
    g.stf(offset + 4, ctx->f[1]);
    g.stf(offset + 8, ctx->f[0]);
    // the game holds this method in t0 and its offset in v1
    const uint32_t vtable5 = g.ld32(obj + 0x48);
    const int32_t delta5 = static_cast<int16_t>(g.ld16(vtable5 + 0x100));
    const uint32_t method5 = g.ld32(vtable5 + 0x104);
    setReg(ctx, 2, vtable5);
    setReg(ctx, 3, static_cast<uint32_t>(delta5));
    setReg(ctx, 8, method5);
    call(rdram, ctx, runtime, method5, {body + delta5, pos, offset, ground ^ 1});
    retVoid(ctx);
}
