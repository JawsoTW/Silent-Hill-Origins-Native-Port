// rwa 0x93C4 ReaderClose(Reader *r): cancels what the reader has pending (ReaderCancel) and closes a file
// stream's handle.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ReaderCancel = 0x941C;

IOP_DECOMP(rwa, 0x93C4, ReaderClose)
{
    const uint32_t r = arg(c, 0);
    frame(c, 0x18);
    call(c, mod(c, ReaderCancel), r);
    const uint32_t s = ld32(c, r + reader::stream);
    if (ld32(c, s) == 2)
    {
        c.v0 = FileIo(c, fileio::close); // jalr v0
        call(c, c.v0, ld32(c, s + 0xC), s);
    }
}
