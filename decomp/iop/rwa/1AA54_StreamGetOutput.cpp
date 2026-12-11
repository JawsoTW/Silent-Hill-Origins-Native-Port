// rwa 0x1AA54 uint32_t StreamGetOutput(Stream *st, a1): for a stream in state 5 only (st[8]), the object fn_1B6E0
// (st, a1, 0) gives; returns output 1 of that object's binding (+0x70) (BindingGetOutput). Otherwise 0.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t StreamObject = 0x1B6E0, BindingGetOutput = 0x9C54;

IOP_DECOMP(rwa, 0x1AA54, StreamGetOutput)
{
    const uint32_t st = arg(c, 0), a1 = arg(c, 1);
    frame(c, 0x18);
    if (ld32(c, st + 8) != 5)
    {
        ret(c, 0);
        return;
    }
    const uint32_t o = call(c, mod(c, StreamObject), st, a1, 0);
    call(c, mod(c, BindingGetOutput), o, ld32(c, o + 0x70), 1);
}
