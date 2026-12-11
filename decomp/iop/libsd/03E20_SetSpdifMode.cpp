// libsd 0x3E20 SetSpdifMode(mode): sets the S/PDIF output (registers 0x7C0, 0x7C6 and 0x7C8 of the SPU2), the
// sceSdSetCoreAttr(SD_CORE_SPDIF_MODE) case. mode & 0xF: 0 PCM (0x7C0 bit 0x20), 1 bitstream (0x7C0 bit 0x100 and
// 0x7C6 bit 2), 2 off, 3 bitstream without the 0x7C6 bit; anything else returns -100 with nothing changed.
// mode & 0x80: copy protection bit (0x7C6 bit 15). mode & 0xF00: 0x800 / 0x400 / other media (0x7C6 bits 8-13
// and 0x7C8). Keeps the mode in g_spdifMode and returns 0.
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x3E20, SetSpdifMode)
{
    const uint32_t mode = arg(c, 0);
    const uint32_t f = frame(c, 0x8);
    uint32_t out = ld16(c, 0xBF9007C0u) & 0xFE57;
    uint32_t media = ld16(c, 0xBF9007C6u) & 0xFFF9;
    switch (mode & 0xF)
    {
    case 0: out |= 0x20; break;
    case 1: out |= 0x100; media |= 2; break;
    case 2: break;
    case 3: out |= 0x100; break;
    default: ret(c, static_cast<uint32_t>(-100)); return;
    }
    media = (mode & 0x80) ? (media | 0x8000) : (media & 0x7FFF);
    if ((mode & 0xF00) == 0x800)
    {
        st16(c, 0xBF9007C8u, 0x200);
        media = (media & 0xC0FF) | 0x1900;
    }
    else if ((mode & 0xF00) == 0x400)
    {
        st16(c, 0xBF9007C8u, 0);
        media = (media & 0xC0FF) | 0x100;
    }
    else
    {
        st16(c, 0xBF9007C8u, 0x200);
        media = (media & 0xC0FF) | 0x900;
    }
    st16(c, 0xBF9007C0u, out);
    st16(c, 0xBF9007C6u, media);
    st32(c, mod(c, g_spdifMode), mode);
    st32(c, f, ld32(c, mod(c, g_spdifMode))); // a volatile local
    ret(c, 0);
}
