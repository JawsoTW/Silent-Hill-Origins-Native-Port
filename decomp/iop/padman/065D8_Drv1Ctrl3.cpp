// padman 0x65D8 Drv1Ctrl3(): driver 1: the SIO2 command word: 0x1C0740.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x65D8, Drv1Ctrl3)
{
    ret(c, 0x1C0740);
}
