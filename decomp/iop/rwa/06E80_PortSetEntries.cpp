// rwa 0x6E80 Port *PortSetEntries(Port *p, Entry *inputs, nIn, Entry *outputs, nOut): gives the port its input
// and output entries. Entries it owned before are freed. With both arrays given they are used in place (flag 1)
// after each entry's +8 is zeroed and its +0xC list set up (0x7AB0); without them one zeroed MemAlloc block holds
// nIn + nOut entries. Quirk kept: the counts are only stored in the first case. Returns p, or 0.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t MemFree = 0x5B74, MemAlloc = 0x5AFC, EntryListInit = 0x7AB0;

IOP_DECOMP(rwa, 0x6E80, PortSetEntries)
{
    const uint32_t p = arg(c, 0), inputs = arg(c, 1), nIn = arg(c, 2), outputs = arg(c, 3), nOut = arg(c, 4);
    frame(c, 0x30);
    const uint32_t oldInputs = ld32(c, p + port::inputs);
    if (oldInputs != 0 && ld32(c, p + port::outputs) != 0)
    {
        if ((ld32(c, p + port::flags) & 1) == 0)
            call(c, mod(c, MemFree), oldInputs);
        st32(c, p + port::inputs, 0);
        st32(c, p + port::outputs, 0);
    }

    if (inputs != 0 && outputs != 0)
    {
        for (uint32_t i = 0; i < nIn; ++i)
        {
            const uint32_t e = inputs + port::entrySize * i;
            st32(c, e + 8, 0);
            if (call(c, mod(c, EntryListInit), e + 0xC) == 0)
            {
                ret(c, 0);
                return;
            }
        }
        for (uint32_t i = 0; i < nOut; ++i)
        {
            const uint32_t e = outputs + port::entrySize * i;
            st32(c, e + 8, 0);
            if (call(c, mod(c, EntryListInit), e + 0xC) == 0)
            {
                ret(c, 0);
                return;
            }
        }
        st32(c, p + port::inputs, inputs);
        st32(c, p + port::outputs, outputs);
        st16(c, p + port::inCount, nIn);
        st16(c, p + port::outCount, nOut);
        st32(c, p + port::flags, ld32(c, p + port::flags) | 1);
        ret(c, p);
        return;
    }

    const uint32_t size = port::entrySize * (nIn + nOut);
    st32(c, p + port::inputs, call(c, mod(c, MemAlloc), size, 0x3080A));
    const uint32_t block = ld32(c, p + port::inputs);
    if (block == 0)
    {
        ret(c, 0);
        return;
    }
    st32(c, p + port::outputs, block + port::entrySize * nIn);
    call(c, mod(c, stub::memset), ld32(c, p + port::inputs), 0, size);
    st32(c, p + port::flags, ld32(c, p + port::flags) & ~1u);
    ret(c, p);
}
