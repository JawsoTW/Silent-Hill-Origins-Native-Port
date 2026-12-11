// 0x217748 FlushPending28C(obj): nothing when the list at obj+0x28C is empty. Otherwise obj+0x294 =
// 0x2287C8(word obj+0x290, 0, 3); each node of the list (next at node+0x10) goes to 0x216A80(obj, node) and the
// list head steps on; then 0x2282C0(word obj+0x290).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x217748, FlushPending28C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 5, 0);
    if (ld32(rdram, obj + 0x28Cu) == 0)
    {
        ret(ctx, 0);
        return;
    }
    st32(rdram, obj + 0x294u, call(rdram, ctx, runtime, 0x2287C8u, {ld32(rdram, obj + 0x290u), 0u, 3u}));
    while (ld32(rdram, obj + 0x28Cu) != 0)
    {
        const uint32_t node = ld32(rdram, obj + 0x28Cu);
        const uint32_t next = ld32(rdram, node + 0x10u);
        call(rdram, ctx, runtime, 0x216A80u, {obj, node});
        st32(rdram, obj + 0x28Cu, next);
        if (next == 0)
            break;
    }
    call(rdram, ctx, runtime, 0x2282C0u, {ld32(rdram, obj + 0x290u)});
    retVoid(ctx);
}
