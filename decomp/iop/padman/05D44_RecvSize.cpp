// padman 0x5D44 RecvSize(): the reply size for pad id `id`: the same formula as SendSize (a separate copy).
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x5D44, RecvSize)
{
    uint32_t id = arg(c, 0);
    if ((id & 0xFF) == 0)
        id = 0x41;
    ret(c, (id & 0xF) * 2 + 3);
}
