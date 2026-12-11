// rtfssiop 0x2200 RwFSIOPAsyncInterfaceOpen(): opens the async file system (its arguments passed on); 1 if it worked, else 0.
#include "rtfssiop.h"
using namespace rtfssiop;

static constexpr uint32_t RtFsAsyncFsystemOpen = 0x2F40;

IOP_DECOMP(rtfssiop, 0x2200, RwFSIOPAsyncInterfaceOpen)
{
    frame(c, 0x18);
    ret(c, call(c, mod(c, RtFsAsyncFsystemOpen), arg(c, 0), arg(c, 1), arg(c, 2), arg(c, 3)) != 0 ? 1 : 0);
}
