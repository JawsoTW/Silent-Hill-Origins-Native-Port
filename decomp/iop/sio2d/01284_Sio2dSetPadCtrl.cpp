// sio2d 0x1284 Sio2dSetPadCtrl(ctrl1, ctrl2) (not exported, unused here): sets the pad port control words from
// bytes: ctrl1[0..1], ctrl2's low half, byte 2 and bits 24-25. Returns 1.
#include "sio2d.h"
using namespace sio2d;

IOP_DECOMP(sio2d, 0x1284, Sio2dSetPadCtrl)
{
    homeArgs(c, 2);
    const uint32_t ctrl1 = arg(c, 0), ctrl2 = arg(c, 1);
    st8(c, mod(c, g_padCtrl1) + 0, ld8(c, ctrl1 + 0));
    st8(c, mod(c, g_padCtrl1) + 1, ld8(c, ctrl1 + 1));
    st16(c, mod(c, g_padCtrl2), ld16(c, ctrl2));
    st8(c, mod(c, g_padCtrl2) + 2, ld8(c, ctrl2 + 2));
    const uint32_t bits = (ld32(c, ctrl2) >> 24) & 3;
    st32(c, mod(c, g_padCtrl2), (ld32(c, mod(c, g_padCtrl2)) & 0xFCFFFFFF) | bits << 24);
    ret(c, 1);
}
