// padman 0x6A50 Drv2Ctrl3(): driver 2: the SIO2 command word: 0x240940.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x6A50, Drv2Ctrl3)
{
    ret(c, 0x240940);
}
