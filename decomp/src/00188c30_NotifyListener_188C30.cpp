// 0x188C30 NotifyListener_188C30(obj, unused, second): listener = obj->+0x10C when second is set, else
// obj->+0x108; when there is one, the virtual call at slot +0x20 of its vtable (listener->+0x30) and returns 1; else
// returns 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x188C30, NotifyListener_188C30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t listener = g.ld32(obj + (reg64(ctx, 6) != 0 ? 0x10Cu : 0x108u));
    setReg(ctx, 6, listener);
    if (listener == 0)
    {
        ret(ctx, 0);
        return;
    }
    {
        const uint32_t vtable = g.ld32(listener + 0x30);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x20));
        const uint32_t method = g.ld32(vtable + 0x24);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        setReg(ctx, 4, listener + static_cast<uint32_t>(delta));
        call(rdram, ctx, runtime, method);
    }
    ret(ctx, 1);
}
