// padman 0x6D24 Drv3Ctrl3(): driver 3: the SIO2 command word: 0x140540.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x6D24, Drv3Ctrl3)
{
    ret(c, 0x140540);
}
