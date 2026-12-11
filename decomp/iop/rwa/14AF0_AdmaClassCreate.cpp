// rwa 0x14AF0 Class *AdmaClassCreate(void): makes the AutoDMA stream output class under the class with GUID
// 0x1DC3C (fn_3E98 with 12 and the statics 0x277EC / 0x277D4 / 0x277CC, hint 0x3080B), sets it up (AdmaClassSetup)
// and gives it its ports (fn_4ACC: 5 outputs at 0x1EB40, 4 inputs at 0x1EBB8; on failure the class is dropped with
// fn_426C and 0 returned); its default port is the player port (GUID 0x1DAEC). Returns the class, or 0.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ClassFindByGuid = 0x4868, ClassCreate = 0x3E98, ClassSetPorts = 0x4ACC, ClassDrop = 0x426C;
static constexpr uint32_t AdmaClassSetup = 0x14BC4, PortFind = 0x7264, ClassSetDefaultPort = 0x4474;
static constexpr uint32_t s_parentGuid = 0x1DC3C, s_playerPortGuid = 0x1DAEC;
static constexpr uint32_t g_admaA = 0x277EC, g_admaB = 0x277D4, g_admaC = 0x277CC;
static constexpr uint32_t s_admaOutputs = 0x1EB40, s_admaInputs = 0x1EBB8;

IOP_DECOMP(rwa, 0x14AF0, AdmaClassCreate)
{
    frame(c, 0x20);
    const uint32_t parent = call(c, mod(c, ClassFindByGuid), 0, mod(c, s_parentGuid), 0);
    const uint32_t cls = call(c, mod(c, ClassCreate), parent, 0xC, mod(c, g_admaA), mod(c, g_admaB), mod(c, g_admaC),
                              0x3080B);
    if (cls == 0)
    {
        ret(c, 0);
        return;
    }
    call(c, mod(c, AdmaClassSetup), cls);
    if (call(c, mod(c, ClassSetPorts), cls, mod(c, s_admaOutputs), 5, mod(c, s_admaInputs), 4) == 0)
    {
        call(c, mod(c, ClassDrop), cls);
        ret(c, 0);
        return;
    }
    call(c, mod(c, ClassSetDefaultPort), cls, call(c, mod(c, PortFind), mod(c, s_playerPortGuid)));
    ret(c, cls);
}
