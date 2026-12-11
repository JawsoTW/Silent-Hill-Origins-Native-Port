// padman 0x65EC Drv1RecvSize(): driver 1: the reply size: 0x7.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x65EC, Drv1RecvSize)
{
    ret(c, 0x7);
}
