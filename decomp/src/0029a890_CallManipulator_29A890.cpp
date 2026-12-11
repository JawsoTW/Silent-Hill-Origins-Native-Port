// 0x29A890 CallManipulator(stream, manipulator) (C++ library, stream << / >> a stream manipulator such as endl):
// calls manipulator(stream) and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29A890, CallManipulator_29A890, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, arg(ctx, 1));
    ctx->pc = reg(ctx, 31);
}
