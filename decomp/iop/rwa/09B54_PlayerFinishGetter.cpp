// rwa 0x9B54 Object *PlayerFinishGetter(Object *o, index, Request *r): fills the callback record r->out
// (r+4) with { o, Return0, r->arg }. Returns o.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t Return0 = 0x9A30;

IOP_DECOMP(rwa, 0x9B54, PlayerFinishGetter)
{
    const uint32_t o = arg(c, 0), r = arg(c, 2);
    st32(c, ld32(c, r + 4), o);
    st32(c, ld32(c, r + 4) + 4, mod(c, Return0));
    st32(c, ld32(c, r + 4) + 8, ld32(c, r));
    ret(c, o);
}
