// rwa 0x13FC4 StreamPlayerStop(Object *o, int stop): when stop is set, stops the stream at o+0x74 (fn_2C54, a1
// passed on; its v0). Otherwise v0 is untouched.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t StreamStop = 0x2C54;

IOP_DECOMP(rwa, 0x13FC4, StreamPlayerStop)
{
    const uint32_t o = arg(c, 0), stop = arg(c, 1);
    frame(c, 0x18);
    if (stop != 0)
        ret(c, call(c, mod(c, StreamStop), o + 0x74, stop, arg(c, 2), arg(c, 3)));
}
