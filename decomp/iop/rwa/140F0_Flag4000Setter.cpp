// rwa 0x140F0 Object *Flag4000Setter(Object *o, index, const int *value): sets bit 0x4000 of o[0x1FC] when *value
// is non-zero, else clears it. Returns o.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x140F0, Flag4000Setter)
{
    const uint32_t o = arg(c, 0), value = arg(c, 2);
    if (ld32(c, value) != 0)
        st32(c, o + 0x1FC, ld32(c, o + 0x1FC) | 0x4000);
    else
        st32(c, o + 0x1FC, ld32(c, o + 0x1FC) & ~0x4000u);
    ret(c, o);
}
