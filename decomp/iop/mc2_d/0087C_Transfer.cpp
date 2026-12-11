// mc2_d 0x087C Transfer(): sends the transfer through sio2man, up to five times, until the SIO2 status says it went
// through (bits 12-15 = 1). 1 then, else 0.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x087C, Transfer)
{
    frame(c, 0x20);
    for (int n = 0;;)
    {
        call(c, mod(c, stub::sio2_mc2_transfer_init));
        call(c, mod(c, stub::sio2_transfer2), mod(c, g_td));
        call(c, mod(c, stub::sio2_transfer_reset3));
        if ((ld32(c, mod(c, g_td) + td::stat6c) & 0xF000) == 0x1000)
            return ret(c, 1);
        if (++n >= 5)
            return ret(c, 0);
    }
}
