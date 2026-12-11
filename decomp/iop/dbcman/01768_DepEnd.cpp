// dbcman 0x1768 DepEnd(): calls function 1 of attached dep d with d, if the dep has one (v0 is that function's result, or 0).
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1768, DepEnd)
{
    frame(c, 0x18);
    const uint32_t d = arg(c, 0);
    const uint32_t f = call(c, mod(c, fn::DepFunc), d, 1);
    if (f != 0)
        call(c, f, d); // v0 holds f when it is called
}
