// dbcman 0x0930 DebugPrint(): a debug printf compiled out: only stores its arguments in the caller's argument slots.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x0930, DebugPrint)
{
    homeArgs(c);
}
