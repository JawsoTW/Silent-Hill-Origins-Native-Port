// rwa 0x951C ReaderOnSearch(a0, a1, int status, a3, Reader *r): a step of the chunk search finished (state 2).
// Status 4 (end/error):
// the header is cleared and the callback told. Otherwise the reader looks for the 12-byte chunk header with its
// magic: after a seek (searching) it reads the next header; a header with the magic ends the search (callback
// gets 0xC); another one means: note the position (tell) and seek past that chunk (its size, header word 1), or
// on a failed tell clear the header and report status 4.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x951C, ReaderOnSearch)
{
    const uint32_t status = arg(c, 2), a3 = arg(c, 3), r = arg(c, 4);
    frame(c, 0x28);
    auto clearHeader = [&]() {
        st32(c, ld32(c, r + reader::header) + 0, 0);
        st32(c, ld32(c, r + reader::header) + 4, 0);
        st32(c, ld32(c, r + reader::header) + 8, 0);
    };
    if (status == 4)
    {
        st32(c, r + reader::state, 0);
        clearHeader();
        c.v0 = ld32(c, r + reader::callback); // jalr v0
        call(c, c.v0, ReaderHandle(c, r), 0, status, a3, ld32(c, r + reader::param));
        return;
    }
    if (ld32(c, r + reader::searching) != 0)
    {
        st32(c, r + reader::searching, 0);
        c.v0 = FileIo(c, fileio::read); // jalr v0
        call(c, c.v0, ld32(c, r + reader::header), 0xC, 1, ReaderHandle(c, r), mod(c, kReaderCallback), r);
        return;
    }
    if (ld32(c, ld32(c, r + reader::header)) == ld32(c, r + reader::magic))
    {
        st32(c, r + reader::state, 0);
        c.v0 = ld32(c, r + reader::callback); // jalr v0
        call(c, c.v0, ReaderHandle(c, r), 0xC, status, a3, ld32(c, r + reader::param));
        return;
    }
    st32(c, r + reader::searching, 1);
    c.v0 = FileIo(c, fileio::tell); // jalr v0
    const uint32_t pos = call(c, c.v0, ReaderHandle(c, r));
    if (static_cast<int32_t>(pos) < 0)
    {
        clearHeader();
        c.v0 = ld32(c, r + reader::callback); // jalr v0
        call(c, c.v0, ReaderHandle(c, r), 0, 4, a3, ld32(c, r + reader::param));
        return;
    }
    call(c, FileIo(c, fileio::seek) /* jalr v1: v0 stays the tell result */, ReaderHandle(c, r), pos + ld32(c, ld32(c, r + reader::header) + 4), 0,
         mod(c, kReaderCallback), r);
}
