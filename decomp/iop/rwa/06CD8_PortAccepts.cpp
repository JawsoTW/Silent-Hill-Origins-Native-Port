// rwa 0x6CD8 Port *PortAccepts(Port *p, Class *cls, int unused): p when cls has, for every one of p's inputs
// and outputs, an entry with the same GUID; else 0. The third argument is not read.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t GuidCompare = 0x7F9C;

IOP_DECOMP(rwa, 0x6CD8, PortAccepts)
{
    const uint32_t p = arg(c, 0), klass = arg(c, 1);
    frame(c, 0x40);
    const uint32_t table = ld32(c, klass + rwclass::ports);
    bool all = true;

    const uint32_t inputs = ld16(c, p + port::inCount), classInputs = ld16(c, table + 0xC);
    for (uint32_t i = 0; i < inputs; ++i)
    {
        bool found = false;
        for (uint32_t j = 0; j < classInputs; ++j)
            if (call(c, mod(c, GuidCompare), ld32(c, ld32(c, table + 0x10) + 24 * j),
                     ld32(c, ld32(c, p + port::inputs) + port::entrySize * i)) == 0)
            {
                found = true;
                break;
            }
        if (!found)
            all = false;
    }
    const uint32_t outputs = ld16(c, p + port::outCount), classOutputs = ld16(c, ld32(c, klass + rwclass::ports) + 0xE);
    for (uint32_t i = 0; i < outputs; ++i)
    {
        bool found = false;
        for (uint32_t j = 0; j < classOutputs; ++j)
            if (call(c, mod(c, GuidCompare), ld32(c, ld32(c, table + 0x14) + 24 * j),
                     ld32(c, ld32(c, p + port::outputs) + port::entrySize * i)) == 0)
            {
                found = true;
                break;
            }
        if (!found)
            all = false;
    }
    ret(c, all ? p : 0);
}
