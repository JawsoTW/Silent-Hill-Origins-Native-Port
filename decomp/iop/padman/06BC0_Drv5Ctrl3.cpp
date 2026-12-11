// padman 0x6BC0 Drv5Ctrl3(): driver 5: the SIO2 command word: 0x240940.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x6BC0, Drv5Ctrl3)
{
    ret(c, 0x240940);
}
