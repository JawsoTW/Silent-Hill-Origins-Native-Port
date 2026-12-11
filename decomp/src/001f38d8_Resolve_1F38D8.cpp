// 0x1F38D8 Resolve_1F38D8(req): by state +0xC: 1 runs 0x1522A0() and 0x1F4210(); 3 runs 0x1F4058(req); 2 looks for
// key req+0: the root of the tree at *0x33EAF8 (+0x10) matches by the compare function *0x7310B8(key, node+0) and
// counts unless its state +0xC is 2; otherwise each child (+0x1C, siblings at +0x24) is searched by
// 0x1F3FA0(child, key, 1); a found node goes to 0x1F4058(node).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F38D8, Resolve_1F38D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t req = arg(ctx, 0);
    const uint32_t state = g.ld32(req + 0xCu);
    setReg(ctx, 3, state);
    setReg(ctx, 2, static_cast<int32_t>(state) < 2 ? 1u : 0u);
    if (state == 1)
    {
        call(rdram, ctx, runtime, 0x1522A0u, {});
        call(rdram, ctx, runtime, 0x1F4210u, {});
        retVoid(ctx);
        return;
    }
    if (static_cast<int32_t>(state) < 2)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, 3);
    if (state == 3)
    {
        call(rdram, ctx, runtime, 0x1F4058u, {});
        retVoid(ctx);
        return;
    }
    if (state != 2)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t key = g.ld32(req);
    const uint32_t tree = g.ld32(0x33EAF8u);
    const uint32_t cmp = g.ld32(0x7310B8u);
    setReg(ctx, 3, 0x730000u);
    uint32_t node = g.ld32(tree + 0x10u);
    uint32_t found = 0;
    if (call(rdram, ctx, runtime, cmp, {key, g.ld32(node)}) == 0)
    {
        setReg(ctx, 2, g.ld32(node + 0xCu) ^ 2u);
        if ((g.ld32(node + 0xCu) ^ 2u) != 0)
            found = node;
    }
    node = g.ld32(node + 0x1Cu);
    if (found == 0)
    {
        setReg(ctx, 4, node);
        while (node != 0)
        {
            found = call(rdram, ctx, runtime, 0x1F3FA0u, {node, key, 1});
            node = g.ld32(node + 0x24u);
            if (found != 0)
                break;
            setReg(ctx, 4, node);
        }
    }
    if (found != 0)
        call(rdram, ctx, runtime, 0x1F4058u, {found});
    retVoid(ctx);
}
