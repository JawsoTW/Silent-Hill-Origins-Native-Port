// rtfssiop 0x0EF0 RwFSEETransferThread(): the thread that sends file data to the EE. Forever: under g_eeSema,
// finishes the last job and picks the next one; with nothing to do it clears event bit 2 and sleeps until an EE
// read sets it again, otherwise it DMAs the job.
#include "rtfssiop.h"
using namespace rtfssiop;

static constexpr uint32_t RwFSEETransferRequestCompleted = 0x102C, RwFSGetNextEETransferCommand = 0x111C,
                          RwFSTransferToEE = 0x124C;

IOP_DECOMP(rtfssiop, 0x0EF0, RwFSEETransferThread)
{
    const uint32_t fr = frame(c, 0x30);
    const uint32_t bits = fr + 0x18, transfer = fr + 0x1C; // u32 bits; EETransfer transfer
    uint32_t haveJob = 0;
    for (;;)
    {
        call(c, mod(c, stub::WaitSema), ld32(c, mod(c, g_eeSema)));
        if (haveJob != 0)
            call(c, mod(c, RwFSEETransferRequestCompleted), transfer);
        haveJob = call(c, mod(c, RwFSGetNextEETransferCommand), transfer);
        if (haveJob == 0)
            call(c, mod(c, stub::ClearEventFlag), ld32(c, mod(c, g_workEvent)), ~2u);
        call(c, mod(c, stub::SignalSema), ld32(c, mod(c, g_eeSema)));
        if (haveJob == 0)
            call(c, mod(c, stub::WaitEventFlag), ld32(c, mod(c, g_workEvent)), 2, 0, bits);
        else
            call(c, mod(c, RwFSTransferToEE), transfer);
    }
}
