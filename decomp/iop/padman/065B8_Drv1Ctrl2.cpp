// padman 0x65B8 Drv1Ctrl2(): driver 1: port control word 2: 0x0002012C on a multitap port (mode != 0), else 0x00020014.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x65B8, Drv1Ctrl2)
{
    ret(c, arg(c, 0) != 0 ? 0x2012Cu : 0x20014u);
}
