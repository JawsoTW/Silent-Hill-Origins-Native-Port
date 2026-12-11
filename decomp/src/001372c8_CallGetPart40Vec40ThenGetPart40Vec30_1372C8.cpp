// 0x1372C8 CallGetPart40Vec40ThenGetPart40Vec30_1372C8(obj): GetPart40Vec40 (0x13C308)(a0 as it came, obj + 0x88),
// then GetPart40Vec30 (0x13C3D0)(obj, obj + 0x94), then obj->+0xBC (byte) = 0x83, then returns obj + 0x88
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1372C8, CallGetPart40Vec40ThenGetPart40Vec30_1372C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t objWhole = reg64(ctx, 4); // a0, all 64 bits
    setReg(ctx, 5, obj + 0x88);
    call(rdram, ctx, runtime, 0x13C308u);
    setReg64(ctx, 4, objWhole);
    setReg(ctx, 5, obj + 0x94);
    call(rdram, ctx, runtime, 0x13C3D0u);
    g.st8(obj + 0xBC, 0x83u);
    ret(ctx, obj + 0x88);
}
