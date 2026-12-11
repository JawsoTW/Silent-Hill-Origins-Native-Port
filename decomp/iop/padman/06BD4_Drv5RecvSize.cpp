// padman 0x6BD4 Drv5RecvSize(): driver 5: the reply size: 0x9.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x6BD4, Drv5RecvSize)
{
    ret(c, 0x9);
}
