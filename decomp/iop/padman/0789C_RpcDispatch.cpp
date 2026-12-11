// padman 0x789C RpcDispatch(): the RPC server function of 0x80000100: runs the command in buf[0] (1..24, jump table at 0x8230; the
// rest print "... code (%03x)"). Returns buf.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x789C, RpcDispatch)
{
    frame(c, 0x18);
    const uint32_t buf = arg(c, 1);
    const uint32_t cmd = ld32(c, buf);
    static const uint16_t handlers[24] = {
        0x7574, 0,      0x75EC, 0x762C, 0x766C, 0x76AC, 0x76EC, 0x7724, 0x775C, 0x7794, 0x77D0, 0x7808,
        0x7834, 0x75B0, 0x74E8, 0x74B0, 0,      0x7548, 0xFFFF, 0x7514, 0,      0,      0,      0x7868};
    const uint32_t h = cmd - 1 < 24 ? handlers[cmd - 1] : 0;
    if (h == 0xFFFF) // command 19: nothing
        return ret(c, buf);
    if (h == 0)
    {
        call(c, mod(c, stub::printf), mod(c, 0x08210), ld32(c, buf)); // "invalid function code (%03x)\n"
        return ret(c, buf);
    }
    call(c, mod(c, h), buf);
    ret(c, buf);
}
