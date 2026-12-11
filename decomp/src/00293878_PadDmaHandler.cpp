// 0x293878 PadDmaHandler(info) (pad library interrupt handler): when a user callback is set (0x67E728) calls it with
// info+0xC, under the gp the library saved at 0x707900 (the caller's gp is kept in s0 and put back); then sync and ei
// (interrupts back on, cop0 status bit 16). Returns the callback's result, or 0x680000 (the address part the game
// leaves in v0) without one.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x293878, PadDmaHandler, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    st<uint64_t>(rdram, frame.at(0x00), reg64(ctx, 16));
    const uint32_t callback = g.ld32(0x67E728u);
    setReg64(ctx, 3, sext(callback));
    setReg64(ctx, 2, sext(0x680000u));
    if (callback != 0)
    {
        const uint64_t callerGp = reg64(ctx, 28);
        setReg64(ctx, 16, callerGp);
        setReg64(ctx, 28, sext(g.ld32(0x707900u)));
        const uint32_t info = static_cast<uint32_t>(reg64(ctx, 4));
        call(rdram, ctx, runtime, callback, {g.ld32(info + 0xCu)});
        setReg64(ctx, 28, callerGp);
    }
    ctx->cop0_status |= 0x10000; // ei
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x10)));
    setReg64(ctx, 16, ld<uint64_t>(rdram, frame.at(0x00)));
    ctx->pc = reg(ctx, 31);
}
