// rwa 0x94C8 ReaderSeek(Reader *r, uint32_t pos, callback, param): seeks to pos from the start (state 3),
// reporting to callback(param) through ReaderCallback.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x94C8, ReaderSeek)
{
    const uint32_t r = arg(c, 0);
    frame(c, 0x20);
    st32(c, r + reader::callback, arg(c, 2));
    st32(c, r + reader::param, arg(c, 3));
    st32(c, r + reader::state, 3);
    c.v0 = FileIo(c, fileio::seek); // jalr v0
    call(c, c.v0, ReaderHandle(c, r), arg(c, 1), 0, mod(c, kReaderCallback), r);
}
