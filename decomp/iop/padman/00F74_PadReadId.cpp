// padman 0x0F74 PadReadId(): reads the pad's id (command of id 0). When the reply's id byte is one a driver knows (checked twice, the
// second time re-read), stores it in +0xC1 and in the exchange; then 1.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x0F74, PadReadId)
{
    frame(c, 0x30);
    const uint32_t p = arg(c, 0);
    const uint32_t port = ld16(c, p + 0x1AC), slot = ld16(c, p + 0x1AE);
    setupCommand(c, p, 0);
    call(c, mod(c, fn::DriverBuildCmd), 0, p + 0x108);
    uint32_t r = 0;
    if (exchange(c, p, port, slot))
    {
        const uint32_t first = ld8(c, p + 0x129);
        if (first != 0 && call(c, mod(c, fn::DriverKnown), first) == 1)
        {
            const uint32_t id = ld8(c, p + 0x129);
            if (id != 0 && call(c, mod(c, fn::DriverKnown), id) == 1)
            {
                r = 1;
                st8(c, p + 0xC1, id);
                call(c, mod(c, fn::TdSetId), port, slot, id & 0xFF);
            }
        }
    }
    exchangeDone(c, p);
    ret(c, r);
}
