// sio2man 0x0324 Sio2RecvTransfer(td): after the transfer, stores the three status words in td and reads the
// device's answer bytes out of the FIFO into td->out.
#include "sio2man.h"
using namespace sio2man;

IOP_DECOMP(sio2man, 0x0324, Sio2RecvTransfer)
{
    const uint32_t t = arg(c, 0);
    frame(c, 0x20);
    st32(c, t + td::stat6c, call(c, mod(c, fn::sio2_stat6c_get)));
    st32(c, t + td::stat70, call(c, mod(c, fn::sio2_stat70_get)));
    st32(c, t + td::stat74, call(c, mod(c, fn::sio2_stat74_get)));
    for (int32_t i = 0; i < static_cast<int32_t>(ld32(c, t + td::out_size)); ++i)
    {
        const uint32_t b = call(c, mod(c, fn::sio2_data_in));
        st8(c, ld32(c, t + td::out) + i, b);
        ret(c, 0); // v0 ends as the loop test (false) once the loop has run, else stays stat74
    }
}
