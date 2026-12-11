// rwa 0x1AD5C StreamDropAll(Stream *st): drops (unlinks and destroys, as StreamDropChild) every child of st:
// ChildFindDemux(st, StreamDropChild, st) drops the ones before the match, then the match and its chain (+0x50),
// then every object on the list at +0x18. v0 is left as the last call's result.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ChildFindDemux = 0x1AC48, StreamDropChild = 0x1AD28, ObjectDestroy = 0x6318;

IOP_DECOMP(rwa, 0x1AD5C, StreamDropAll)
{
    const uint32_t st = arg(c, 0);
    frame(c, 0x20);
    auto drop = [&](uint32_t x) {
        st32(c, ld32(c, x + 0x48), ld32(c, x + 0x44));
        st32(c, ld32(c, x + 0x44) + 4, ld32(c, x + 0x48));
        call(c, mod(c, ObjectDestroy), x, ld32(c, st + 0x54), ld32(c, st + 0x58));
    };
    for (uint32_t x = call(c, mod(c, ChildFindDemux), st, mod(c, StreamDropChild), st); x != 0;)
    {
        const uint32_t next = ld32(c, x + 0x50);
        drop(x);
        x = next;
    }
    for (uint32_t link = ld32(c, st + 0x18); link != st + 0x18;)
    {
        const uint32_t x = link - 0x44;
        link = ld32(c, link);
        drop(x);
    }
}
