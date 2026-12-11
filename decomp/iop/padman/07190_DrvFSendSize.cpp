// padman 0x7190 DrvFSendSize(): driver F: the send size: 0x9.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x7190, DrvFSendSize)
{
    ret(c, 0x9);
}
