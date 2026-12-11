// padman 0x6004 DriverCall2C(): calls driver word +0x2C of the pad id's type with (a1) and returns its result; 0 when none.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x6004, DriverCall2C)
{
    frame(c, 0x18);
    driverCall(c, 0x2C);
}
