// rtfssiop 0x3DB8 _RtFsThreadStart(thread, param): stores param and starts the thread (StartThread hands it the
// RtFsThread). Returns thread, or 0 when StartThread failed.
#include "rtfssiop.h"
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x3DB8, RtFsThreadStart)
{
    const uint32_t thread = arg(c, 0), param = arg(c, 1);
    frame(c, 0x20);
    RWASSERT(c, thread != 0, s_thread);
    RWASSERT(c, static_cast<int32_t>(ld32(c, thread + rtthread::handle)) > 0, s_threadHandle);
    st32(c, thread + rtthread::param, param);
    ret(c, call(c, mod(c, stub::StartThread), ld32(c, thread + rtthread::handle), thread) != 0 ? 0 : thread);
}
