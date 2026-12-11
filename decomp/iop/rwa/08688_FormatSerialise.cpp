// rwa 0x8688 WaveFormat *FormatSerialise(WaveFormat *f, uint8_t *buf, int write, int swap): writes f to buf
// (write != 0) or reads it back from buf into f, in the layout FormatSize gives: the 0x1C-byte record (with swap
// each field byte-swapped, the data type pointer as a 0/1 word and two zero bytes after each byte pair), then the
// data type GUID, then the extension. Writing marks f's flag 2; reading points f's data type at the known GUID
// (0 when unknown: returns 0) and its extension into buf. Returns f.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t PutSwapped = 0x5930, GuidCopy = 0x81E8, DataTypeFind = 0x897C;

// the 0x1C-byte record, field by field through PutSwapped, from src to the cursor at cursorAt
static void putRecord(Ctx &c, uint32_t cursorAt, const uint32_t fields[9])
{
    static const uint32_t sizes[9] = {4, 4, 4, 1, 1, 4, 4, 1, 1};
    for (int i = 0; i < 9; ++i)
    {
        call(c, mod(c, PutSwapped), cursorAt, fields[i], sizes[i]);
        if (i == 4 || i == 8)
        {
            call(c, mod(c, stub::memset), ld32(c, cursorAt), 0, 2);
            st32(c, cursorAt, ld32(c, cursorAt) + 2);
        }
    }
}

IOP_DECOMP(rwa, 0x8688, FormatSerialise)
{
    const uint32_t f = arg(c, 0), buf = arg(c, 1), write = arg(c, 2), swap = arg(c, 3);
    const uint32_t fr = frame(c, 0x30);
    if (write != 0)
    {
        const uint32_t cursor = fr + 0x2C, hasType = fr + 0x28;
        st32(c, cursor, buf);
        if (swap != 0)
        {
            st32(c, hasType, ld32(c, f + wfmt::dataType) != 0);
            const uint32_t fields[9] = {f, hasType, f + 8, f + 0xC, f + 0xD, f + 0x10, f + 0x14, f + 0x18, f + 0x19};
            putRecord(c, cursor, fields);
        }
        else
        {
            call(c, mod(c, stub::memcpy), buf, f, 0x1C);
            st32(c, cursor, ld32(c, cursor) + 0x1C);
        }
        if (const uint32_t type = ld32(c, f + wfmt::dataType); type != 0)
        {
            call(c, mod(c, GuidCopy), type, ld32(c, cursor), swap);
            st32(c, cursor, ld32(c, cursor) + 0x10);
        }
        if (const uint32_t ext = ld32(c, f + wfmt::ext); ext != 0)
        {
            call(c, mod(c, stub::memcpy), ld32(c, cursor), ext, ld32(c, f + wfmt::extSize));
            st32(c, cursor, ld32(c, cursor) + ld32(c, f + wfmt::extSize));
            st8(c, f + wfmt::flags, ld8(c, f + wfmt::flags) | 2);
        }
        ret(c, f);
        return;
    }

    uint32_t p = buf;
    if (swap != 0)
    {
        const uint32_t cursor = fr + 0x24;
        st32(c, cursor, f);
        const uint32_t fields[9] = {p, p + 4, p + 8, p + 0xC, p + 0xD, p + 0x10, p + 0x14, p + 0x18, p + 0x19};
        putRecord(c, cursor, fields);
    }
    else
        call(c, mod(c, stub::memcpy), f, p, 0x1C);
    p += 0x1C;
    if (ld32(c, f + wfmt::dataType) != 0)
    {
        call(c, mod(c, GuidCopy), p, p, swap);
        st32(c, f + wfmt::dataType, call(c, mod(c, DataTypeFind), p));
        if (ld32(c, f + wfmt::dataType) == 0)
        {
            ret(c, 0);
            return;
        }
        p += 0x10;
    }
    if (ld32(c, f + wfmt::ext) != 0)
        st32(c, f + wfmt::ext, p);
    ret(c, f);
}
