// rwa 0x16870 Class *EeLinkClassCreate(void): makes the EE link device class (GUID 0x1DC3C) under the root class
// (fn_3E98 with 12 and the statics 0x278C0 / 0x278A8 / 0x278A0, hint 0x3080E), sets it up (EeLinkClassSetup)
// and gives it its ports (fn_4ACC: 6 outputs at 0x1EDF8, 9 inputs at 0x1EE88; on failure the class is dropped
// with fn_426C and 0 returned). Returns the class, or 0.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ClassCreate = 0x3E98, ClassSetPorts = 0x4ACC, ClassDrop = 0x426C;
static constexpr uint32_t EeLinkClassSetup = 0x1691C;
static constexpr uint32_t g_linkA = 0x278C0, g_linkB = 0x278A8, g_linkC = 0x278A0;
static constexpr uint32_t s_linkOutputs = 0x1EDF8, s_linkInputs = 0x1EE88;

IOP_DECOMP(rwa, 0x16870, EeLinkClassCreate)
{
    frame(c, 0x20);
    const uint32_t cls = call(c, mod(c, ClassCreate), ld32(c, mod(c, g_rootClass)), 0xC, mod(c, g_linkA),
                              mod(c, g_linkB), mod(c, g_linkC), 0x3080E);
    if (cls == 0)
    {
        ret(c, 0);
        return;
    }
    call(c, mod(c, EeLinkClassSetup), cls);
    if (call(c, mod(c, ClassSetPorts), cls, mod(c, s_linkOutputs), 6, mod(c, s_linkInputs), 9) == 0)
    {
        call(c, mod(c, ClassDrop), cls);
        ret(c, 0);
        return;
    }
    ret(c, cls);
}
