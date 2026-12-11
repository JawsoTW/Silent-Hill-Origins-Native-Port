// padman 0x6744 Drv4RecvSize(): driver 4: the reply size: 0x5.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x6744, Drv4RecvSize)
{
    ret(c, 0x5);
}
