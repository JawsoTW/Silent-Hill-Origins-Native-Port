// mc2_d 0x0794 BuildCmd(): (port, slot, bytes, n, i, answer): makes the bytes command i of the transfer: sets the
// transfer's DMA parts (commands from g_cmdBuf, answers to g_reply, 0x24 words each, i of them), the port's
// control words, register word i (port | 0x70, the answer length at bits 8 and 18) and copies the n bytes to
// command i's buffer. The slot is not used.
#include "mc2_d.h"
using namespace mc2_d;

IOP_DECOMP(mc2_d, 0x0794, BuildCmd)
{
    frame(c, 0x18);
    const uint32_t port = arg(c, 0), i = arg(c, 4), answer = arg(c, 5) & 0x1FF;
    const uint32_t t = mod(c, g_td);
    st32(c, t + td::outDma + 0, mod(c, g_reply));
    st32(c, t + td::inDma + 0, mod(c, g_cmdBuf));
    st32(c, t + td::outDma + 4, 0x24);
    st32(c, t + td::inDma + 4, 0x24);
    const uint32_t reg = (port & 3) | 0x70 | answer << 18 | answer << 8;
    st32(c, t + td::inDma + 8, i);
    st32(c, t + td::ctrl1 + port * 4, ld32(c, mod(c, g_ctrl1)));
    st32(c, t + td::ctrl2 + port * 4, ld32(c, mod(c, g_ctrl2)));
    st32(c, t + td::regdata + i * 4, reg);
    call(c, mod(c, stub::memcpy), mod(c, g_cmdBuf) + i * kCmdSize, arg(c, 2), arg(c, 3));
}
