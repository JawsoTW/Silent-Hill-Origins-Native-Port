// 0x2DE0C0 SetSource28 (obj, source, size): when bit 0 of obj->+0x48 says the old source is owned, frees it (0x2DC200) when set and
// clears the bit (v0 = -2); then obj->+0x28 = source, +0x24 = size, +0x2C = 0 (v0 = 0 when the bit was clear)
#include "decomp_d.h"

PS2X_DECOMP(0x2DE0C0, SetSource28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), source = arg(ctx, 1), size = arg(ctx, 2);
    uint32_t v0 = 0;
    if (g.ld32(obj + 0x48) & 1u)
    {
        const uint32_t old = g.ld32(obj + 0x28);
        if (old != 0)
            jal(rdram, ctx, runtime, 0x2DC200u, {old});
        v0 = 0xFFFFFFFEu;
        g.st32(obj + 0x48, g.ld32(obj + 0x48) & v0);
    }
    g.st32(obj + 0x28, source);
    g.st32(obj + 0x24, size);
    g.st32(obj + 0x2C, 0);
    ret(ctx, v0);
}
