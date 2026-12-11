// rwa 0x19008 Object *DemuxBlockGetter(Object *o, index, Request *r): the "blocks" output: r->out (r+4) gets the
// callback record PlayerFinishGetter makes, then its +8 = r->arg (r+0) and its function = DemuxNextBlock.
// Returns o.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t PlayerFinishGetter = 0x9B54, DemuxNextBlock = 0x18BA8;

IOP_DECOMP(rwa, 0x19008, DemuxBlockGetter)
{
    const uint32_t o = arg(c, 0), r = arg(c, 2);
    frame(c, 0x20);
    call(c, mod(c, PlayerFinishGetter), o, 0, r);
    st32(c, ld32(c, r + 4) + 8, ld32(c, r + 0));
    st32(c, ld32(c, r + 4) + 4, mod(c, DemuxNextBlock));
    ret(c, o);
}
