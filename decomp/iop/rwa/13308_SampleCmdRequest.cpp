// rwa 0x13308 Object *SampleCmdRequest(Object *o, a1, const uint32_t *request): the "request" port entry: o[0x60]
// = *request (1 stop, 2 play, 3 pause; SampleSuspend acts on it). Returns o.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x13308, SampleCmdRequest)
{
    const uint32_t o = arg(c, 0);
    st32(c, o + 0x60, ld32(c, arg(c, 2)));
    ret(c, o);
}
