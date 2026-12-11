// libsd 0x41A8 sceSdGetTransIntrHandlerArgument(channel): the argument given with the channel's transfer handler.
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x41A8, sceSdGetTransIntrHandlerArgument)
{
    ret(c, ld32(c, mod(c, g_transIntrData) + 8 * arg(c, 0) + 4));
}
