// cdvdstm 0x0124 TermCall(): export 2, run when the IOP is reset: stops the EE stream (EeStreamHandler command 3,
// a request built on the stack with every other field 0) and cdvdman's own stream. Returns 0.
#include "cdvdstm.h"
using namespace cdvdstm;

IOP_DECOMP(cdvdstm, 0x0124, TermCall)
{
    const uint32_t f = frame(c, 0x50);
    saveRa(c, 0x48);
    const uint32_t request = f + 0x10, result = f + 0x28;
    st32(c, request + 0x0, 0);
    st32(c, request + 0x4, 0);
    st32(c, request + 0x8, 0);
    st32(c, request + 0xC, 3);  // command: stop
    st8(c, request + 0x12, 0); // read mode: datapattern
    st8(c, request + 0x11, 0); //   spindlctrl
    st8(c, request + 0x10, 0); //   trycount
    call(c, mod(c, fn_EeStreamHandler), request, 0x14, result);
    call(c, mod(c, stub::sceCdStStop));
    ret(c, 0);
}
