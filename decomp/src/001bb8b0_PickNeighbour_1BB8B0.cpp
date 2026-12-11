// 0x1BB8B0 PickNeighbour_1BB8B0(menu, forward, fromHere): finds entry +0x320 in the list *(+0x2DC) +4 (next links at
// +4, back links at +8) and moves two entries on (forward) or back from it (or from its neighbour when fromHere is
// 0). With an entry there it sets +0x354 = 1, +0x358 = 1 going back (0 going forward), takes the first free one of the
// six slots at +0x36C (8 bytes each; -1 when all are used), shows the entry's item there (0x1F1078(slot's +0x368
// word, item, menu + 0x368, f12 = 35, f13 = 1.5443)), marks the slot used and sets +0x350 = the slot. Returns
// 0x1F1078's result, else 1 going forward or the found entry (0 when none) going back.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BB8B0, PickNeighbour_1BB8B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), forward = arg(ctx, 1), fromHere = arg(ctx, 2);
    uint32_t found = g.ld32(g.ld32(menu + 0x2DCu) + 4u);
    if (found != 0)
    {
        const uint32_t want = g.ld32(menu + 0x320u);
        if (forward != 0)
            setReg(ctx, 4, want);
        for (uint32_t i = 0; i != want; ++i)
        {
            found = g.ld32(found + 4u);
            if (found == 0)
                break;
        }
    }
    auto show = [&](uint32_t entry, uint32_t back)
    {
        g.st32(menu + 0x354u, 1);
        g.st32(menu + 0x358u, back);
        const uint32_t item = g.ld32(entry);
        int32_t slot = 0;
        if (g.ld32(menu + 0x36Cu) != 0)
        {
            slot = -1;
            for (int32_t k = 1; k < 6; ++k)
                if (g.ld32(menu + 0x36Cu + static_cast<uint32_t>(k) * 8u) == 0)
                {
                    slot = k;
                    break;
                }
        }
        const uint32_t at = static_cast<uint32_t>(slot) * 8u;
        ctx->f[12] = 35.0f;
        ctx->f[13] = asFloat(0x3FC5ABBFu);
        call(rdram, ctx, runtime, 0x1F1078u, {g.ld32(menu + 0x368u + at), item, menu + 0x368u});
        g.st32(menu + 0x36Cu + at, 1);
        g.st32(menu + 0x350u, static_cast<uint32_t>(slot));
        retVoid(ctx);
    };
    if (forward != 0)
    {
        uint32_t entry = fromHere != 0 ? found : g.ld32(found + 4u);
        setReg(ctx, 7, 3);
        if (entry == 0)
        {
            setReg(ctx, 5, 0);
            ret(ctx, 1);
            return;
        }
        for (uint32_t step = 3; step != 5; )
        {
            entry = g.ld32(entry + 4u);
            ++step;
            setReg(ctx, 7, step);
            if (entry == 0)
            {
                setReg(ctx, 5, 0);
                ret(ctx, 1);
                return;
            }
        }
        show(entry, 0);
        return;
    }
    uint32_t entry = fromHere != 0 ? found : g.ld32(found + 8u);
    setReg(ctx, 4, 1);
    if (entry == 0)
    {
        setReg(ctx, 5, 0);
        ret(ctx, found);
        return;
    }
    for (int32_t left = 1; ; --left)
    {
        entry = g.ld32(entry + 8u);
        if (left == 0)
        {
            if (entry == 0)
            {
                setReg(ctx, 4, 0);
                setReg(ctx, 5, 0);
                ret(ctx, found);
                return;
            }
            show(entry, 1);
            return;
        }
        if (entry == 0)
        {
            setReg(ctx, 4, static_cast<uint32_t>(left - 1));
            setReg(ctx, 5, 0);
            ret(ctx, found);
            return;
        }
    }
}
