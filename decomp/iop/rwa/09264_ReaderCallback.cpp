// rwa 0x9264 ReaderCallback(a0, a1, a2, a3, Reader *r): where the file I/O reports back: by the reader's state,
// straight to the reader's callback with its param (3: a plain read or seek), to the chunk search (2,
// ReaderOnSearch) or to ReaderOnOpen (1). Other states: nothing. Returns what the handler returns.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ReaderOnOpen = 0x92F0, ReaderOnSearch = 0x951C;

IOP_DECOMP(rwa, 0x9264, ReaderCallback)
{
    const uint32_t r = arg(c, 4);
    frame(c, 0x20);
    switch (ld32(c, r + reader::state))
    {
    case 3: call(c, ld32(c, r + reader::callback), c.a[0], c.a[1], c.a[2], c.a[3], ld32(c, r + reader::param)); break;
    case 2: call(c, mod(c, ReaderOnSearch), c.a[0], c.a[1], c.a[2], c.a[3], r); break;
    case 1: call(c, mod(c, ReaderOnOpen), c.a[0], c.a[1], c.a[2], c.a[3], r); break;
    default: break;
    }
}
