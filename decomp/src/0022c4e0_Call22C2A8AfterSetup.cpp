// 0x22C4E0 Call22C2A8AfterSetup(a, b, c): 0x22B6B8(a, b, c); then 0x22C2A8(b, &record, the word at gp-0x7C08, c, a),
// record a cleared 16-byte stack record. Returns a (the whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x22C4E0, Call22C2A8AfterSetup, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint64_t a = reg64(ctx, 4), b = reg64(ctx, 5), c = reg64(ctx, 6);
    const uint32_t record = stackFrame.at(0);
    g.st64(stackFrame.at(0x10), reg64(ctx, 31)); // the saved ra right after the record, as the game leaves it
    for (uint32_t i = 0; i < 4; ++i)
        g.st32(record + i * 4, 0);
    call(rdram, ctx, runtime, 0x22B6B8u);
    setReg(ctx, 6, g.ld32(reg(ctx, 28) - 0x7C08u));
    setReg64(ctx, 4, b);
    setReg64(ctx, 7, c);
    setReg64(ctx, 8, a);
    setReg(ctx, 5, record);
    call(rdram, ctx, runtime, 0x22C2A8u);
    setReg64(ctx, 2, a);
    ctx->pc = reg(ctx, 31);
}
