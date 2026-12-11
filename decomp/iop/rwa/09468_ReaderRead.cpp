// rwa 0x9468 ReaderRead(Reader *r, void *buf, uint32_t size, callback, param): reads size bytes into buf
// (state 3), reporting to callback(param) through ReaderCallback.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x9468, ReaderRead)
{
    const uint32_t r = arg(c, 0);
    frame(c, 0x20);
    st32(c, r + reader::callback, arg(c, 3));
    st32(c, r + reader::param, arg(c, 4));
    st32(c, r + reader::state, 3);
    c.v0 = FileIo(c, fileio::read); // jalr v0
    call(c, c.v0, arg(c, 1), arg(c, 2), 1, ReaderHandle(c, r), mod(c, kReaderCallback), r);
}
