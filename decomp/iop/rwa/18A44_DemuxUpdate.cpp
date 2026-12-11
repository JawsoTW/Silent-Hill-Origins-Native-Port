// rwa 0x18A44 Object *DemuxUpdate(Object *o): with request slots (o[0x64] > 0), moves the play state o[0x68] by the
// mode o[0x60]: state 3 -> 4 in modes 2 and 3; states 4-6 -> 7 when the stream ran dry (p[0x68]), then -> 4 in
// mode 3 or -> 3 in mode 1; state 7 -> 6 in mode 2 unless it ran dry, then -> 4 in mode 3, -> 3 in mode 1;
// state 8 -> 3. Returns o.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x18A44, DemuxUpdate)
{
    const uint32_t o = arg(c, 0);
    const uint32_t p = o + 0x40;
    ret(c, o);
    if (static_cast<int32_t>(ld32(c, o + 0x64)) <= 0)
        return;
    const uint32_t state = ld32(c, o + 0x68), mode = ld32(c, o + 0x60);
    switch (state)
    {
    case 3:
        if (mode == 3 || mode == 2)
            st32(c, o + 0x68, 4);
        break;
    case 4:
    case 5:
    case 6:
        if (ld32(c, p + 0x68) != 0)
            st32(c, o + 0x68, 7);
        if (mode == 3)
            st32(c, o + 0x68, 4);
        else if (mode == 1)
            st32(c, o + 0x68, 3);
        break;
    case 7:
        if (ld32(c, p + 0x68) == 0 && mode == 2)
            st32(c, o + 0x68, 6);
        if (mode == 3)
            st32(c, o + 0x68, 4);
        if (mode == 1)
            st32(c, o + 0x68, 3);
        break;
    case 8:
        st32(c, o + 0x68, 3);
        break;
    }
}
