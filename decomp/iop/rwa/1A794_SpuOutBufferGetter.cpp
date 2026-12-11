// rwa 0x1A794 Object *SpuOutBufferGetter(Object *o, index, uint32_t *out): *out = o + 0xAC (the trailer copy).
// Returns o.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x1A794, SpuOutBufferGetter)
{
    const uint32_t o = arg(c, 0), out = arg(c, 2);
    st32(c, out, o + 0xAC);
    ret(c, o);
}
