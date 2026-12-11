// padman 0x5DB4 DriverCall1C(): calls driver word +0x1C of the pad id's type with (a1) and returns its result; 0 when none.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x5DB4, DriverCall1C)
{
    frame(c, 0x18);
    driverCall(c, 0x1C);
}
