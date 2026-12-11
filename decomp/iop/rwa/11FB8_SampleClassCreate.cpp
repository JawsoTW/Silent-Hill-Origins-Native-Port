// rwa 0x11FB8 Class *SampleClassCreate(void): makes the SPU2 sample voice class under the class with GUID 0x1DC3C
// (ClassCreate with 12 and the statics 0x276F4 / 0x276DC / 0x276D4, hint 0x3080B), sets it up (SampleClassSetup)
// and gives it its ports (ClassSetPorts: 5 outputs at 0x1E944, 4 inputs at 0x1E9BC; on failure the class is dropped
// and 0 returned); its default port is the player port (GUID 0x1DAEC). Returns the class, or 0.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ClassFindByGuid = 0x4868, ClassCreate = 0x3E98, ClassSetPorts = 0x4ACC, ClassDrop = 0x426C;
static constexpr uint32_t SampleClassSetup = 0x1208C, PortFind = 0x7264, ClassSetDefaultPort = 0x4474;
static constexpr uint32_t s_parentGuid = 0x1DC3C, s_playerPortGuid = 0x1DAEC;
static constexpr uint32_t g_sampleA = 0x276F4, g_sampleB = 0x276DC, g_sampleC = 0x276D4;
static constexpr uint32_t s_sampleOutputs = 0x1E944, s_sampleInputs = 0x1E9BC;

IOP_DECOMP(rwa, 0x11FB8, SampleClassCreate)
{
    frame(c, 0x20);
    const uint32_t parent = call(c, mod(c, ClassFindByGuid), 0, mod(c, s_parentGuid), 0);
    const uint32_t cls = call(c, mod(c, ClassCreate), parent, 0xC, mod(c, g_sampleA), mod(c, g_sampleB),
                              mod(c, g_sampleC), 0x3080B);
    if (cls == 0)
    {
        ret(c, 0);
        return;
    }
    call(c, mod(c, SampleClassSetup), cls);
    if (call(c, mod(c, ClassSetPorts), cls, mod(c, s_sampleOutputs), 5, mod(c, s_sampleInputs), 4) == 0)
    {
        call(c, mod(c, ClassDrop), cls);
        ret(c, 0);
        return;
    }
    call(c, mod(c, ClassSetDefaultPort), cls, call(c, mod(c, PortFind), mod(c, s_playerPortGuid)));
    ret(c, cls);
}
