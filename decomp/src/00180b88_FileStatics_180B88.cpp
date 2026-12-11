// 0x180B88 FileStatics_180B88(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize ClearRef_1FEF98 (0x1FEF98)(the static at 0x6BFA68), else
// DeletingDtor_1FEFB0 (0x1FEFB0)(it, 2)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x180B88, FileStatics_180B88, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            call(rdram, ctx, runtime, 0x1FEF98u, {0x6BFA68u});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FEFB0u, {0x6BFA68u, 2});
        }
    }
    retVoid(ctx);
}
