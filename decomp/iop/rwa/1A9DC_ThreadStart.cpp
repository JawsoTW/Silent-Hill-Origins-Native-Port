// rwa 0x1A9DC ThreadStart(RwaThread *thread, param): stores param and starts the thread with the RwaThread as its
// argument. Returns thread, or 0 when StartThread failed.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x1A9DC, ThreadStart)
{
    const uint32_t thread = arg(c, 0);
    frame(c, 0x18);
    st32(c, thread + rwthread::param, arg(c, 1));
    const uint32_t failed = call(c, mod(c, stub::StartThread), ld32(c, thread + rwthread::handle), thread);
    ret(c, failed == 0 ? thread : 0);
}
