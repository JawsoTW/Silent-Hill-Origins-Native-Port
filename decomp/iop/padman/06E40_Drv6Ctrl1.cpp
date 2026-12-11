// padman 0x6E40 Drv6Ctrl1(): driver 6: port control word 1: 0xFF060505 on a multitap port (mode != 0), else 0xFFC00505.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x6E40, Drv6Ctrl1)
{
    ret(c, arg(c, 0) != 0 ? 0xFF060505u : 0xFFC00505u);
}
