// padman 0x6A64 Drv2RecvSize(): driver 2: the reply size: 0x9.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x6A64, Drv2RecvSize)
{
    ret(c, 0x9);
}
