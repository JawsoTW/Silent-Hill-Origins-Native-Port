// mc2_d 0x18B8 SecrCommandHandler(): (port, slot, transfer): secrman's way to talk to the card while it authenticates it:
// runs the transfer through sio2man. Returns sio2_transfer2's result.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x18B8, SecrCommandHandler)
{
    frame(c, 0x18);
    call(c, mod(c, stub::sio2_mc2_transfer_init));
    const uint32_t r = call(c, mod(c, stub::sio2_transfer2), arg(c, 2));
    call(c, mod(c, stub::sio2_transfer_reset3));
    ret(c, r);
}
