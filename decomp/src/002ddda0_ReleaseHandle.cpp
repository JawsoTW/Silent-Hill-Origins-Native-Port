// 0x2DDDA0 ReleaseHandle (obj): unless bit 1 of the byte obj->+0x18 is set, 0x2DC200(obj->+0x10) when it is not 0; then clears
// obj->+0x14 and obj->+0x10 (v0 = the callee's, else the bit test)
#include "decomp_d.h"

PS2X_DECOMP(0x2DDDA0, ReleaseHandle, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t flag = g.ld8(obj + 0x18) & 2u;
    bool called = false;
    if (flag == 0)
    {
        const uint32_t handle = g.ld32(obj + 0x10);
        if (handle != 0)
        {
            jal(rdram, ctx, runtime, 0x2DC200u, {handle});
            called = true;
        }
    }
    g.st32(obj + 0x14, 0);
    g.st32(obj + 0x10, 0);
    if (called)
        retVoid(ctx);
    else
        ret(ctx, flag);
}
