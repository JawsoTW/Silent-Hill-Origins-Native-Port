// 0x136E48 Update_136E48(obj): func_126F90 (0x126F90)(obj), func_13C3D0 (0x13C3D0)(obj, obj + 0x1880), then
// the 12 bytes at +0x1880 go to +0x1890 and on to +0x18A0, and +0x18D0 = 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x136E48, Update_136E48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x126F90u, {obj});
    call(rdram, ctx, runtime, 0x13C3D0u, {obj, obj + 0x1880});
    for (uint32_t k = 0; k < 12; ++k)
        g.st8(obj + 0x1890 + k, g.ld8(obj + 0x1880 + k));
    for (uint32_t k = 0; k < 12; ++k)
        g.st8(obj + 0x18A0 + k, g.ld8(obj + 0x1890 + k));
    setReg(ctx, 3, g.ld32(obj + 0x18A8));
    g.st32(obj + 0x18D0, 1);
    ret(ctx, 1);
}
