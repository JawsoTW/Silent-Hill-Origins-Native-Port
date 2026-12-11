// rwa 0x1CF50 StreamSetChildRates(Stream *st, const StreamDesc *d): child i (list at +0x20) whose class takes a
// rate (class +0x54, +0xC set) gets track i's rate (the first word of the header's track table entry format,
// st[0xC][0x18] + 40i + 0x14) as input 0 (its binding at +0x70, BindingSetInput2). With d[0] bit 1 and a shift
// st[0x44] below 32 the rate is first rounded down to a multiple of st[0x4C] at that shift, less up to 2 when it
// equals st[0x40] (halved each step while still equal and not 0). v0 is left as the last call's result.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t BindingSetInput2 = 0x9CCC;

IOP_DECOMP(rwa, 0x1CF50, StreamSetChildRates)
{
    const uint32_t st = arg(c, 0), d = arg(c, 1);
    frame(c, 0x28);
    uint32_t i = 0;
    for (uint32_t link = ld32(c, st + 0x20); link != st + 0x20; link = ld32(c, link), ++i)
    {
        const uint32_t x = link - 0x44;
        if (ld32(c, ld32(c, ld32(c, x) + 0x54) + 0xC) == 0)
            continue;
        uint32_t rate = ld32(c, ld32(c, ld32(c, ld32(c, st + 0xC) + 0x18) + i * 40 + 0x14));
        if ((ld32(c, d) & 2) && ld32(c, st + 0x44) < 0x20)
        {
            uint32_t v = ld32(c, st + 0x40), less = 2;
            while (rate == v && v != 0)
            {
                --less;
                v >>= 1;
            }
            const uint32_t shift = (ld32(c, st + 0x44) - less) & 31, step = ld32(c, st + 0x4C);
            rate = (step * divu(rate << shift, step)) >> shift;
        }
        call(c, mod(c, BindingSetInput2), x, ld32(c, x + 0x70), 0, rate);
    }
}
