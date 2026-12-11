// padman 0x6E8C Drv6SendSize(): driver 6: the send size: 0x9.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x6E8C, Drv6SendSize)
{
    ret(c, 0x9);
}
