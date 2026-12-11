// libsd 0x416C sceSdSetTransIntrHandler(channel, handler, argument): sets the interrupt-time handler for the end
// of a transfer on the DMA channel and its argument. Returns the handler it replaces.
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x416C, sceSdSetTransIntrHandler)
{
    const uint32_t channel = arg(c, 0), handler = arg(c, 1), argument = arg(c, 2);
    const uint32_t local = frame(c, 0x8);
    const uint32_t old = ld32(c, mod(c, g_transIntrHandler) + 4 * channel);
    st32(c, mod(c, g_transIntrHandler) + 4 * channel, handler);
    st32(c, mod(c, g_transIntrData) + 8 * channel + 4, argument);
    st32(c, local, argument); // a volatile local
    ret(c, old);
}
