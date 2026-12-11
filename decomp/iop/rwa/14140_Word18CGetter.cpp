// rwa 0x14140 Object *Word18CGetter(Object *o, index, uint32_t *out): *out = o[0x18C]. Returns o.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x14140, Word18CGetter)
{
    const uint32_t o = arg(c, 0), out = arg(c, 2);
    st32(c, out, ld32(c, o + 0x18C));
    ret(c, o);
}
