// padman 0x02D8 PadDeleteThreads(): deletes the pad's six command threads.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x02D8, PadDeleteThreads)
{
    frame(c, 0x18);
    const uint32_t p = arg(c, 0);
    static const uint32_t threads[] = {0x18C, 0x190, 0x198, 0x19C, 0x1A0, 0x1A4};
    for (uint32_t o : threads)
        call(c, mod(c, stub::DeleteThread), ld32(c, p + o));
}
