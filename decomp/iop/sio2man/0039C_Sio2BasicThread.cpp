// sio2man 0x039C Sio2BasicThread(): the SIO2 thread. It waits for a driver to ask for the port (pad, memory card,
// multitap, remote, ...: a request bit in g_eventFlag), grants it (the bit above), then runs that driver's transfers
// one by one (EV_TRANSFER: send, start, wait for the interrupt, read back, EV_TRANSFER_DONE) until the driver sends
// EV_RESET, and goes back to waiting. EV_UNLOCK hands the transfer lock on. An unknown wake-up ends the thread.
#include "sio2man.h"
using namespace sio2man;

IOP_DECOMP(sio2man, 0x039C, Sio2BasicThread)
{
    const uint32_t f = frame(c, 0x40);
    saveRa(c, 0x3C); // next to the bits word the callee is given
    const uint32_t semaInfo = f + 0x10; // iop_sema_info_t; +0x10 = current count
    const uint32_t bitsOut = f + 0x30;
    const uint32_t evf = mod(c, g_eventFlag);

    for (;;)
    {
        // wait for a request
        call(c, mod(c, stub::WaitEventFlag), ld32(c, evf), 0x4155, 1, bitsOut); // 1 = WEF_OR
        const uint32_t bits = ld32(c, bitsOut);
        uint32_t answer;
        if (bits & EV_UNLOCK)
        {
            call(c, mod(c, stub::ReferSemaStatus), ld32(c, mod(c, g_sema)), semaInfo);
            if (ld32(c, semaInfo + 0x10) == 0)
                call(c, mod(c, stub::ClearEventFlag), ld32(c, evf), ~EV_UNLOCK);
            call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_sema)));
            goto transfers;
        }
        if (bits & EV_PAD_REQ)
        {
            call(c, mod(c, stub::ClearEventFlag), ld32(c, evf), ~EV_PAD_REQ);
            answer = EV_PAD_ACK;
        }
        else if (bits & EV_RM_REQ)
        {
            call(c, mod(c, stub::ClearEventFlag), ld32(c, evf), ~EV_RM_REQ);
            answer = EV_RM_ACK;
        }
        else if (bits & EV_UNK_REQ)
        {
            call(c, mod(c, stub::ClearEventFlag), ld32(c, evf), ~EV_UNK_REQ);
            answer = EV_UNK_ACK;
        }
        else if (bits & EV_MC_REQ)
        {
            call(c, mod(c, stub::ClearEventFlag), ld32(c, evf), ~EV_MC_REQ);
            answer = EV_MC_ACK;
        }
        else if (bits & EV_MTAP_REQ)
        {
            call(c, mod(c, stub::ClearEventFlag), ld32(c, evf), ~EV_MTAP_REQ);
            answer = EV_MTAP_ACK;
        }
        else
        {
            call(c, mod(c, stub::printf), mod(c, s_wakeupWhy), bits);
            return;
        }
        call(c, mod(c, stub::SetEventFlag), ld32(c, evf), answer);

    transfers:
        for (;;)
        {
            call(c, mod(c, stub::WaitEventFlag), ld32(c, evf), EV_TRANSFER | EV_RESET, 1, bitsOut);
            if (ld32(c, bitsOut) & EV_RESET)
            {
                call(c, mod(c, stub::ClearEventFlag), ld32(c, evf), ~EV_RESET);
                break; // back to waiting for a request
            }
            call(c, mod(c, stub::ClearEventFlag), ld32(c, evf), ~EV_TRANSFER);
            call(c, mod(c, fn::Sio2CtrlReset));
            call(c, mod(c, fn::Sio2SendTransfer), ld32(c, mod(c, g_transfer)));
            call(c, mod(c, fn::Sio2CtrlStart));
            call(c, mod(c, stub::WaitEventFlag), ld32(c, evf), EV_INTR, 0, 0);
            call(c, mod(c, stub::ClearEventFlag), ld32(c, evf), ~EV_INTR);
            call(c, mod(c, fn::Sio2RecvTransfer), ld32(c, mod(c, g_transfer)));
            call(c, mod(c, stub::SetEventFlag), ld32(c, evf), EV_TRANSFER_DONE);
        }
    }
}
