// rwa 0x15B24 Object *AdmaQueueGetter(Object *o, index, uint32_t *out): *out = o + 0xD8. Returns o.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x15B24, AdmaQueueGetter)
{
    const uint32_t o = arg(c, 0), out = arg(c, 2);
    st32(c, out, o + 0xD8);
    ret(c, o);
}
