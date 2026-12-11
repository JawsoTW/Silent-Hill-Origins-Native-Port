// padman 0x6098 DriverCall30(): calls driver word +0x30 of the pad id's type with (a1) and returns its result; 0 when none.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x6098, DriverCall30)
{
    frame(c, 0x18);
    driverCall(c, 0x30);
}
