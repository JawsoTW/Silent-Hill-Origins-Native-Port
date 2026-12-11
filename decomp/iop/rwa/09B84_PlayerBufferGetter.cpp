// rwa 0x9B84 Object *PlayerBufferGetter(Object *o, index, Request *r): r->out (r+4) = o + 0x50. Returns o.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x9B84, PlayerBufferGetter)
{
    const uint32_t o = arg(c, 0);
    st32(c, arg(c, 2) + 4, o + 0x50);
    ret(c, o);
}
