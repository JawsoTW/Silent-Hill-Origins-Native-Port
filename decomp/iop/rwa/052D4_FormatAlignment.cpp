// rwa 0x52D4 FormatAlignment(format): the alignment that goes with a single format bit (low 16 bits of format):
// 1,2 -> 1; 4,8 -> 2; 0x10,0x20 -> 4; 0x40,0x80 -> 8; 0x100,0x200 -> 16; 0x400-0x2000 -> 4; anything else 0.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x52D4, FormatAlignment)
{
    switch (arg(c, 0) & 0xFFFF)
    {
    case 0x1: case 0x2: ret(c, 1); break;
    case 0x4: case 0x8: ret(c, 2); break;
    case 0x10: case 0x20: ret(c, 4); break;
    case 0x40: case 0x80: ret(c, 8); break;
    case 0x100: case 0x200: ret(c, 16); break;
    case 0x400: case 0x800: case 0x1000: case 0x2000: ret(c, 4); break;
    default: ret(c, 0); break;
    }
}
