// dbcman 0x17A0 DepFunc2(): calls function 2 of attached dep d with d, if the dep has one (v0 is that function's result, or 0).
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x17A0, DepFunc2)
{
    frame(c, 0x18);
    const uint32_t d = arg(c, 0);
    const uint32_t f = call(c, mod(c, fn::DepFunc), d, 2);
    if (f != 0)
        call(c, f, d); // v0 holds f when it is called
}
