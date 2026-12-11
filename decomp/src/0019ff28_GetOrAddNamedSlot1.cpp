// 0x19FF28 GetOrAddNamedSlot1(tab, ref, value): ref = {+0 name, +4 the slot once found}; the slot is
// ref->+4, else FindEntryByName20 (0x1A0190)(tab, name) (non-zero, all 64 bits), else the first free one of the 64
// slots of tab (0x20 bytes: +0 in use (set to 1), +8 the name (strncpy (0x312FA8), 0x14 bytes), +0x1C its IdHash
// (0x197100)),
// else 0; ref->+4 = the slot (when it looked) and slot->+4 = value (at address 4 when there was none, as the game
// does); returns the slot
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19FF28, GetOrAddNamedSlot1, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t tab = arg(ctx, 0), ref = arg(ctx, 1), value = arg(ctx, 2);
    uint32_t slot = g.ld32(ref + 4);
    if (slot != 0)
    {
        g.st32(slot + 4, value);
        ret(ctx, slot);
        return;
    }
    setReg(ctx, 5, g.ld32(ref));
    call(rdram, ctx, runtime, 0x1A0190u);
    if (reg64(ctx, 2) != 0)
    {
        slot = reg(ctx, 2);
        g.st32(ref + 4, slot);
        g.st32(slot + 4, value);
        retVoid(ctx);
        return;
    }
    const uint32_t name = g.ld32(ref);
    slot = 0;
    for (uint32_t i = 0, s = tab; i < 0x40; ++i, s += 0x20)
    {
        if (g.ld32(s) != 0)
            continue;
        call(rdram, ctx, runtime, 0x312FA8u, {s + 8, name, 0x14});
        g.st32(s, 1);
        g.st32(s + 0x1C, call(rdram, ctx, runtime, 0x197100u, {s + 8, 0x14}));
        slot = s;
        break;
    }
    g.st32(ref + 4, slot);
    g.st32(slot + 4, value);
    ret(ctx, slot);
}
