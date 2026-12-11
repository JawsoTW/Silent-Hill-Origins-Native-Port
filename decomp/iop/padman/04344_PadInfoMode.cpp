// padman 0x4344 PadInfoMode(): padInfoMode(port, slot, term, index), for a ready pad with no request running (else 0): term 1 = the id's
// type (high nibble; 0 in config mode), 2 = the current mode's id, 3 = the current mode's index, 4 = the mode count
// (index -1) or mode index's id; terms 2-4 are 0 for a plain pad. -1 for other terms.
#include "padman.h"
using namespace padman;

IOP_DECOMP(padman, 0x4344, PadInfoMode)
{
    const uint32_t p = padAt(c, arg(c, 0), arg(c, 1));
    const int32_t term = static_cast<int32_t>(arg(c, 2)), index = static_cast<int32_t>(arg(c, 3));
    if (ld16(c, p + 0x1B0) != 1 || ld16(c, p + 0x17E) == 2)
        return ret(c, 0);
    switch (term)
    {
    case 1:
    {
        const uint32_t id = ld8(c, p + 0xC1);
        return ret(c, id == 0xF3 ? 0 : id >> 4);
    }
    case 2:
        if (ld8(c, p + 0xC0) == 1)
            return ret(c, 0);
        return ret(c, ld16(c, p + 0xE8 + ld8(c, p + 0xC4) * 2));
    case 3:
        if (ld8(c, p + 0xC0) == 1)
            return ret(c, 0);
        return ret(c, ld8(c, p + 0xC4));
    case 4:
        if (ld8(c, p + 0xC0) == 1)
            return ret(c, 0);
        if (index == -1)
            return ret(c, ld8(c, p + 0xC3));
        if (index < static_cast<int32_t>(ld8(c, p + 0xC3)))
            return ret(c, ld16(c, p + 0xE8 + index * 2));
        return ret(c, 0);
    default:
        return ret(c, static_cast<uint32_t>(-1));
    }
}
