// rwa 0x68C8 PortsClose(): destroys every port (PortDestroy), empties g_ports and destroys the Port FreeList.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t PortDestroy = 0x7148, FreeListDestroy = 0x38B0;

IOP_DECOMP(rwa, 0x68C8, PortsClose)
{
    frame(c, 0x18);
    const uint32_t head = mod(c, g_ports);
    for (uint32_t lk = ld32(c, head); lk != head; lk = ld32(c, head))
        call(c, mod(c, PortDestroy), lk - port::link);
    st32(c, head, head);
    st32(c, head + 4, head);
    c.v0 = head;
    call(c, mod(c, FreeListDestroy), mod(c, g_portPool));
    st32(c, mod(c, g_portsOpen), 0);
}
