// rwa 0x15AE8 Object *AdmaWord78Getter(Object *o, index, uint32_t *out): *out = o[0x78]. Returns o.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x15AE8, AdmaWord78Getter)
{
    const uint32_t o = arg(c, 0), out = arg(c, 2);
    st32(c, out, ld32(c, o + 0x78));
    ret(c, o);
}
