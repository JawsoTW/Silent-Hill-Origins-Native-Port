// rwa 0x16E78 int ModuleStart(int argc): the module's entry. argc < 0 (unload): RwaClose, fn_1067C, returns 1
// (NO_RESIDENT_END). Otherwise opens rwa (RwaOpen; failing returns 1), starts the EE RPC server (fn_10328 with
// 0x17A40, the space 0x27AF0 and 0x72; failing closes again and returns 1) and the key-off semaphore (EndxInit);
// returns 2 (REMOVABLE_RESIDENT_END).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t RwaOpen = 0x17160, RwaClose = 0x1774C, RpcStart = 0x10328, RpcStop = 0x1067C;
static constexpr uint32_t EndxInit = 0x17360, RpcServer = 0x17A40, g_rpcSpace = 0x27AF0;

IOP_DECOMP(rwa, 0x16E78, ModuleStart)
{
    const int32_t argc = static_cast<int32_t>(arg(c, 0));
    frame(c, 0x18);
    if (argc < 0)
    {
        call(c, mod(c, RwaClose));
        call(c, mod(c, RpcStop));
        ret(c, 1);
        return;
    }
    if (call(c, mod(c, RwaOpen), static_cast<uint32_t>(argc)) == 0)
    {
        ret(c, 1);
        return;
    }
    if (call(c, mod(c, RpcStart), mod(c, RpcServer), mod(c, g_rpcSpace), 0x72) == 0)
    {
        call(c, mod(c, RwaClose));
        ret(c, 1);
        return;
    }
    call(c, mod(c, EndxInit));
    ret(c, 2);
}
