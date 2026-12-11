// padman 0x6D30 Drv3SendSize(): driver 3: the send size: 0x5.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x6D30, Drv3SendSize)
{
    ret(c, 0x5);
}
