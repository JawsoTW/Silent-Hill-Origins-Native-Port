// rwa 0x1A748 Object *SpuOutWord80Getter(Object *o, index, uint32_t *out): *out = o[0x80]. Returns o.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x1A748, SpuOutWord80Getter)
{
    const uint32_t o = arg(c, 0), out = arg(c, 2);
    st32(c, out, ld32(c, o + 0x80));
    ret(c, o);
}
