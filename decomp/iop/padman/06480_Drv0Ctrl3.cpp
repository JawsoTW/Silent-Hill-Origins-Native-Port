// padman 0x6480 Drv0Ctrl3(): driver 0: the SIO2 command word, from the send and reply sizes: (send << 8) | 0x40 | (reply << 18).
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x6480, Drv0Ctrl3)
{
    frame(c, 0x18);
    const uint32_t send = call(c, mod(c, 0x06470)) & 0x1FF; // Drv0SendSize
    const uint32_t recv = call(c, mod(c, 0x06478)) & 0x1FF; // Drv0RecvSize
    ret(c, (send << 8 | 0x40) | recv << 18);
}
