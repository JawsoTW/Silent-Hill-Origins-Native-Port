// rwa 0x16234 Port *PlayerPortCreate(void): makes the player port in its static space 0x27848 (PortCreate), with
// GUID 0x1DAEC and no name, 5 outputs (0x1EC18) and 4 inputs (0x1EC7C). Returns the port, or 0.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t PortCreate = 0x7084, IdentitySetGuidName = 0x7044, PortSetEntries = 0x6E80;
static constexpr uint32_t g_playerPort = 0x27848, s_playerPortGuid = 0x1DAEC;
static constexpr uint32_t s_playerOutputs = 0x1EC18, s_playerInputs = 0x1EC7C;

IOP_DECOMP(rwa, 0x16234, PlayerPortCreate)
{
    frame(c, 0x20);
    if (call(c, mod(c, PortCreate), mod(c, g_playerPort)) == 0)
    {
        ret(c, 0);
        return;
    }
    call(c, mod(c, IdentitySetGuidName), mod(c, g_playerPort), mod(c, s_playerPortGuid), 0);
    call(c, mod(c, PortSetEntries), mod(c, g_playerPort), mod(c, s_playerOutputs), 5, mod(c, s_playerInputs), 4);
    ret(c, mod(c, g_playerPort));
}
