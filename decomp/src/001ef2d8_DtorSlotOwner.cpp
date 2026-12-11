// 0x1EF2D8 DtorSlotOwner(obj, flags): o = word at obj+0: 0x255FC0(o, 0), 0x1DCE70(o, 0), 0x226348(word at obj+4),
// 0x2554D0(o) (o read again for each); then if flags bit 0 is set, 0x2022E0(obj) (frees it).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EF2D8, DtorSlotOwner, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    call(rdram, ctx, runtime, 0x255FC0u, {g.ld32(obj), 0u});
    call(rdram, ctx, runtime, 0x1DCE70u, {g.ld32(obj), 0u});
    call(rdram, ctx, runtime, 0x226348u, {g.ld32(obj + 4u)});
    call(rdram, ctx, runtime, 0x2554D0u, {g.ld32(obj)});
    if ((flags & 1u) != 0)
    {
        setReg64(ctx, 4, obj64);
        call(rdram, ctx, runtime, 0x2022E0u);
    }
    retVoid(ctx);
}
