// dbcman 0x0718 GetStatus(): (RPC 0x80001317) not supported: prints so and returns 0.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x0718, GetStatus)
{
    frame(c, 0x18);
    call(c, mod(c, stub::printf), mod(c, s_noStatus));
    ret(c, 0);
}
