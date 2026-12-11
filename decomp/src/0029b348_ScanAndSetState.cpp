// 0x29B348 ScanAndSetState(a, b, c, ios) (C++ library): state = 0 (a stack word); result = 0x29D6D0(a, b, c,
// &state); when ios is set, ORs state into its state byte (+0x1A). Returns result.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29B348, ScanAndSetState, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint64_t ios = reg64(ctx, 7);
    const uint32_t state = stackFrame.at(0);
    g.st32(state, 0);
    setReg(ctx, 7, state);
    call(rdram, ctx, runtime, 0x29D6D0u);
    const uint64_t result = reg64(ctx, 2);
    setReg64(ctx, 4, result);
    if (ios != 0)
    {
        const uint32_t i = static_cast<uint32_t>(ios);
        const uint32_t merged = g.ld8(i + 0x1Au) | g.ld32(state);
        setReg(ctx, 3, g.ld32(state));
        g.st8(i + 0x1Au, static_cast<uint8_t>(merged));
    }
    setReg64(ctx, 2, result);
    ctx->pc = reg(ctx, 31);
}
