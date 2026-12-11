// 0x1F6960 StartOnce_1F68B0(...): the first time (word at 0x701A00 is 0) sets that word to 1 and goes on to
// 0x1F68B0 (a tail call, arguments passed on); later calls just return 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F6960, StartOnce_1F68B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (g.ld32(0x701A00u) != 0)
    {
        ret(ctx, 1);
        return;
    }
    g.st32(0x701A00u, 1);
    setReg(ctx, 2, 1);
    call(rdram, ctx, runtime, 0x1F68B0u);
    retVoid(ctx);
}
