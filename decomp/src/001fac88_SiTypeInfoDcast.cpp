// 0x1FAC88 SiTypeInfoDcast(info, target, a, obj, b, c): __si_type_info::dcast: obj when info is target
// (SameNamePtr, 0x1FABB0); otherwise asks the base type (word info+8) through its vtable (base+4, entry +0x10:
// {delta (int16), function at +0x14}) with (base + delta, target, a, obj, b, c).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FAC88, SiTypeInfoDcast, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t info = arg(ctx, 0), target = arg(ctx, 1), a = arg(ctx, 2), obj = arg(ctx, 3);
    const uint32_t b = arg(ctx, 4), c = arg(ctx, 5);
    if (call(rdram, ctx, runtime, 0x1FABB0u) != 0)
    {
        ret(ctx, obj);
        return;
    }
    const uint32_t base = g.ld32(info + 8u);
    const uint32_t vtable = g.ld32(base + 4u);
    const int16_t delta = static_cast<int16_t>(g.ld16(vtable + 0x10u));
    const uint32_t fn = g.ld32(vtable + 0x14u);
    setReg(ctx, 10, base);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {base + static_cast<uint32_t>(static_cast<int32_t>(delta)), target, a, obj, b, c});
    retVoid(ctx);
}
