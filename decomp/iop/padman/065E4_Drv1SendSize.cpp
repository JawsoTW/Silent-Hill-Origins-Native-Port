// padman 0x65E4 Drv1SendSize(): driver 1: the send size: 0x7.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x65E4, Drv1SendSize)
{
    ret(c, 0x7);
}
