// padman 0x5C90 DriverCtrl2(): port control word 2 for the pad id's type: driver word +0xC called with (mode). 0 when none.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x5C90, DriverCtrl2)
{
    frame(c, 0x18);
    driverCall(c, drv::ctrl2);
}
