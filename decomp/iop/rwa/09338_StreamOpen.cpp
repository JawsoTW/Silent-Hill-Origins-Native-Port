// rwa 0x9338 Stream *StreamOpen(Stream *s, Reader *r, mode, a3, name, callback, param): sets up the stream; a
// file stream (mode 2) also binds the reader to it (state 1: opening) and asks the file I/O to open name with
// s_openMode, reporting to ReaderCallback. Returns s.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x9338, StreamOpen)
{
    const uint32_t s = arg(c, 0), r = arg(c, 1), mode = arg(c, 2);
    frame(c, 0x18);
    st32(c, s + 8, 0);
    st32(c, s + 0, mode);
    st32(c, s + 4, arg(c, 3));
    if (mode == 2)
    {
        st32(c, r + reader::stream, s);
        st32(c, r + reader::callback, arg(c, 5));
        st32(c, r + reader::param, arg(c, 6));
        st32(c, r + reader::state, 1);
        c.v0 = FileIo(c, fileio::open); // jalr v0
        call(c, c.v0, arg(c, 4), mod(c, s_openMode), mod(c, kReaderCallback), r);
    }
    ret(c, s);
}
