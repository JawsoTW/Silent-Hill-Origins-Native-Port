// padman 0x6470 Drv0SendSize(): driver 0: the send size: 0x5.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x6470, Drv0SendSize)
{
    ret(c, 0x5);
}
