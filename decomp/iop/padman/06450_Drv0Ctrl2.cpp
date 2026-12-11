// padman 0x6450 Drv0Ctrl2(): driver 0: port control word 2: 0x0002012C on a multitap port (mode != 0), else 0x0002000A.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x6450, Drv0Ctrl2)
{
    ret(c, arg(c, 0) != 0 ? 0x2012Cu : 0x2000Au);
}
