// 0x299960 OstreamOsfx(stream) (libio ostream::osfx): with the unitbuf flag (0x2000 of the ios flags +0x10) flushes
// the stream (0x299680); with the stdio flag (0x4000) flushes the C files in the stdio block at 0x686CCC (+8 and +0xC,
// 0x313228 fflush).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x299960, OstreamOsfx, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0);
    uint32_t ios = g.ld32(stream);
    uint64_t flags = g.ld64(ios + 0x10u);
    setReg(ctx, 3, ios);
    if (flags & 0x2000u)
    {
        call(rdram, ctx, runtime, 0x299680u);
        ios = g.ld32(stream);
        flags = g.ld64(ios + 0x10u);
        setReg(ctx, 3, ios);
    }
    const uint32_t stdioBit = static_cast<uint32_t>(flags) & 0x4000u;
    setReg(ctx, 2, stdioBit);
    if (stdioBit != 0)
    {
        const uint32_t files = g.ld32(0x686CCCu);
        setReg(ctx, 2, files);
        call(rdram, ctx, runtime, 0x313228u, {g.ld32(files + 8u)});
        const uint32_t files2 = g.ld32(0x686CCCu);
        setReg(ctx, 3, files2);
        call(rdram, ctx, runtime, 0x313228u, {g.ld32(files2 + 0xCu)});
    }
    ctx->pc = reg(ctx, 31);
}
