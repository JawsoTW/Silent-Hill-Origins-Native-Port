// 0x19C520 OnEvent19C520(obj, p): h = obj->+0x50; *p == the word at 0x6F8880: no h returns 0x700000 (an
// address's upper half, as the code leaves it), else 0x2E9DA0(h, *p) then returns 0x2E9DD0(obj->+0x50); *p ==
// obj->+0x40: returns 0x2E9D80(obj->+0x50, 2); *p == obj->+0x48: returns 0x2E9D80(obj->+0x50, 1); else returns
// obj->+0x48
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19C520, OnEvent19C520, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint32_t want = g.ld32(0x6F8880u);
    const uint32_t key = g.ld32(p);
    if (key == want)
    {
        const uint32_t h = g.ld32(obj + 0x50);
        if (h == 0)
        {
            ret(ctx, 0x700000u);
            return;
        }
        call(rdram, ctx, runtime, 0x2E9DA0u, {h, key});
        call(rdram, ctx, runtime, 0x2E9DD0u, {g.ld32(obj + 0x50)});
        retVoid(ctx);
        return;
    }
    if (key == g.ld32(obj + 0x40))
    {
        call(rdram, ctx, runtime, 0x2E9D80u, {g.ld32(obj + 0x50), 2});
        retVoid(ctx);
        return;
    }
    const uint32_t k2 = g.ld32(obj + 0x48);
    if (key != k2)
    {
        ret(ctx, k2);
        return;
    }
    call(rdram, ctx, runtime, 0x2E9D80u, {g.ld32(obj + 0x50), 1});
    retVoid(ctx);
}
