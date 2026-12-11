// rwa 0x13344 Class *StreamClassCreate(void): makes the stream player class under the root class (g_rootClass)
// (ClassCreate with 12 and the statics 0x27770 / 0x27758 / 0x27750, hint 0x3080E), sets it up
// (StreamClassSetup) and gives it its ports (ClassSetPorts: 5 outputs at 0x1EA1C, 5 inputs at 0x1EA94). Its
// default port is fn_32B0's. When the ports or the default port fail the class is dropped and 0 returned.
// Returns the class, or 0.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ClassCreate = 0x3E98, ClassSetPorts = 0x4ACC, ClassDrop = 0x426C;
static constexpr uint32_t StreamClassSetup = 0x13418, DefaultPortFn = 0x32B0, ClassSetDefaultPort = 0x4474;
static constexpr uint32_t g_streamA = 0x27770, g_streamB = 0x27758, g_streamC = 0x27750;
static constexpr uint32_t s_streamPlayerOutputs = 0x1EA1C, s_streamPlayerInputs = 0x1EA94;

IOP_DECOMP(rwa, 0x13344, StreamClassCreate)
{
    frame(c, 0x20);
    const uint32_t cls = call(c, mod(c, ClassCreate), ld32(c, mod(c, g_rootClass)), 0xC, mod(c, g_streamA),
                              mod(c, g_streamB), mod(c, g_streamC), 0x3080E);
    if (cls == 0)
    {
        ret(c, 0);
        return;
    }
    call(c, mod(c, StreamClassSetup), cls);
    if (call(c, mod(c, ClassSetPorts), cls, mod(c, s_streamPlayerOutputs), 5, mod(c, s_streamPlayerInputs), 5) == 0)
    {
        call(c, mod(c, ClassDrop), cls);
        ret(c, 0);
        return;
    }
    const uint32_t port = call(c, mod(c, DefaultPortFn));
    if (port == 0)
    {
        call(c, mod(c, ClassDrop), cls);
        ret(c, 0);
        return;
    }
    call(c, mod(c, ClassSetDefaultPort), cls, port);
    ret(c, cls);
}
