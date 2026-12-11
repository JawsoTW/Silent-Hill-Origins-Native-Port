// sio2d 0x1350 Sio2dPadSetup(port, slot, command, length): fills the pad transfer for one command on one port: no
// DMA, the port's control words, command list entry 0 (port, 0x40, send and receive length = length) ending the
// list, and the command bytes copied to the send buffer. Returns 1.
#include "sio2d.h"
using namespace sio2d;

IOP_DECOMP(sio2d, 0x1350, Sio2dPadSetup)
{
    homeArgs(c, 4);
    frame(c, 0x18);
    const uint32_t port = arg(c, 0), command = arg(c, 2), length = arg(c, 3);
    const uint32_t t = mod(c, g_padTd);
    st32(c, t + td::in_size, 0);
    st32(c, t + td::out_size, 0);
    st32(c, t + td::out_dma_addr, 0);
    st32(c, t + td::in_dma_addr, 0);
    st32(c, t + td::port_ctrl1 + port * 4, ld32(c, mod(c, g_padCtrl1)));
    st32(c, t + td::port_ctrl2 + port * 4, ld32(c, mod(c, g_padCtrl2)));
    const uint32_t reg0 = t + td::regdata;
    st32(c, reg0, (ld32(c, reg0) & ~3u) | (port & 3));
    st32(c, reg0, (ld32(c, reg0) & ~0xC0u) | 0x40);
    st32(c, reg0, (ld32(c, reg0) & 0xFFFE00FF) | (length & 0x1FF) << 8);
    st32(c, reg0, (ld32(c, reg0) & 0xF803FFFF) | (length & 0x1FF) << 18);
    st32(c, reg0 + 4, 0); // end of the list
    call(c, mod(c, stub::memcpy), ld32(c, t + td::in), command, length);
    st32(c, t + td::in_size, length);
    st32(c, t + td::out_size, length);
    ret(c, 1);
}
