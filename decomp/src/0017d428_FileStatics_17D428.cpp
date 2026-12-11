// 0x17D428 FileStatics_17D428(initialize, priority): only for priority 0xFFFF: initialize != 0 clears the refs
// 0x6BF948 and 0x6BF950 (ClearRef (0x1FEF98)), sets the word 0x6BF958 = func_1FC9A8 (0x1FC9A8)(0x6974D0) and makes
// the pool 0x6BF960 (func_1FE1A8 (0x1FE1A8)(0x6BF960, 0x6974D0, 0x17D4D8, 0x50)); initialize == 0 destroys them in
// reverse order (func_1FD730 (0x1FD730)(pool, 2), DeletingDtor (0x1FEFB0)(ref, 2))
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17D428, FileStatics_17D428, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (reg64(ctx, 5) != 0xFFFFu)
        return ret(ctx, 0xFFFFu);
    if (reg64(ctx, 4) != 0)
    {
        call(rdram, ctx, runtime, 0x1FEF98u, {0x6BF948u});
        call(rdram, ctx, runtime, 0x1FEF98u, {0x6BF950u});
        call(rdram, ctx, runtime, 0x1FC9A8u, {0x6974D0u});
        g.st32(0x6BF958u, reg(ctx, 2));
        call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF960u, 0x6974D0u, 0x17D4D8u, 0x50});
    }
    else
    {
        call(rdram, ctx, runtime, 0x1FD730u, {0x6BF960u, 2});
        call(rdram, ctx, runtime, 0x1FEFB0u, {0x6BF950u, 2});
        call(rdram, ctx, runtime, 0x1FEFB0u, {0x6BF948u, 2});
    }
    retVoid(ctx);
}
