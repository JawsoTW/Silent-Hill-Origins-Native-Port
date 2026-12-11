// sio2man 0x0164 sio2_stat_set(value): SIO2 interrupt status (writing the read value back acknowledges it).
#include "sio2man.h"
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0164, sio2_stat_set)
{
    st32(c, hw::STAT, arg(c, 0));
    ret(c, hw::STAT);
}
