// sio2man 0x0154 sio2_data_in(): pops one byte from the SIO2 receive FIFO.
#include "sio2man.h"
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0154, sio2_data_in)
{
    ret(c, ld8(c, hw::DATA_IN));
}
