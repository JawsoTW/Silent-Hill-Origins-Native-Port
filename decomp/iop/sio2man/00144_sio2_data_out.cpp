// sio2man 0x0144 sio2_data_out(byte): pushes one byte into the SIO2 send FIFO.
#include "sio2man.h"
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0144, sio2_data_out)
{
    st8(c, hw::DATA_OUT, arg(c, 0));
}
