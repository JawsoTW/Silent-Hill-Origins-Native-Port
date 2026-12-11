// sio2d 0x108C Sio2dStop() (export 5): clears g_running (the thread itself keeps going). Returns 1.
#include "sio2d.h"
using namespace sio2d;

IOP_DECOMP(sio2d, 0x108C, Sio2dStop)
{
    if (ld32(c, mod(c, g_running)) != 0)
        st32(c, mod(c, g_running), 0);
    ret(c, 1);
}
