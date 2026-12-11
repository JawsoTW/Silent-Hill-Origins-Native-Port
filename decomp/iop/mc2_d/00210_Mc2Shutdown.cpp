// mc2_d 0x0210 Mc2Shutdown(): under the semaphore, for both cards: takes its sio2d entry away; when a card is in, disconnects
// its dep, resets the device and terminates its thread; unregisters the dep. Then takes the authentication handlers
// back. Returns 1.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x0210, Mc2Shutdown)
{
    const uint32_t f = frame(c, 0x38);
    call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_sema)));
    for (uint32_t i = 0; i < 2; ++i)
    {
        const uint32_t k = mod(c, g_cards) + i * card::size;
        call(c, mod(c, fn::DevExit), ld32(c, k + card::port), ld32(c, k + card::slot));
        call(c, mod(c, fn::DevGet), k + card::type, k + card::port, k + card::slot, f + 0x10);
        if (ld32(c, f + 0x10) != 0)
        {
            call(c, mod(c, fn::DepDisconnect), ld32(c, k + card::port), ld32(c, k + card::slot));
            call(c, mod(c, fn::DevReset), ld32(c, k + card::port), ld32(c, k + card::slot));
            call(c, mod(c, stub::TerminateThread), ld32(c, k + card::thread));
        }
        call(c, mod(c, fn::DepUnregister), ld32(c, k + card::port), ld32(c, k + card::slot));
    }
    call(c, mod(c, fn::Mc2SecrHandlersOff));
    call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_sema)));
    ret(c, 1);
}
