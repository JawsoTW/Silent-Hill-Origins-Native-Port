// rwa 0x14014 Object *SourceInfoGetter(Object *o, index, Request *r): reports on the current source entry
// e = o[0x1BC] + o[0x1C4] * 20 by what r[1] asks for: 1 -> r[0] = e->first[1], 2 -> r[0] = e->first[0], anything
// else -> r[1] = 3 and r[0] = (e->first - o[0x18C]->base (+0x10)) / 32. Then r[3] = 2 and r[2] = fn_2E4C(o + 0x74,
// e, 0). Returns o. (A port output of a class whose other functions are below 0x14000.)
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t fn_2E4C = 0x2E4C;

IOP_DECOMP(rwa, 0x14014, SourceInfoGetter)
{
    const uint32_t o = arg(c, 0), r = arg(c, 2);
    frame(c, 0x20);
    const uint32_t what = ld32(c, r + 4);
    const uint32_t index = ld32(c, o + 0x1C4);
    const uint32_t e = ld32(c, o + 0x1BC) + index * 20;
    if (what == 1)
        st32(c, r, ld32(c, ld32(c, e) + 4));
    else if (what == 2)
        st32(c, r, ld32(c, ld32(c, e)));
    else
    {
        st32(c, r + 4, 3);
        const uint32_t base = ld32(c, ld32(c, o + 0x18C) + 0x10);
        st32(c, r, (ld32(c, e) - base) >> 5);
    }
    st32(c, r + 0xC, 2);
    st32(c, r + 8, call(c, mod(c, fn_2E4C), o + 0x74, e, 0, index));
    ret(c, o);
}
