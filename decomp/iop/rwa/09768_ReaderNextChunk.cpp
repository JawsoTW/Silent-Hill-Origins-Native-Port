// rwa 0x9768 ReaderNextChunk(Reader *r, void *header, callback, param): reads the next 12-byte chunk header
// into header (state 3).
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x9768, ReaderNextChunk)
{
    const uint32_t r = arg(c, 0);
    frame(c, 0x20);
    st32(c, r + reader::callback, arg(c, 2));
    st32(c, r + reader::param, arg(c, 3));
    st32(c, r + reader::state, 3);
    c.v0 = FileIo(c, fileio::read); // jalr v0
    call(c, c.v0, arg(c, 1), 0xC, 1, ReaderHandle(c, r), mod(c, kReaderCallback), r);
}
