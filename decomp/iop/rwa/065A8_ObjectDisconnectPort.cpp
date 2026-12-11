// rwa 0x65A8 Object *ObjectDisconnectPort(Object *o, uint32_t index, int kind): drops the connections of one
// of o's ports (kind 1: input index, else output index): each connection node is unlinked from both lists it is
// on and given back to g_schedulerNodes. Quirk kept: the walk stops at the list's last node instead of its head,
// so the last connection (or a lone one) stays. Returns o.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t FreeListFree = 0x3B40;

IOP_DECOMP(rwa, 0x65A8, ObjectDisconnectPort)
{
    const uint32_t o = arg(c, 0), index = arg(c, 1), kind = arg(c, 2);
    frame(c, 0x20);
    const uint32_t data = ld32(c, o + rwobj::data);
    const uint32_t own = (ld32(c, o + rwobj::flags) & 2) ? 4 : 0;
    const uint32_t tables = data != 0 ? data + rwclass::dataSize(ld32(c, ld32(c, o + rwobj::cls) + rwclass::layout)) + own
                                      : o + 0x28 + own;
    // a node is on an input's list by its +0x14 link and on an output's by its +0xC link
    const uint32_t port = kind == 1 ? ld32(c, tables) + 12 * index : ld32(c, tables + 4) + 8 * index;
    const uint32_t onList = kind == 1 ? 0x14 : 0xC;
    uint32_t lk = ld32(c, port + link::next);
    const uint32_t last = ld32(c, port + link::prev);
    while (lk != last)
    {
        const uint32_t node = lk - onList;
        lk = ld32(c, lk);
        st32(c, ld32(c, node + 0x10) + link::next, ld32(c, node + 0xC));
        st32(c, ld32(c, node + 0xC) + link::prev, ld32(c, node + 0x10));
        st32(c, ld32(c, node + 0x18) + link::next, ld32(c, node + 0x14));
        st32(c, ld32(c, node + 0x14) + link::prev, ld32(c, node + 0x18));
        call(c, mod(c, FreeListFree), mod(c, g_schedulerNodes), node);
    }
    ret(c, o);
}
