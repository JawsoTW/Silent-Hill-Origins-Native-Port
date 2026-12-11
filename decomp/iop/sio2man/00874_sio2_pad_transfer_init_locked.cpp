// sio2man 0x0874 sio2_pad_transfer_init (export 61, the locking one): takes the transfer lock, then asks the thread
// for the port for the controllers.
#include "sio2man.h"
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0874, sio2_pad_transfer_init_locked)
{
    frame(c, 0x18);
    call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_sema)));
    call(c, mod(c, fn::sio2_pad_transfer_init));
}
