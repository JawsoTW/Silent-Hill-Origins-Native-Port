// sio2d 0x014C Sio2dDevReset(device) (export 10): forgets the device's driver and marks it not attached. Returns 1.
#include "sio2d.h"
using namespace sio2d;

IOP_DECOMP(sio2d, 0x014C, Sio2dDevReset)
{
    homeArgs(c, 1);
    const uint32_t d = arg(c, 0);
    st32(c, d + dev::driver, 0);
    st32(c, d + dev::attached, 0);
    ret(c, 1);
}
