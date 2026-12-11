// sio2d 0x1880 Sio2dMcTransfer(port, slot, command, length, replyLength): runs the memory-card transfer through
// sio2man (lock, transfer, unlock), up to 5 times, until the status reads 0x1000 in bits 12-15. Returns 1 then,
// 0 after 5 tries. The arguments are not used.
//
// Quirk kept: the status it checks is the PAD transfer's stat6c (g_padTd), not that of the memory-card transfer it
// just ran.
#include "sio2d.h"
using namespace sio2d;

IOP_DECOMP(sio2d, 0x1880, Sio2dMcTransfer)
{
    homeArgs(c, 4);
    frame(c, 0x20);
    for (int32_t attempt = 0; attempt < 5; ++attempt)
    {
        call(c, mod(c, stub::sio2_mc_transfer_init_lock));
        call(c, mod(c, stub::sio2_transfer), mod(c, g_mcTd));
        call(c, mod(c, stub::sio2_transfer_reset_unlock));
        if ((ld32(c, mod(c, g_padTd) + td::stat6c) & 0xF000) == 0x1000)
            return ret(c, 1);
    }
    ret(c, 0);
}
