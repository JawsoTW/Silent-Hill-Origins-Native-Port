// sio2man 0x009C sio2_stat70_get(): SIO2 status register 0x70.
#include "sio2man.h"
using namespace sio2man;

IOP_DECOMP(sio2man, 0x009C, sio2_stat70_get)
{
    ret(c, ld32(c, hw::STAT70));
}
