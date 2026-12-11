// padman 0x6730 Drv4Ctrl3(): driver 4: the SIO2 command word: 0x140540.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x6730, Drv4Ctrl3)
{
    ret(c, 0x140540);
}
