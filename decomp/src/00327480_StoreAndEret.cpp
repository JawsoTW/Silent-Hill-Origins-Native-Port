// 0x327480 StoreAndEret (addr, word): with interrupts off, sets Status ERL (and EXL clear) keeping EIE as it was, stores word at
// addr, then returns to the caller through ErrorEPC = ra and eret (which clears ERL again)
#include "decomp_d.h"

PS2X_DECOMP(0x327480, StoreAndEret, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t was = ctx->cop0_status & 0x10000u;
    if (was != 0)
        do
            ctx->cop0_status &= ~0x10000u; // di; sync.p
        while ((ctx->cop0_status & 0x10000u) != 0);
    const uint32_t status = ((ctx->cop0_status | 6u) ^ 2u) | was;
    setReg(ctx, 2, status);
    setReg(ctx, 3, was);
    setReg(ctx, 6, 0x10000u);
    ctx->cop0_status = status & 0xFF57FFFFu; // mtc0 Status
    g.st32(arg(ctx, 0), arg(ctx, 1));
    ctx->cop0_errorepc = reg(ctx, 31);
    // eret
    if (ctx->cop0_status & 0x4u)
    {
        ctx->pc = ctx->cop0_errorepc;
        ctx->cop0_status &= ~0x4u;
    }
    else
    {
        ctx->pc = ctx->cop0_epc;
        ctx->cop0_status &= ~0x2u;
    }
    runtime->clearLLBit(ctx);
}
