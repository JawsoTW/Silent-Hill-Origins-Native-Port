// padman 0x7548 RpcModVersion(): RPC: the module version; the result goes to buf+0xC. Returns buf.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x7548, RpcModVersion)
{
    frame(c, 0x18);
    const uint32_t buf = arg(c, 0);
    st32(c, buf + 0xC, call(c, mod(c, 0x04918))); // PadModVersion
    ret(c, buf);
}
