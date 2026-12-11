// sio2man 0x0954 sio2_mc_transfer_init(): asks the SIO2 thread for the port for the memory cards: sets EV_MC_REQ and waits for the thread's answer, EV_MC_ACK.
// The caller then runs its transfers with sio2_transfer and gives the port back with sio2_transfer_reset.
#include "sio2man.h"
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0954, sio2_mc_transfer_init)
{
    const uint32_t evf = mod(c, g_eventFlag);
    frame(c, 0x18);
    call(c, mod(c, stub::SetEventFlag), ld32(c, evf), EV_MC_REQ);
    call(c, mod(c, stub::WaitEventFlag), ld32(c, evf), EV_MC_ACK, 0, 0); // 0 = WEF_AND
    call(c, mod(c, stub::ClearEventFlag), ld32(c, evf), ~EV_MC_ACK);
}
