// mc2_d 0x05B0 Mc2TransferInit(): clears the SIO2 transfer, sets the port control words copied into every transfer, and gives
// secrman the module's command and device-id handlers for card authentication.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x05B0, Mc2TransferInit)
{
    frame(c, 0x18);
    call(c, mod(c, stub::memset), mod(c, g_td), 0, 0x94);
    const uint32_t ctrl1 = mod(c, g_ctrl1), ctrl2 = mod(c, g_ctrl2);
    st8(c, ctrl1 + 1, 4);
    st8(c, ctrl1 + 2, 2);
    st8(c, ctrl1 + 0, 5);
    st16(c, ctrl2, 0xFFFF);
    st8(c, ctrl2 + 2, 5);
    const uint32_t w = ld32(c, ctrl2);
    st8(c, ctrl1 + 3, 0xFF);
    st32(c, ctrl2, w & 0xFCFFFFFF);
    call(c, mod(c, stub::SecrSetMcCommandHandler), mod(c, fn::SecrCommandHandler));
    call(c, mod(c, stub::SecrSetMcDevIDHandler), mod(c, fn::SecrDevIdHandler));
}
