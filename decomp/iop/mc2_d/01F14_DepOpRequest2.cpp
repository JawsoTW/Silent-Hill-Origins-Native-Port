// mc2_d 0x1F14 DepOpRequest2(): (id, request, out, data): the same with no fifth and sixth argument (0, 0).
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x1F14, DepOpRequest2)
{
    frame(c, 0x30);
    call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_sema)));
    const uint32_t r = call(c, mod(c, fn::Mc2Request), arg(c, 0), arg(c, 1), arg(c, 2), arg(c, 3), 0, 0);
    call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_sema)));
    ret(c, r);
}
