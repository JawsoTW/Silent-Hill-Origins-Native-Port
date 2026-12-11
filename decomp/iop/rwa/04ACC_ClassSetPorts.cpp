// rwa 0x4ACC Class *ClassSetPorts(Class *cls, Entry *inputs, u16 nIn, Entry *outputs, u16 nOut): gives the class
// its port entries. With neither array given, allocates room for nIn + nOut entries (the class owns them: flag 1
// cleared) without setting the counts. Else resolves every entry's TypeRef (0 when one names an unknown type),
// fills in missing functions and keeps the caller's arrays (flag 1). Returns cls, or 0.
#include "rwa.h"
using namespace rwa;

// A port entry (24 bytes): Identity at +0, a TypeRef {type or GUID, isGuid} at +0xC, a function at +0x14
// (ReturnArg0 when none).
static constexpr uint32_t MemAlloc = 0x5AFC, TypeRefResolve = 0x7AB0, ReturnArg0 = 0x4EF4;
static constexpr uint32_t kEntrySize = 24;

IOP_DECOMP(rwa, 0x4ACC, ClassSetPorts)
{
    frame(c, 0x30);
    const uint32_t cls = arg(c, 0), inputs = arg(c, 1), nIn = arg(c, 2) & 0xFFFF, outputs = arg(c, 3);
    const uint32_t nOutAt = c.sp + 0x10; // the fifth argument, read as a u16 where the caller put it
    if (inputs == 0 && outputs == 0)
    {
        st32(c, cls + rwclass::flags, ld32(c, cls + rwclass::flags) & ~1u);
        st32(c, ld32(c, cls + rwclass::ports) + 0x10,
             call(c, mod(c, MemAlloc), (nIn + ld16(c, nOutAt)) * kEntrySize, 0x30809));
        const uint32_t t = ld32(c, cls + rwclass::ports), room = ld32(c, t + 0x10);
        if (room == 0)
            return ret(c, 0);
        st32(c, t + 0x14, room + nIn * kEntrySize);
        return ret(c, cls);
    }
    for (uint32_t k = 0; k < nIn; ++k)
    {
        const uint32_t e = inputs + k * kEntrySize;
        if (call(c, mod(c, TypeRefResolve), e + 0xC) == 0)
            return ret(c, 0);
        if (ld32(c, e + 0x14) == 0)
            st32(c, e + 0x14, mod(c, ReturnArg0));
    }
    st32(c, ld32(c, cls + rwclass::ports) + 0x10, inputs);
    st16(c, ld32(c, cls + rwclass::ports) + 0xC, arg(c, 2));
    const uint32_t nOut = ld16(c, nOutAt);
    for (uint32_t k = 0; k < nOut; ++k)
    {
        const uint32_t e = outputs + k * kEntrySize;
        if (call(c, mod(c, TypeRefResolve), e + 0xC) == 0)
            return ret(c, 0);
        if (ld32(c, e + 0x14) == 0)
            st32(c, e + 0x14, mod(c, ReturnArg0));
    }
    st32(c, cls + rwclass::flags, ld32(c, cls + rwclass::flags) | 1);
    st32(c, ld32(c, cls + rwclass::ports) + 0x14, outputs);
    st16(c, ld32(c, cls + rwclass::ports) + 0xE, ld16(c, nOutAt));
    ret(c, cls);
}
