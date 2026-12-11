// rwa 0x190C4 Object *DemuxFlushSetter(Object *o, index, const int *all): DemuxFlush(o, *all). Returns o.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t DemuxFlush = 0x18DA4;

IOP_DECOMP(rwa, 0x190C4, DemuxFlushSetter)
{
    const uint32_t o = arg(c, 0), all = arg(c, 2);
    frame(c, 0x18);
    call(c, mod(c, DemuxFlush), o, ld32(c, all), all);
    ret(c, o);
}
