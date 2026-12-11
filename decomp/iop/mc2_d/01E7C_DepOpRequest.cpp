// mc2_d 0x1E7C DepOpRequest(): (id, request, out, data, a4, a5): the dep's request entry: Mc2Request under the semaphore.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1E7C, DepOpRequest)
{
    frame(c, 0x38);
    call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_sema)));
    const uint32_t r = call(c, mod(c, fn::Mc2Request), arg(c, 0), arg(c, 1), arg(c, 2), arg(c, 3), arg(c, 4), arg(c, 5));
    call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_sema)));
    ret(c, r);
}
