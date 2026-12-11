// padman 0x0340 DmaDone(): the end interrupt of the pad-state DMA and SIF command: signals the semaphore it is given.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x0340, DmaDone)
{
    frame(c, 0x18);
    call(c, mod(c, stub::iSignalSema), arg(c, 0));
}
