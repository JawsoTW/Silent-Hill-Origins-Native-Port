// rtfssiop 0x2220 RwFSIOPAsyncInterfaceClose(): closes the async file system (jumps straight to
// RtFsAsyncFsystemClose, which returns for it).
#include "rtfssiop.h"
using namespace rtfssiop;

static constexpr uint32_t RtFsAsyncFsystemClose = 0x3020;

IOP_DECOMP(rtfssiop, 0x2220, RwFSIOPAsyncInterfaceClose)
{
    ret(c, call(c, mod(c, RtFsAsyncFsystemClose), arg(c, 0), arg(c, 1), arg(c, 2), arg(c, 3)));
}
