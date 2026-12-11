// sio2d 0x07B4 Sio2dDriversInit(): 16 empty driver slots.
#include "sio2d.h"
using namespace sio2d;

IOP_DECOMP(sio2d, 0x07B4, Sio2dDriversInit)
{
    st32(c, mod(c, g_driverCount), 16);
    for (int32_t i = 0; i < static_cast<int32_t>(ld32(c, mod(c, g_driverCount))); ++i)
        st32(c, driverSlot(c, i), 0);
    ret(c, 0); // v0 is the loop test that ended it
}
