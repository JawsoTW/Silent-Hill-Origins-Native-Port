// sio2man 0x0178 sio2_stat_get(): SIO2 interrupt status.
#include "sio2man.h"
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0178, sio2_stat_get)
{
    ret(c, ld32(c, hw::STAT));
}
