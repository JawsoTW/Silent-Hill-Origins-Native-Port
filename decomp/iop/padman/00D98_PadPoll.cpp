// padman 0x0D98 PadPoll(): one normal read of the pad (its own id as the command): sends the actuator values (+0x16C, by the
// alignment at +0x176; 0xFF = none) after the 3 command bytes. 1 when the exchange went through.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x0D98, PadPoll)
{
    frame(c, 0x28);
    const uint32_t p = arg(c, 0);
    const uint32_t port = ld16(c, p + 0x1AC), slot = ld16(c, p + 0x1AE);
    setupCommand(c, p, -1);
    for (uint32_t i = 0; i < 0x20; ++i)
    {
        st8(c, p + 0x108 + i, 0);
        st8(c, p + 0x128 + i, 0);
    }
    call(c, mod(c, fn::DriverBuildCmd), ld8(c, p + 0xC1), p + 0x108);
    for (uint32_t i = 0; static_cast<int32_t>(i) < static_cast<int32_t>(ld16(c, p + 0x174)); ++i)
    {
        const uint32_t a = ld8(c, p + 0x176 + i);
        st8(c, p + 0x108 + 3 + i, a == 0xFF ? 0 : ld8(c, p + 0x16C + i));
    }
    uint32_t r = 0;
    if (exchange(c, p, port, slot))
        r = 1;
    exchangeDone(c, p);
    ret(c, r);
}
