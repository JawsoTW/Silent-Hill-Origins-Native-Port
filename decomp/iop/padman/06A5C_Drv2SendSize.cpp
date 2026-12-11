// padman 0x6A5C Drv2SendSize(): driver 2: the send size: 0x9.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x6A5C, Drv2SendSize)
{
    ret(c, 0x9);
}
