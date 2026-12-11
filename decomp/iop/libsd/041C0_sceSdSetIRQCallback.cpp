// libsd 0x41C0 sceSdSetIRQCallback(callback): sets the (old style) SPU2 IRQ callback. Returns the one it replaces.
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x41C0, sceSdSetIRQCallback)
{
    const uint32_t old = ld32(c, mod(c, g_irqCallback));
    st32(c, mod(c, g_irqCallback), arg(c, 0));
    st32(c, frame(c, 0x8), arg(c, 0)); // a volatile local
    ret(c, old);
}
