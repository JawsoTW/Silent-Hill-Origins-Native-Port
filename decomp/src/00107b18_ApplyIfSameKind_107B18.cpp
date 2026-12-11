// 0x107B18 ApplyIfSameKind_107B18(obj, item): when item->+0 is the kind at 0x6F8880 and obj->+0x20 and
// obj->+0x1C are both set, func_1077C8 (0x1077C8)(obj, item->+0x4) and returns what that returns; else returns the
// value that failed the test
#include "ps2x_decomp.h"

PS2X_DECOMP(0x107B18, ApplyIfSameKind_107B18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), item = arg(ctx, 1);
    const uint32_t kind = g.ld32(0x6F8880u);
    setReg(ctx, 3, kind);
    setReg(ctx, 2, g.ld32(item));
    if (g.ld32(item) == kind)
    {
        setReg(ctx, 2, g.ld32(obj + 0x20));
        if (g.ld32(obj + 0x20) != 0)
        {
            setReg(ctx, 2, g.ld32(obj + 0x1C));
            if (g.ld32(obj + 0x1C) != 0)
            {
                setReg(ctx, 5, g.ld32(item + 4));
                call(rdram, ctx, runtime, 0x1077C8u);
            }
        }
    }
    retVoid(ctx);
}
