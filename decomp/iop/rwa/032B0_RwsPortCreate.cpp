// rwa 0x32B0 Port *RwsPortCreate(): creates the RWS stream port at 0x1F140 with its GUID (0x1D7D0), 5 inputs
// (0x1DCF4) and 5 outputs (0x1DD58). Returns it, or 0 when PortCreate fails.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t PortCreate = 0x7084, IdentitySetGuidName = 0x7044, PortSetEntries = 0x6E80;
static constexpr uint32_t g_rwsPort = 0x1F140, s_rwsPortGuid = 0x1D7D0, s_rwsPortInputs = 0x1DCF4,
                          s_rwsPortOutputs = 0x1DD58;

IOP_DECOMP(rwa, 0x32B0, RwsPortCreate)
{
    frame(c, 0x20);
    const uint32_t port = mod(c, g_rwsPort);
    if (call(c, mod(c, PortCreate), port) == 0)
    {
        ret(c, 0);
        return;
    }
    call(c, mod(c, IdentitySetGuidName), port, mod(c, s_rwsPortGuid), 0);
    call(c, mod(c, PortSetEntries), port, mod(c, s_rwsPortInputs), 5, mod(c, s_rwsPortOutputs), 5);
    ret(c, port);
}
