// mc2_d 0x043C Mc2CardThread(): (i): card i's thread, started when the card turns up: takes the card's port/slot from its
// sio2d entry, then every 30 vblanks asks the card for its terminator under the semaphore. When the card no longer
// answers: disconnects its dep, resets the device and exits.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x043C, Mc2CardThread)
{
    const uint32_t f = frame(c, 0x28);
    const uint32_t k = mod(c, g_cards) + arg(c, 0) * card::size;
    call(c, mod(c, fn::DevGet), k + card::type, k + card::port, k + card::slot, f + 0x10);
    for (int32_t n = 0;;)
    {
        do
        {
            call(c, mod(c, stub::WaitVblankEnd));
            ++n;
        } while (n % 30 != 0);
        call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_sema)));
        if (call(c, mod(c, fn::GetTerminator), ld32(c, k + card::port), ld32(c, k + card::slot)) == 0)
        {
            call(c, mod(c, fn::DepDisconnect), ld32(c, k + card::port), ld32(c, k + card::slot));
            call(c, mod(c, fn::DevReset), ld32(c, k + card::port), ld32(c, k + card::slot));
            call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_sema)));
            call(c, mod(c, stub::ExitThread));
        }
        call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_sema)));
    }
}
