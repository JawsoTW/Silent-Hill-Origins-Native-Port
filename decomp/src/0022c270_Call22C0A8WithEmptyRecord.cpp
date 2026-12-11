// 0x22C270 Call22C0A8WithEmptyRecord(a, b, c): 0x22C0A8(a, &record, the word at gp-0x7C08, b, c), record a cleared
// 16-byte stack record. Returns what that returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x22C270, Call22C0A8WithEmptyRecord, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t record = stackFrame.at(0);
    g.st64(stackFrame.at(0x10), reg64(ctx, 31)); // the saved ra right after the record, as the game leaves it
    for (uint32_t i = 0; i < 4; ++i)
        g.st32(record + i * 4, 0);
    const uint64_t b = reg64(ctx, 5), c = reg64(ctx, 6);
    setReg64(ctx, 8, c);
    setReg64(ctx, 7, b);
    setReg(ctx, 6, g.ld32(reg(ctx, 28) - 0x7C08u));
    setReg(ctx, 5, record);
    call(rdram, ctx, runtime, 0x22C0A8u);
    ctx->pc = reg(ctx, 31);
}
