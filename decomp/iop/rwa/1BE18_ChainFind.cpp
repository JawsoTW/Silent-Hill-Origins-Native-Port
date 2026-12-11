// rwa 0x1BE18 int ChainFind(const WaveFormat *in, const WaveFormat *out, track, a3, PtrList *classes, Link *nodes,
// Stream *st, Node **made): finds a class chain that turns format in into out for a track, recording each step as
// a node (NodeCreate on nodes: class, a3, in, out, track, the next step). Classes already used for this track are
// skipped. A class without conversions (+0x54, +4 0) is tried by making and destroying an object of it
// (ObjectCreate with its defaults at frame + 0x58: the header st[0xC], st[0x10] and the track's +0x20, the two
// formats; then ObjectDestroy) and ends the chain. A class with conversions (pairs at +4, count +8) whose input side
// matches in either outputs out directly or, through a middle format made from its output side (frame + 0xB8,
// FormatFromDesc), continues with ChainFind (into frame + 0xD4); when the node for it can't be made every node of
// the track is freed. Stores the node at *made (when given) and returns 1, or returns 0.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ClassGetDefaults = 0x4510, ObjectCreate = 0x5CB4, ObjectDestroy = 0x6318;
static constexpr uint32_t NodeCreate = 0x1D394, NodeFree = 0x1D474, FormatMatchesDesc = 0x8584;
static constexpr uint32_t FormatFromDesc = 0x84E0, ChainFindReturn = 0x1C100;

IOP_DECOMP(rwa, 0x1BE18, ChainFind)
{
    const uint32_t in = arg(c, 0), out = arg(c, 1), track = arg(c, 2), a3 = arg(c, 3);
    const uint32_t classes = arg(c, 4), nodes = arg(c, 5), st = arg(c, 6), made = arg(c, 7);
    const uint32_t fr = frame(c, 0xD8);
    st32(c, fr + 0x50, track * 40);
    for (uint32_t pn = ld32(c, classes + 4); pn != classes; pn = ld32(c, pn + 4))
    {
        const uint32_t cls = ld32(c, pn + 8), desc = ld32(c, cls + 0x54);
        bool used = false;
        for (uint32_t link = ld32(c, nodes); link != nodes; link = ld32(c, link))
            if (ld32(c, link - 0x48) == cls && ld32(c, link - 0x4C + 0x48) == track)
            {
                used = true;
                break;
            }
        if (used)
            continue;
        if (ld32(c, desc + 4) == 0)
        {
            const uint32_t set = fr + 0x58;
            call(c, mod(c, ClassGetDefaults), cls, set);
            st32(c, fr + 0x60, ld32(c, st + 0xC));
            st32(c, fr + 0xB0, ld32(c, st + 0x10));
            st32(c, fr + 0xAC, ld32(c, ld32(c, fr + 0x50) + ld32(c, ld32(c, st + 0xC) + 0x18) + 0x20));
            call(c, mod(c, stub::memcpy), fr + 0x74, in, 0x1C);
            call(c, mod(c, stub::memcpy), fr + 0x90, out, 0x1C);
            const uint32_t o = call(c, mod(c, ObjectCreate), cls, 0, 4, set, ld32(c, st + 0x50), ld32(c, st + 0x58));
            if (o == 0)
                continue;
            call(c, mod(c, ObjectDestroy), o, ld32(c, st + 0x54), ld32(c, st + 0x58));
            ret(c, call(c, mod(c, NodeCreate), nodes, cls, a3, in, out, track, 0) != 0);
            return;
        }
        const uint32_t i = fr + 0x54;
        for (st32(c, i, 0); ld32(c, i) < ld32(c, desc + 8); st32(c, i, ld32(c, i) + 1))
        {
            st32(c, fr + 0x4C, ld32(c, i) * 4);
            auto pair = [&] { return ld32(c, ld32(c, desc + 4) + ld32(c, fr + 0x4C)); };
            if (call(c, mod(c, FormatMatchesDesc), ld32(c, pair()), in) == 0)
                continue;
            if (call(c, mod(c, FormatMatchesDesc), ld32(c, pair() + 4), out) != 0)
            {
                const uint32_t n = call(c, mod(c, NodeCreate), nodes, cls, a3, in, out, track, 0);
                if (n == 0)
                {
                    ret(c, 0);
                    return;
                }
                if (made != 0)
                    st32(c, made, n);
                ret(c, 1);
                return;
            }
            const uint32_t mid = fr + 0xB8;
            st32(c, mid + 0, 0);
            st32(c, mid + 4, 0);
            st32(c, mid + 8, 0);
            st8(c, mid + 0xC, 0);
            st8(c, mid + 0xD, 0);
            st8(c, mid + 0x18, 0);
            st8(c, mid + 0x19, 0);
            st32(c, mid + 0x10, 0);
            st32(c, mid + 0x14, 0);
            st32(c, mid, ld32(c, in));
            call(c, mod(c, FormatFromDesc), ld32(c, pair() + 4), mid, 1);
            // the recursion runs this C function itself (on the original's frame layout, arguments 4-7 at
            // frame + 0x10), so the calls it makes are compared as the original's are
            st32(c, fr + 0x10, classes);
            st32(c, fr + 0x14, nodes);
            st32(c, fr + 0x18, st);
            st32(c, fr + 0x1C, fr + 0xD4);
            iop_decomp::Ctx inner{c.m, c.base, c.gp, {mid, out, track, a3}, fr, fr, c.v0, mod(c, ChainFindReturn)};
            ChainFind(inner);
            c.v0 = inner.v0;
            if (c.v0 == 0)
                continue;
            const uint32_t n = call(c, mod(c, NodeCreate), nodes, cls, a3, in, out, track, ld32(c, fr + 0xD4));
            if (n != 0)
            {
                if (made != 0)
                    st32(c, made, n);
                ret(c, 1);
                return;
            }
            for (uint32_t link = ld32(c, nodes); link != nodes;)
            {
                const uint32_t node = link - 0x4C;
                const uint32_t t = ld32(c, node + 0x48);
                link = ld32(c, link);
                if (track == t)
                    call(c, mod(c, NodeFree), node);
            }
            ret(c, 0);
            return;
        }
    }
    ret(c, 0);
}
