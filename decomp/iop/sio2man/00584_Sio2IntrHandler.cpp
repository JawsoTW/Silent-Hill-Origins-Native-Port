// sio2man 0x0584 Sio2IntrHandler(data): the SIO2 interrupt. Acknowledges it (status written back) and wakes the
// thread (EV_INTR in the event flag at data + 4). Returns 1 (keep the interrupt enabled).
#include "sio2man.h"
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0584, Sio2IntrHandler)
{
    const uint32_t data = arg(c, 0);
    frame(c, 0x18);
    call(c, mod(c, fn::sio2_stat_set), call(c, mod(c, fn::sio2_stat_get)));
    call(c, mod(c, stub::iSetEventFlag), ld32(c, data + 4), EV_INTR);
    ret(c, 1);
}
