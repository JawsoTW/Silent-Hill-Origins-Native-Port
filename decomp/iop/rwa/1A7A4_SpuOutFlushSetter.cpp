// rwa 0x1A7A4 Object *SpuOutFlushSetter(Object *o, index, const int *all): SpuOutFlush(o, *all). Returns o.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t SpuOutFlush = 0x1A5D8;

IOP_DECOMP(rwa, 0x1A7A4, SpuOutFlushSetter)
{
    const uint32_t o = arg(c, 0), all = arg(c, 2);
    frame(c, 0x18);
    call(c, mod(c, SpuOutFlush), o, ld32(c, all), all);
    ret(c, o);
}
