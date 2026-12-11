// rwa 0x9DF8 Port *StreamPortCreate(): creates the stream port g_streamPort with its GUID, 3 outputs and 2 inputs.
// Returns it, or 0 when PortCreate fails.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t PortCreate = 0x7084, IdentitySetGuidName = 0x7044, PortSetEntries = 0x6E80;

IOP_DECOMP(rwa, 0x9DF8, StreamPortCreate)
{
    frame(c, 0x20);
    const uint32_t port = mod(c, g_streamPort);
    if (call(c, mod(c, PortCreate), port) == 0)
    {
        ret(c, 0);
        return;
    }
    call(c, mod(c, IdentitySetGuidName), port, mod(c, s_streamGuid), 0);
    call(c, mod(c, PortSetEntries), port, mod(c, s_streamOutputs), 3, mod(c, s_streamInputs), 2);
    ret(c, port);
}
