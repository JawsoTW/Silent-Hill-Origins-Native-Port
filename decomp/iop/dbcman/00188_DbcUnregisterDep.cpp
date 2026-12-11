// dbcman 0x0188 DbcUnregisterDep(): library entry: a driver gives its dep back (unlinking it first if a socket uses it). Returns 1,
// or -12 when the dep was not registered.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x0188, DbcUnregisterDep)
{
    frame(c, 0x18);
    ret(c, call(c, mod(c, fn::DepFree), arg(c, 0)) == 1 ? 1 : static_cast<uint32_t>(-12));
}
