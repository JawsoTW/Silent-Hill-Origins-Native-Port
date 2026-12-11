// rtfssiop 0x3CEC _RtFsThreadCreate(thread, func, priority, stackSize): creates an IOP thread (attr TH_C) that
// will run func through _RtFsThreadFunc. Returns thread, or 0 when CreateThread failed (handle <= 0).
#include "rtfssiop.h"
using namespace rtfssiop;

static constexpr uint32_t RtFsThreadFunc = 0x3C94;

IOP_DECOMP(rtfssiop, 0x3CEC, RtFsThreadCreate)
{
    const uint32_t thread = arg(c, 0), func = arg(c, 1), priority = arg(c, 2), stackSize = arg(c, 3);
    const uint32_t params = frame(c, 0x40) + 0x2C; // iop_thread_t: attr, option, thread, stacksize, priority
    RWASSERT(c, thread != 0, s_thread);
    RWASSERT(c, func != 0, s_threadFunc);
    st32(c, params + 0x00, 0x02000000); // TH_C
    st32(c, params + 0x08, mod(c, RtFsThreadFunc));
    st32(c, params + 0x10, priority);
    st32(c, params + 0x0C, stackSize);
    st32(c, params + 0x04, thread);     // option: _RtFsThreadFunc gets the RtFsThread
    st32(c, thread + rtthread::handle, call(c, mod(c, stub::CreateThread), params));
    st32(c, thread + rtthread::func, func);
    ret(c, static_cast<int32_t>(ld32(c, thread + rtthread::handle)) > 0 ? thread : 0);
}
