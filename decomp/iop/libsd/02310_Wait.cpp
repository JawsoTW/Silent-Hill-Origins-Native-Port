// libsd 0x2310 Wait(n): BusyWait n times. v0 is left 0 (untouched when n <= 0).
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x2310, Wait)
{
    const int32_t n = static_cast<int32_t>(arg(c, 0));
    frame(c, 0x20);
    for (int32_t i = 0; i < n; ++i)
        call(c, mod(c, fn_BusyWait), 1);
    if (n > 0)
        c.v0 = 0;
}
