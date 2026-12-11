// padman 0x6BCC Drv5SendSize(): driver 5: the send size: 0x9.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x6BCC, Drv5SendSize)
{
    ret(c, 0x9);
}
