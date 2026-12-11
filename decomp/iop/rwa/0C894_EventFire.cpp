// rwa 0xC894 EventFire(Event *e, a, b): kind 2 calls e->fn(a, b, e->arg) (a3 still holds e), 3 signals semaphore
// e->arg, 4 wakes thread e->fn; kind 1 (none) and anything else do nothing.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0xC894, EventFire)
{
    const uint32_t e = arg(c, 0), a = arg(c, 1), b = arg(c, 2);
    frame(c, 0x18);
    switch (ld32(c, e + event::kind))
    {
    case event::kCall:
        c.v0 = ld32(c, e + event::fn); // jalr v0
        call(c, c.v0, a, b, ld32(c, e + event::arg), e);
        break;
    case event::kSignal:
        call(c, mod(c, stub::SignalSema), ld32(c, e + event::arg));
        break;
    case event::kWakeup:
        call(c, mod(c, stub::WakeupThread), ld32(c, e + event::fn));
        break;
    default:
        break;
    }
}
