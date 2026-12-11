// padman 0x75B0 RpcPortClose(): RPC: padPortClose(port, slot, buf[4]); the result goes to buf+0xC. Returns buf.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x75B0, RpcPortClose)
{
    frame(c, 0x18);
    const uint32_t buf = arg(c, 0);
    st32(c, buf + 0xC, call(c, mod(c, 0x03C78), ld32(c, buf + 0x4), ld32(c, buf + 0x8), ld32(c, buf + 0x10))); // PadPortClose
    ret(c, buf);
}
