// padman 0x6478 Drv0RecvSize(): driver 0: the reply size: 0x5.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x6478, Drv0RecvSize)
{
    ret(c, 0x5);
}
