// rwa 0x1BCCC Class *ClassFindForFormat(PtrList *list, const WaveFormat *f): the first class on list (nodes: +4
// next, +8 class) with a format description (class +0x54: +4 table, +8 count) that matches f: same type GUID
// (GuidCompare of f[4] and d[0]), channels (byte +0xC / d +4), flag bit 0 (f +0x18 / d +0x10), bits (+0xD / d
// +5) and a rate f[0] within [d[8], d[0xC]]. Returns 0 when none does.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t GuidCompare = 0x7F9C;

IOP_DECOMP(rwa, 0x1BCCC, ClassFindForFormat)
{
    const uint32_t list = arg(c, 0), f = arg(c, 1);
    frame(c, 0x38);
    for (uint32_t node = ld32(c, list + 4); node != list; node = ld32(c, node + 4))
    {
        const uint32_t cls = ld32(c, node + 8), table = ld32(c, cls + 0x54);
        for (uint32_t i = 0; i < ld32(c, table + 8); ++i)
        {
            const uint32_t d = ld32(c, ld32(c, table + 4) + i * 4);
            const bool fFlag = (ld8(c, f + 0x18) & 1) != 0, dFlag = (ld8(c, d + 0x10) & 1) != 0;
            if (call(c, mod(c, GuidCompare), ld32(c, f + 4), ld32(c, d)) != 0)
                continue;
            if (ld8(c, f + 0xC) != ld8(c, d + 4) || dFlag != fFlag || ld8(c, f + 0xD) != ld8(c, d + 5))
                continue;
            const uint32_t rate = ld32(c, f);
            if (ld32(c, d + 0xC) < rate || rate < ld32(c, d + 8))
                continue;
            ret(c, cls);
            return;
        }
    }
    ret(c, 0);
}
