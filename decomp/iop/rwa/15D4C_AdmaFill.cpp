// rwa 0x15D4C AdmaFill(ring, a1, Adma *p): the second ring's filler: picks the next 0x200-byte half of each
// channel to send. From the flags at p[0x248] (0x200 held, 0x100 run dry (set here when no request is queued:
// read index p[0xB0] == write index p[0xAC], with 0x200), 0x20 -> 0x40, 0x10 -> 0x20, 2 -> cleared, 1 -> 2, and
// 0x80 not set) it decides whether to send from the current request, the silent buffer p[0xC0], or nothing.
// From a request r (p[0x94][p[0xB0]]): left = r[4] + p[0xC8] * 0x200, right = left + p[0x8C] / 2; the first piece
// copies r's 16-byte header to p + 0x98, the others add 0x100 to p[0xA0]; after p[0xC4] pieces the next request.
// Then both rings get their piece (BufferRingSubmit). v0 is the last call's result.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t BufferRingSubmit = 0xE5B8;

IOP_DECOMP(rwa, 0x15D4C, AdmaFill)
{
    const uint32_t p = arg(c, 2);
    frame(c, 0x30);
    uint32_t left = 0, right = 0;
    bool fromRequest = true, advance = true, submit = true, silence = false;
    auto none = [&](bool send) { silence = true; fromRequest = false; advance = false; submit = send; };

    if (ld32(c, p + 0xB0) == ld32(c, p + 0xAC))
        st32(c, p + 0x248, ld32(c, p + 0x248) | 0x300);
    else
        st32(c, p + 0x248, ld32(c, p + 0x248) & ~0x100u);
    uint32_t f = ld32(c, p + 0x248);
    if (f & 0x200)
        none(true);
    if (f & 0x100)
        none(true);
    if (f & 0x20)
    {
        none(true);
        st32(c, p + 0x248, ld32(c, p + 0x248) & ~0x20u);
        st32(c, p + 0x248, ld32(c, p + 0x248) | 0x40);
    }
    f = ld32(c, p + 0x248);
    if (f & 0x10)
    {
        st32(c, p + 0x248, f & ~0x10u);
        none(true);
        st32(c, p + 0x248, ld32(c, p + 0x248) | 0x20);
    }
    f = ld32(c, p + 0x248);
    if (f & 2)
    {
        st32(c, p + 0x248, f & ~2u);
        none(false);
    }
    f = ld32(c, p + 0x248);
    if (f & 1)
    {
        st32(c, p + 0x248, f & ~1u);
        none(true);
        st32(c, p + 0x248, ld32(c, p + 0x248) | 2);
    }
    if ((ld32(c, p + 0x248) & 0x80) == 0)
        none(false);

    if (fromRequest)
    {
        const uint32_t r = ld32(c, ld32(c, p + 0x94) + ld32(c, p + 0xB0) * 4);
        const uint32_t piece = ld32(c, p + 0xC8);
        const uint32_t offset = (piece << 10) >> 1;
        const uint32_t data = ld32(c, r + 4);
        right = data + (ld32(c, p + 0x8C) >> 1) + offset;
        left = data + offset;
        if (piece == 0)
            call(c, mod(c, stub::memcpy), p + 0x98, ld32(c, r + 0xC), 0x10);
        else
            st32(c, p + 0xA0, ld32(c, p + 0xA0) + 0x100);
        st32(c, p + 0xC8, ld32(c, p + 0xC8) + 1);
        if (ld32(c, p + 0xC8) == ld32(c, p + 0xC4))
        {
            st32(c, p + 0xC8, 0);
            if (advance)
            {
                st32(c, p + 0xB0, ld32(c, p + 0xB0) + 1);
                if (ld32(c, p + 0xB0) == ld32(c, p + 0x84))
                    st32(c, p + 0xB0, 0);
            }
        }
    }
    if (silence)
    {
        left = ld32(c, p + 0xC0);
        right = left;
    }
    if (submit)
    {
        call(c, mod(c, BufferRingSubmit), p + 0xD0, left);
        call(c, mod(c, BufferRingSubmit), p + 0x11C, right);
    }
}
