// 0x164EC0 FileStatics_164EC0(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the list at 0x6BF5E0 is set up (func_1FEF98 (0x1FEF98)) and the
// word
// at 0x6BF5E8 = func_1FC9A8 (0x1FC9A8)(0x693ED0); else the list is destroyed (func_1FEFB0 (0x1FEFB0)(list, 2))
#include "ps2x_decomp.h"

PS2X_DECOMP(0x164EC0, FileStatics_164EC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            call(rdram, ctx, runtime, 0x1FEF98u, {0x6BF5E0u});
            g.st32(0x6BF5E8u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x693ED0u}));
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FEFB0u, {0x6BF5E0u, 2});
        }
    }
    retVoid(ctx);
}
