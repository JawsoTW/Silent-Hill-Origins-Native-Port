// rwa 0x7264 Port *PortFind(const Guid *guid): the port in g_ports with that GUID, or 0 (also for no guid).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t GuidCompare = 0x7F9C;

IOP_DECOMP(rwa, 0x7264, PortFind)
{
    const uint32_t guid = arg(c, 0);
    frame(c, 0x28);
    if (guid == 0)
    {
        ret(c, 0);
        return;
    }
    const uint32_t head = mod(c, g_ports);
    for (uint32_t lk = ld32(c, head); lk != head; lk = ld32(c, lk))
        if (call(c, mod(c, GuidCompare), ld32(c, lk - port::link), guid) == 0)
        {
            ret(c, lk - port::link);
            return;
        }
    ret(c, 0);
}
