// rwa 0x16C6C Object *EeLinkSuspend(Object *o): ObjectSuspend(o, 1). Returns o.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ObjectSuspend = 0x6428;

IOP_DECOMP(rwa, 0x16C6C, EeLinkSuspend)
{
    const uint32_t o = arg(c, 0);
    frame(c, 0x18);
    call(c, mod(c, ObjectSuspend), o, 1);
    ret(c, o);
}
