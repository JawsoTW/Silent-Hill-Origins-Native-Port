// padman 0x74B0 RpcInit(): RPC: padInit(buf[4], buf[5]); the result goes to buf+0xC. Returns buf.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x74B0, RpcInit)
{
    frame(c, 0x18);
    const uint32_t buf = arg(c, 0);
    st32(c, buf + 0xC, call(c, mod(c, 0x035B0), ld32(c, buf + 0x10), ld32(c, buf + 0x14))); // PadInit
    ret(c, buf);
}
