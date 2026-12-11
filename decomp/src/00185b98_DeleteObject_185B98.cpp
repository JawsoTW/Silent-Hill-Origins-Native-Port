// 0x185B98 DeleteObject_185B98(obj): when obj is set, the virtual call at slot +0x8 of its vtable
// (obj->+0x4) with flags 3 (the deleting destructor); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x185B98, DeleteObject_185B98, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    setReg64(ctx, 6, obj);
    if (obj != 0)
    {
        const uint32_t vtable = g.ld32(static_cast<uint32_t>(obj) + 4);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 8));
        const uint32_t method = g.ld32(vtable + 0xC);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        setReg(ctx, 5, 3);
        setReg(ctx, 4, static_cast<uint32_t>(obj) + static_cast<uint32_t>(delta));
        call(rdram, ctx, runtime, method);
    }
    retVoid(ctx);
}
