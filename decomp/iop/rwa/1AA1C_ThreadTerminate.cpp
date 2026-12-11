// rwa 0x1AA1C ThreadTerminate(RwaThread *thread): terminates and deletes the IOP thread. Returns nothing (v0 is
// DeleteThread's result).
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x1AA1C, ThreadTerminate)
{
    const uint32_t thread = arg(c, 0);
    frame(c, 0x18);
    call(c, mod(c, stub::TerminateThread), ld32(c, thread + rwthread::handle));
    call(c, mod(c, stub::DeleteThread), ld32(c, thread + rwthread::handle));
}
