// libsd 0x41E0 sceSdSetSpu2IntrHandler(handler, argument): sets the SPU2 interrupt handler and its argument.
// Returns the handler it replaces.
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x41E0, sceSdSetSpu2IntrHandler)
{
    const uint32_t old = ld32(c, mod(c, g_spu2IntrHandler));
    st32(c, mod(c, g_spu2IntrHandler), arg(c, 0));
    st32(c, mod(c, g_spu2IntrArg), arg(c, 1));
    st32(c, frame(c, 0x8), arg(c, 1)); // a volatile local
    ret(c, old);
}
