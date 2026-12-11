// sio2man 0x0AEC sio2_transfer_reset(): gives the port back (EV_RESET); the thread goes back to waiting for a
// request.
#include "sio2man.h"
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0AEC, sio2_transfer_reset)
{
    frame(c, 0x18);
    call(c, mod(c, stub::SetEventFlag), ld32(c, mod(c, g_eventFlag)), EV_RESET);
}
