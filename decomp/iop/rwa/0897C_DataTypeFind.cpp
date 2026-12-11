// rwa 0x897C const Guid *DataTypeFind(const Guid *guid): the known data type GUID equal to guid, or 0.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t GuidCompare = 0x7F9C;

IOP_DECOMP(rwa, 0x897C, DataTypeFind)
{
    const uint32_t guid = arg(c, 0);
    frame(c, 0x20);
    for (uint32_t i = 0; i < 9; ++i)
        if (call(c, mod(c, GuidCompare), ld32(c, mod(c, g_dataTypes) + 4 * i), guid) == 0)
        {
            ret(c, ld32(c, mod(c, g_dataTypes) + 4 * i));
            return;
        }
    ret(c, 0);
}
