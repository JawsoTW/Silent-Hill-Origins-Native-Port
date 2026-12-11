// padman 0x673C Drv4SendSize(): driver 4: the send size: 0x5.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x673C, Drv4SendSize)
{
    ret(c, 0x5);
}
