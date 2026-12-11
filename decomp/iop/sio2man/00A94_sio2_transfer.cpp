// sio2man 0x0A94 sio2_transfer(td): has the SIO2 thread run one transfer (EV_TRANSFER) and waits until it has
// (EV_TRANSFER_DONE); the results are then in td. Returns 1.
#include "sio2man.h"
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0A94, sio2_transfer)
{
    const uint32_t evf = mod(c, g_eventFlag);
    frame(c, 0x18);
    st32(c, mod(c, g_transfer), arg(c, 0));
    call(c, mod(c, stub::SetEventFlag), ld32(c, evf), EV_TRANSFER);
    call(c, mod(c, stub::WaitEventFlag), ld32(c, evf), EV_TRANSFER_DONE, 0, 0);
    call(c, mod(c, stub::ClearEventFlag), ld32(c, evf), ~EV_TRANSFER_DONE);
    ret(c, 1);
}
