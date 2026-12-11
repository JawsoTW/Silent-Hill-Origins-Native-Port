// padman 0x700C DrvESendSize(): driver E: the send size: 0xD.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x700C, DrvESendSize)
{
    ret(c, 0xD);
}
