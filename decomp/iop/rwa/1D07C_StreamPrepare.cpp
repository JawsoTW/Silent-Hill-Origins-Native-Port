// rwa 0x1D07C StreamPrepare(Stream *st, StreamDesc *d, StreamCommand *cmd): moves a stream towards open, by its
// state +8: 2 (closed): with a name (cmd[8]) clears the shared words st[0] (0) and st[4] (1, both with interrupts
// off), mode 1, and opens it (StreamOpen): state 3, or failure; without one, state 6. 3 (opening): waits while
// st[0] or st[4] is held (st[0] held is a failure); then the header (output 2 of the source +0x14, binding +0x70)
// goes to +0xC and the children are made (StreamBuild; failure) and it is state 4. 4: st[0] held sets state 6
// (failure); waits while st[4] is held; the volume table (VolumeTableFill into cmd + 0x18, 0xC0 entries' room) to
// d[4] (none is a failure), the children's rates (StreamSetChildRates) and state 5. Any other state (5 and 6
// included) counts as a failure. A failure drops every child (as StreamDropAll) and sets state 6. v0 is left as the last call's result.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t AtomicLoadMinus = 0x1A868, StreamOpen = 0x1B8C0, BindingGetOutput = 0x9C54;
static constexpr uint32_t StreamBuild = 0x1C5A8, VolumeTableFill = 0x1D57C, StreamSetChildRates = 0x1CF50;
static constexpr uint32_t ChildFindDemux = 0x1AC48, StreamDropChild = 0x1AD28, ObjectDestroy = 0x6318;

IOP_DECOMP(rwa, 0x1D07C, StreamPrepare)
{
    const uint32_t st = arg(c, 0), d = arg(c, 1), cmd = arg(c, 2);
    const uint32_t fr = frame(c, 0x30);
    auto held = [&](uint32_t word) {
        return static_cast<int32_t>(call(c, mod(c, AtomicLoadMinus), word, 0)) > 0;
    };
    bool failed = false;
    switch (ld32(c, st + 8))
    {
    default:
        failed = true;
        break;
    case 2:
        if (ld32(c, cmd + 8) == 0)
        {
            st32(c, st + 8, 6);
            break;
        }
        call(c, mod(c, stub::CpuSuspendIntr), fr + 0x2C);
        st32(c, st + 0, 0);
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, fr + 0x2C));
        call(c, mod(c, stub::CpuSuspendIntr), fr + 0x28);
        st32(c, st + 4, 1);
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, fr + 0x28));
        st32(c, st + 0x38, 1);
        if (call(c, mod(c, StreamOpen), st, ld32(c, cmd + 8)) != 0)
            st32(c, st + 8, 3);
        else
            failed = true;
        break;
    case 3:
        if (held(st))
        {
            failed = true;
            break;
        }
        if (held(st + 4))
            break;
        {
            const uint32_t src = ld32(c, st + 0x14);
            st32(c, st + 0xC, call(c, mod(c, BindingGetOutput), src, ld32(c, src + 0x70), 2));
        }
        if (call(c, mod(c, StreamBuild), st, d) == 0)
        {
            failed = true;
            break;
        }
        st32(c, st + 8, 4);
        [[fallthrough]];
    case 4:
        if (held(st))
        {
            st32(c, st + 8, 6);
            failed = true;
        }
        if (held(st + 4))
            break;
        st32(c, d + 4, call(c, mod(c, VolumeTableFill), cmd + 0x18, 0xC0, ld32(c, st + 0xC)));
        if (ld32(c, d + 4) == 0)
        {
            failed = true;
            break;
        }
        call(c, mod(c, StreamSetChildRates), st, d);
        st32(c, st + 8, 5);
        break;
    }
    if (!failed)
        return;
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
    st32(c, st + 8, 6);
}
