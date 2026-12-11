// rwa 0x1B190 StreamQuery(Stream *st, a1, uint32_t *out): out[0] = StreamStatus, out[1] = the source's output 3 (the
// object at +0x14, its binding +0x70; 0 unless in states 3-5), out[2] = StreamChildrenState; then fn_1D688(st, a1,
// out), whose result v0 keeps.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t StreamStatus = 0x1B004, StreamChildrenState = 0x1AE48, BindingGetOutput2 = 0x9D08;
static constexpr uint32_t Fn1D688 = 0x1D688;

IOP_DECOMP(rwa, 0x1B190, StreamQuery)
{
    const uint32_t st = arg(c, 0), a1 = arg(c, 1), out = arg(c, 2);
    frame(c, 0x20);
    st32(c, out + 0, call(c, mod(c, StreamStatus), st));
    uint32_t v = 0;
    const uint32_t state = ld32(c, st + 8);
    if (state == 5 || state == 4 || state == 3)
    {
        const uint32_t src = ld32(c, st + 0x14);
        v = call(c, mod(c, BindingGetOutput2), src, ld32(c, src + 0x70), 3);
    }
    st32(c, out + 4, v);
    st32(c, out + 8, call(c, mod(c, StreamChildrenState), st));
    call(c, mod(c, Fn1D688), st, a1, out);
}
