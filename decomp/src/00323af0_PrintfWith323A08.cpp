// 0x323AF0 PrintfWith323A08 (fmt, ...): with interrupts off (0x326E90; back on with 0x326EE0 when they were on), runs the formatter 0x322C98(0x323A08,
// &state (a 0 word), -1, fmt, t0 = the other arguments saved as doublewords in a 0xC0-byte stack frame); returns what the last
// call gave
#include "decomp_d.h"

PS2X_DECOMP(0x323AF0, PrintfWith323A08, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xC0);
    const uint32_t fmt = arg(ctx, 0);
    for (int i = 1; i < 8; ++i)
        g.st64(frame.at(0x80 + 8 * i), reg64(ctx, 4 + i));
    g.st32(frame.at(0), 0);
    const uint32_t wasOn = jal(rdram, ctx, runtime, 0x326E90u);
    const uint64_t wasOn64 = reg64(ctx, 2);
    (void)wasOn;
    setReg(ctx, 8, frame.at(0x88));
    jal(rdram, ctx, runtime, 0x322C98u, {0x323A08u, frame.at(0), 0xFFFFFFFFu, fmt});
    if (wasOn64 != 0)
        jal(rdram, ctx, runtime, 0x326EE0u);
    retVoid(ctx);
}
