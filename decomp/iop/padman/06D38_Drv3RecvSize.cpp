// padman 0x6D38 Drv3RecvSize(): driver 3: the reply size: 0x5.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x6D38, Drv3RecvSize)
{
    ret(c, 0x5);
}
