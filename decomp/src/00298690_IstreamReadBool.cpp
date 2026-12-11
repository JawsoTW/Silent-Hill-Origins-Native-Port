// 0x298690 IstreamReadBool(stream, out): istream >> bool: reads a number with 0x2980F0(stream, &value, &negative) and, when that
// worked, stores 1 when the value (its -value when negative) is non-zero, else 0, as a word at out; returns stream.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x298690, IstreamReadBool, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0), out = arg(ctx, 1);
    const uint32_t value = stackFrame.at(0);
    call(rdram, ctx, runtime, 0x2980F0u, {stream, value, value | 8u});
    if (reg64(ctx, 2) == 0)
        return ret(ctx, stream);
    if (g.ld32(value + 8u) != 0)
        g.st64(value, 0 - g.ld64(value));
    g.st32(out, g.ld64(value) != 0 ? 1u : 0u);
    return ret(ctx, stream);
}
