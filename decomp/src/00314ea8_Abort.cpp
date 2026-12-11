// TESTED in the never-return (jump-out) mode of kit decomp-0900 (JUMPOUT=1, JUMPOUT_NORET 0x1F63A0): 4000 cases,
// 0 differ, compared at the _exit call. The ordinary kit cannot run it (it never returns).
// 0x314EA8 Abort(): the C library's abort: _exit 0x1F63A0(1). Never returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x314EA8, Abort, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x10);
    g.st64(frame.at(0), reg64(ctx, 31)); // sd ra
    call(rdram, ctx, runtime, 0x1F63A0u, {1u}); // _exit(1)
}
