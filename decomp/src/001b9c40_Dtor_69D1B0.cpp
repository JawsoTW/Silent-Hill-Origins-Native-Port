// 0x1B9C40 Dtor_69D1B0(obj, flags): destructor of the class with vtable 0x69D1B0 (at +0x258): the object at +0x270
// (if any) is destroyed through its own vtable (word at +0x3C, slot +0x8/+0xC, with flags 3) and cleared, then the
// base destructor 0x1AEEA0(obj, flags) runs.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B9C40, Dtor_69D1B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5); // passed on as the whole register
    setReg(ctx, 2, 0x69D1B0u);
    g.st32(obj + 0x258u, 0x69D1B0u);
    const uint32_t part = g.ld32(obj + 0x270u);
    setReg(ctx, 6, part);
    if (part != 0)
    {
        const uint32_t vtable = g.ld32(part + 0x3Cu);
        const int16_t adjust = static_cast<int16_t>(g.ld16(vtable + 0x8u));
        const uint32_t method = g.ld32(vtable + 0xCu);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {part + static_cast<uint32_t>(adjust), 3u});
        g.st32(obj + 0x270u, 0);
    }
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1AEEA0u, {});
    retVoid(ctx);
}
