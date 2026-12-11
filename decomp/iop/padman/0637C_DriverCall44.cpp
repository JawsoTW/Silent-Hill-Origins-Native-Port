// padman 0x637C DriverCall44(): calls driver word +0x44 of the pad id's type with (a1) and returns its result; 0 when none.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x637C, DriverCall44)
{
    frame(c, 0x18);
    driverCall(c, 0x44);
}
