// padman 0x7198 DrvFRecvSize(): driver F: the reply size: 0x9.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x7198, DrvFRecvSize)
{
    ret(c, 0x9);
}
