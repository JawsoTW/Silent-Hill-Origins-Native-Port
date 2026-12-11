// 0x1BE3C0 Pick_1BE3C0(obj): with +0x324 > 0: 0x1BC490(+0x360, the first word of entry +0x320 in the list at
// obj+0x2DC (next at +4), or the word at 0 when there is no such entry, obj+0x2F0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BE3C0, Pick_1BE3C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 7, obj);
    setReg(ctx, 2, g.ld32(obj + 0x324u));
    setReg(ctx, 3, 0);
    if (static_cast<int32_t>(g.ld32(obj + 0x324u)) <= 0)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, g.ld32(obj + 0x2DCu));
    uint32_t node = g.ld32(g.ld32(obj + 0x2DCu) + 4u);
    uint32_t index = 0;
    if (node != 0)
    {
        const uint32_t want = g.ld32(obj + 0x320u);
        setReg(ctx, 2, want);
        while (index != want)
        {
            node = g.ld32(node + 4u);
            ++index;
            if (node == 0)
                break;
        }
    }
    setReg(ctx, 3, index);
    call(rdram, ctx, runtime, 0x1BC490u, {g.ld32(obj + 0x360u), g.ld32(node), obj + 0x2F0u});
    retVoid(ctx);
}
