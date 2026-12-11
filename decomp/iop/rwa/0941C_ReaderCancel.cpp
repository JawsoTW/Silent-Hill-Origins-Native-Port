// rwa 0x941C ReaderCancel(Reader *r): cancels the file I/O pending on a file stream's handle.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x941C, ReaderCancel)
{
    const uint32_t r = arg(c, 0);
    frame(c, 0x18);
    const uint32_t s = ld32(c, r + reader::stream);
    if (ld32(c, s) == 2)
    {
        c.v0 = FileIo(c, fileio::cancel); // jalr v0
        call(c, c.v0, ld32(c, s + 0xC), s);
    }
}
