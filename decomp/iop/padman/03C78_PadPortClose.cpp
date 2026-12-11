// padman 0x3C78 PadPortClose(): padPortClose(port, slot, wait): asks an open pad's main-thread loop to close it (request 3) unless a
// request is running; with `wait`, waits until it is closed (flag 0x400) and deletes its event flag. 1 when
// asked.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x3C78, PadPortClose)
{
    const uint32_t f = frame(c, 0x20);
    saveRa(c, 0x1C); // next to the result word given to WaitEventFlag
    const uint32_t port = arg(c, 0), slot = arg(c, 1), wait = arg(c, 2);
    const uint32_t result = f + 0x10;
    st32(c, result, 0);
    const uint32_t p = padAt(c, port, slot);
    if (((ld32(c, mod(c, g_openMask) + port * 4) >> slot) & 1) == 0)
        return ret(c, 0);
    if (ld16(c, p + 0x17E) == 2)
        return ret(c, 0);
    st16(c, p + 0x1B2, 3);
    st32(c, p + 0x1B4, 0);
    st16(c, p + 0x17E, 2);
    st32(c, p + 0x1C0, wait);
    if (wait != 0)
    {
        call(c, mod(c, stub::WaitEventFlag), ld32(c, p + 0x1A8), 0x400, 0x10, result);
        call(c, mod(c, stub::DeleteEventFlag), ld32(c, p + 0x1A8));
        st32(c, p + 0x1A8, 0);
    }
    ret(c, 1);
}
