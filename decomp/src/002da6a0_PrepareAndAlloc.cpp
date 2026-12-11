// 0x2DA6A0 PrepareAndAlloc (obj, &flags, unused, size): unless obj->+0x48 is set, first 0x2E4130(obj, size, bit 2 of flags) (0 when
// that fails); then returns AllocFromSource (0x2E41F8)(obj, size)
#include "decomp_d.h"

PS2X_DECOMP(0x2DA6A0, PrepareAndAlloc, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), size = arg(ctx, 3);
    const uint32_t flags = g.ld32(arg(ctx, 1));
    if (g.ld32(obj + 0x48) == 0)
    {
        jal(rdram, ctx, runtime, 0x2E4130u, {obj, size, (flags >> 2) & 1u});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    jal(rdram, ctx, runtime, 0x2E41F8u, {obj, size});
    retVoid(ctx);
}
