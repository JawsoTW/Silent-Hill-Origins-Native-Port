// rwa 0x1C5A8 int StreamBuild(Stream *st, StreamDesc *d): makes the objects that play the stream's tracks. With
// the header h = st[0xC] (none: 0), d[8] = its track count; several tracks start at a demultiplexer node (class
// GUID 0x1DC4C, the stream port, track -1), one track at a node kept in the frame (+0xC0) for the source object
// st[0x14]. Every track whose format some class on the player port takes directly (ClassFindForFormat) gets a node
// for it; the others get class chains (StreamPlanTracks, which fails without a port here). Over the nodes it then
// works out the output rate +0x40 (the highest track rate), the smallest step +0x44 (class +0x54, +0xC) and flags in
// d[0] (1: a player class with no step, 3: tracks at different rates), and allocates one settings buffer as big as
// the largest class settings (MemAlloc). A demultiplexer node's object is made first (ObjectCreate with the class
// defaults, the header and st[0x10]; one more holder of st[4]) and joined to the source (BindingExchange). Then for
// each player-port node (NodeFind) its chain is made from the source end back: player classes get the track's
// format (for a direct node the chosen format at node +0xC stands in for the track's while the object is made),
// st[0x48] as parent, a release callback StreamRelease(st) with one more holder, and go on st's children (+0x20,
// kept sorted by track at child +0x64); converters are made with their in / out formats (node +0xC / +0x28) and go
// on the list at +0x18. Each is joined to the next (BindingExchange; the track number only towards the demuxer),
// and the chain's nodes are freed. Finally every child's +0x64 becomes 1, the buffer and nodes are freed and it
// returns 1; any failure frees them (where the original does) and returns 0. The chain walk starts from the
// previous chain's last node (fp), which the kit enters as 0.
#include <initializer_list>
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ClassFindByGuid = 0x4868, PortFind = 0x7264, NodeCreate = 0x1D394, NodeListFree = 0x1D4A8;
static constexpr uint32_t ClassCollectForPort = 0x47E4, ClassFindForFormat = 0x1BCCC, PtrListClear = 0x34D8;
static constexpr uint32_t StreamPlanTracks = 0x1C1FC, MemAlloc = 0x5AFC, MemFree = 0x5B74, ClassGetDefaults = 0x4510;
static constexpr uint32_t ObjectCreate = 0x5CB4, BindingExchange = 0x9B94, NodeFind = 0x1D518, NodeFree = 0x1D474;
static constexpr uint32_t FormatBlockSamples = 0x8A04, FormatBlockSize = 0x836C, StreamRelease = 0x1D334;
static constexpr uint32_t s_demuxGuid = 0x1DC4C, s_streamPortGuid = 0x1D9C0, s_readerPortGuid = 0x1D7D0;
static constexpr uint32_t s_playerPortGuid = 0x1DAEC;

