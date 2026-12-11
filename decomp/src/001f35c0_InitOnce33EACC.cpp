// 0x1F35C0 InitOnce33EACC(): runs once (flag word at 0x33EACC; returns it when already set). Sets the flag, calls
// 0x1F31D0(), then v = 0x1F3040(0x6A2580, buffer, 0, 0) with a 0x100-byte buffer on the stack (0x120-byte frame:
// return address at +0x100, s0 at +0x110); if v is set, the word at +0x24 of 0x2052A8(v, 0, 0) = 1. Then
// 0x1B24A0(word 0x339168) and 0x1AFD58(word 0x339168).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F35C0, InitOnce33EACC, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x120);
    uint64_t s0[2];
    std::memcpy(s0, &ctx->r[16], 16);
    g.st64(f.at(0x110), s0[0]);
    g.st64(f.at(0x118), s0[1]);
    g.st64(f.at(0x100), reg64(ctx, 31));
    const uint32_t done = g.ld32(0x33EACCu);
    setReg(ctx, 2, done);
    setReg(ctx, 3, 0x340000u);
    if (done != 0)
    {
        retVoid(ctx);
        return;
    }
    g.st32(0x33EACCu, 1);
    call(rdram, ctx, runtime, 0x1F31D0u);
    call(rdram, ctx, runtime, 0x1F3040u, {0x6A2580u, f.at(0), 0u, 0u});
    const uint64_t v = reg64(ctx, 2);
    setReg64(ctx, 4, v);
    if (v != 0)
    {
        setReg(ctx, 5, 0);
        setReg(ctx, 6, 0);
        call(rdram, ctx, runtime, 0x2052A8u);
        g.st32(reg(ctx, 2) + 0x24u, 1);
    }
    call(rdram, ctx, runtime, 0x1B24A0u, {g.ld32(0x339168u)});
    call(rdram, ctx, runtime, 0x1AFD58u, {g.ld32(0x339168u)});
    retVoid(ctx);
}
