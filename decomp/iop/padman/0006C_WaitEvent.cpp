// padman 0x006C WaitEvent(): waits for any of `bits` on an event flag (or bit 0x1000, "exit": then the thread sets 0x1000
// again for whoever waits next and exits), then clears the bits it waited for. The mode and result arguments the
// callers pass are not used.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x006C, WaitEvent)
{
    const uint32_t f = frame(c, 0x70);
    saveRa(c, 0x68); // next to the result word WaitEventFlag is given
    const uint32_t ef = arg(c, 0), bits = arg(c, 1);
    const uint32_t result = f + 0x58;
    call(c, mod(c, stub::WaitEventFlag), ef, bits | 0x1000, 1, result); // 1 = WEF_OR
    if (ld32(c, result) & 0x1000)
    {
        call(c, mod(c, stub::ReferThreadStatus), 0, f + 0x10);
        call(c, mod(c, stub::SetEventFlag), ef, 0x1000);
        call(c, mod(c, stub::ExitThread));
    }
    call(c, mod(c, stub::ClearEventFlag), ef, ~bits);
}
