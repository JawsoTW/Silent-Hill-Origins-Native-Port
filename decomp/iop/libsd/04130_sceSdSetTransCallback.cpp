// libsd 0x4130 sceSdSetTransCallback(channel, callback): sets the function called when a transfer on the DMA
// channel (its low 16 bits) ends. Returns the one it replaces.
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x4130, sceSdSetTransCallback)
{
    const uint32_t slot = mod(c, g_transCallback) + 4 * (arg(c, 0) & 0xFFFF);
    const uint32_t old = ld32(c, slot);
    st32(c, slot, arg(c, 1));
    st32(c, frame(c, 0x8), ld32(c, slot)); // a volatile local
    ret(c, old);
}
