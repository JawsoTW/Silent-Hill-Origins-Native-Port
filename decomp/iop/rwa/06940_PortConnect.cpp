// rwa 0x6940 Binding *PortConnect(Port *port, Class *cls, allocFn, allocParam): the binding of port to cls: an
// existing one (on the class's port table list) gets one more reference; else, when the port accepts the
// class, a new one is made (from allocFn(size, allocParam) when given, flag 1 = not to be freed, else MemAlloc)
// and put at the head of that list. A binding maps each of the port's inputs and outputs to the class's
// input/output with the same GUID: { class index (u16 at +4), the class entry's word +0x14 }. Returns the
// binding, or 0.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t PortAccepts = 0x6CD8, MemAlloc = 0x5AFC, GuidCompare = 0x7F9C;

IOP_DECOMP(rwa, 0x6940, PortConnect)
{
    const uint32_t port = arg(c, 0), klass = arg(c, 1), allocFn = arg(c, 2), allocParam = arg(c, 3);
    frame(c, 0x48);
    const uint32_t table = ld32(c, klass + rwclass::ports);
    const uint32_t bindings = table + 4;
    for (uint32_t lk = ld32(c, bindings); lk != bindings; lk = ld32(c, lk))
    {
        const uint32_t b = lk - 0x14;
        if (ld32(c, b) == port)
        {
            st32(c, b + 0xC, ld32(c, b + 0xC) + 1);
            ret(c, b);
            return;
        }
    }
    if (call(c, mod(c, PortAccepts), port, klass, 1) == 0)
    {
        ret(c, 0);
        return;
    }

    const uint32_t size = 0x1C + 8 * ld16(c, port + 0x14) + 8 * ld16(c, port + 0x16);
    uint32_t b;
    if (allocFn != 0)
    {
        b = call(c, allocFn, size, allocParam);
        if (b != 0)
            st32(c, b + 0x10, 1);
    }
    else
    {
        b = call(c, mod(c, MemAlloc), size, 0x3080A);
        if (b != 0)
            st32(c, b + 0x10, 0);
    }
    if (b == 0)
    {
        ret(c, 0);
        return;
    }
    st32(c, b + 4, b + 0x1C);
    st32(c, b + 8, ld32(c, b + 4) + 8 * ld16(c, port + 0x14));
    st32(c, b + 0, port);
    st32(c, b + 0xC, 0);

    // inputs: port entries are 20 bytes at port+0x10, class entries 24 bytes at table+0x10
    const uint32_t portInputs = ld16(c, port + 0x14), classInputs = ld16(c, table + 0xC);
    for (uint32_t i = 0; i < portInputs; i = (i + 1) & 0xFFFF)
        for (uint32_t j = 0; j < classInputs; j = (j + 1) & 0xFFFF)
            if (call(c, mod(c, GuidCompare), ld32(c, ld32(c, table + 0x10) + 24 * j),
                     ld32(c, ld32(c, port + 0x10) + 20 * i)) == 0)
            {
                st16(c, ld32(c, b + 4) + 8 * i + 4, j);
                st32(c, ld32(c, b + 4) + 8 * i, ld32(c, ld32(c, table + 0x10) + 24 * j + 0x14));
            }
    // outputs: port entries at port+0xC, class entries at table+0x14
    const uint32_t portOutputs = ld16(c, port + 0x16), classOutputs = ld16(c, ld32(c, klass + rwclass::ports) + 0xE);
    for (uint32_t i = 0; i < portOutputs; i = (i + 1) & 0xFFFF)
        for (uint32_t j = 0; j < classOutputs; j = (j + 1) & 0xFFFF)
            if (call(c, mod(c, GuidCompare), ld32(c, ld32(c, table + 0x14) + 24 * j),
                     ld32(c, ld32(c, port + 0xC) + 20 * i)) == 0)
            {
                st16(c, ld32(c, b + 8) + 8 * i + 4, j);
                st32(c, ld32(c, b + 8) + 8 * i, ld32(c, ld32(c, table + 0x14) + 24 * j + 0x14));
            }

    const uint32_t lk = b + 0x14;
    st32(c, lk + link::next, ld32(c, bindings));
    st32(c, lk + link::prev, bindings);
    st32(c, ld32(c, bindings) + link::prev, lk);
    st32(c, bindings, lk);
    ret(c, b);
}
