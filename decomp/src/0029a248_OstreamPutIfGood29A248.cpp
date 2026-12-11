// 0x29A248 OstreamPutIfGood29A248(stream, c): when the ios state byte (+0x1A) is 0, 0x29B878(the streambuf, c as a signed char); if that
// gives -1 the state becomes 4 (fail); returns stream. (0x29A248 and 0x29A2F0 are the same code.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29A248, OstreamPutIfGood29A248, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0);
    const int32_t c = static_cast<int8_t>(reg(ctx, 5));
    const uint32_t ios = g.ld32(stream);
    setReg(ctx, 5, static_cast<uint32_t>(c));
    setReg(ctx, 4, ios);
    if (g.ld8(ios + 0x1Au) != 0)
        return ret(ctx, stream);
    call(rdram, ctx, runtime, 0x29B878u, {g.ld32(ios)});
    const bool failed = reg64(ctx, 2) == ~0ull;
    setReg(ctx, 3, 0xFFFFFFFFu);
    if (failed)
    {
        const uint32_t state = g.ld32(stream);
        setReg(ctx, 3, state);
        setReg(ctx, 4, 4);
        g.st8(state + 0x1Au, 4);
    }
    return ret(ctx, stream);
}
