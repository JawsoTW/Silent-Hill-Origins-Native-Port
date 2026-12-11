// padman 0x7794 RpcRequestMode(): RPC: the 0x4768 request for port, slot with buf[3]; the result goes to buf+0x10. Returns buf.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x7794, RpcRequestMode)
{
    frame(c, 0x18);
    const uint32_t buf = arg(c, 0);
    st32(c, buf + 0x10, call(c, mod(c, 0x04768), ld32(c, buf + 0x4), ld32(c, buf + 0x8), ld32(c, buf + 0xC))); // PadRequestMode
    ret(c, buf);
}
