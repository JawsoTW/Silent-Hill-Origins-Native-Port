// sdrdrv 0x03A0 SdrModuleEntry(argc, argv): the module's entry point (export 0). A negative argc means "unload"
// (SdrUnload, given -argc); otherwise SdrStart. Returns what they return.
#include "sdrdrv.h"
using namespace sdrdrv;

IOP_DECOMP(sdrdrv, 0x03A0, SdrModuleEntry)
{
    const int32_t argc = static_cast<int32_t>(arg(c, 0));
    frame(c, 0x18);
    if (argc < 0)
        call(c, mod(c, fn_SdrUnload), -argc, arg(c, 1), arg(c, 2), arg(c, 3));
    else
        call(c, mod(c, fn_SdrStart), argc, arg(c, 1), arg(c, 2), arg(c, 3));
}
