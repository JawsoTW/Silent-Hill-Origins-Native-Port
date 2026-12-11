// rwa 0x190F0 Class *SpuOutClassCreate(void): makes the second SPU output class (it streams through two SPU buffer
// rings, like AutoDMA's) under the class with GUID 0x1DC3C (fn_3E98 with 12 and the statics 0x2870C / 0x286F4 /
// 0x286EC, hint 0x3080B), sets it up (SpuOutClassSetup) and gives it its ports (fn_4ACC: 5 outputs at 0x1F05C, 4
// inputs at 0x1F0D4; on failure the class is dropped with fn_426C and 0 returned); its default port is the player
// port (GUID 0x1DAEC). Returns the class, or 0.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ClassFindByGuid = 0x4868, ClassCreate = 0x3E98, ClassSetPorts = 0x4ACC, ClassDrop = 0x426C;
static constexpr uint32_t SpuOutClassSetup = 0x191C4, PortFind = 0x7264, ClassSetDefaultPort = 0x4474;
static constexpr uint32_t s_parentGuid = 0x1DC3C, s_playerPortGuid = 0x1DAEC;
static constexpr uint32_t g_spuOutA = 0x2870C, g_spuOutB = 0x286F4, g_spuOutC = 0x286EC;
static constexpr uint32_t s_spuOutOutputs = 0x1F05C, s_spuOutInputs = 0x1F0D4;

IOP_DECOMP(rwa, 0x190F0, SpuOutClassCreate)
{
    frame(c, 0x20);
    const uint32_t parent = call(c, mod(c, ClassFindByGuid), 0, mod(c, s_parentGuid), 0);
    const uint32_t cls = call(c, mod(c, ClassCreate), parent, 0xC, mod(c, g_spuOutA), mod(c, g_spuOutB), mod(c, g_spuOutC),
                              0x3080B);
    if (cls == 0)
    {
        ret(c, 0);
        return;
    }
    call(c, mod(c, SpuOutClassSetup), cls);
    if (call(c, mod(c, ClassSetPorts), cls, mod(c, s_spuOutOutputs), 5, mod(c, s_spuOutInputs), 4) == 0)
    {
        call(c, mod(c, ClassDrop), cls);
        ret(c, 0);
        return;
    }
    call(c, mod(c, ClassSetDefaultPort), cls, call(c, mod(c, PortFind), mod(c, s_playerPortGuid)));
    ret(c, cls);
}
