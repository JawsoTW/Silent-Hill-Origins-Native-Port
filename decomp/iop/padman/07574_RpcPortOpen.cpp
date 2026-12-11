// padman 0x7574 RpcPortOpen(): RPC: padPortOpen(port, slot, EE address buf[4], &buf[5]); the result goes to buf+0xC. Returns buf.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x7574, RpcPortOpen)
{
    frame(c, 0x18);
    const uint32_t buf = arg(c, 0);
    st32(c, buf + 0xC, call(c, mod(c, 0x039CC), ld32(c, buf + 0x4), ld32(c, buf + 0x8), ld32(c, buf + 0x10), buf + 0x14)); // PadPortOpen
    ret(c, buf);
}
