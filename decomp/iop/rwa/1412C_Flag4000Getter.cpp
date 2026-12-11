// rwa 0x1412C Object *Flag4000Getter(Object *o, index, int *out): *out = o[0x1FC] & 0x4000. Returns o.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x1412C, Flag4000Getter)
{
    const uint32_t o = arg(c, 0), out = arg(c, 2);
    st32(c, out, ld32(c, o + 0x1FC) & 0x4000);
    ret(c, o);
}
