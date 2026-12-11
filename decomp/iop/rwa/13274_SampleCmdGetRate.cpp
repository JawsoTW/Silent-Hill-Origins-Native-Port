// rwa 0x13274 Object *SampleCmdGetRate(Object *o, a1, uint32_t *rate): the "get rate" port entry: *rate =
// o[0x78]. Returns o.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x13274, SampleCmdGetRate)
{
    const uint32_t o = arg(c, 0);
    st32(c, arg(c, 2), ld32(c, o + 0x78));
    ret(c, o);
}
