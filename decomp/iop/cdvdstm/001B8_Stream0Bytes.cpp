// cdvdstm 0x01B8 Stream0Bytes(bytes, buffer, mode, error): sceCdStream0 in bytes: reads from the IOP stream into
// buffer. mode 0: whatever is there (IopStreamHandler command 2 once; error is set by it). Otherwise blocks until
// all bytes are read, waiting on bit 3 of cdvdman's event flag between tries, and leaves in *error the last error
// seen (0 if none). Returns the bytes read; 0 when the stream isn't running (sceCdSC(-1)).
#include "cdvdstm.h"
using namespace cdvdstm;

IOP_DECOMP(cdvdstm, 0x01B8, Stream0Bytes)
{
    const uint32_t bytes = arg(c, 0), buffer = arg(c, 1), mode = arg(c, 2), error = arg(c, 3);
    const uint32_t f = frame(c, 0x50);
    saveRa(c, 0x4C);
    if (Verbose(c))
        call(c, mod(c, stub::Kprintf), mod(c, str_Stream0Call), bytes, mode, buffer);
    if (call(c, mod(c, stub::sceCdSC), 0xFFFFFFFFu, f + 0x18) == 0)
    {
        ret(c, 0);
        return;
    }
    if (mode == 0)
    {
        call(c, mod(c, fn_IopStreamHandler), 0, bytes, buffer, 2, mod(c, g_stream0Mode), error);
        return; // v0: the handler's result
    }
    call(c, mod(c, fn_vSetEventFlag));
    const uint32_t err = f + 0x20;
    uint32_t done = 0, lastError = 0;
    for (;;)
    {
        call(c, mod(c, stub::WaitEventFlag), ld32(c, mod(c, g_cdIntrEvent)), 8, 0, f + 0x1C);
        const uint32_t want = bytes - done;
        const uint32_t got = call(c, mod(c, fn_IopStreamHandler), 0, want, buffer + done, 2, mod(c, g_stream0Mode), err);
        if (want != got)
            call(c, mod(c, fn_vClearEventFlag));
        const uint32_t e = ld32(c, err);
        done += got;
        if (e != 0)
            lastError = e;
        if (Verbose(c))
            call(c, mod(c, stub::Kprintf), mod(c, str_Stream0Blk), done, bytes, e);
        if (done == bytes)
            break;
        if (ld32(c, err) != 0 && got == 0)
            break;
    }
    st32(c, error, lastError);
    ret(c, done);
}
