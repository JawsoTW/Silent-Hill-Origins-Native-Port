// 0x1BB6E0 ShiftSlots5(obj, back, clear): moves the 5 slot numbers at obj+0x33C..+0x34C along by one (the old values
// are read first). Forward (back == 0): slot i = old slot i-1, slot 0 = obj->+0x350 when obj->+0x354 is set; with
// clear set slots 3 and 4 stay. Back: slot i = old slot i+1, slot 4 = obj->+0x350 when +0x354 is set; with clear set
// slots 0 and 1 stay. The 8-byte entries at obj+0x36C (indexed by slot number) of a slot pushed out get +0 = 0 in
// some cases; with clear set, the entry of old slot 2 (whose address is returned; else 0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BB6E0, ShiftSlots5, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t o = arg(ctx, 0);
    const bool back = arg(ctx, 1) != 0, clear = arg(ctx, 2) != 0;
    const uint32_t slots = o + 0x33C, entries = o + 0x36C;
    uint32_t old[5];
    for (int i = 0; i < 5; ++i)
        old[i] = g.ld32(slots + i * 4);
    uint32_t kept = 0;
    for (uint32_t i = 0; i < 5; ++i)
    {
        const bool on = g.ld32(o + 0x354) != 0;
        if (!back)
        {
            if (i == 0)
            {
                if (on)
                    g.st32(slots, g.ld32(o + 0x350));
            }
            else
            {
                if (i == 4 && !clear &&
                    !(static_cast<int32_t>(g.ld32(o + 0x324) - g.ld32(o + 0x320)) < 4))
                    g.st32(entries + g.ld32(o + 0x34C) * 8, 0);
                if (i < 3 || !clear)
                    g.st32(slots + i * 4, old[i - 1]);
            }
        }
        else if (i == 4)
        {
            if (on)
                g.st32(o + 0x34C, g.ld32(o + 0x350));
        }
        else if (clear)
        {
            if (i >= 2)
                g.st32(slots + i * 4, old[i + 1]);
        }
        else
        {
            if (i == 0 && !(static_cast<int32_t>(g.ld32(o + 0x320)) < 3))
                g.st32(entries + g.ld32(o + 0x33C) * 8, 0);
            g.st32(slots + i * 4, old[i + 1]);
        }
        if (i == 2 && clear)
            kept = old[2];
    }
    if (clear)
        g.st32(o + kept * 8 + 0x36C, 0);
    ret(ctx, clear ? o + kept * 8 : 0u);
}
