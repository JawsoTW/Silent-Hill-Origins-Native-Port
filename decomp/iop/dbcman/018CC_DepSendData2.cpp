// dbcman 0x18CC DepSendData2(): calls function 5 of attached dep d with (d, the other 3 arguments) and returns its result, or -1
// when the dep has none.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x18CC, DepSendData2)
{
    frame(c, 0x28);
    const uint32_t d = arg(c, 0);
    const uint32_t a1 = arg(c, 1), a2 = arg(c, 2), a3 = arg(c, 3);
    const uint32_t f = call(c, mod(c, fn::DepFunc), d, 5);
    if (f == 0)
        return ret(c, static_cast<uint32_t>(-1));
    call(c, f, d, a1, a2, a3); // v0 holds f when it is called
}
