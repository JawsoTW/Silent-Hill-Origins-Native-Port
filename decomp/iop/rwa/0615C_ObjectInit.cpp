// rwa 0x615C ObjectInit(Object *o, Class *cls, flags, uint32_t dataOffset): fills in a new object's header:
// class, flags, data block (o + dataOffset: never 0, even for a class without data), empty child list. With
// ports (flag 1) the port tables after the data (and after the own reference count, flag 2) are set up: two
// pointers, then each input an empty list plus a self pointer (12 bytes), each output an empty list (8 bytes).
// With flag 2 the reference count is zeroed.
#include "rwa.h"
using namespace rwa;

IOP_DECOMP(rwa, 0x615C, ObjectInit)
{
    const uint32_t o = arg(c, 0), klass = arg(c, 1);
    st32(c, o + rwobj::cls, klass);
    st32(c, o + rwobj::flags, arg(c, 2));
    st32(c, o + rwobj::data, o + arg(c, 3));

    const uint32_t flags = ld32(c, o + rwobj::flags);
    if (flags & 1)
    {
        const uint32_t data = ld32(c, o + rwobj::data);
        uint32_t tables;
        if (data != 0)
            tables = data + rwclass::dataSize(ld32(c, ld32(c, o + rwobj::cls) + rwclass::layout)) + ((flags & 2) ? 4 : 0);
        else
            tables = (flags & 2) ? o + 0x2C : o + 0x28;
        st32(c, tables, tables + 8);
        st32(c, tables + 4, ld32(c, tables) + 12 * ld16(c, ld32(c, klass + rwclass::ports) + 0xC));

        const uint32_t inputs = ld32(c, tables), inCount = ld16(c, ld32(c, klass + rwclass::ports) + 0xC);
        for (uint32_t i = 0; i < inCount; i = (i + 1) & 0xFFFF)
        {
            const uint32_t e = inputs + 12 * i;
            st32(c, e, e);
            st32(c, e + 4, e);
            st32(c, e + 8, ld32(c, e));
        }
        const uint32_t outputs = ld32(c, tables + 4), outCount = ld16(c, ld32(c, klass + rwclass::ports) + 0xE);
        for (uint32_t i = 0; i < outCount; i = (i + 1) & 0xFFFF)
        {
            const uint32_t e = outputs + 8 * i;
            st32(c, e, e);
            st32(c, e + 4, e);
        }
    }
    if (ld32(c, o + rwobj::flags) & 2)
        st32(c, ObjectRefs(c, o), 0);
    st32(c, o + rwobj::children, o + rwobj::children);
    st32(c, o + rwobj::children + 4, o + rwobj::children);
    st32(c, o + rwobj::childLink + 4, 0);
    st32(c, o + rwobj::childLink, 0);
}
