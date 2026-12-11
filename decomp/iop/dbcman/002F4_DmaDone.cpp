// dbcman 0x02F4 DmaDone(): the SIF DMA end interrupt handler: gives the DMA lock back.
#include "dbcman.h"
using namespace dbcman;

IOP_DECOMP(dbcman, 0x02F4, DmaDone)
{
    frame(c, 0x18);
    call(c, mod(c, stub::iSignalSema), ld32(c, mod(c, g_sema)));
}
