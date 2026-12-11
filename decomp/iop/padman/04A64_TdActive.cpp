// padman 0x4A64 TdActive(): 1 when the exchange of port, slot is active.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x4A64, TdActive)
{
    ret(c, ld32(c, tdAt(c, arg(c, 0), arg(c, 1)) + td::active));
}
