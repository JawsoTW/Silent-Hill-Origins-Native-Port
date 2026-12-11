// 0x21AF40 DtorList21B318(list, flags): pops every node off the list at list+0 (next at node+0xC) and passes it to
// 0x21B318; then frees list (operator delete, 0x2022E0) when bit 0 of flags is set.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21AF40, DtorList21B318, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t list = arg(ctx, 0), flags = arg(ctx, 1);
    while (ld32(rdram, list) != 0)
    {
        const uint32_t node = ld32(rdram, list);
        st32(rdram, list, ld32(rdram, node + 0xCu));
        call(rdram, ctx, runtime, 0x21B318u, {node});
    }
    setReg(ctx, 2, flags & 1u);
    if ((flags & 1u) != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {list});
    retVoid(ctx);
}
