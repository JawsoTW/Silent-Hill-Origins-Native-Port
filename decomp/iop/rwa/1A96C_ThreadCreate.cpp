// rwa 0x1A96C ThreadCreate(RwaThread *thread, func, priority, stackSize): creates an IOP thread (attr TH_C) that
// will run func through ThreadEntry. Returns thread, or 0 when CreateThread failed (handle <= 0). The option word
// is left as whatever was on the stack.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ThreadEntry = 0x1A904;

IOP_DECOMP(rwa, 0x1A96C, ThreadCreate)
{
    const uint32_t thread = arg(c, 0), func = arg(c, 1), priority = arg(c, 2), stackSize = arg(c, 3);
    const uint32_t params = frame(c, 0x38) + 0x24; // iop_thread_t: attr, option, thread, stacksize, priority
    st32(c, params + 0x00, 0x02000000);
    st32(c, params + 0x10, priority);
    st32(c, params + 0x0C, stackSize);
    st32(c, params + 0x08, mod(c, ThreadEntry));
    st32(c, thread + rwthread::handle, call(c, mod(c, stub::CreateThread), params));
    st32(c, thread + rwthread::func, func);
    ret(c, static_cast<int32_t>(ld32(c, thread + rwthread::handle)) > 0 ? thread : 0);
}
