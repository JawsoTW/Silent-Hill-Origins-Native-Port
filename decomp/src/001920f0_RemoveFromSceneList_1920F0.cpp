// 0x1920F0 RemoveFromSceneList_1920F0(obj): RemoveAt188BD8_188B68 (0x188B68)(the list at 0x338AC0, obj),
// AimOrIdle_1892E8 (0x1892E8)(obj, obj->+0xFC), then obj->+0xFC = 0; returns what the second call returned
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1920F0, RemoveFromSceneList_1920F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    setReg(ctx, 2, 0x340000u);
    setReg64(ctx, 5, obj);
    call(rdram, ctx, runtime, 0x188B68u, {g.ld32(0x338AC0u)});
    setReg(ctx, 5, g.ld32(static_cast<uint32_t>(obj) + 0xFC));
    setReg64(ctx, 4, obj);
    call(rdram, ctx, runtime, 0x1892E8u);
    g.st32(static_cast<uint32_t>(obj) + 0xFC, 0);
    retVoid(ctx);
}
