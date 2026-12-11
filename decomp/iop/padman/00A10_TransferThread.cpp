// padman 0x0A10 TransferThread(): the SIO2 thread: on each wake-up (bit 1 of the main event flag) runs every queued exchange, then
// tells the main thread (bit 4). Never returns.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x0A10, TransferThread)
{
    frame(c, 0x18);
    for (;;)
    {
        call(c, mod(c, fn::WaitEvent), ld32(c, mod(c, g_mainEvent)), 1, 0x10, 0);
        call(c, mod(c, fn::TransferAll));
        call(c, mod(c, stub::SetEventFlag), ld32(c, mod(c, g_mainEvent)), 4);
    }
}
