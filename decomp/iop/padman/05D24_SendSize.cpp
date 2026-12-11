// padman 0x5D24 SendSize(): the send size of a command for pad id `id` (id 0 counts as 0x41): 3 + 2 * (low nibble).
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x5D24, SendSize)
{
    uint32_t id = arg(c, 0);
    if ((id & 0xFF) == 0)
        id = 0x41;
    ret(c, (id & 0xF) * 2 + 3);
}
