// sio2man 0x00E0 sio2_stat74_get(): SIO2 status register 0x74.
#include "sio2man.h"
using namespace sio2man;

IOP_DECOMP(sio2man, 0x00E0, sio2_stat74_get)
{
    ret(c, ld32(c, hw::STAT74));
}
