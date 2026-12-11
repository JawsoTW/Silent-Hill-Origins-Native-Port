// 0x199190 SendPacket_199190(a, b, src): copies the 0x10C-byte block at src into its own frame (32 bytes at a
// time, unaligned-safe when src is not 8-byte aligned), waits for the GS path (GsSyncPath294DC0(0, 0)) and hands
// the copy on: 0x2A59A8(a, b, copy).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x199190, SendPacket_199190, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x140);
    std::memcpy(mem(rdram, frame.at(0x130u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x120u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x110u)), &ctx->r[31], 8);
    const uint32_t sp = frame.at(0u);
    const uint64_t aReg = reg64(ctx, 4), bReg = reg64(ctx, 5);
    const uint32_t src = arg(ctx, 2);
    setReg64(ctx, 16, aReg);
    setReg64(ctx, 17, bReg);
    // the 32-byte chunks go through four registers: a0, a1, a2, t0 (unaligned) or t1, a0, a1, a2 (aligned)
    static const int kUnaligned[4] = {4, 5, 6, 8}, kAligned[4] = {9, 4, 5, 6};
    const int *regs = (src & 7u) != 0 ? kUnaligned : kAligned;
    setReg(ctx, 2, src + 0x100u);
    for (uint32_t o = 0; o < 0x100u; o += 0x20u)
    {
        uint64_t w[4];
        for (int i = 0; i < 4; ++i)
            setReg64(ctx, regs[i], w[i] = g.ldu64(src + o + 8u * i));
        for (int i = 0; i < 4; ++i)
            g.stu64(sp + o + 8u * i, w[i]);
    }
    setReg(ctx, 2, src + 0x100u);
    setReg(ctx, 3, src + 0x100u);
    setReg(ctx, 7, sp + 0x100u);
    setReg64(ctx, 8, g.ldu64(src + 0x100u));
    setReg(ctx, 9, g.ld32(src + 0x108u));
    g.stu64(sp + 0x100u, g.ldu64(src + 0x100u));
    g.st32(sp + 0x108u, g.ld32(src + 0x108u));
    setReg(ctx, 4, 0u);
    setReg(ctx, 5, 0u);
    call(rdram, ctx, runtime, 0x294DC0u, {}); // GsSyncPath294DC0(0, 0)
    setReg64(ctx, 4, aReg);
    setReg64(ctx, 5, bReg);
    setReg(ctx, 6, sp);
    call(rdram, ctx, runtime, 0x2A59A8u, {}); // 0x2A59A8(a, b, copy)
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x130u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x120u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x110u)), 8);
    retVoid(ctx);
}
