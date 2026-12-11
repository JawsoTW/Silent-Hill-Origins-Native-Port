// padman 0x7514 RpcSetDebug(): RPC: sets the debug level to buf[1]; the result goes to buf+0x8. Returns buf.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x7514, RpcSetDebug)
{
    frame(c, 0x18);
    const uint32_t buf = arg(c, 0);
    st32(c, buf + 0x8, call(c, mod(c, 0x04928), ld32(c, buf + 0x4))); // PadSetDebug
    ret(c, buf);
}
