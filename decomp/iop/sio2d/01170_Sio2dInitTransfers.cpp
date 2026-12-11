// sio2d 0x1170 Sio2dInitTransfers(): the pad transfer's buffers and empty sizes, and the default port control
// words for pads (ctrl1 bytes 05 05 C0 FF, ctrl2 0x14 | 2 << 16) and memory cards (05 04 02 FF, 0xFFFF | 5 << 16),
// with ctrl2 bits 24-25 cleared.
#include "sio2d.h"
using namespace sio2d;

IOP_DECOMP(sio2d, 0x1170, Sio2dInitTransfers)
{
    const uint32_t pad = mod(c, g_padTd);
    st32(c, pad + td::in, mod(c, g_padIn));
    st32(c, pad + td::out, mod(c, g_padOut));
    st32(c, pad + td::in_size, 0);
    st32(c, pad + td::out_size, 0);
    st8(c, mod(c, g_padCtrl1) + 0, 5);
    st8(c, mod(c, g_padCtrl1) + 1, 5);
    st8(c, mod(c, g_padCtrl1) + 2, 0xC0);
    st8(c, mod(c, g_padCtrl1) + 3, 0xFF);
    st16(c, mod(c, g_padCtrl2), 0x14);
    st8(c, mod(c, g_padCtrl2) + 2, 2);
    st32(c, mod(c, g_padCtrl2), ld32(c, mod(c, g_padCtrl2)) & 0xFCFFFFFF);
    st8(c, mod(c, g_mcCtrl1) + 0, 5);
    st8(c, mod(c, g_mcCtrl1) + 1, 4);
    st8(c, mod(c, g_mcCtrl1) + 2, 2);
    st8(c, mod(c, g_mcCtrl1) + 3, 0xFF);
    st16(c, mod(c, g_mcCtrl2), 0xFFFF);
    st8(c, mod(c, g_mcCtrl2) + 2, 5);
    const uint32_t mcCtrl2 = ld32(c, mod(c, g_mcCtrl2)) & 0xFCFFFFFF;
    st32(c, mod(c, g_mcCtrl2), mcCtrl2);
    ret(c, mcCtrl2); // v0 is left holding the last value stored
}
