// rwa 0x1C1FC int StreamPlanTracks(Stream *st, a1, Port *port, a3, Link *nodes, PtrList *classes): plans a class
// chain for every track of the header st[0xC] (count +0x14, 40-byte entries at +0x18, format +0x14) that nodes has
// none for yet. Needs a port (else 0) and, once, the classes the port accepts (ClassCollectForPort into frame +
// 0x74; none: 0). For a track it picks among classes the last one whose level (+0x54, +0x10) is at least the
// level reached so far (the original compares the best level, not each class's, so the last one wins) and tries
// each of its output formats (FormatFromDesc into frame + 0x58) as the start of a chain to the track's format
// (ChainFind into a temporary list at frame + 0x50), raising the level past it; no class left: frees the class
// list and returns 0. The chain's first node gets +0x44 = a3 and a head node (NodeCreate: the class, a1, the
// chosen format, track, the chain's last node) is added; failing frees both lists and returns 0. The chain's nodes
// then move to the front of nodes. Returns 1 when every track has one (the class list is kept).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ClassCollectForPort = 0x47E4, FormatFromDesc = 0x84E0, ChainFind = 0x1BE18;
static constexpr uint32_t PtrListClear = 0x34D8, NodeCreate = 0x1D394, NodeListFree = 0x1D4A8;

IOP_DECOMP(rwa, 0x1C1FC, StreamPlanTracks)
{
    const uint32_t st = arg(c, 0), a1 = arg(c, 1), port = arg(c, 2), a3 = arg(c, 3);
    const uint32_t nodes = arg(c, 4), classes = arg(c, 5);
    const uint32_t fr = frame(c, 0x80);
    const uint32_t list = fr + 0x74, chain = fr + 0x50, mid = fr + 0x58;
    st32(c, fr + 0x84, a1);
    st32(c, fr + 0x8C, a3);
    st32(c, fr + 0x4C, 0);
    for (uint32_t track = 0; track < ld32(c, ld32(c, st + 0xC) + 0x14); ++track)
    {
        bool planned = false;
        for (uint32_t link = ld32(c, nodes); link != nodes; link = ld32(c, link))
            if (ld32(c, link - 4) == track)
            {
                planned = true;
                break;
            }
        if (planned)
            continue;
        if (port == 0)
        {
            ret(c, 0);
            return;
        }
        if (ld32(c, fr + 0x4C) == 0)
        {
            st32(c, list, list);
            st32(c, list + 4, list);
            st32(c, list + 8, 0);
            if (call(c, mod(c, ClassCollectForPort), 0, port, list) == 0)
            {
                ret(c, 0);
                return;
            }
            st32(c, fr + 0x4C, 1);
        }
        st32(c, chain, chain);
        st32(c, chain + 4, chain);
        st32(c, fr + 0x48, ld32(c, ld32(c, ld32(c, st + 0xC) + 0x18) + track * 40 + 0x14));
        uint32_t level = 0, best;
        bool done = false;
        do
        {
            best = 0;
            uint32_t bestLevel = 0xFFFFFFFFu;
            for (uint32_t pn = ld32(c, classes + 4); pn != classes; pn = ld32(c, pn + 4))
            {
                const uint32_t cls = ld32(c, pn + 8), lvl = ld32(c, ld32(c, cls + 0x54) + 0x10);
                if (lvl < level || bestLevel < level)
                    continue;
                best = cls;
                bestLevel = lvl;
            }
            if (best == 0)
                break;
            const uint32_t desc = ld32(c, best + 0x54);
            level = ld32(c, desc + 0x10) + 1;
            for (uint32_t i = 0; i < ld32(c, desc + 8); ++i)
            {
                st32(c, mid + 0, 0);
                st32(c, mid + 4, 0);
                st32(c, mid + 8, 0);
                st8(c, mid + 0xC, 0);
                st8(c, mid + 0xD, 0);
                st8(c, mid + 0x18, 0);
                st8(c, mid + 0x19, 0);
                st32(c, mid + 0x10, 0);
                st32(c, mid + 0x14, 0);
                st32(c, mid, ld32(c, ld32(c, fr + 0x48)));
                call(c, mod(c, FormatFromDesc), ld32(c, ld32(c, desc + 4) + i * 4), mid, 0);
                if (call(c, mod(c, ChainFind), ld32(c, fr + 0x48), mid, track, port, list, chain, st, 0) != 0)
                {
                    done = true;
                    break;
                }
            }
        } while (!done);
        if (!done)
        {
            call(c, mod(c, PtrListClear), list);
            ret(c, 0);
            return;
        }
        st32(c, ld32(c, chain) - 8, ld32(c, fr + 0x8C));
        if (call(c, mod(c, NodeCreate), chain, best, ld32(c, fr + 0x84), mid, 0, track,
                 ld32(c, chain + 4) - 0x4C) == 0)
        {
            call(c, mod(c, PtrListClear), list);
            call(c, mod(c, NodeListFree), chain);
            ret(c, 0);
            return;
        }
        for (uint32_t link = ld32(c, chain); link != chain;)
        {
            const uint32_t next = ld32(c, link), n = link - 0x4C;
            st32(c, ld32(c, link + 4), next);
            st32(c, ld32(c, link) + 4, ld32(c, link + 4));
            st32(c, n + 0x50, 0);
            st32(c, n + 0x4C, 0);
            st32(c, n + 0x4C, ld32(c, nodes));
            st32(c, n + 0x50, nodes);
            st32(c, ld32(c, nodes) + 4, link);
            st32(c, nodes, link);
            link = next;
        }
    }
    ret(c, 1);
}
