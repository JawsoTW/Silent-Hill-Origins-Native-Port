// rwa 0x92F0 ReaderOnOpen(handle, a1, a2, a3, Reader *r): keeps the opened file's handle in the stream, then
// passes everything on to the reader's callback (with its param). Returns what that returns.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x92F0, ReaderOnOpen)
{
    const uint32_t r = arg(c, 4);
    frame(c, 0x20);
    st32(c, ld32(c, r + reader::stream) + 0xC, c.a[0]);
    c.v0 = ld32(c, r + reader::callback); // jalr v0
    call(c, c.v0, c.a[0], c.a[1], c.a[2], c.a[3], ld32(c, r + reader::param));
}
