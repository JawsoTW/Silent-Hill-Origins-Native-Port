// rtfssiop 0x3C94 _RtFsThreadFunc(thread): every RtFs thread starts here: runs thread->func(thread->param),
// then ExitThread. Returns ExitThread's result if it ever comes back.
#include "rtfssiop.h"
using namespace rtfssiop;

IOP_DECOMP(rtfssiop, 0x3C94, RtFsThreadFunc)
{
    const uint32_t thread = arg(c, 0);
    frame(c, 0x18);
    RWASSERT(c, thread != 0, s_param);
    // a1-a3 reach the thread function unchanged; v0 holds its address (jalr v0)
    c.v0 = ld32(c, thread + rtthread::func);
    call(c, ld32(c, thread + rtthread::func), ld32(c, thread + rtthread::param), arg(c, 1), arg(c, 2), arg(c, 3));
    ret(c, call(c, mod(c, stub::ExitThread)));
}
