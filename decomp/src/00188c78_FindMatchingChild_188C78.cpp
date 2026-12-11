// 0x188C78 FindMatchingChild_188C78(obj, key, out): walks the list obj->+0x114 (node +0 item, +4 next) and asks each
// item's virtual method (vtable +0x30, int16 delta at +0x28, method at +0x2C)(item + delta, key, item); the first
// that says yes goes to *out and 1 is returned; else *out = 0 and 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x188C78, FindMatchingChild_188C78, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 2);
    const uint64_t key = reg64(ctx, 5);
    for (uint32_t node = g.ld32(obj + 0x114); node != 0; node = g.ld32(node + 4))
    {
        const uint32_t item = g.ld32(node);
        const uint32_t vtable = g.ld32(item + 0x30);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x28));
        const uint32_t method = g.ld32(vtable + 0x2C);
        setReg(ctx, 3, vtable);
        setReg(ctx, 4, item + delta);
        setReg64(ctx, 5, key);
        setReg(ctx, 6, item);
        if (call(rdram, ctx, runtime, method) != 0)
        {
            const uint32_t found = g.ld32(node);
            setReg(ctx, 3, found);
            g.st32(out, found);
            ret(ctx, 1);
            return;
        }
    }
    g.st32(out, 0);
    ret(ctx, 0);
}