IOP_DECOMP(rwa, 0x1C5A8, StreamBuild)
{
    const uint32_t st = arg(c, 0), d = arg(c, 1);
    const uint32_t fr = frame(c, 0x128);
    const uint32_t nodes = fr + 0x120, classes = fr + 0x114, local = fr + 0xC0;
    st32(c, st + 0x40, 0);
    st32(c, st + 0x44, 0x20);
    const uint32_t h = ld32(c, st + 0xC);
    if (h == 0)
    {
        ret(c, 0);
        return;
    }
    st32(c, d + 8, ld32(c, h + 0x14));
    st32(c, nodes, nodes);
    st32(c, nodes + 4, nodes);
    uint32_t step = 0xFFFFFFFFu, first;
    if (ld32(c, d + 8) >= 2)
    {
        const uint32_t demux = call(c, mod(c, ClassFindByGuid), 0, mod(c, s_demuxGuid), 0);
        const uint32_t port = call(c, mod(c, PortFind), mod(c, s_streamPortGuid));
        first = call(c, mod(c, NodeCreate), nodes, demux, port, 0, 0, 0xFFFFFFFFu, 0);
        if (first == 0)
        {
            ret(c, 0);
            return;
        }
    }
    else
    {
        st32(c, fr + 0x104, 0);
        st32(c, fr + 0xC8, call(c, mod(c, PortFind), mod(c, s_readerPortGuid)));
        first = local;
        st32(c, local + 0, ld32(c, st + 0x14));
        st32(c, local + 4, ld32(c, ld32(c, st + 0x14)));
        st32(c, fr + 0x108, 0xFFFFFFFFu);
        for (uint32_t off : {0xCCu, 0xD0u, 0xD4u})
            st32(c, fr + off, 0);
        for (uint32_t off : {0xD8u, 0xD9u, 0xE4u, 0xE5u})
            st8(c, fr + off, 0);
        for (uint32_t off : {0xDCu, 0xE0u, 0xE8u, 0xECu, 0xF0u})
            st32(c, fr + off, 0);
        for (uint32_t off : {0xF4u, 0xF5u, 0x100u, 0x101u})
            st8(c, fr + off, 0);
        for (uint32_t off : {0xF8u, 0xFCu, 0x110u, 0x10Cu})
            st32(c, fr + off, 0);
    }
    const uint32_t player = call(c, mod(c, PortFind), mod(c, s_playerPortGuid));
    st32(c, classes, classes);
    st32(c, classes + 4, classes);
    st32(c, classes + 8, 0);
    if (call(c, mod(c, ClassCollectForPort), 0, player, classes) == 0)
    {
        ret(c, 0);
        return;
    }
    for (uint32_t t = 0; t < ld32(c, ld32(c, st + 0xC) + 0x14); ++t)
    {
        const uint32_t f = ld32(c, ld32(c, ld32(c, st + 0xC) + 0x18) + t * 40 + 0x14);
        const uint32_t cls = call(c, mod(c, ClassFindForFormat), classes, f);
        if (cls != 0 && call(c, mod(c, NodeCreate), nodes, cls, player, f, 0, t, first) == 0)
        {
            call(c, mod(c, NodeListFree), nodes);
            call(c, mod(c, PtrListClear), classes);
            ret(c, 0);
            return;
        }
    }
    if (call(c, mod(c, StreamPlanTracks), st, player, 0, first, nodes, classes) == 0)
    {
        call(c, mod(c, NodeListFree), nodes);
        call(c, mod(c, PtrListClear), classes);
        ret(c, 0);
        return;
    }
    call(c, mod(c, PtrListClear), classes);
    uint32_t biggest = 0;
    {
        const uint32_t tracks = ld32(c, ld32(c, st + 0xC) + 0x18);
        uint32_t rate = 0, last = 0;
        for (uint32_t link = ld32(c, nodes); link != nodes; link = ld32(c, link))
        {
            const uint32_t n = link - 0x4C;
            if (ld32(c, link - 0x44) == player)
            {
                const uint32_t s = ld32(c, ld32(c, ld32(c, n + 4) + 0x54) + 0xC);
                auto trackRate = [&] { return ld32(c, ld32(c, tracks + ld32(c, n + 0x48) * 40 + 0x14)); };
                if (s == 0)
                    st32(c, d, ld32(c, d) | 1);
                else
                {
                    if (rate < trackRate())
                        rate = trackRate();
                    if (s < step)
                        step = s;
                }
                if (last < trackRate())
                {
                    if (last != 0)
                        st32(c, d, ld32(c, d) | 3);
                    last = ld32(c, ld32(c, ld32(c, ld32(c, st + 0xC) + 0x18) + ld32(c, n + 0x48) * 40 + 0x14));
                }
            }
            const uint32_t size = ld16(c, ld32(c, n + 4) + rwclass::settingsSize);
            if (biggest < size)
                biggest = size;
        }
        st32(c, st + 0x44, step);
        st32(c, st + 0x40, rate);
    }
    const uint32_t set = call(c, mod(c, MemAlloc), biggest, 0x1080E);
    auto fail = [&](bool freeSet) {
        if (freeSet)
            call(c, mod(c, MemFree), set);
        call(c, mod(c, NodeListFree), nodes);
        ret(c, 0);
    };
    if (set == 0)
        return fail(false);
    if (first != local)
    {
        if (call(c, mod(c, ClassGetDefaults), ld32(c, first + 4), set) == 0)
            return fail(true);
        call(c, mod(c, stub::CpuSuspendIntr), fr + 0xBC);
        st32(c, st + 4, ld32(c, st + 4) + 1);
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, fr + 0xBC));
        st32(c, set + 8, ld32(c, st + 0xC));
        st32(c, set + 0xC, ld32(c, st + 0x10));
        st32(c, set + 0x10, st + 0x28);
        st32(c, first, call(c, mod(c, ObjectCreate), ld32(c, first + 4), 0, 4, set, ld32(c, st + 0x50),
                             ld32(c, st + 0x58)));
        if (ld32(c, first) == 0)
            return fail(true);
        const uint32_t x = ld32(c, first);
        st32(c, x + 0x44, ld32(c, st + 0x18));
        st32(c, ld32(c, first) + 0x48, st + 0x18);
        st32(c, ld32(c, st + 0x18) + 4, ld32(c, first) + 0x44);
        st32(c, st + 0x18, ld32(c, first) + 0x44);
        call(c, mod(c, BindingExchange), ld32(c, st + 0x14), 0, ld32(c, first), 0);
    }
    uint32_t prev = 0; // fp
    for (uint32_t head; (head = call(c, mod(c, NodeFind), nodes, player)) != 0;)
    {
        uint32_t n;
        do
        {
            n = head;
            while (n != 0)
            {
                if (ld32(c, n) != 0)
                {
                    n = prev;
                    break;
                }
                prev = n;
                n = ld32(c, n + 0x44);
            }
            if (call(c, mod(c, ClassGetDefaults), ld32(c, n + 4), set) == 0)
                return fail(true);
            st32(c, set + 8, ld32(c, st + 0xC));
            st32(c, set + 0x10, st + 0x28);
            if (ld32(c, n + 8) == player)
            {
                uint32_t after = 0;
                const uint32_t tr = ld32(c, ld32(c, st + 0xC) + 0x18) + ld32(c, n + 0x48) * 40;
                const bool direct = ld32(c, ld32(c, n + 0x44) + 8) == 0;
                if (direct)
                {
                    st32(c, fr + 0x54, ld32(c, tr + 0x14));
                    st32(c, fr + 0x50, ld32(c, tr + 0xC));
                    st32(c, fr + 0x4C, ld16(c, tr + 0x1A));
                    st32(c, tr + 0x14, n + 0xC);
                    st32(c, tr + 0xC, call(c, mod(c, FormatBlockSamples), ld32(c, tr + 0x14)));
                    st16(c, tr + 0x1A, call(c, mod(c, FormatBlockSize), ld32(c, tr + 0x14)));
                }
                st32(c, set + 0x1C, tr);
                st32(c, set + 0xC, ld32(c, st + 0x10));
                st32(c, set + 0x28, st);
                st32(c, set + 0x24, mod(c, StreamRelease));
                call(c, mod(c, stub::CpuSuspendIntr), fr + 0xB8);
                st32(c, st + 4, ld32(c, st + 4) + 1);
                call(c, mod(c, stub::CpuResumeIntr), ld32(c, fr + 0xB8));
                st32(c, n, call(c, mod(c, ObjectCreate), ld32(c, n + 4), ld32(c, st + 0x48), 4, set,
                                ld32(c, st + 0x50), ld32(c, st + 0x58)));
                if (ld32(c, ld32(c, n + 0x44) + 8) == 0)
                {
                    st32(c, tr + 0x14, ld32(c, fr + 0x54));
                    st16(c, tr + 0x1A, ld32(c, fr + 0x4C));
                    st32(c, tr + 0xC, ld32(c, fr + 0x50));
                }
                const uint32_t x = ld32(c, n);
                if (x == 0)
                    return fail(true);
                st32(c, x + 0x64, ld32(c, n + 0x48));
                const uint32_t kids = st + 0x20, front = ld32(c, kids);
                for (uint32_t link = front; link != kids; link = ld32(c, link))
                {
                    if (ld32(c, n + 0x48) < ld32(c, link + 0x20))
                        break;
                    after = link;
                }
                const uint32_t at = after != 0 ? after : kids;
                st32(c, ld32(c, n) + 0x44, after != 0 ? ld32(c, after) : front);
                st32(c, ld32(c, n) + 0x48, at);
                st32(c, ld32(c, at) + 4, ld32(c, n) + 0x44);
                st32(c, at, ld32(c, n) + 0x44);
            }
            else
            {
                const uint32_t cls = ld32(c, n + 4), t = ld32(c, n + 0x48);
                call(c, mod(c, ClassGetDefaults), cls, fr + 0x58);
                st32(c, fr + 0x60, ld32(c, st + 0xC));
                st32(c, fr + 0xB0, ld32(c, st + 0x10));
                st32(c, fr + 0xAC, ld32(c, ld32(c, ld32(c, st + 0xC) + 0x18) + t * 40 + 0x20));
                call(c, mod(c, stub::memcpy), fr + 0x74, n + 0xC, 0x1C);
                call(c, mod(c, stub::memcpy), fr + 0x90, n + 0x28, 0x1C);
                st32(c, n, call(c, mod(c, ObjectCreate), cls, 0, 4, fr + 0x58, ld32(c, st + 0x50),
                                ld32(c, st + 0x58)));
                const uint32_t x = ld32(c, n);
                if (x == 0)
                    return fail(true);
                st32(c, x + 0x44, ld32(c, st + 0x18));
                st32(c, ld32(c, n) + 0x48, st + 0x18);
                st32(c, ld32(c, st + 0x18) + 4, ld32(c, n) + 0x44);
                st32(c, st + 0x18, ld32(c, n) + 0x44);
            }
            const uint32_t next = ld32(c, n + 0x44);
            const uint32_t value = next == first ? ld32(c, n + 0x48) : 0;
            call(c, mod(c, BindingExchange), ld32(c, next), value, ld32(c, n), 0);
        } while (n != head);
        for (uint32_t k = head; k != first;)
        {
            prev = k;
            k = ld32(c, k + 0x44);
            call(c, mod(c, NodeFree), prev);
        }
    }
    for (uint32_t link = ld32(c, st + 0x20); link != st + 0x20; link = ld32(c, link))
        st32(c, link + 0x20, 1);
    call(c, mod(c, MemFree), set);
    call(c, mod(c, NodeListFree), nodes);
    ret(c, 1);
}
