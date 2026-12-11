// sio2d 0x10D4 Sio2dReturn1() (export 3): does nothing, returns 1.
#include "sio2d.h"
using namespace sio2d;

IOP_DECOMP(sio2d, 0x10D4, Sio2dReturn1)
{
    ret(c, 1);
}
