// rwa 0x13318 Object *SampleCmdStop(Object *o, a1, const uint32_t *now): the "stop" port entry: SampleStop(o,
// *now). Returns o.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t SampleStop = 0x1312C;

IOP_DECOMP(rwa, 0x13318, SampleCmdStop)
{
    const uint32_t o = arg(c, 0);
    frame(c, 0x18);
    call(c, mod(c, SampleStop), o, ld32(c, arg(c, 2)), arg(c, 2), arg(c, 3));
    ret(c, o);
}
