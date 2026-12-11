// sio2d 0x14D8 Sio2dPadTransfer(): runs the pad transfer through sio2man (lock, transfer, unlock).
#include "sio2d.h"
using namespace sio2d;

IOP_DECOMP(sio2d, 0x14D8, Sio2dPadTransfer)
{
    frame(c, 0x18);
    call(c, mod(c, stub::sio2_pad_transfer_init_lock));
    call(c, mod(c, stub::sio2_transfer), mod(c, g_padTd));
    call(c, mod(c, stub::sio2_transfer_reset_unlock));
}
