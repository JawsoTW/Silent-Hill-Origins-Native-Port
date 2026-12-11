// rwa 0x12E0 int RwsStreamFindGuid(RwsStream *st, const GUID *guid): the index of the first data entry (count
// st[0x118] +0xC, 32-byte entries at st[0x118] +0x10, GUID pointer at +0) whose GUID matches (GuidCompare 0), or -1.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t GuidCompare = 0x7F9C;

IOP_DECOMP(rwa, 0x12E0, RwsStreamFindGuid)
{
    const uint32_t st = arg(c, 0), guid = arg(c, 1);
    frame(c, 0x20);
    for (uint32_t i = 0; i < ld32(c, ld32(c, st + 0x118) + 0xC); i++)
    {
        const uint32_t g = ld32(c, ld32(c, ld32(c, st + 0x118) + 0x10) + (i << 5));
        if (g != 0 && call(c, mod(c, GuidCompare), g, guid) == 0)
        {
            ret(c, i);
            return;
        }
    }
    ret(c, 0xFFFFFFFFu);
}
