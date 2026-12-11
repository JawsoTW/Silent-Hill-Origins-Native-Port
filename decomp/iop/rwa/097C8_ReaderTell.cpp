// rwa 0x97C8 ReaderTell(Reader *r): a tail call of the file I/O's tell on the reader's handle (a1-a3 pass
// through; the function pointer is left in v0).
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x97C8, ReaderTell)
{
    const uint32_t r = arg(c, 0);
    c.v0 = FileIo(c, fileio::tell); // jr v0
    call(c, c.v0, ReaderHandle(c, r), c.a[1], c.a[2], c.a[3]);
}
