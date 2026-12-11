// sio2d 0x0E14 _start(): module entry. Registers the sio2d library (failure: prints and returns 1, don't stay)
// and sets everything up with Sio2dInit. Returns 0 (stay resident).
#include "sio2d.h"
using namespace sio2d;

IOP_DECOMP(sio2d, 0x0E14, start)
{
    frame(c, 0x18);
    st32(c, mod(c, g_running), 0);
    if (call(c, mod(c, stub::RegisterLibraryEntries), mod(c, g_exports)) != 0)
    {
        call(c, mod(c, stub::printf), mod(c, s_registerFailed));
        return ret(c, 1);
    }
    call(c, mod(c, fn::Sio2dInit));
    ret(c, 0);
}
