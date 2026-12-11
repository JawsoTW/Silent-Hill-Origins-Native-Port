// sio2man 0x08D4 sio2_transfer_reset (export 62, the unlocking one): gives the port back, then releases the lock.
#include "sio2man.h"
using namespace sio2man;

IOP_DECOMP(sio2man, 0x08D4, sio2_transfer_reset_unlock)
{
    frame(c, 0x18);
    call(c, mod(c, fn::sio2_transfer_reset));
    call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_sema)));
}
