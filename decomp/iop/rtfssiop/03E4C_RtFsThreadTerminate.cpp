// rtfssiop 0x3E4C RtFsThreadTerminate(thread): stops and deletes the thread. Returns DeleteThread's result.
#include "rtfssiop.h"
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x3E4C, RtFsThreadTerminate)
{
    const uint32_t thread = arg(c, 0);
    frame(c, 0x18);
    RWASSERT(c, thread != 0, s_thread);
    call(c, mod(c, stub::TerminateThread), ld32(c, thread + rtthread::handle));
    ret(c, call(c, mod(c, stub::DeleteThread), ld32(c, thread + rtthread::handle)));
}
