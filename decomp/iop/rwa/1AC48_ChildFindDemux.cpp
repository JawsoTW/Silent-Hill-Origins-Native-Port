// rwa 0x1AC48 Object *ChildFindDemux(Object *o, void (*fn)(Object *, arg), arg): walks o's children (list at +0x20,
// each entry 0x44 into its object) and, through each one's chain (+0x50), looks for o's current child (+0x14) or a
// demultiplexer (class GUID 0x1DC4C, GuidCompare); objects before the match are passed to fn when there is one.
// Without fn it stops after the first child's chain; with fn it goes through all children, keeping the last match.
// Returns the match, or 0.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t GuidCompare = 0x7F9C, s_demuxGuid = 0x1DC4C;

IOP_DECOMP(rwa, 0x1AC48, ChildFindDemux)
{
    const uint32_t o = arg(c, 0), fn = arg(c, 1), fnArg = arg(c, 2);
    frame(c, 0x38);
    uint32_t found = 0;
    for (uint32_t link = ld32(c, o + 0x20); link != o + 0x20;)
    {
        uint32_t x = link - 0x44;
        link = ld32(c, link);
        for (;;)
        {
            const uint32_t next = ld32(c, x + 0x50), cls = ld32(c, x);
            if (ld32(c, o + 0x14) == x || call(c, mod(c, GuidCompare), ld32(c, cls), mod(c, s_demuxGuid)) == 0)
            {
                found = x;
                break;
            }
            if (fn != 0)
            {
                c.v0 = fn;
                call(c, fn, x, fnArg);
            }
            if (next == 0)
                break;
            x = next;
        }
        if (fn == 0)
            break;
    }
    ret(c, found);
}
