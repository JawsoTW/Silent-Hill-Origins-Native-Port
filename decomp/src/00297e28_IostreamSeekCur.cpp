// 0x297E28 IostreamSeekCur(stream, off...): 0x29E808(the stream's streambuf, the arguments as given, 1 in the last argument) (a seek
// with direction 1); when that gives -1 sets the fail bit (4) of the ios state byte (+0x1A); returns stream.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x297E28, IostreamSeekCur, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0);
    const uint32_t ios = g.ld32(stream);
    setReg(ctx, 7, 1);
    setReg(ctx, 2, ios);
    setReg(ctx, 4, g.ld32(ios));
    call(rdram, ctx, runtime, 0x29E808u);
    const bool failed = reg64(ctx, 2) == ~0ull;
    setReg(ctx, 3, 0xFFFFFFFFu);
    if (failed)
    {
        const uint32_t state = g.ld32(stream);
        g.st8(state + 0x1Au, g.ld8(state + 0x1Au) | 4u);
        setReg(ctx, 3, state);
    }
    return ret(ctx, stream);
}
