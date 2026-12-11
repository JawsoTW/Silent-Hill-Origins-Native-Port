// 0x29AA78 StreamPutc29AA78(stream, c): 0x29EF40(c as a signed char, the stream's streambuf (the word at stream's +0));
// returns stream. (0x29AA40, 0x29AA78 and 0x29AAB0 are the same code.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29AA78, StreamPutc29AA78, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0);
    const int32_t c = static_cast<int8_t>(reg(ctx, 5));
    const uint32_t obj = g.ld32(stream);
    setReg(ctx, 2, obj);
    call(rdram, ctx, runtime, 0x29EF40u, {static_cast<uint32_t>(c), g.ld32(obj)});
    return ret(ctx, stream);
}
