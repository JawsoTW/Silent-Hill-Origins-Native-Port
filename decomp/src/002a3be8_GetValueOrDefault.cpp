// 0x2A3BE8 GetValueOrDefault (obj, value): -1 when 0x29F3B8(obj, value) returns -1; else value, or 0x313228(obj->+0x58) when value
// is -1
#include "decomp_d.h"

PS2X_DECOMP(0x2A3BE8, GetValueOrDefault, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t value = reg64(ctx, 5);
    jal(rdram, ctx, runtime, 0x29F3B8u);
    if (reg64(ctx, 2) == ~0ull)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    if (value != ~0ull)
    {
        setReg64(ctx, 2, value);
        retVoid(ctx);
        return;
    }
    jal(rdram, ctx, runtime, 0x313228u, {g.ld32(obj + 0x58)});
    retVoid(ctx);
}
