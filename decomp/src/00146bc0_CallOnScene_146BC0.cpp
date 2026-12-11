// 0x146BC0 CallOnScene_146BC0(obj): scene = the word at 0x33870C; CallOnOwnerList_17BA40 (0x17BA40)(scene,
// obj->+0x4C, scene->+0xC); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x146BC0, CallOnScene_146BC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t scene = g.ld32(0x33870Cu);
    setReg(ctx, 3, scene);
    setReg(ctx, 5, g.ld32(arg(ctx, 0) + 0x4C));
    setReg(ctx, 4, scene);
    setReg(ctx, 6, g.ld32(scene + 0xC));
    call(rdram, ctx, runtime, 0x17BA40u);
    retVoid(ctx);
}
