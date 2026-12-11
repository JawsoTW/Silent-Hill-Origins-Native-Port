// rwa 0x160C4 int AdmaRetire(Object *o): finishes every sent request (read index p[0xB4] up to p[0xB0]): a request
// marked last (r[0] & 8) first switches the player to mode 1 (PlayerSetMode, interrupts held off) and clears
// p[0x248] bit 1; each request gets its done callback (r[0x10]: cb[0](r), cb[1] in a1, interrupts held off), its
// slot is cleared, the index moves on (wrapping at p[0x84]) and the queued count p[0xB8] goes down; once a last
// request was seen, the end callback p[0x24C](o, p[0x250]) runs (when set) after each. Returns 1.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t PlayerSetMode = 0x9A74;

IOP_DECOMP(rwa, 0x160C4, AdmaRetire)
{
    const uint32_t o = arg(c, 0);
    const uint32_t fr = frame(c, 0x30);
    const uint32_t p = o + 0x40;
    bool ended = false;
    while (ld32(c, p + 0xB4) != ld32(c, p + 0xB0))
    {
        if (ld32(c, ld32(c, ld32(c, p + 0x94) + ld32(c, p + 0xB4) * 4)) & 8)
        {
            call(c, mod(c, stub::CpuSuspendIntr), fr + 0x2C);
            st32(c, fr + 0x28, 1);
            call(c, mod(c, PlayerSetMode), o, 0, fr + 0x28);
            call(c, mod(c, stub::CpuResumeIntr), ld32(c, fr + 0x2C));
            st32(c, p + 0x248, ld32(c, p + 0x248) & ~1u);
            ended = true;
        }
        call(c, mod(c, stub::CpuSuspendIntr), fr + 0x24);
        const uint32_t r = ld32(c, ld32(c, p + 0x94) + ld32(c, p + 0xB4) * 4);
        const uint32_t cb = ld32(c, r + 0x10);
        c.v0 = ld32(c, cb + 0);
        call(c, c.v0, r, ld32(c, cb + 4));
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, fr + 0x24));
        st32(c, ld32(c, p + 0x94) + ld32(c, p + 0xB4) * 4, 0);
        st32(c, p + 0xB4, ld32(c, p + 0xB4) + 1);
        if (ld32(c, p + 0xB4) == ld32(c, p + 0x84))
            st32(c, p + 0xB4, 0);
        st32(c, p + 0xB8, ld32(c, p + 0xB8) - 1);
        if (ended)
        {
            c.v0 = ld32(c, p + 0x24C);
            if (c.v0 != 0)
                call(c, c.v0, o, ld32(c, p + 0x250));
        }
    }
    ret(c, 1);
}
