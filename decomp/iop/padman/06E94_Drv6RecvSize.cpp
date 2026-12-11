// padman 0x6E94 Drv6RecvSize(): driver 6: the reply size: 0x9.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x6E94, Drv6RecvSize)
{
    ret(c, 0x9);
}
