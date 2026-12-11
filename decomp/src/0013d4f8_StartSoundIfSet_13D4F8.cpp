// 0x13D4F8 StartSoundIfSet_13D4F8(obj): when obj->+0xEC is set, Call1FECD8IfNot701A70_1FF260 (0x1FF260)(obj +
// 0x38, 0x6BF880, 0, 0x8000); returns what that returns, else 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13D4F8, StartSoundIfSet_13D4F8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t on = g.ld32(obj + 0xEC);
    setReg(ctx, 2, on);
    setReg(ctx, 5, 0x6C0000u);
    if (on != 0)
        call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6BF880u, 0, 0x8000});
    retVoid(ctx);
}
