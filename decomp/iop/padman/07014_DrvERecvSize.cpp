// padman 0x7014 DrvERecvSize(): driver E: the reply size: 0xD.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x7014, DrvERecvSize)
{
    ret(c, 0xD);
}
