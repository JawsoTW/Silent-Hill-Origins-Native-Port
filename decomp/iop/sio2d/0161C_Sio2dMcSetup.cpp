// sio2d 0x161C Sio2dMcSetup(port, slot, command, length, replyLength): fills the memory-card transfer for one
// command on one port. It goes by DMA: one 0x24-byte block each way. Command list entry 0 is port, 0x40, 0x10,
// 0x20 with both lengths set from replyLength, then the end of the list. Returns 1.
#include "sio2d.h"
using namespace sio2d;

IOP_DECOMP(sio2d, 0x161C, Sio2dMcSetup)
{
    homeArgs(c, 4);
    frame(c, 0x18);
    const uint32_t port = arg(c, 0), command = arg(c, 2), length = arg(c, 3), replyLength = arg(c, 4);
    const uint32_t t = mod(c, g_mcTd);
    st32(c, t + td::in_dma_addr, mod(c, g_mcIn));
    st32(c, t + td::out_dma_addr, mod(c, g_mcOut));
    st32(c, t + td::out_dma_size, 0x24);
    st32(c, t + td::in_dma_size, 0x24);
    st32(c, t + td::in_dma_count, 0);
    st32(c, t + td::port_ctrl1 + port * 4, ld32(c, mod(c, g_mcCtrl1)));
    st32(c, t + td::port_ctrl2 + port * 4, ld32(c, mod(c, g_mcCtrl2)));
    const uint32_t reg0 = t + td::regdata;
    st32(c, reg0, 0);
    st32(c, reg0, (ld32(c, reg0) & ~3u) | (port & 3));
    st32(c, reg0, (ld32(c, reg0) & ~0xC0u) | 0x40);
    st32(c, reg0, ld32(c, reg0) | 0x10);
    st32(c, reg0, ld32(c, reg0) | 0x20);
    st32(c, reg0, (ld32(c, reg0) & 0xF803FFFF) | (replyLength & 0x1FF) << 18);
    st32(c, reg0, (ld32(c, reg0) & 0xFFFE00FF) | (replyLength & 0x1FF) << 8);
    call(c, mod(c, stub::memcpy), mod(c, g_mcIn), command, length);
    st32(c, t + td::in_dma_count, 1);
    st32(c, t + td::out_dma_count, 1);
    st32(c, reg0 + 4, 0); // end of the list
    ret(c, 1);
}
