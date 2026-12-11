// sio2man 0x0028 sio2_stat6c_get(): SIO2 status register 0x6C (per-port "device answered" bits).
#include "sio2man.h"
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0028, sio2_stat6c_get)
{
    ret(c, ld32(c, hw::STAT6C));
}
