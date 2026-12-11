// libsd 0x48C8 InitState(): marks the driver as not initialised and forgets both channels' event flags.
// v0 is left as &g_transEvent.
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x48C8, InitState)
{
    st32(c, mod(c, g_initDone), 0);
    st32(c, mod(c, g_transEvent), 0);
    st32(c, mod(c, g_transEvent) + 4, 0);
    c.v0 = mod(c, g_transEvent);
}
