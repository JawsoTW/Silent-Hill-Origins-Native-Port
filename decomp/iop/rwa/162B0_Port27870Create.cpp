// rwa 0x162B0 Port *Port27870Create(void): makes the port in static space 0x27870 (PortCreate), with GUID 0x1DB3C
// and no name, 6 outputs (0x1ECCC) and 9 inputs (0x1ED44). Returns the port, or 0.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t PortCreate = 0x7084, IdentitySetGuidName = 0x7044, PortSetEntries = 0x6E80;
static constexpr uint32_t g_port = 0x27870, s_portGuid = 0x1DB3C, s_outputs = 0x1ECCC, s_inputs = 0x1ED44;

IOP_DECOMP(rwa, 0x162B0, Port27870Create)
{
    frame(c, 0x20);
    if (call(c, mod(c, PortCreate), mod(c, g_port)) == 0)
    {
        ret(c, 0);
        return;
    }
    call(c, mod(c, IdentitySetGuidName), mod(c, g_port), mod(c, s_portGuid), 0);
    call(c, mod(c, PortSetEntries), mod(c, g_port), mod(c, s_outputs), 6, mod(c, s_inputs), 9);
    ret(c, mod(c, g_port));
}
