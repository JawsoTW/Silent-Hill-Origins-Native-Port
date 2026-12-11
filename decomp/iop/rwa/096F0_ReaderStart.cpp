// rwa 0x96F0 ReaderStart(Stream *s, Reader *r, magic, header, callback, param): binds the reader to the stream
// and starts looking for the chunk with that magic by reading the first 12-byte header (state 2).
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x96F0, ReaderStart)
{
    const uint32_t s = arg(c, 0), r = arg(c, 1), header = arg(c, 3);
    frame(c, 0x20);
    st32(c, r + reader::stream, s);
    st32(c, r + reader::magic, arg(c, 2));
    st32(c, r + reader::header, header);
    st32(c, r + reader::searching, 0);
    st32(c, r + reader::callback, arg(c, 4));
    st32(c, r + reader::param, arg(c, 5));
    st32(c, r + reader::state, 2);
    c.v0 = FileIo(c, fileio::read); // jalr v0
    call(c, c.v0, header, 0xC, 1, ReaderHandle(c, r), mod(c, kReaderCallback), r);
}
