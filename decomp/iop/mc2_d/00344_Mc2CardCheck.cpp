// mc2_d 0x0344 Mc2CardCheck(): (i): a card turned up in card i's port: under the semaphore, authentication reset and probe;
// when both work, marks the card new if the probe said so, connects its dep and returns 1. Else 0.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x0344, Mc2CardCheck)
{
    frame(c, 0x20);
    const uint32_t i = arg(c, 0);
    call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_sema)));
    const uint32_t k = mod(c, g_cards) + i * card::size;
    if (call(c, mod(c, fn::AuthReset), ld32(c, k + card::port), ld32(c, k + card::slot)) != 0)
    {
        const uint32_t r = call(c, mod(c, fn::Mc2Probe), ld32(c, k + card::port), ld32(c, k + card::slot));
        if (r != 0)
        {
            if (r == 2)
                st32(c, mod(c, g_flags) + (i << 2), 1);
            call(c, mod(c, fn::DepConnect), ld32(c, k + card::port), ld32(c, k + card::slot));
            call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_sema)));
            return ret(c, 1);
        }
    }
    call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_sema)));
    ret(c, 0);
}
