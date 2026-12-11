// dbcman 0x1324 DebugPrint2(): another debug printf compiled out: only stores its arguments in the caller's argument slots.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x1324, DebugPrint2)
{
    homeArgs(c);
}
