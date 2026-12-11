// rwa 0x19098 Object *DemuxBufferGetter(Object *o, index, Request *r): PlayerBufferGetter(o, 0, r). Returns o.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t PlayerBufferGetter = 0x9B84;

IOP_DECOMP(rwa, 0x19098, DemuxBufferGetter)
{
    const uint32_t o = arg(c, 0), r = arg(c, 2);
    frame(c, 0x18);
    call(c, mod(c, PlayerBufferGetter), o, 0, r);
    ret(c, o);
}
