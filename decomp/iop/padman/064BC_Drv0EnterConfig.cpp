// padman 0x64BC Drv0EnterConfig(): driver 0: no "enter config" command (0): 0x0.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x64BC, Drv0EnterConfig)
{
    ret(c, 0x0);
}
