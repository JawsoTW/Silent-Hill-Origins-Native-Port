// rwa 0x14588 Desc *ClassDescRelocate(Desc *d): points everything in a class description that was read back as one
// flat block at its place in that block, which starts at d + 0x2C: d's own GUID (16 bytes) and name (its length + 1,
// rounded up to g_minWorkSize), the 32-byte entries (d[0x10], d[0xC] of them) with each entry's word table
// (d[0x14] words, when e[0xC] is set), each entry's GUID and name, each entry's 20-byte items (e[0x14], e[0x10] of
// them) and their GUIDs and names; then the 40-byte formats (d[0x18], d[0x14] of them), each one's WaveFormat read
// back (FormatSerialise; a failure returns 0) and rounded up; an ADPCM first format with 2 channels gets the fixed
// values 0x40 / 0x24 / 4; then the formats' GUIDs and names. Returns d.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t IdentitySetName = 0x8054, IdentitySetGuid = 0x809C, GuidCompare = 0x7F9C;
static constexpr uint32_t FormatSerialise = 0x8688, FormatSize = 0x8650;
static constexpr uint32_t g_strlen = g_stringFns + 0x30;

// a name at the cursor: the identity points at it, and the cursor moves past it (rounded up to g_minWorkSize)
static uint32_t PlaceName(Ctx &c, uint32_t id, uint32_t cur)
{
    call(c, mod(c, IdentitySetName), id, cur);
    const uint32_t mask = ld32(c, mod(c, g_minWorkSize)) - 1;
    c.v0 = ld32(c, mod(c, g_strlen));
    const uint32_t len = call(c, c.v0, cur) + 1;
    return cur + ((mask + len) & ~mask);
}

IOP_DECOMP(rwa, 0x14588, ClassDescRelocate)
{
    const uint32_t d = arg(c, 0);
    frame(c, 0x30);
    uint32_t cur = d + 0x2C;
    if (ld32(c, d + 0) != 0)
    {
        call(c, mod(c, IdentitySetGuid), d, cur);
        cur += 0x10;
    }
    if (ld32(c, d + 4) != 0)
        cur = PlaceName(c, d, cur);

    // the entries
    st32(c, d + 0x10, cur);
    cur += ld32(c, d + 0xC) * 32;
    const uint32_t tableBytes = ld32(c, d + 0x14) * 4;
    for (uint32_t i = 0; i < ld32(c, d + 0xC); ++i)
    {
        const uint32_t e = ld32(c, d + 0x10) + i * 32;
        if (ld32(c, e + 0xC) != 0)
        {
            st32(c, e + 0xC, cur);
            cur += tableBytes;
        }
    }
    for (uint32_t i = 0; i < ld32(c, d + 0xC); ++i)
    {
        const uint32_t e = ld32(c, d + 0x10) + i * 32;
        if (ld32(c, e + 0) != 0)
        {
            call(c, mod(c, IdentitySetGuid), e, cur);
            cur += 0x10;
        }
    }
    for (uint32_t i = 0; i < ld32(c, d + 0xC); ++i)
    {
        const uint32_t e = ld32(c, d + 0x10) + i * 32;
        if (ld32(c, e + 4) != 0)
            cur = PlaceName(c, e, cur);
    }
    for (uint32_t i = 0; i < ld32(c, d + 0xC); ++i)
    {
        const uint32_t e = ld32(c, d + 0x10) + i * 32;
        if (ld32(c, e + 0x14) != 0)
        {
            st32(c, e + 0x14, cur);
            cur += ld32(c, e + 0x10) * 20;
        }
    }
    for (uint32_t i = 0; i < ld32(c, d + 0xC); ++i)
    {
        const uint32_t e = ld32(c, d + 0x10) + i * 32;
        for (uint32_t j = 0; j < ld32(c, e + 0x10); ++j)
        {
            const uint32_t item = ld32(c, e + 0x14) + j * 20;
            if (ld32(c, item + 0) != 0)
            {
                call(c, mod(c, IdentitySetGuid), item, cur);
                cur += 0x10;
            }
        }
    }
    for (uint32_t i = 0; i < ld32(c, d + 0xC); ++i)
    {
        const uint32_t e = ld32(c, d + 0x10) + i * 32;
        for (uint32_t j = 0; j < ld32(c, e + 0x10); ++j)
        {
            const uint32_t item = ld32(c, e + 0x14) + j * 20;
            if (ld32(c, item + 4) != 0)
                cur = PlaceName(c, item, cur);
        }
    }

    // the formats
    st32(c, d + 0x18, cur);
    cur += ld32(c, d + 0x14) * 40;
    for (uint32_t i = 0; i < ld32(c, d + 0x14); ++i)
    {
        const uint32_t f = ld32(c, d + 0x18) + i * 40;
        if (ld32(c, f + 0x14) != 0)
        {
            st32(c, f + 0x14, cur);
            if (call(c, mod(c, FormatSerialise), cur, cur, 0, 0) == 0)
            {
                ret(c, 0);
                return;
            }
            const uint32_t mask = ld32(c, mod(c, g_minWorkSize)) - 1;
            cur += (mask + call(c, mod(c, FormatSize), cur)) & ~mask;
        }
    }
    const uint32_t type = ld32(c, ld32(c, ld32(c, d + 0x18) + 0x14) + wfmt::dataType);
    if (call(c, mod(c, GuidCompare), type, mod(c, s_guidAdpcmA)) == 0 ||
        call(c, mod(c, GuidCompare), ld32(c, ld32(c, ld32(c, d + 0x18) + 0x14) + wfmt::dataType),
             mod(c, s_guidAdpcmB)) == 0)
    {
        const uint32_t f = ld32(c, d + 0x18);
        if (ld8(c, ld32(c, f + 0x14) + wfmt::channels) == 2)
        {
            st32(c, f + 0xC, 0x40);
            st16(c, ld32(c, d + 0x18) + 0x1A, 0x24);
            st16(c, ld32(c, d + 0x18) + 0x18, 4);
        }
    }
    for (uint32_t i = 0; i < ld32(c, d + 0x14); ++i)
    {
        const uint32_t f = ld32(c, d + 0x18) + i * 40;
        if (ld32(c, f + 0) != 0)
        {
            call(c, mod(c, IdentitySetGuid), f, cur);
            cur += 0x10;
        }
    }
    for (uint32_t i = 0; i < ld32(c, d + 0x14); ++i)
    {
        const uint32_t f = ld32(c, d + 0x18) + i * 40;
        if (ld32(c, f + 4) != 0)
            cur = PlaceName(c, f, cur);
    }
    ret(c, d);
}
