// padman 0x3D48 PadGetState(): copies the pad's last reply to out (32 bytes) when it is valid (+0x168 == 1): byte 0 = 0, byte 1 = id,
// 2..30 from the reply, 31 = reply byte 2. Id 0x12 gets "no buttons, centre" filled in; id 0x79 (pressure pad) gets
// each pressure byte 8..0x13 forced to 1 when its button is down and it read 0, or to 0 when the button is up.
// Returns 0x20. Not valid: byte 0 = 0xFF, the rest 0, returns 0.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x3D48, PadGetState)
{
    const uint32_t p = padAt(c, arg(c, 0), arg(c, 1)), out = arg(c, 2);
    if (ld16(c, p + 0x168) != 1)
    {
        st8(c, out, 0xFF);
        for (uint32_t i = 1; i < 0x20; ++i)
            st8(c, out + i, 0);
        return ret(c, 0);
    }
    st8(c, out + 0x00, 0);
    st8(c, out + 0x01, ld8(c, p + 0xC1));
    st8(c, out + 0x1F, ld8(c, p + 0x14A));
    for (uint32_t i = 2; i < 0x1F; ++i)
        st8(c, out + i, ld8(c, p + 0x149 + i));
    if (ld8(c, p + 0xC1) == 0x12)
    {
        st8(c, out + 2, 0xFF);
        st8(c, out + 3, 0xFF);
        st8(c, out + 4, 0);
        st8(c, out + 5, 0);
    }
    if (ld8(c, p + 0xC1) != 0x79)
        return ret(c, 0x20);
    const uint32_t down = ~((ld8(c, out + 2) << 8) | ld8(c, out + 3));
    static const uint16_t map[][2] = {{0x2000, 0x08}, {0x8000, 0x09}, {0x1000, 0x0A}, {0x4000, 0x0B},
                                      {0x0010, 0x0C}, {0x0020, 0x0D}, {0x0040, 0x0E}, {0x0080, 0x0F},
                                      {0x0004, 0x10}, {0x0008, 0x11}, {0x0001, 0x12}, {0x0002, 0x13}};
    for (const auto &m : map)
    {
        const uint32_t b = out + m[1];
        if (down & m[0])
        {
            if (ld8(c, b) == 0)
                st8(c, b, 1);
        }
        else if (ld8(c, b) != 0)
            st8(c, b, 0);
    }
    ret(c, 0x20);
}
