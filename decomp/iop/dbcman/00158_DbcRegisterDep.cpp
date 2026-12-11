// dbcman 0x0158 DbcRegisterDep(): library entry: a driver registers a dep (info = {id1, id2, function table}). Returns its number,
// or -11 when all 16 are taken.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x0158, DbcRegisterDep)
{
    frame(c, 0x18);
    const int32_t r = static_cast<int32_t>(call(c, mod(c, fn::DepAlloc), arg(c, 0)));
    ret(c, r < 0 ? static_cast<uint32_t>(-11) : static_cast<uint32_t>(r));
}
