// rwa 0x1B8C0 int StreamOpen(Stream *st, const StreamDesc *d): finds the source class for d by its kind d[4]: 1 (a
// file) the reader class whose extension list (class +0x54: +4 names, +8 count) has one that d[0]'s extension
// (FileExtension) starts with (NameCompare over the listed name's strlen, called through g_stringFns); 2 (a
// format) the last class whose format descriptions (+0xC, count +0x10) take d[8] (FormatMatchesDesc); 3 the class
// with GUID 0x1DA84. Classes come from ClassCollectForPort with the reader port (GUID 0x1D7D0) into a list in the
// frame, cleared after. Then the class's settings (MemAlloc of its settings size, ClassGetDefaults) are filled from
// d: +0x10 = st + 0x28, d[0] / d[4] / d[8] / d[0xC] / d[0x10] / d[0x18] / d[0x14] at +0x2C / +0x30 / +0x28 /
// +0x34 / +0x38 / +0x40 / +0x44, d[0x1C] (st[0x10], and +0x4C when d[0x20] is set), the rest 0 / 1; an object is
// made (ObjectCreate with st's allocator +0x50 / +0x58), becomes the source (+0x14) and goes on st's list at
// +0x18. The settings are freed. Returns 1, or 0 when any step fails.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t ClassFindByGuid = 0x4868, PortFind = 0x7264, ClassCollectForPort = 0x47E4;
static constexpr uint32_t FileExtension = 0x53FC, PtrListClear = 0x34D8, NameCompare = 0x828C;
static constexpr uint32_t FormatMatchesDesc = 0x8584, MemAlloc = 0x5AFC, MemFree = 0x5B74;
static constexpr uint32_t ClassGetDefaults = 0x4510, ObjectCreate = 0x5CB4;
static constexpr uint32_t s_readerPortGuid = 0x1D7D0, s_rawSourceGuid = 0x1DA84, g_strlenFn = 0x1F838;

IOP_DECOMP(rwa, 0x1B8C0, StreamOpen)
{
    const uint32_t st = arg(c, 0), d = arg(c, 1);
    const uint32_t fr = frame(c, 0x60);
    uint32_t cls = 0;
    switch (ld32(c, d + 4))
    {
    case 1:
    {
        const uint32_t list = fr + 0x50;
        st32(c, list, list);
        st32(c, list + 4, list);
        st32(c, list + 8, 0);
        if (call(c, mod(c, ClassCollectForPort), 0, call(c, mod(c, PortFind), mod(c, s_readerPortGuid)), list) == 0)
        {
            ret(c, 0);
            return;
        }
        const uint32_t name = ld32(c, d);
        const uint32_t ext = call(c, mod(c, FileExtension), name);
        if (ext == name)
        {
            call(c, mod(c, PtrListClear), list);
            ret(c, 0);
            return;
        }
        st32(c, fr + 0x40, mod(c, g_strlenFn));
        for (uint32_t node = ld32(c, list + 4); node != list && cls == 0; node = ld32(c, node + 4))
        {
            const uint32_t k = ld32(c, node + 8), names = ld32(c, k + 0x54);
            for (uint32_t i = 0; i < ld32(c, names + 8); ++i)
            {
                c.v0 = ld32(c, ld32(c, fr + 0x40));
                const uint32_t n = call(c, c.v0, ld32(c, ld32(c, names + 4) + i * 4));
                if (call(c, mod(c, NameCompare), ld32(c, ld32(c, names + 4) + i * 4), ext, n) == 0)
                {
                    cls = k;
                    break;
                }
            }
        }
        call(c, mod(c, PtrListClear), list);
        break;
    }
    case 2:
    {
        if (ld32(c, d + 8) == 0)
            break;
        const uint32_t list = fr + 0x44;
        st32(c, list, list);
        st32(c, list + 4, list);
        st32(c, list + 8, 0);
        if (call(c, mod(c, ClassCollectForPort), 0, call(c, mod(c, PortFind), mod(c, s_readerPortGuid)), list) == 0)
        {
            ret(c, 0);
            return;
        }
        for (uint32_t node = ld32(c, list + 4); node != list; node = ld32(c, node + 4))
        {
            const uint32_t k = ld32(c, node + 8), descs = ld32(c, k + 0x54);
            for (uint32_t i = 0; i < ld32(c, descs + 0x10); ++i)
                if (call(c, mod(c, FormatMatchesDesc), ld32(c, ld32(c, descs + 0xC) + i * 4), ld32(c, d + 8)) != 0)
                {
                    cls = k;
                    break;
                }
        }
        call(c, mod(c, PtrListClear), list);
        break;
    }
    case 3:
        cls = call(c, mod(c, ClassFindByGuid), 0, mod(c, s_rawSourceGuid), fr + 0x5C);
        break;
    }
    if (cls == 0)
    {
        ret(c, 0);
        return;
    }
    const uint32_t set = call(c, mod(c, MemAlloc), ld16(c, cls + rwclass::settingsSize), 0x1080E);
    if (set == 0)
    {
        ret(c, 0);
        return;
    }
    if (call(c, mod(c, ClassGetDefaults), cls, set) == 0)
    {
        call(c, mod(c, MemFree), set);
        ret(c, 0);
        return;
    }
    st32(c, set + 0, 0);
    st32(c, set + 4, 1);
    st32(c, set + 8, 0);
    st32(c, set + 0x10, st + 0x28);
    st32(c, set + 0x2C, ld32(c, d + 0));
    st32(c, set + 0x30, ld32(c, d + 4));
    st32(c, set + 0x28, ld32(c, d + 8));
    st32(c, set + 0x34, ld32(c, d + 0xC));
    st32(c, set + 0x38, ld32(c, d + 0x10));
    st32(c, set + 0x40, ld32(c, d + 0x18));
    st32(c, set + 0x44, ld32(c, d + 0x14));
    st32(c, st + 0x10, ld32(c, d + 0x1C));
    st32(c, set + 0x4C, ld32(c, d + 0x20) != 0 ? ld32(c, d + 0x1C) : 0);
    st32(c, set + 0x3C, 0);
    st32(c, set + 0x48, 0);
    st32(c, set + 0x54, 0);
    st32(c, set + 0x50, 0);
    const uint32_t x = call(c, mod(c, ObjectCreate), cls, 0, 0, set, ld32(c, st + 0x50), ld32(c, st + 0x58));
    if (x == 0)
    {
        call(c, mod(c, MemFree), set);
        ret(c, 0);
        return;
    }
    st32(c, x + 0x44, ld32(c, st + 0x18));
    st32(c, x + 0x48, st + 0x18);
    st32(c, ld32(c, st + 0x18) + 4, x + 0x44);
    st32(c, st + 0x18, x + 0x44);
    st32(c, st + 0x14, x);
    call(c, mod(c, MemFree), set);
    ret(c, 1);
}
