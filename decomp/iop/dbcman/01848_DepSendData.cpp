// dbcman 0x1848 DepSendData(): calls function 4 of attached dep d with (d, the other 5 arguments) and returns its result, or -1
// when the dep has none.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1848, DepSendData)
{
    frame(c, 0x30);
    const uint32_t d = arg(c, 0);
    const uint32_t a1 = arg(c, 1), a2 = arg(c, 2), a3 = arg(c, 3), a4 = arg(c, 4), a5 = arg(c, 5);
    const uint32_t f = call(c, mod(c, fn::DepFunc), d, 4);
    if (f == 0)
        return ret(c, static_cast<uint32_t>(-1));
    c.v0 = a5; // v0 holds the last stack argument, copied through it, when f is called
    call(c, f, d, a1, a2, a3, a4, a5);
}
