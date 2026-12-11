// libsd 0x4208 sceSdGetSpu2IntrHandlerArgument(): the argument given with the SPU2 interrupt handler.
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x4208, sceSdGetSpu2IntrHandlerArgument)
{
    ret(c, ld32(c, mod(c, g_spu2IntrArg)));
}
