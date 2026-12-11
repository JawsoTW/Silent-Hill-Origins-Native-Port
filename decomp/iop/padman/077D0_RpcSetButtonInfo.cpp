// padman 0x77D0 RpcSetButtonInfo(): RPC: padSetButtonInfo(port, slot, the 12 bytes at buf+0xC); the result goes to buf+0x1C. Returns buf.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x77D0, RpcSetButtonInfo)
{
    frame(c, 0x18);
    const uint32_t buf = arg(c, 0);
    st32(c, buf + 0x1C, call(c, mod(c, 0x046A0), ld32(c, buf + 0x4), ld32(c, buf + 0x8), buf + 0xC)); // PadRequestButtonInfo
    ret(c, buf);
}
