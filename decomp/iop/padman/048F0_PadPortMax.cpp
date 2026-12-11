// padman 0x48F0 PadPortMax(): library entry: the number of ports (2).
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x48F0, PadPortMax)
{
    ret(c, 2);
}
