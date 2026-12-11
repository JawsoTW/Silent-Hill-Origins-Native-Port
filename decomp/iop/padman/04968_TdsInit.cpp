// padman 0x4968 TdsInit(): marks every queued exchange idle and points the SIO2 transfer at the module's send and receive
// buffers.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x4968, TdsInit)
{
    for (uint32_t port = 0; port < 2; ++port)
    {
        for (int32_t slot = 3; slot >= 0; --slot)
            st32(c, tdAt(c, port, slot) + td::active, 0);
        // The original clears +0x0C one port further on (port 0: port 1 slot 0's mode; port 1: the word after
        // the table, inside g_sio2), copied as is.
        st32(c, tdAt(c, port + 1, 0) + td::mode, 0);
    }
    const uint32_t s = mod(c, g_sio2);
    st32(c, s + sio2td::in, mod(c, g_dmaIn));
    st32(c, s + sio2td::out, mod(c, g_dmaOut));
    ret(c, s + sio2td::in); // left in v0
}
