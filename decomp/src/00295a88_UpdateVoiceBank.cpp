// 0x295A88 UpdateVoiceBank(state, bank): b = bank & 1; 0x294A80(state + b * 0x28), then 0x295BB0(state + 0x1C0) for
// bank 1 or 0x295BB0(state + 0x50) for bank 0. Returns what that returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x295A88, UpdateVoiceBank, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t state = arg(ctx, 0);
    const uint32_t bank = arg(ctx, 1) & 1u;
    setReg(ctx, 2, bank * 0x28u); // mult
    call(rdram, ctx, runtime, 0x294A80u, {state + bank * 0x28u});
    call(rdram, ctx, runtime, 0x295BB0u, {state + (bank != 0 ? 0x1C0u : 0x50u)});
    ctx->pc = reg(ctx, 31);
}
