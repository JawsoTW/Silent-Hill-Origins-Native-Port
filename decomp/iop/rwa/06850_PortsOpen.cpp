// rwa 0x6850 int PortsOpen(): empties g_ports and makes the FreeList of 0x28-byte Ports (16 per block,
// 64-aligned). Returns 1, or 0.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t FreeListCreate = 0x3650;

IOP_DECOMP(rwa, 0x6850, PortsOpen)
{
    frame(c, 0x20);
    st32(c, mod(c, g_ports), mod(c, g_ports));
    st32(c, mod(c, g_ports) + 4, mod(c, g_ports));
    if (call(c, mod(c, FreeListCreate), 0x28, 0x10, 0x40, 0, mod(c, g_portPool), 0x4080A) == 0)
    {
        ret(c, 0);
        return;
    }
    st32(c, mod(c, g_portsOpen), 1);
    ret(c, 1);
}
