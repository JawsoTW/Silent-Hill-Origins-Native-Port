// Hand-written game functions 0x2F1D10 to 0x2F7E58 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x2F1D10 PlainName2F1D10
//   0x2F1D70 MatchWildcard
//   0x2F1EF0 strtokQuoted
//   0x2F2010 CountSlashes
//   0x2F2058 MakeFullPath
//   0x2F21E0 InitChannels71B748
//   0x2F2240 InitChannel71B748
//   0x2F22A8 LookupBlock
//   0x2F23C8 FlushChannel
//   0x2F2458 LookupBlockData
//   0x2F2570 NextOrError
//   0x2F25B8 CallWithErrorCode
//   0x2F2620 SetBlockData
//   0x2F2750 FindFreeBlock
//   0x2F2880 CountUsedBlocks
//   0x2F2958 ReadDirEntry
//   0x2F2AD8 CountChain
//   0x2F2B68 Call2F7248Rect
//   0x2F2BC0 CheckMemoryCard
//   0x2F2F58 FormatMemoryCard
//   0x2F3888 InitPortRecord
//   0x2F3988 StartChannel
//   0x2F3A30 CheckPath2F3A30
//   0x2F3A90 FindDirEntry
//   0x2F3D08 LookupPath
//   0x2F4158 WriteSectorInChain
//   0x2F4300 CountUsedInChain
//   0x2F4430 AddDirEntry
//   0x2F4900 SetFileTime
//   0x2F4A30 StatFileInChannel
//   0x2F4B20 CreateEntry
//   0x2F50B0 ReadFileAt
//   0x2F52B8 WriteMemoryCardFile
//   0x2F5898 RemoveEntry
//   0x2F5AC8 ChangeDirectory
//   0x2F5BF0 ListDirectory
//   0x2F6110 SetFileMode
//   0x2F6298 RenameFile
//   0x2F6418 OpenFileInChannel
//   0x2F64E0 ResetChannels71CC80
//   0x2F6518 Forward2F6518To2F7288
//   0x2F6538 Forward2F6538To2F7460
//   0x2F6558 Forward2F6558To2F7638
//   0x2F6578 LoadChannelHeader
//   0x2F6690 WriteChannelHeader
//   0x2F67B0 ScaledCall2F7B00
//   0x2F67F0 ScaledCall2F7B20
//   0x2F6830 CloseSlot71CC80
//   0x2F68A0 CacheStreamSector
//   0x2F6C38 ReadCachedSector
//   0x2F6D78 Forward2F6D78To2F6C38
//   0x2F6D98 Forward2F6D98To2F68A0
//   0x2F6DB8 HasId686340
//   0x2F6E00 ScaleCall2F6DB8
//   0x2F6E48 FindUsedBlocks
//   0x2F6FC0 PickNewerSector
//   0x2F7090 ReadInto7235C0
//   0x2F70E8 Call321350OnHandleThenEi
//   0x2F7118 InitSlots7214C8
//   0x2F71A8 CloseAll7214C8
//   0x2F7220 SetSlot7214C8Pair
//   0x2F7248 SetSlot7214C8Key
//   0x2F7288 ReadSlotInfo
//   0x2F7460 ReadSlotDirectory4
//   0x2F7560 ReadSlotDirectory
//   0x2F7638 ReadSlotDirectory2
//   0x2F7728 ReadSlotDirectory6
//   0x2F7860 ReadSlotDirectoryA
//   0x2F7968 ReadSlotData
//   0x2F7B00 Jump2F7968Entry
//   0x2F7B20 WriteSlotData
//   0x2F7CB8 ReadSlotDirectory9
//   0x2F7DE8 IsChannelNotState3
//   0x2F7E20 FreeSlot7214C8
//   0x2F7E58 OpenSlot

// ===== 0x2F1D10 PlainName2F1D10 (was 002f1d10_PlainName2F1D10.cpp) =====
// 0x2F1D10 PlainName2F1D10 (s): 1 when s has no '?' or '*' and no character below 0x20 (signed, so bytes 0x80+ count as below),
// else 0
#include "decomp_d.h"
namespace fn_002f1d10 {
PS2X_DECOMP(0x2F1D10, PlainName2F1D10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint32_t p = arg(ctx, 0);
    for (;; ++p)
    {
        const int32_t c = static_cast<int8_t>(g.ld8(p));
        if (c == 0)
            break;
        if (c == '?' || c == '*' || c < 0x20)
        {
            ret(ctx, 0);
            return;
        }
    }
    ret(ctx, 1);
}
} // namespace fn_002f1d10

// ===== 0x2F1D70 MatchWildcard (was 002f1d70_MatchWildcard.cpp) =====
// 0x2F1D70 MatchWildcard (name, pattern): whether name matches pattern with '?' (any one character, or the end) and '*' (any run): the literal
// part up to the first wildcard must match (strncmp 0x312DE0; with no wildcard the whole strings, strcmp 0x31287C); a '*'
// (with the wildcards after it) tries every place the next pattern character occurs in name (0x2F1C40 finds a character's
// index, -1 when absent) and matches the rest recursively
#include "decomp_d.h"
namespace fn_002f1d70 {
PS2X_DECOMP(0x2F1D70, MatchWildcard, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    uint32_t name = arg(ctx, 0), pat = arg(ctx, 1);
    for (;;)
    {
        jal(rdram, ctx, runtime, 0x2F1C40u, {pat, '?'});
        const uint64_t q = reg64(ctx, 2);
        jal(rdram, ctx, runtime, 0x2F1C40u, {pat, '*'});
        const uint64_t star = reg64(ctx, 2);
        // PS2RECOMP-QUIRK: bltz / bgez / blez on a register test only its low 32 bits here; the real EE tests all 64 bits
        if (static_cast<int32_t>(q) < 0 && static_cast<int32_t>(star) < 0)
        {
            jal(rdram, ctx, runtime, 0x31287Cu, {pat, name});
            ret(ctx, reg64(ctx, 2) == 0 ? 1u : 0u);
            return;
        }
        uint64_t n;
        if (static_cast<int32_t>(q) < 0)
            n = star;
        else if (static_cast<int32_t>(star) < 0)
            n = q;
        else
            n = static_cast<int64_t>(q) < static_cast<int64_t>(star) ? q : star;
        setReg64(ctx, 6, n);
        jal(rdram, ctx, runtime, 0x312DE0u, {pat, name});
        if (reg64(ctx, 2) != 0)
        {
            ret(ctx, 0);
            return;
        }
        pat += static_cast<uint32_t>(n);
        name += static_cast<uint32_t>(n);
        while (static_cast<int8_t>(g.ld8(pat)) == '?')
        {
            if (g.ld8(name) == 0)
            {
                ret(ctx, 1);
                return;
            }
            ++pat;
            ++name;
        }
        if (static_cast<int8_t>(g.ld8(pat)) != '*')
            continue;
        do
            ++pat;
        while (static_cast<int8_t>(g.ld8(pat)) == '*' || static_cast<int8_t>(g.ld8(pat)) == '?');
        int32_t c = static_cast<int8_t>(g.ld8(pat));
        if (c == 0)
        {
            ret(ctx, 1);
            return;
        }
        for (;;)
        {
            jal(rdram, ctx, runtime, 0x2F1C40u, {name, static_cast<uint32_t>(c)});
            const uint64_t at = reg64(ctx, 2);
            name += static_cast<uint32_t>(at);
            // PS2RECOMP-QUIRK: bltz / bgez / blez on a register test only its low 32 bits here; the real EE tests all 64 bits
            if (static_cast<int32_t>(at) < 0)
            {
                ret(ctx, 0);
                return;
            }
            jal(rdram, ctx, runtime, 0x2F1D70u, {name, pat});
            if (reg64(ctx, 2) == 1)
            {
                ret(ctx, 1);
                return;
            }
            c = static_cast<int8_t>(g.ld8(pat));
            ++name;
        }
    }
}
} // namespace fn_002f1d70

// ===== 0x2F1EF0 strtokQuoted (was 002f1ef0_strtokQuoted.cpp) =====
// 0x2F1EF0 strtokQuoted (s, delims): the game's strtok: a new s is first copied to its own buffer 0x71B648 (strcpy), else it goes on
// from the saved position (0x71B640; 0: returns 0). Skips leading delimiters (strchr, 0x3126DC; a 0 char ends it:
// returns 0); a token starting with '"' runs to the next char from the set at 0x6B0150 and starts after the quote,
// else to the next delimiter. That char becomes 0, the position after it is saved (0 at the end of the string).
// Returns the token
#include "decomp_d.h"
namespace fn_002f1ef0 {
PS2X_DECOMP(0x2F1EF0, strtokQuoted, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0), delims = arg(ctx, 1);
    auto sb = [&](uint32_t p) { return static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(g.ld8(p)))); };
    uint32_t p;
    if (s != 0)
    {
        jal(rdram, ctx, runtime, 0x3129C8u, {0x71B648u, s});
        p = 0x71B648u;
    }
    else
    {
        p = g.ld32(0x71B640u);
        if (p == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    if (g.ld8(p) == 0)
    {
        ret(ctx, 0);
        return;
    }
    for (;;)
    {
        const uint32_t c = sb(p);
        ++p;
        if (jal(rdram, ctx, runtime, 0x3126DCu, {delims, c}) == 0)
            break;
        if (g.ld8(p - 1) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    uint32_t tok;
    const bool quoted = sb(p - 1) == 0x22u;
    const uint32_t stops = quoted ? 0x6B0150u : delims;
    tok = quoted ? p : p - 1;
    for (;;)
    {
        const uint32_t c = sb(p);
        ++p;
        if (jal(rdram, ctx, runtime, 0x3126DCu, {stops, c}) != 0)
            break;
    }
    g.st32(0x71B640u, g.ld8(p - 1) == 0 ? 0u : p);
    g.st8(p - 1, 0);
    ret(ctx, tok);
}
} // namespace fn_002f1ef0

// ===== 0x2F2010 CountSlashes (was 002f2010_CountSlashes.cpp) =====
// 0x2F2010 CountSlashes(s): the number of '/' characters in the string s.
#include "ps2x_decomp.h"
namespace fn_002f2010 {
PS2X_DECOMP(0x2F2010, CountSlashes, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t n = 0;
    for (uint32_t p = arg(ctx, 0); g.ld8(p) != 0; ++p)
        if (g.ld8(p) == '/')
            ++n;
    ret(ctx, n);
}
} // namespace fn_002f2010

// ===== 0x2F2058 MakeFullPath (was 002f2058_MakeFullPath.cpp) =====
// 0x2F2058 MakeFullPath (i, path, out): 0 when path is 0x80 bytes or more (strlen 0x312AE0); out = channel i's current directory (+0x808 of the
// 0x71B748 table), or "/" for an absolute path; then each '/'-separated part (strtok 0x2F1EF0): "." is skipped, ".."
// drops the last directory (0 when there is none: strrchr 0x317420), others are appended with a '/' (strcat 0x3125AC);
// the trailing '/' is removed unless out is "/"; 1
#include "decomp_d.h"
namespace fn_002f2058 {
PS2X_DECOMP(0x2F2058, MakeFullPath, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t i = arg(ctx, 0), path = arg(ctx, 1), out = arg(ctx, 2);
    const uint32_t slash = 0x6B0158u, dot = 0x6B0140u, dotdot = 0x6B0148u;
    jal(rdram, ctx, runtime, 0x312AE0u, {path});
    if (!(reg64(ctx, 2) < 0x80))
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x3129C8u, {out, i * 0x898u + 0x71BF50u});
    uint64_t part;
    if (static_cast<int8_t>(g.ld8(path)) == '/')
    {
        const uint8_t c0 = g.ld8(slash), c1 = g.ld8(slash + 1);
        g.st8(out, c0);
        g.st8(out + 1, c1);
        jal(rdram, ctx, runtime, 0x2F1EF0u, {path + 1, slash});
    }
    else
        jal(rdram, ctx, runtime, 0x2F1EF0u, {path, slash});
    part = reg64(ctx, 2);
    while (part != 0)
    {
        const uint32_t p = static_cast<uint32_t>(part);
        jal(rdram, ctx, runtime, 0x31287Cu, {p, dot});
        if (reg64(ctx, 2) != 0)
        {
            jal(rdram, ctx, runtime, 0x31287Cu, {p, dotdot});
            if (reg64(ctx, 2) == 0)
            {
                const uint32_t len = jal(rdram, ctx, runtime, 0x312AE0u, {out});
                g.st8(len + out - 1, 0);
                jal(rdram, ctx, runtime, 0x317420u, {out, '/'});
                if (reg64(ctx, 2) == 0)
                {
                    ret(ctx, 0);
                    return;
                }
                g.st8(reg(ctx, 2) + 1, 0);
            }
            else
            {
                jal(rdram, ctx, runtime, 0x3125ACu, {out, p});
                jal(rdram, ctx, runtime, 0x3125ACu, {out, slash});
            }
        }
        jal(rdram, ctx, runtime, 0x2F1EF0u, {0u, slash});
        part = reg64(ctx, 2);
    }
    jal(rdram, ctx, runtime, 0x31287Cu, {out, slash});
    if (reg64(ctx, 2) != 0)
    {
        const uint32_t last = jal(rdram, ctx, runtime, 0x317420u, {out, '/'});
        g.st8(last, 0);
    }
    ret(ctx, 1);
}
} // namespace fn_002f2058

// ===== 0x2F21E0 InitChannels71B748 (was 002f21e0_InitChannels71B748.cpp) =====
// 0x2F21E0 InitChannels71B748(): resets both 0x898-byte records of the table at 0x71B748: +0x800 and +0x804 = -1,
// +0x888 = 1, +0x88C..+0x894 = 0, and the 2 bytes at +0x808 = the 2 bytes at 0x6B0158. Returns 1.
#include "ps2x_decomp.h"
namespace fn_002f21e0 {
PS2X_DECOMP(0x2F21E0, InitChannels71B748, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    for (uint32_t i = 0; i < 2; ++i)
    {
        const uint32_t p = 0x71B748u + 0x808 + i * 0x898u;
        g.st32(p - 8, 0xFFFFFFFFu);
        g.st32(p - 4, 0xFFFFFFFFu);
        g.st32(p + 0x8C, 0);
        g.st32(p + 0x80, 1);
        g.st32(p + 0x84, 0);
        g.st32(p + 0x88, 0);
        const uint8_t c0 = g.ld8(0x6B0158u), c1 = g.ld8(0x6B0159u);
        g.st8(p, c0);
        g.st8(p + 1, c1);
    }
    ret(ctx, 1);
}
} // namespace fn_002f21e0

// ===== 0x2F2240 InitChannel71B748 (was 002f2240_InitChannel71B748.cpp) =====
// 0x2F2240 InitChannel71B748(i): resets record i (0x898 bytes) of the table at 0x71B748 (see 0x2F21E0
// InitChannels71B748): +0x800 and +0x804 = -1, +0x894 = 0, +0x888 = 1, +0x88C and +0x890 = 0, and the 2 bytes at
// +0x808 = the 2 bytes at 0x6B0158. Returns 1.
#include "ps2x_decomp.h"
namespace fn_002f2240 {
PS2X_DECOMP(0x2F2240, InitChannel71B748, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t r = 0x71B748u + arg(ctx, 0) * 0x898u;
    g.st32(r + 0x800, 0xFFFFFFFFu);
    g.st32(r + 0x804, 0xFFFFFFFFu);
    g.st32(r + 0x894, 0);
    g.st32(r + 0x888, 1);
    g.st32(r + 0x88C, 0);
    g.st32(r + 0x890, 0);
    const uint8_t c0 = g.ld8(0x6B0158u), c1 = g.ld8(0x6B0159u);
    g.st8(r + 0x808, c0);
    g.st8(r + 0x809, c1);
    ret(ctx, 1);
}
} // namespace fn_002f2240

// ===== 0x2F22A8 LookupBlock (was 002f22a8_LookupBlock.cpp) =====
// 0x2F22A8 LookupBlock (i, offset, err): the block entry for offset in channel i: the 0x100-entry page offset >> 16 (signed) is loaded into the
// channel's page (0x71B748 + i * 0x898) when it is not the current one (+0x804): 0x2F67B0(i, page, the page's sector from
// the 0x686340 table +0x50, 1), 0 with *err = 0x8101006F when that fails; then entry (offset / 256 - page * 256) of it:
// returned with *err = 0, or 0 with *err = 0x81019001 when negative
#include "decomp_d.h"
namespace fn_002f22a8 {
PS2X_DECOMP(0x2F22A8, LookupBlock, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t i = arg(ctx, 0), offset = arg(ctx, 1), err = arg(ctx, 2);
    const uint32_t header = i * 0x184u + 0x686340u, chan = i * 0x898u, pages = 0x71B748u;
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    const int32_t rounded = static_cast<int32_t>(offset) < 0 ? static_cast<int32_t>(offset + 0xFFFF) : static_cast<int32_t>(offset);
    const int32_t page = rounded >> 16;
    const int32_t block = (static_cast<int32_t>(offset) > -1 ? static_cast<int32_t>(offset) : static_cast<int32_t>(offset + 0xFF)) >> 8;
    const int32_t entry = block - static_cast<int32_t>(static_cast<uint32_t>(page) << 8);
    const uint32_t currentAt = chan + pages + 0x804;
    if (static_cast<int32_t>(g.ld32(currentAt)) != page)
    {
        jal(rdram, ctx, runtime, 0x2F67B0u, {i, chan + pages, g.ld32(header + 0x50 + (static_cast<uint32_t>(page) << 2)), 1u});
        if (reg64(ctx, 2) == 0)
        {
            g.st32(err, 0x8101006Fu);
            ret(ctx, 0);
            return;
        }
        g.st32(currentAt, static_cast<uint32_t>(page));
    }
    const uint32_t v = g.ld32((static_cast<uint32_t>(entry) << 2) + chan + pages);
    if (static_cast<int32_t>(v) >= 0)
    {
        g.st32(err, 0);
        ret(ctx, v);
        return;
    }
    g.st32(err, 0x81019001u);
    ret(ctx, 0);
}
} // namespace fn_002f22a8

// ===== 0x2F23C8 FlushChannel (was 002f23c8_FlushChannel.cpp) =====
// 0x2F23C8 FlushChannel (i): channel i (0x898 bytes each) of the table at 0x71B748: when +0x800 (bytes waiting) > 0 and +0x894 is 1,
// 0x2F67F0(i, channel + 0x400, waiting, 1) must work (else 0); then +0x894 = 0 and 1
#include "decomp_d.h"
namespace fn_002f23c8 {
PS2X_DECOMP(0x2F23C8, FlushChannel, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t i = arg(ctx, 0);
    const uint32_t ch = 0x71B748u + i * 0x898u;
    const uint32_t waiting = g.ld32(ch + 0x800);
    if (static_cast<int32_t>(waiting) > 0 && g.ld32(ch + 0x894) == 1)
    {
        jal(rdram, ctx, runtime, 0x2F67F0u, {i, ch + 0x400, waiting, 1u});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    g.st32(0x71B748u + i * 0x898u + 0x894, 0);
    ret(ctx, 1);
}
} // namespace fn_002f23c8

// ===== 0x2F2458 LookupBlockData (was 002f2458_LookupBlockData.cpp) =====
// 0x2F2458 LookupBlockData (i, offset, err): b = LookupBlock (0x2F22A8(i, offset, err)); 0 when that set *err; when block b is not the one held
// (channel i's +0x800 of the 0x71B748 table) it is flushed (0x2F23C8(i)) and read (0x2F67B0(i, +0x400 buffer, b, 1)), 0
// with *err = 0x8101006F when either fails; returns word (offset % 256) of the buffer with *err = 0
#include "decomp_d.h"
namespace fn_002f2458 {
PS2X_DECOMP(0x2F2458, LookupBlockData, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint32_t i = arg(ctx, 0), offset = arg(ctx, 1), err = arg(ctx, 2);
    const int32_t rounded = static_cast<int32_t>(offset) > -1 ? static_cast<int32_t>(offset) : static_cast<int32_t>(offset + 0xFF);
    const int32_t word = static_cast<int32_t>(offset - (static_cast<uint32_t>(rounded >> 8) << 8));
    setReg64(ctx, 7, reg64(ctx, 5)); // a3 = offset too, as the game leaves it
    jal(rdram, ctx, runtime, 0x2F22A8u);
    const uint64_t b = reg64(ctx, 2);
    if (g.ld32(err) != 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t chan = i * 0x898u, table = 0x71B748u;
    const uint32_t heldAt = chan + table + 0x800;
    if (sext(g.ld32(heldAt)) != b)
    {
        jal(rdram, ctx, runtime, 0x2F23C8u, {i});
        bool ok = reg64(ctx, 2) != 0;
        if (ok)
        {
            setReg(ctx, 4, i);
            setReg(ctx, 5, chan + table + 0x400);
            setReg64(ctx, 6, b);
            setReg(ctx, 7, 1);
            jal(rdram, ctx, runtime, 0x2F67B0u);
            ok = reg64(ctx, 2) != 0;
        }
        if (!ok)
        {
            g.st32(err, 0x8101006Fu);
            ret(ctx, 0);
            return;
        }
        g.st32(heldAt, static_cast<uint32_t>(b));
    }
    const uint32_t v = g.ld32(table + (static_cast<uint32_t>(word) << 2) + chan + 0x400);
    g.st32(err, 0);
    ret(ctx, v);
}
} // namespace fn_002f2458

// ===== 0x2F2570 NextOrError (was 002f2570_NextOrError.cpp) =====
// 0x2F2570 NextOrError (a, b, &err): r = 0x2F2458(a, b, &err); when r is 0x7FFFFFFF, err = 0x81019002; returns r
#include "decomp_d.h"
namespace fn_002f2570 {
PS2X_DECOMP(0x2F2570, NextOrError, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t err = arg(ctx, 2);
    jal(rdram, ctx, runtime, 0x2F2458u);
    if (reg64(ctx, 2) == 0x7FFFFFFFu)
        g.st32(err, 0x81019002u);
    retVoid(ctx);
}
} // namespace fn_002f2570

// ===== 0x2F25B8 CallWithErrorCode (was 002f25b8_CallWithErrorCode.cpp) =====
// 0x2F25B8 CallWithErrorCode (a, b, &error): r = 0x2F2570(a, b, &error); 0 when error is set; when r is -1 sets error = 0x81010059
// and returns -1; else returns r & 0x7FFFFFFF
#include "decomp_d.h"
namespace fn_002f25b8 {
PS2X_DECOMP(0x2F25B8, CallWithErrorCode, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t error = arg(ctx, 2);
    jal(rdram, ctx, runtime, 0x2F2570u);
    const uint64_t r = reg64(ctx, 2);
    if (g.ld32(error) != 0)
    {
        ret(ctx, 0);
        return;
    }
    if (r == ~0ull)
    {
        g.st32(error, 0x81010059u);
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    setReg64(ctx, 2, r & 0x7FFFFFFFull);
    retVoid(ctx);
}
} // namespace fn_002f25b8

// ===== 0x2F2620 SetBlockData (was 002f2620_SetBlockData.cpp) =====
// 0x2F2620 SetBlockData (i, offset, value, err): as LookupBlockData, b = LookupBlock (0x2F22A8(i, offset, err)) and block b brought in (flushed
// 0x2F23C8 and read 0x2F67B0 when it is not the one held; 0 with *err = 0x8101006F when that fails); then word (offset %
// 256) of the buffer = value, the dirty flag (+0x894) = 1, *err = 0 and 1
#include "decomp_d.h"
namespace fn_002f2620 {
PS2X_DECOMP(0x2F2620, SetBlockData, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xA0);
    const uint32_t i = arg(ctx, 0), offset = arg(ctx, 1), value = arg(ctx, 2), err = arg(ctx, 3);
    const int32_t rounded = static_cast<int32_t>(offset) > -1 ? static_cast<int32_t>(offset) : static_cast<int32_t>(offset + 0xFF);
    const int32_t word = static_cast<int32_t>(offset - (static_cast<uint32_t>(rounded >> 8) << 8));
    setReg(ctx, 6, err);
    jal(rdram, ctx, runtime, 0x2F22A8u);
    const uint64_t b = reg64(ctx, 2);
    if (g.ld32(err) != 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t chan = i * 0x898u, table = 0x71B748u;
    const uint32_t heldAt = chan + table + 0x800;
    if (sext(g.ld32(heldAt)) != b)
    {
        jal(rdram, ctx, runtime, 0x2F23C8u, {i});
        bool ok = reg64(ctx, 2) != 0;
        if (ok)
        {
            setReg(ctx, 4, i);
            setReg(ctx, 5, chan + table + 0x400);
            setReg64(ctx, 6, b);
            setReg(ctx, 7, 1);
            jal(rdram, ctx, runtime, 0x2F67B0u);
            ok = reg64(ctx, 2) != 0;
        }
        if (!ok)
        {
            g.st32(err, 0x8101006Fu);
            ret(ctx, 0);
            return;
        }
        g.st32(heldAt, static_cast<uint32_t>(b));
    }
    g.st32(table + (static_cast<uint32_t>(word) << 2) + chan + 0x400, value);
    g.st32(table + chan + 0x894, 1);
    g.st32(err, 0);
    ret(ctx, 1);
}
} // namespace fn_002f2620

// ===== 0x2F2750 FindFreeBlock (was 002f2750_FindFreeBlock.cpp) =====
// 0x2F2750 FindFreeBlock (i, err): scans channel i's blocks from its cursor (+0x890 of the 0x71B748 table) up to the block count (+0x170 of the
// 0x686340 table) for one whose entry (LookupBlockData 0x2F2458) has bit 31 clear: it becomes the cursor and is returned
// (*err = 0); a lookup error stops the scan (0); at the end the scan restarts once from 0, then *err = 0x8101001C and 0
#include "decomp_d.h"
namespace fn_002f2750 {
PS2X_DECOMP(0x2F2750, FindFreeBlock, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xB0);
    const uint32_t i = arg(ctx, 0), err = arg(ctx, 1);
    const uint32_t header = i * 0x184u + 0x686340u, cursorAt = i * 0x898u + 0x71BFD8u;
    g.st32(err, 0);
    int32_t count = static_cast<int32_t>(g.ld32(header + 0x170));
    for (;;)
    {
        for (int32_t b = static_cast<int32_t>(g.ld32(cursorAt)); b < count;)
        {
            jal(rdram, ctx, runtime, 0x2F2458u, {i, static_cast<uint32_t>(b), err});
            const uint64_t entry = reg64(ctx, 2);
            if (g.ld32(err) != 0)
            {
                ret(ctx, 0);
                return;
            }
            if ((entry & 0xFFFFFFFF80000000ull) == 0)
            {
                g.st32(err, 0);
                g.st32(cursorAt, static_cast<uint32_t>(b));
                ret(ctx, static_cast<uint32_t>(b));
                return;
            }
            count = static_cast<int32_t>(g.ld32(header + 0x170));
            ++b;
        }
        if (g.ld32(cursorAt) == 0)
            break;
        g.st32(cursorAt, 0);
    }
    g.st32(err, 0x8101001Cu);
    ret(ctx, 0);
}
} // namespace fn_002f2750

// ===== 0x2F2880 CountUsedBlocks (was 002f2880_CountUsedBlocks.cpp) =====
// 0x2F2880 CountUsedBlocks (i, &err): err = 0; for every block number from channel i's +0x890 (0x898-byte channels at 0x71B748) below the
// limit +0x170 of table entry i (0x184 bytes each at 0x686340): r = 0x2F2458(i, block, &err); 0 as soon as err is set;
// counts the blocks whose r has the top bit clear; returns the count
#include "decomp_d.h"
namespace fn_002f2880 {
PS2X_DECOMP(0x2F2880, CountUsedBlocks, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t i = arg(ctx, 0), err = arg(ctx, 1);
    const uint32_t entry = i * 0x184u + 0x686340u;
    g.st32(err, 0);
    uint32_t block = g.ld32(0x71B748u + i * 0x898u + 0x890);
    uint32_t count = 0;
    while (static_cast<int32_t>(block) < static_cast<int32_t>(g.ld32(entry + 0x170)))
    {
        jal(rdram, ctx, runtime, 0x2F2458u, {i, block, err});
        const uint64_t r = reg64(ctx, 2);
        if (g.ld32(err) != 0)
        {
            ret(ctx, 0);
            return;
        }
        if ((r & 0xFFFFFFFF80000000ull) == 0)
            ++count;
        ++block;
    }
    ret(ctx, count);
}
} // namespace fn_002f2880

// ===== 0x2F2958 ReadDirEntry (was 002f2958_ReadDirEntry.cpp) =====
// 0x2F2958 ReadDirEntry (i, out, sector, index): follows the chain from sector two entries per sector (0x2F25B8(i, sector, &err) gives the next;
// 0x81010002 for the end (0x81010059), any other error is returned) to the one holding entry index; that sector is read
// (0x2F6D78(i, 0x71C880, sector, 1); 0x8101006F when it fails) and its 0x200-byte entry copied to out (32 bytes at a time),
// with out[0x5F] = 0; 0
#include "decomp_d.h"
namespace fn_002f2958 {
PS2X_DECOMP(0x2F2958, ReadDirEntry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t i = arg(ctx, 0), out = arg(ctx, 1), err = frame.at(0), buf = 0x71C880u;
    uint64_t sector = reg64(ctx, 6);
    int32_t index = static_cast<int32_t>(arg(ctx, 3));
    g.st32(err, 0);
    while (!(index < 2))
    {
        setReg(ctx, 4, i);
        setReg64(ctx, 5, sector);
        setReg(ctx, 6, err);
        jal(rdram, ctx, runtime, 0x2F25B8u);
        sector = reg64(ctx, 2);
        const uint32_t e = g.ld32(err);
        if (e == 0x81010059u)
        {
            ret(ctx, 0x81010002u);
            return;
        }
        if (e != 0)
        {
            ret(ctx, e);
            return;
        }
        index -= 2;
    }
    setReg(ctx, 4, i);
    setReg(ctx, 5, buf);
    setReg64(ctx, 6, sector);
    setReg(ctx, 7, 1);
    jal(rdram, ctx, runtime, 0x2F6D78u);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0x8101006Fu);
        return;
    }
    const uint32_t from = (static_cast<uint32_t>(index) << 9) + buf;
    for (uint32_t k = 0; k < 0x200; k += 0x20)
    {
        const uint64_t d0 = g.ldu64(from + k), d1 = g.ldu64(from + k + 8), d2 = g.ldu64(from + k + 0x10),
                       d3 = g.ldu64(from + k + 0x18);
        g.stu64(out + k, d0);
        g.stu64(out + k + 8, d1);
        g.stu64(out + k + 0x10, d2);
        g.stu64(out + k + 0x18, d3);
    }
    g.st8(out + 0x5F, 0);
    ret(ctx, 0);
}
} // namespace fn_002f2958

// ===== 0x2F2AD8 CountChain (was 002f2ad8_CountChain.cpp) =====
// 0x2F2AD8 CountChain (a, start): follows the chain from start with 0x2F2570(a, x, &err) (a 0x40-byte stack frame) and counts the links: 0 for
// start -1; returns err when one is set, the count when the chain ends (-1), keeps going on negative links (top bit
// cleared), else 0x81019002
#include "decomp_d.h"
namespace fn_002f2ad8 {
PS2X_DECOMP(0x2F2AD8, CountChain, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t a = arg(ctx, 0);
    const uint32_t err = frame.at(0);
    uint64_t x = reg64(ctx, 5);
    if (x == ~0ull)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t count = 1;
    for (;;)
    {
        setReg(ctx, 4, a);
        setReg64(ctx, 5, x);
        setReg(ctx, 6, err);
        jal(rdram, ctx, runtime, 0x2F2570u);
        x = reg64(ctx, 2);
        if (g.ld32(err) != 0)
        {
            ret(ctx, g.ld32(err));
            return;
        }
        if (x == ~0ull)
        {
            ret(ctx, count);
            return;
        }
        // PS2RECOMP-QUIRK: bltz on the link tests only its low 32 bits here; the real EE tests the whole 64-bit register
        if (static_cast<int32_t>(x) >= 0)
        {
            ret(ctx, 0x81019002u);
            return;
        }
        ++count;
        x &= 0x7FFFFFFFu;
    }
}
} // namespace fn_002f2ad8

// ===== 0x2F2B68 Call2F7248Rect (was 002f2b68_Call2F7248Rect.cpp) =====
// 0x2F2B68 Call2F7248Rect (a, src): builds {w = src->+0x28, h = src->+0x2C (16-bit), (src->+0x30 << 10) / w, 1} at the bottom
// of its 0x20-byte frame and returns 0x2F7248(a, that, w, h, w, 1) (signed divide; by 0: the game's break 7)
#include "decomp_d.h"
namespace fn_002f2b68 {
PS2X_DECOMP(0x2F2B68, Call2F7248Rect, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), src = arg(ctx, 1);
    const Frame frame(ctx, 0x20);
    const uint32_t sp = frame.at(0);
    const uint32_t v = g.ld32(src + 0x30) << 10;
    const uint32_t w = g.ld16(src + 0x28), h = g.ld16(src + 0x2C);
    const uint32_t q = divLo(ctx, v, w);
    g.st32(sp, w);
    g.st32(sp + 4, h);
    if (w == 0)
        divZeroBreak(rdram, ctx, runtime);
    g.st32(sp + 0xC, 1);
    g.st32(sp + 8, q);
    jal(rdram, ctx, runtime, 0x2F7248u, {a, sp, w, h, w, 1u});
    retVoid(ctx);
}
} // namespace fn_002f2b68

// ===== 0x2F2BC0 CheckMemoryCard (was 002f2bc0_CheckMemoryCard.cpp) =====
// 0x2F2BC0 CheckMemoryCard (port, info): checks the memory card in port (0 / 1). info (3 words, may be 0) gets type, formatted, free.
// Card state 0x71B748 + port*0x898 (+0x888 changed, +0x88C formatted, +0x808 current directory), superblock 0x686340 +
// port*0x184. When the card is new or changed: reads its superblock, checks "Sony PS2 Memory Card Format" and version
// 1.1 or later, sets up the cluster tables, counts the free clusters, and looks for "." and ".." in the root directory.
// Returns 0, 0x81019003 (a new card), the directory reader's error, or 0x81010013 / 0x6F / 0x86 / 0x2F (no card, unreadable,
// too old, unformatted)
#include "decomp_d.h"
namespace fn_002f2bc0 {
PS2X_DECOMP(0x2F2BC0, CheckMemoryCard, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x2C0);
    const uint32_t sp = frame.at(0);
    const uint32_t port = arg(ctx, 0), info = arg(ctx, 1);
    const uint32_t super = 0x686340u + port * 0x184;        // the card's superblock
    const uint32_t card = 0x71B748u + port * 0x898;         // the card's state
    const uint32_t entry = sp + 0x10;                       // a directory entry (+0 mode, +0x40 name)
    const uint32_t error = sp + 0x210;

    if (jal(rdram, ctx, runtime, 0x2F7DE8u, {port}) == 0)
    {
        ret(ctx, 0x81010013u);
        return;
    }
    if (info != 0)
    {
        g.st32(info + 4, 0);
        g.st32(info + 0, 0);
        g.st32(info + 8, 0);
    }
    const uint32_t state = jal(rdram, ctx, runtime, 0x2F6538u, {port});
    if (state == 0)
    {
        ret(ctx, 0x81010013u);
        return;
    }
    if (state == 2) // another card was put in
    {
        jal(rdram, ctx, runtime, 0x2F7560u, {port});
        g.st32(card + 0x888, 1);
    }
    if (g.ld32(card + 0x888) != 0)
    {
        if (jal(rdram, ctx, runtime, 0x2F6518u, {port, sp}) == 0 || g.ld32(sp) == 0)
        {
            ret(ctx, 0x8101006Fu);
            return;
        }
        g.st32(card + 0x894, 0);
        g.st32(card + 0x800, 0xFFFFFFFFu);
        g.st32(card + 0x804, 0xFFFFFFFFu);
        g.st32(card + 0x890, 0);
        g.st8(card + 0x808, g.ld8(0x6B0158u)); // current directory "/"
        g.st8(card + 0x809, g.ld8(0x6B0159u));
        if (jal(rdram, ctx, runtime, 0x2F6578u, {port}) == 0) // read the superblock
        {
            ret(ctx, 0x8101006Fu);
            return;
        }
        if (info != 0)
            g.st32(info, 2);
        if (jal(rdram, ctx, runtime, 0x312DE0u, {super, 0x6B0160u, 0x1B}) != 0) // "Sony PS2 Memory Card Format"
        {
            if (info != 0)
                g.st32(info + 4, 0);
            ret(ctx, 0x8101002Fu);
            return;
        }
        const int32_t version = (static_cast<int8_t>(g.ld8(super + 0x1C)) - '0') * 10 + static_cast<int8_t>(g.ld8(super + 0x1E)) - '0';
        if (version < 11)
        {
            ret(ctx, 0x81010086u);
            return;
        }
        jal(rdram, ctx, runtime, 0x2F2B68u, {port, super});
        jal(rdram, ctx, runtime, 0x2F7220u, {port, g.ld32(super + 0x44), g.ld32(super + 0x40)}); // the backup blocks
        jal(rdram, ctx, runtime, 0x2F7728u, {port});
        const int32_t clusters = static_cast<int32_t>(g.ld32(super + 0x30));
        const int32_t mark = (clusters / 1000) * 1000 + 1;
        int32_t freeClusters = 0;
        uint32_t cluster = g.ld32(super + 0x34);
        for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(super + 0x38)); ++i, ++cluster)
        {
            if (freeClusters == mark)
                g.st32(super + 0x170, cluster - g.ld32(super + 0x34));
            if (jal(rdram, ctx, runtime, 0x2F6E00u, {port, cluster}) == 0)
                ++freeClusters;
        }
        // the root directory must start with "." and ".."
        for (uint32_t index = 0; index < 2; ++index)
        {
            const uint32_t r = jal(rdram, ctx, runtime, 0x2F2958u, {port, entry, g.ld32(super + 0x3C), index});
            g.st32(error, r);
            if (r != 0)
            {
                ret(ctx, r);
                return;
            }
            if ((g.ld16(entry) & 0x8000) == 0 ||
                jal(rdram, ctx, runtime, 0x31287Cu, {entry + 0x40, index == 0 ? 0x6B0140u : 0x6B0148u}) != 0) // "." / ".."
            {
                ret(ctx, 0x8101002Fu);
                return;
            }
        }
        g.st32(card + 0x88C, 1);
    }
    if (g.ld32(card + 0x88C) == 0)
    {
        ret(ctx, 0x8101002Fu);
        return;
    }
    if (info != 0)
    {
        const uint32_t freeSpace = jal(rdram, ctx, runtime, 0x2F2880u, {port, error});
        if (g.ld32(error) != 0)
        {
            ret(ctx, g.ld32(error));
            return;
        }
        g.st32(info, 2);
        g.st32(info + 4, g.ld32(card + 0x88C));
        g.st32(info + 8, freeSpace);
    }
    if (g.ld32(card + 0x888) != 0)
    {
        g.st32(card + 0x888, 0);
        ret(ctx, 0x81019003u);
        return;
    }
    ret(ctx, 0);
}
} // namespace fn_002f2bc0

// ===== 0x2F2F58 FormatMemoryCard (was 002f2f58_FormatMemoryCard.cpp) =====
// 0x2F2F58 FormatMemoryCard (port): formats the memory card in port. Resets the card state (0x71B748 + port*0x898: +0 / +0x400 the
// indirect and FAT cluster buffers, +0x808 current directory) and builds a new superblock (0x686340 + port*0x184) from the
// card's geometry (on the stack: page size, pages per block, pages): "Sony PS2 Memory Card Format 1.2.0.0", 1 KB clusters,
// the two backup blocks (the last good blocks), the indirect FAT cluster list (+0x50), FAT clusters all free (-1), the
// allocatable clusters (bad ones marked 0xFFFFFFFD), then the root directory ("." and "..") in its first cluster. Writes it
// all back and checks the card again (0x2F2BC0). Returns 0, 0x81019001 (too few good clusters), 0x81010013 / 0x6F (no card,
// card error), or a callee's error
#include "decomp_d.h"
namespace fn_002f2f58 {
PS2X_DECOMP(0x2F2F58, FormatMemoryCard, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xE0);
    const uint32_t sp = frame.at(0);
    const uint32_t port = arg(ctx, 0);
    const uint32_t super = 0x686340u + port * 0x184; // the superblock
    const uint32_t card = 0x71B748u + port * 0x898;  // the card state
    const uint32_t ifcList = super + 0x50;           // indirect FAT clusters
    const uint32_t error = sp + 0x30;
    const uint32_t clock = sp + 0x10;                // BCD second +1, minute +2, hour +3, day +5, month +6, year +7
    const uint32_t dirBuf = 0x71C880u;               // one cluster: two directory entries of 0x200
    const uint32_t kCardError = 0x8101006Fu;

    if (jal(rdram, ctx, runtime, 0x2F7DE8u, {port}) == 0)
    {
        ret(ctx, 0x81010013u);
        return;
    }
    g.st32(card + 0x894, 0);
    g.st32(card + 0x800, 0xFFFFFFFFu);
    g.st32(card + 0x804, 0xFFFFFFFFu);
    g.st32(card + 0x890, 0);
    g.st8(card + 0x808, g.ld8(0x6B0158u)); // current directory "/"
    g.st8(card + 0x809, g.ld8(0x6B0159u));
    if (jal(rdram, ctx, runtime, 0x2F6518u, {port, sp}) == 0 || jal(rdram, ctx, runtime, 0x2F6578u, {port}) == 0)
    {
        ret(ctx, kCardError);
        return;
    }
    if (jal(rdram, ctx, runtime, 0x312DE0u, {super, 0x6B0160u, 0x1B}) != 0) // never formatted: no bad blocks known
    {
        for (int32_t i = 31; i >= 0; --i)
            g.st32(super + 0xD0 + i * 4, 0xFFFFFFFFu);
        if (jal(rdram, ctx, runtime, 0x2F6E48u, {port, sp, super + 0xD0}) == 0)
        {
            ret(ctx, kCardError);
            return;
        }
    }

    // the superblock
    jal(rdram, ctx, runtime, 0x3124F4u, {super, 0, 0x28}); // memset
    for (uint32_t i = 0; i < 0x1C; ++i)
        g.st8(super + i, g.ld8(0x6B0160u + i)); // "Sony PS2 Memory Card Format"
    jal(rdram, ctx, runtime, 0x3125ACu, {super, 0x6B0180u}); // strcat " 1.2.0.0"
    // div: PS2RECOMP-QUIRK: by 0 gives lo = dividend < 0 ? 1 : -1 (divu: 0xFFFFFFFF), and the game's break 7 goes to
    // handleBreak and the game keeps going; on the PS2 the break traps first (the divisions without a break are undefined there).
    const uint32_t pageSize = g.ld32(sp);
    const uint32_t pagesPerCluster = divLo(ctx, 0x400, pageSize);
    if (pageSize == 0)
        divZeroBreak(rdram, ctx, runtime);
    g.st16(super + 0x28, g.ld16(sp));
    g.st16(super + 0x2E, 0xFF00);
    g.st16(super + 0x2C, g.ld16(sp + 4));
    g.st16(super + 0x2A, pagesPerCluster);
    const uint32_t clusters = divLo(ctx, g.ld32(sp + 8), pagesPerCluster & 0xFFFF);
    g.st32(super + 0x154, 0x400);
    g.st8(super + 0x150, 2);
    g.st8(super + 0x151, 0x2B);
    g.st32(super + 0x158, 0x100);
    g.st32(super + 0x3C, 0);
    g.st32(super + 0x48, 0);
    g.st32(super + 0x4C, 0);
    g.st32(super + 0x170, 0);
    const uint32_t clustersPerBlock = divuLo(ctx, g.ld16(super + 0x2C), g.ld16(super + 0x2A));
    g.st32(super + 0x30, clusters);
    g.st32(super + 0x180, 0xFFFFFFFFu);
    g.st32(super + 0x164, 0);
    g.st32(super + 0x168, 0);
    g.st32(super + 0x16C, 0);
    g.st32(super + 0x174, 0xFFFFFFFFu);
    g.st32(super + 0x178, 0xFFFFFFFFu);
    g.st32(super + 0x17C, 0xFFFFFFFFu);
    const uint32_t blocks = divLo(ctx, g.ld32(sp + 8), g.ld32(sp + 4));
    g.st32(super + 0x15C, clustersPerBlock);
    // the backup blocks: the last two good blocks
    g.st32(super + 0x40, blocks - 1);
    while (jal(rdram, ctx, runtime, 0x2F6DB8u, {port, g.ld32(super + 0x40)}) != 0)
        g.st32(super + 0x40, g.ld32(super + 0x40) - 1);
    g.st32(super + 0x44, g.ld32(super + 0x40) - 1);
    while (jal(rdram, ctx, runtime, 0x2F6DB8u, {port, g.ld32(super + 0x44)}) != 0)
        g.st32(super + 0x44, g.ld32(super + 0x44) - 1);
    jal(rdram, ctx, runtime, 0x2F7220u, {port, g.ld32(super + 0x44), g.ld32(super + 0x40)});

    // how many FAT clusters (1 KB of 4-byte entries) and indirect FAT clusters; the first cluster after block 0
    const auto kilo = [](uint32_t bytes) { return static_cast<int32_t>(bytes) / 1024; };
    int32_t fatClusters = kilo(g.ld32(super + 0x30) * 4 - 1) + 1;
    const uint32_t blockBytes = g.ld32(sp + 4) * g.ld32(sp);
    int32_t ifcClusters = kilo(static_cast<uint32_t>(fatClusters) * 4 - 1) + 1;
    uint32_t cluster = static_cast<uint32_t>(kilo(blockBytes));
    if (ifcClusters > 0x20)
    {
        ifcClusters = 0x20;
        fatClusters = 0x2000;
    }
    jal(rdram, ctx, runtime, 0x3124F4u, {ifcList, 0, 0x80});
    for (int32_t i = 0; i < ifcClusters; ++i, ++cluster) // the first good clusters hold the indirect FAT
    {
        uint32_t bad;
        do
        {
            bad = jal(rdram, ctx, runtime, 0x2F6E00u, {port, cluster});
            if (bad == 1)
                ++cluster;
        } while (bad != 0);
        g.st32(ifcList + i * 4, cluster);
    }

    // the FAT clusters, every entry free; their numbers go in the indirect FAT clusters (256 each)
    for (uint32_t i = 0; i < 0x400; i += 4)
        g.st32(card + i, 0xFFFFFFFFu);
    for (uint32_t i = 0; i < 0x400; i += 4)
        g.st32(card + 0x400 + i, 0xFFFFFFFFu);
    uint32_t filled = 0, ifcIndex = 0;
    for (int32_t left = fatClusters - 1; left >= 0; --left, ++cluster)
    {
        while (jal(rdram, ctx, runtime, 0x2F6E00u, {port, cluster}) != 0)
            ++cluster;
        if (jal(rdram, ctx, runtime, 0x2F67F0u, {port, card + 0x400, cluster, 1}) == 0)
        {
            ret(ctx, kCardError);
            return;
        }
        g.st32(card + filled * 4, cluster);
        ++filled;
        if (filled >= 0x100 || left == 0)
        {
            if (jal(rdram, ctx, runtime, 0x2F67F0u, {port, card, g.ld32(ifcList + ifcIndex * 4), 1}) == 0)
            {
                ret(ctx, kCardError);
                return;
            }
            ++ifcIndex;
            for (uint32_t i = 0; i < 0x400; i += 4)
                g.st32(card + i, 0xFFFFFFFFu);
            filled = 0;
        }
    }

    // the allocatable clusters: up to the second backup block; bad ones marked, the rest free
    uint32_t pagesPerCluster16 = g.ld16(super + 0x2A);
    g.st32(super + 0x34, cluster);
    if (pagesPerCluster16 == 0)
        divZeroBreak(rdram, ctx, runtime);
    const int32_t mark = static_cast<int32_t>(g.ld32(super + 0x30)) / 1000 * 1000 + 1;
    g.st32(super + 0x38, divLo(ctx, g.ld32(super + 0x44) * g.ld16(super + 0x2C), pagesPerCluster16) - cluster);
    int32_t good = 0;
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(super + 0x38)); ++i, ++cluster)
    {
        if (good == mark)
            g.st32(super + 0x170, cluster - g.ld32(super + 0x34));
        if (jal(rdram, ctx, runtime, 0x2F6E00u, {port, cluster}) == 1)
        {
            jal(rdram, ctx, runtime, 0x2F2620u, {port, static_cast<uint32_t>(i), 0xFFFFFFFDu, error}); // bad
            if (g.ld32(error) != 0)
            {
                ret(ctx, g.ld32(error));
                return;
            }
        }
        else
        {
            if (good == 0)
                g.st32(super + 0x34, cluster);
            jal(rdram, ctx, runtime, 0x2F2620u, {port, static_cast<uint32_t>(i), 0x7FFFFFFFu, error}); // free
            ++good;
            if (g.ld32(error) != 0)
            {
                ret(ctx, g.ld32(error));
                return;
            }
        }
    }
    if (good < mark)
    {
        ret(ctx, 0x81019001u);
        return;
    }
    pagesPerCluster16 = g.ld16(super + 0x2A);
    if (pagesPerCluster16 == 0)
        divZeroBreak(rdram, ctx, runtime);
    g.st32(super + 0x38, divLo(ctx, g.ld32(super + 0x44) * g.ld16(super + 0x2C), pagesPerCluster16) - g.ld32(super + 0x34));
    const uint32_t root = jal(rdram, ctx, runtime, 0x2F2750u, {port, error}); // the root directory's cluster
    if (g.ld32(error) != 0)
    {
        ret(ctx, g.ld32(error));
        return;
    }
    if (root != 0)
    {
        jal(rdram, ctx, runtime, 0x323AF0u, {0x6B0190u, root}); // printf: the root is not the first cluster
        ret(ctx, 0x81019001u);
        return;
    }

    // the root directory: "." and ".."
    jal(rdram, ctx, runtime, 0x2F7860u, {port, clock});
    const auto bcd = [&](uint32_t at) { const uint32_t b = g.ld8(at); return (b >> 4) * 10 + (b & 15); };
    const auto dirEntry = [&](uint32_t e, uint32_t mode, uint32_t length, uint32_t name, uint32_t nameBytes) {
        g.st16(e, mode);
        g.st32(e + 4, length);
        g.st16(e + 0xE, bcd(clock + 7) + 2000); // created
        g.st8(e + 0xD, bcd(clock + 6));
        g.st8(e + 0xC, bcd(clock + 5));
        g.st8(e + 0xB, bcd(clock + 3));
        g.st8(e + 0xA, bcd(clock + 2));
        g.st8(e + 9, bcd(clock + 1));
        g.st16(e + 2, 0);
        g.st8(e + 8, 0);
        g.st32(e + 0x10, 0);
        g.st32(e + 0x14, 0);
        g.st64(e + 0x18, g.ld64(e + 8)); // modified = created
        g.st32(e + 0x20, 0);
        for (uint32_t i = 0; i < nameBytes; ++i)
            g.st8(e + 0x40 + i, g.ld8(name + i));
    };
    jal(rdram, ctx, runtime, 0x3124F4u, {dirBuf, 0, 0x200});
    dirEntry(dirBuf, 0x8427, 2, 0x6B0140u, 2);
    jal(rdram, ctx, runtime, 0x3124F4u, {dirBuf + 0x200, 0, 0x200});
    dirEntry(dirBuf + 0x200, 0xA426, 0, 0x6B0148u, 3);
    if (jal(rdram, ctx, runtime, 0x2F6D98u, {port, dirBuf, 0, 1}) == 0)
    {
        ret(ctx, kCardError);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F2620u, {port, 0, 0xFFFFFFFFu, error}); // the root's chain ends
    if (g.ld32(error) != 0)
    {
        ret(ctx, g.ld32(error));
        return;
    }
    if (jal(rdram, ctx, runtime, 0x2F6830u, {port}) == 0 || jal(rdram, ctx, runtime, 0x2F23C8u, {port}) == 0 ||
        jal(rdram, ctx, runtime, 0x2F6690u, {port}) == 0)
    {
        ret(ctx, kCardError);
        return;
    }
    g.st32(card + 0x888, 1);
    uint32_t r = jal(rdram, ctx, runtime, 0x2F2BC0u, {port, 0}); // check it again
    g.st32(error, r);
    if (r == 0x81019003u) // "a new card" is what a fresh format gives
    {
        g.st32(error, 0);
        r = 0;
    }
    ret(ctx, r);
}
} // namespace fn_002f2f58

// ===== 0x2F3888 InitPortRecord (was 002f3888_InitPortRecord.cpp) =====
// 0x2F3888 InitPortRecord (port): checks the port (0x2F7DE8; 0 gives 0x81010013), reads its info into a stack buffer (0x2F6518; 0 gives
// 0x8101006F), resets its 0x898-byte record at 0x71B748 (+0x800, +0x804 = -1; +0x88C, +0x890, +0x894 = 0; the 2-byte text
// at 0x6B0158 to +0x808), then sets up info+8 / info+4 slots with 0x2F7CB8(port, i) (0 gives 0x8101006F); returns 0
#include "decomp_d.h"
namespace fn_002f3888 {
PS2X_DECOMP(0x2F3888, InitPortRecord, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t sp = reg(ctx, 29), port = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2F7DE8u, {port});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0x81010013u);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F6518u, {port, sp});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0x8101006Fu);
        return;
    }
    const uint32_t slotSize = g.ld32(sp + 4), total = g.ld32(sp + 8);
    const uint32_t rec = 0x71B748u + port * 0x898;
    const uint32_t slots = divLo(ctx, total, slotSize);
    g.st32(rec + 0x894, 0);
    g.st32(rec + 0x800, 0xFFFFFFFFu);
    g.st32(rec + 0x804, 0xFFFFFFFFu);
    g.st32(rec + 0x890, 0);
    g.st32(rec + 0x88C, 0);
    const uint8_t c0 = g.ld8(0x6B0158u), c1 = g.ld8(0x6B0159u);
    g.st8(rec + 0x808, c0);
    g.st8(rec + 0x809, c1);
    if (slotSize == 0)
        divZeroBreak(rdram, ctx, runtime);
    for (int32_t i = 0; i < static_cast<int32_t>(slots); i++)
    {
        jal(rdram, ctx, runtime, 0x2F7CB8u, {port, static_cast<uint32_t>(i)});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0x8101006Fu);
            return;
        }
    }
    ret(ctx, 0);
}
} // namespace fn_002f3888

// ===== 0x2F3988 StartChannel (was 002f3988_StartChannel.cpp) =====
// 0x2F3988 StartChannel (i): 0x81010013 unless 0x2F7DE8(i) works; 0x81019003 unless 0x2F6538(i) works and channel i (0x898 bytes each at
// 0x71B748) +0x888 is not 1; 0x8101002F when +0x88C is 0; 0x81010013 unless 0x2F6558(i) works; else 0x2F7728(i) and 0
#include "decomp_d.h"
namespace fn_002f3988 {
PS2X_DECOMP(0x2F3988, StartChannel, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t i = arg(ctx, 0);
    const uint32_t ch = 0x71B748u + i * 0x898u;
    jal(rdram, ctx, runtime, 0x2F7DE8u, {i});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0x81010013u);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F6538u, {i});
    if (reg64(ctx, 2) == 0 || g.ld32(ch + 0x888) == 1)
    {
        ret(ctx, 0x81019003u);
        return;
    }
    if (g.ld32(ch + 0x88C) == 0)
    {
        ret(ctx, 0x8101002Fu);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F6558u, {i});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0x81010013u);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F7728u, {i});
    ret(ctx, 0);
}
} // namespace fn_002f3988

// ===== 0x2F3A30 CheckPath2F3A30 (was 002f3a30_CheckPath2F3A30.cpp) =====
// 0x2F3A30 CheckPath2F3A30 (a, b, path): 0x81010016 unless 0x2F2058(a, b, path) and 0x2F1D10(path) (no wildcards or control
// chars) both say yes; then 0 when 0x2F1CA0(path) (name length) is fine, else 0x8101005B
#include "decomp_d.h"
namespace fn_002f3a30 {
PS2X_DECOMP(0x2F3A30, CheckPath2F3A30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t path = arg(ctx, 2);
    if (jal(rdram, ctx, runtime, 0x2F2058u) == 0 || jal(rdram, ctx, runtime, 0x2F1D10u, {path}) == 0)
    {
        ret(ctx, 0x81010016u);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F1CA0u, {path});
    ret(ctx, reg64(ctx, 2) != 0 ? 0u : 0x8101005Bu);
}
} // namespace fn_002f3a30

// ===== 0x2F3A90 FindDirEntry (was 002f3a90_FindDirEntry.cpp) =====
// 0x2F3A90 FindDirEntry (dev, out, indexOut, name, cluster, count) (0x4B0-byte stack frame): reads the directory cluster by cluster (1 KB,
// two 0x200-byte entries, 0x2F6D78: 0x8101006F when that fails); the first cluster must start with "." and ".." (names
// under 32 bytes, 0x312AE0 / strcmp 0x31287C with 0x6B0140 / 0x6B0148; else 0x81019002); up to count entries are looked
// at: an entry in use (0x8000) whose name (+0x40, cut at +0x5F) is name is copied to out (when given, 0x200 bytes), its
// index stored at indexOut (when given) and 0 returned; next clusters from 0x2F2570 (its error returned; the chain's end
// is 0x81010002)
#include "decomp_d.h"
namespace fn_002f3a90 {
PS2X_DECOMP(0x2F3A90, FindDirEntry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x4B0);
    const uint32_t dev = arg(ctx, 0), out = arg(ctx, 1), indexOut = arg(ctx, 2), name = arg(ctx, 3);
    uint64_t cluster = reg64(ctx, 8);
    int64_t count = static_cast<int64_t>(reg64(ctx, 9));
    uint32_t index = 0;
    const uint32_t errAt = frame.at(0x400), firstAt = frame.at(0x404);
    g.st32(errAt, 0);
    g.st32(firstAt, 1);
    for (;;)
    {
        setReg64(ctx, 6, cluster);
        setReg(ctx, 7, 1);
        jal(rdram, ctx, runtime, 0x2F6D78u, {dev, frame.at(0)});
        const uint64_t got = reg64(ctx, 2);
        setReg(ctx, 8, g.ld32(firstAt)); // the game loads the flag into t0 here; the next call sees it
        if (got == 0)
        {
            ret(ctx, 0x8101006Fu);
            return;
        }
        if (g.ld32(firstAt) != 0)
        {
            g.st32(firstAt, 0);
            jal(rdram, ctx, runtime, 0x312AE0u, {frame.at(0x40)});
            if (reg64(ctx, 2) >= 0x20)
            {
                ret(ctx, 0x81019002u);
                return;
            }
            jal(rdram, ctx, runtime, 0x31287Cu, {frame.at(0x40), 0x6B0140u, 0x6B0000u});
            if (reg64(ctx, 2) != 0)
            {
                ret(ctx, 0x81019002u);
                return;
            }
            jal(rdram, ctx, runtime, 0x312AE0u, {frame.at(0x240)});
            if (reg64(ctx, 2) >= 0x20)
            {
                ret(ctx, 0x81019002u);
                return;
            }
            setReg(ctx, 7, 0x6B0000u);
            jal(rdram, ctx, runtime, 0x31287Cu, {frame.at(0x240), 0x6B0148u});
            if (reg64(ctx, 2) != 0)
            {
                ret(ctx, 0x81019002u);
                return;
            }
        }
        if (count != 0)
        {
            uint32_t e = frame.at(0);
            for (uint32_t k = 0;;)
            {
                if (g.ld16(e) & 0x8000)
                {
                    g.st8(e + 0x5F, 0);
                    jal(rdram, ctx, runtime, 0x31287Cu, {name, e + 0x40});
                    if (reg64(ctx, 2) == 0)
                    {
                        if (out != 0)
                        {
                            for (uint32_t o = 0; o < 0x200; ++o)
                                g.st8(out + o, g.ld8(e + o)); // the game copies 32 bytes a round with ld/sd (ldl/ldr unaligned)
                            setReg64(ctx, 8, g.ld64(e + 0x1E0));
                            setReg64(ctx, 4, g.ld64(e + 0x1E8));
                            setReg64(ctx, 6, g.ld64(e + 0x1F0));
                            setReg64(ctx, 7, g.ld64(e + 0x1F8));
                            setReg(ctx, 3, e + 0x200);
                            setReg(ctx, 5, out + 0x200);
                        }
                        if (indexOut != 0)
                            g.st32(indexOut, index);
                        ret(ctx, 0);
                        return;
                    }
                }
                ++k;
                count = static_cast<int32_t>(static_cast<uint32_t>(count) - (count > 0 ? 1u : 0u));
                e += 0x200;
                ++index;
                if (k >= 2 || count == 0)
                    break;
            }
        }
        setReg64(ctx, 5, cluster);
        setReg(ctx, 6, errAt);
        jal(rdram, ctx, runtime, 0x2F2570u, {dev});
        if (g.ld32(errAt) != 0)
        {
            ret(ctx, g.ld32(errAt));
            return;
        }
        cluster = reg64(ctx, 2);
        if (cluster == ~0ull)
        {
            ret(ctx, 0x81010002u);
            return;
        }
        cluster &= 0x7FFFFFFFu;
    }
}
} // namespace fn_002f3a90

// ===== 0x2F3D08 LookupPath (was 002f3d08_LookupPath.cpp) =====
// 0x2F3D08 LookupPath (dev, path, entryOut, clusterOut, slotOut) (memory card file system): reads the device's root entry
// (0x2F2958(dev, buf, the device's +0x3C root cluster from 0x686340 + dev * 0x184, 0)), which must be "." (else 0x81019002);
// the path "/" copies it out (0x200 bytes, entryOut not checked) and gives 0x81010011; else each "/" part (0x2F1EF0, a
// strtok) is looked up in the entry before it (FindDirEntry 0x2F3A90); a directory flag 0x2000 gives 0x8101000D; a
// missing middle part 0x81019FFF (other errors as they are); for the last part a found entry is copied out with its slot
// and the parent's cluster (0x81010011), a missing one gives the parent entry, slot 0 and 0x81010002
#include "decomp_d.h"
namespace fn_002f3d08 {
PS2X_DECOMP(0x2F3D08, LookupPath, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x4D0);
    const uint32_t dev = arg(ctx, 0), path = arg(ctx, 1), entryOut = arg(ctx, 2);
    g.st32(frame.at(0x424), arg(ctx, 3));
    g.st32(frame.at(0x428), arg(ctx, 4));
    const uint32_t entry = frame.at(0), parent = frame.at(0x200), part = frame.at(0x400), slot = frame.at(0x420);
    auto copyEntry = [&](uint32_t dst, uint32_t src) {
        for (uint32_t i = 0; i < 0x200; ++i)
            g.st8(dst + i, g.ld8(src + i));
    };
    const uint32_t root = g.ld32(0x686340u + dev * 0x184 + 0x3C);
    const uint32_t err = jal(rdram, ctx, runtime, 0x2F2958u, {dev, entry, root, 0});
    if (err != 0)
    {
        ret(ctx, err);
        return;
    }
    // the root entry is named "."
    if (jal(rdram, ctx, runtime, 0x312AE0u, {frame.at(0x40)}) >= 0x20 ||
        jal(rdram, ctx, runtime, 0x31287Cu, {frame.at(0x40), 0x6B0140u}) != 0)
    {
        ret(ctx, 0x81019002u);
        return;
    }
    if (jal(rdram, ctx, runtime, 0x31287Cu, {path, 0x6B0158u}) == 0) // the path "/"
    {
        copyEntry(entryOut, entry);
        ret(ctx, 0x81010011u);
        return;
    }
    uint32_t next = jal(rdram, ctx, runtime, 0x2F1EF0u, {path, 0x6B0158u});
    for (;;)
    {
        jal(rdram, ctx, runtime, 0x3129C8u, {part, next});
        setReg(ctx, 6, 0x6B0000u);
        next = jal(rdram, ctx, runtime, 0x2F1EF0u, {0, 0x6B0158u});
        const bool last = next == 0;
        copyEntry(parent, entry);
        setReg(ctx, 8, g.ld32(frame.at(0x210)));
        setReg(ctx, 9, g.ld32(frame.at(0x204)));
        const uint32_t found = jal(rdram, ctx, runtime, 0x2F3A90u, {dev, entry, slot, part});
        if ((g.ld16(entry) & 0x2000) != 0)
        {
            ret(ctx, 0x8101000Du);
            return;
        }
        if (!last)
        {
            if (found == 0)
                continue;
            ret(ctx, found == 0x81010002u ? 0x81019FFFu : found);
            return;
        }
        if (found == 0)
        {
            if (entryOut != 0)
                copyEntry(entryOut, entry);
            const uint32_t slotOut = g.ld32(frame.at(0x428));
            if (slotOut != 0)
                g.st32(slotOut, g.ld32(slot));
            const uint32_t clusterOut = g.ld32(frame.at(0x424));
            if (clusterOut != 0)
                g.st32(clusterOut, g.ld32(frame.at(0x210)));
            ret(ctx, 0x81010011u);
            return;
        }
        if (found != 0x81010002u)
        {
            ret(ctx, found);
            return;
        }
        if (entryOut != 0)
            copyEntry(entryOut, parent);
        const uint32_t slotOut = g.ld32(frame.at(0x428));
        if (slotOut != 0)
            g.st32(slotOut, 0);
        const uint32_t clusterOut = g.ld32(frame.at(0x424));
        if (clusterOut != 0)
            g.st32(clusterOut, g.ld32(frame.at(0x210)));
        ret(ctx, 0x81010002u);
        return;
    }
}
} // namespace fn_002f3d08

// ===== 0x2F4158 WriteSectorInChain (was 002f4158_WriteSectorInChain.cpp) =====
// 0x2F4158 WriteSectorInChain (dev, data, cluster, sector): follows the cluster chain (0x2F2570(dev, cluster, &err): err is returned when set,
// 0x8101006F at the end of the chain, else the next cluster & 0x7FFFFFFF) two sectors at a time until sector < 2; then the
// cluster is read into the buffer 0x71C880 (0x2F6D78(dev, buf, cluster, 1)), the 0x200 bytes of data replace that sector
// and it is written back (0x2F6D98); 0 when both work, else 0x8101006F
#include "decomp_d.h"
namespace fn_002f4158 {
PS2X_DECOMP(0x2F4158, WriteSectorInChain, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint32_t dev = arg(ctx, 0), data = arg(ctx, 1);
    uint64_t cluster = reg64(ctx, 6);
    int64_t sector = static_cast<int64_t>(reg64(ctx, 7));
    g.st32(frame.at(0), 0);
    while (sector >= 2)
    {
        jal(rdram, ctx, runtime, 0x2F2570u, {dev, static_cast<uint32_t>(cluster), frame.at(0)});
        const uint32_t err = g.ld32(frame.at(0));
        if (err != 0)
        {
            ret(ctx, err);
            return;
        }
        const uint64_t next = reg64(ctx, 2);
        if (next == ~0ull)
        {
            ret(ctx, 0x8101006Fu);
            return;
        }
        cluster = next & 0x7FFFFFFFu;
        sector = static_cast<int32_t>(static_cast<uint32_t>(sector) - 2u);
    }
    jal(rdram, ctx, runtime, 0x2F6D78u, {dev, 0x71C880u, static_cast<uint32_t>(cluster), 1});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0x8101006Fu);
        return;
    }
    const uint32_t to = 0x71C880u + (static_cast<uint32_t>(sector) << 9);
    for (uint32_t i = 0; i < 0x200; ++i)
        g.st8(to + i, g.ld8(data + i));
    jal(rdram, ctx, runtime, 0x2F6D98u, {dev, 0x71C880u, static_cast<uint32_t>(cluster), 1});
    ret(ctx, reg64(ctx, 2) != 0 ? 0u : 0x8101006Fu);
}
} // namespace fn_002f4158

// ===== 0x2F4300 CountUsedInChain (was 002f4300_CountUsedInChain.cpp) =====
// 0x2F4300 CountUsedInChain (i, sector, n, err): walks n entries of a block chain from sector: each sector (0x2F6D78(i, 0x71C880, sector, 1), -1 with
// *err = 0x8101006F when that fails) holds two 0x200-byte entries; entries without bit 15 of their first halfword are
// counted; the next sector comes from 0x2F2570(i, sector, err) (-1 on error; the count when it is -1; bit 31 masked off);
// when n runs out the count is returned (plus one when it ran out on a sector's first entry)
#include "decomp_d.h"
namespace fn_002f4300 {
PS2X_DECOMP(0x2F4300, CountUsedInChain, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xA0);
    const uint32_t i = arg(ctx, 0), err = arg(ctx, 3), buf = 0x71C880u;
    uint32_t left = arg(ctx, 2);
    uint64_t sector = reg64(ctx, 5);
    uint32_t count = 0;
    g.st32(err, 0);
    for (;;)
    {
        setReg(ctx, 4, i);
        setReg(ctx, 5, buf);
        setReg64(ctx, 6, sector);
        setReg(ctx, 7, 1);
        jal(rdram, ctx, runtime, 0x2F6D78u);
        if (reg64(ctx, 2) == 0)
        {
            g.st32(err, 0x8101006Fu);
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        for (int32_t k = 0; k < 2; ++k)
        {
            if (!(g.ld16(buf + static_cast<uint32_t>(k) * 0x200) & 0x8000))
                ++count;
            if (--left == 0)
            {
                ret(ctx, k != 0 ? count : count + 1);
                return;
            }
        }
        setReg(ctx, 4, i);
        setReg64(ctx, 5, sector);
        setReg(ctx, 6, err);
        jal(rdram, ctx, runtime, 0x2F2570u);
        sector = reg64(ctx, 2);
        if (g.ld32(err) != 0)
        {
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        if (sector == ~0ull)
        {
            ret(ctx, count);
            return;
        }
        sector &= 0x7FFFFFFFu;
    }
}
} // namespace fn_002f4300

// ===== 0x2F4430 AddDirEntry (was 002f4430_AddDirEntry.cpp) =====
// 0x2F4430 AddDirEntry (dev, entry, cluster, skip, errOut) (memory card file system): writes the 0x200-byte entry into
// the directory starting at cluster: each cluster is read into the buffer 0x71C880 (0x2F6D78; failing: error 0x8101006F)
// and its two slots looked at; the "." slot is kept (its +0x10 / +0x14 name the directory's own entry); a free slot (flag
// 0x8000 clear), or the next used one once skip used slots are passed, gets the entry and the cluster is written back
// (0x2F6D98); at the end of the chain (0x2F2570 gives -1) a new cluster is taken (0x2F2750) and linked (0x2F2620) with the
// entry in its first slot (a directory may hold 0x14 entries unless it starts at cluster 0, error 0x81010017); then the
// directory's own entry (0x2F2958) gets one more in its count (+4) and is written (0x2F4158); returns the slot number, or
// -1 with errOut set (0x81019002 when there was no "." slot)
#include "decomp_d.h"
namespace fn_002f4430 {
PS2X_DECOMP(0x2F4430, AddDirEntry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x4B0);
    const uint32_t dev = arg(ctx, 0), entry = arg(ctx, 1), errOut = arg(ctx, 4);
    uint32_t cluster = arg(ctx, 2);
    uint32_t skip = arg(ctx, 3);
    const uint32_t buffer = 0x71C880u, self = frame.at(0), dot = frame.at(0x200);
    g.st32(dot + 0x10, 0xFFFFFFFFu); // no "." slot seen yet
    const uint32_t fromRoot = cluster == 0 ? 1u : 0u;
    g.st32(frame.at(0x404), fromRoot);
    g.st32(frame.at(0x400), 0);
    auto copyEntry = [&](uint32_t dst, uint32_t src) {
        for (uint32_t i = 0; i < 0x200; ++i)
            g.st8(dst + i, g.ld8(src + i));
    };
    auto ld64any = [&](uint32_t at) { // a doubleword at any alignment (ldl / ldr)
        uint64_t v = 0;
        for (uint32_t i = 0; i < 8; ++i)
            v |= static_cast<uint64_t>(g.ld8(at + i)) << (i * 8);
        return v;
    };
    auto fail = [&](uint32_t code) {
        g.st32(errOut, code);
        ret(ctx, 0xFFFFFFFFu);
    };
    // the directory's own entry gets one more in its count
    auto countUp = [&]() {
        const uint32_t err = jal(rdram, ctx, runtime, 0x2F2958u, {dev, self, g.ld32(dot + 0x10), g.ld32(dot + 0x14)});
        g.st32(errOut, err);
        if (err != 0)
        {
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        g.st32(self + 4, g.ld32(self + 4) + 1);
        const uint32_t err2 = jal(rdram, ctx, runtime, 0x2F4158u, {dev, self, g.ld32(dot + 0x10), g.ld32(dot + 0x14)});
        g.st32(errOut, err2);
        if (err2 != 0)
        {
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        g.st32(errOut, 0);
        ret(ctx, g.ld32(frame.at(0x400)));
    };
    for (;;)
    {
        if (jal(rdram, ctx, runtime, 0x2F6D78u, {dev, buffer, cluster, 1}) == 0)
        {
            fail(0x8101006Fu);
            return;
        }
        for (uint32_t i = 0; i < 2; ++i)
        {
            const uint32_t slot = buffer + i * 0x200;
            bool use = (g.ld16(slot) & 0x8000) == 0; // a free slot
            if (!use)
            {
                if (jal(rdram, ctx, runtime, 0x31287Cu, {slot + 0x40, 0x6B0140u}) == 0)
                {
                    copyEntry(dot, slot); // the "." slot
                    setReg64(ctx, 9, g.ld64(slot + 0x1E0));
                    setReg64(ctx, 5, g.ld64(slot + 0x1E8));
                    setReg64(ctx, 6, g.ld64(slot + 0x1F0));
                    setReg64(ctx, 7, g.ld64(slot + 0x1F8));
                }
                use = (g.ld16(slot) & 0x8000) == 0 || skip == 0;
            }
            if (use)
            {
                copyEntry(slot, entry);
                if ((entry & 7) == 0)
                {
                    setReg64(ctx, 8, g.ld64(entry + 0x1E8));
                    setReg64(ctx, 9, g.ld64(entry + 0x1F0));
                }
                else
                {
                    setReg64(ctx, 8, ld64any(entry + 0x1E0));
                    setReg64(ctx, 9, ld64any(entry + 0x1E8));
                }
                if (jal(rdram, ctx, runtime, 0x2F6D98u, {dev, buffer, cluster, 1}) == 0)
                {
                    fail(0x8101006Fu);
                    return;
                }
                if (skip != 0)
                {
                    g.st32(errOut, 0);
                    ret(ctx, g.ld32(frame.at(0x400)));
                    return;
                }
                if (g.ld32(dot + 0x10) == 0xFFFFFFFFu)
                {
                    fail(0x81019002u);
                    return;
                }
                countUp();
                return;
            }
            if (static_cast<int32_t>(skip) > 0)
                --skip;
            const uint32_t count = g.ld32(frame.at(0x400)) + 1;
            setReg(ctx, 8, count);
            g.st32(frame.at(0x400), count);
        }
        setReg(ctx, 9, g.ld32(frame.at(0x404)));
        if (g.ld32(frame.at(0x404)) == 0 && static_cast<int32_t>(g.ld32(frame.at(0x400))) >= 0x14)
        {
            g.st32(errOut, 0x81010017u);
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        const uint32_t last = cluster;
        const uint32_t next = jal(rdram, ctx, runtime, 0x2F2570u, {dev, last, errOut});
        if (g.ld32(errOut) != 0)
        {
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        if (next != 0xFFFFFFFFu)
        {
            cluster = next & 0x7FFFFFFFu;
            continue;
        }
        // the end of the chain: a new cluster holding the entry
        const uint32_t added = jal(rdram, ctx, runtime, 0x2F2750u, {dev, errOut});
        if (g.ld32(errOut) != 0)
        {
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        jal(rdram, ctx, runtime, 0x2F2620u, {dev, last, added | 0x80000000u, errOut});
        if (g.ld32(errOut) != 0)
        {
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        jal(rdram, ctx, runtime, 0x2F2620u, {dev, added, 0xFFFFFFFFu, errOut});
        if (g.ld32(errOut) != 0)
        {
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        copyEntry(buffer, entry);
        g.st16(buffer + 0x200, 0); // the second slot is free
        setReg64(ctx, 8, ld64any(entry + 0x1F0));
        setReg64(ctx, 9, ld64any(entry + 0x1F8));
        if (jal(rdram, ctx, runtime, 0x2F6D98u, {dev, buffer, added, 1}) == 0)
        {
            fail(0x8101006Fu);
            return;
        }
        if (g.ld32(dot + 0x10) == 0xFFFFFFFFu)
        {
            ret(ctx, 0x81019002u);
            return;
        }
        countUp();
        return;
    }
}
} // namespace fn_002f4430

// ===== 0x2F4900 SetFileTime (was 002f4900_SetFileTime.cpp) =====
// 0x2F4900 SetFileTime (i, path, time): finds path in channel i (0x2F2958(i, &found, path, 0), a 0x430-byte stack frame; its error is returned),
// which must name "." (0x6B0140, strcmp 0x31287C; else 0x81019002); reads that entry (0x2F2958(i, &entry, found's
// +0x10, +0x14)), sets its time from the BCD bytes of time (seconds +1, minutes +2, hours +3, day +5, month +6, year
// +7 plus 2000) and writes it back (0x2F4158(i, &entry, found's +0x10, +0x14))
#include "decomp_d.h"
namespace fn_002f4900 {
PS2X_DECOMP(0x2F4900, SetFileTime, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x430);
    const uint32_t i = arg(ctx, 0), path = arg(ctx, 1), time = arg(ctx, 2);
    const uint32_t entry = frame.at(0), found = frame.at(0x200);
    jal(rdram, ctx, runtime, 0x2F2958u, {i, found, path, 0u});
    if (reg64(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    jal(rdram, ctx, runtime, 0x31287Cu, {found + 0x40, 0x6B0140u});
    if (reg64(ctx, 2) != 0)
    {
        ret(ctx, 0x81019002u);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F2958u, {i, entry, g.ld32(found + 0x10), g.ld32(found + 0x14)});
    if (reg64(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    auto bcd = [&](uint32_t at) { const uint32_t b = g.ld8(time + at); return (b >> 4) * 10 + (b & 0xF); };
    const uint32_t year = bcd(7) + 2000, month = bcd(6), day = bcd(5), hours = bcd(3), minutes = bcd(2), seconds = bcd(1);
    g.st16(entry + 0x1E, static_cast<uint16_t>(year));
    g.st8(entry + 0x1D, static_cast<uint8_t>(month));
    g.st8(entry + 0x1C, static_cast<uint8_t>(day));
    g.st8(entry + 0x1B, static_cast<uint8_t>(hours));
    g.st8(entry + 0x1A, static_cast<uint8_t>(minutes));
    g.st8(entry + 0x19, static_cast<uint8_t>(seconds));
    jal(rdram, ctx, runtime, 0x2F4158u, {i, entry, g.ld32(found + 0x10), g.ld32(found + 0x14)});
    retVoid(ctx);
}
} // namespace fn_002f4900

// ===== 0x2F4A30 StatFileInChannel (was 002f4a30_StatFileInChannel.cpp) =====
// 0x2F4A30 StatFileInChannel (i, path, out): StartChannel (0x2F3988(i)), then 0x2F3A30(i, path, &found) and 0x2F3D08(i, &found, &entry, 0, t0 = 0) (a
// 0x300-byte stack frame): errors from the first two are returned; 0x81010011 (found) from the last means 0; with out set and
// no error, the entry's name (+0x40) is copied to out+0x18 (strcpy 0x3129C8), its doublewords +8 and +0x18 to out+0 and
// out+8, its flags halfword (+0) to out+0x14 and its word +4 to out+0x10
#include "decomp_d.h"
namespace fn_002f4a30 {
PS2X_DECOMP(0x2F4A30, StatFileInChannel, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x300);
    const uint32_t i = arg(ctx, 0), path = arg(ctx, 1), out = arg(ctx, 2);
    const uint32_t entry = frame.at(0), found = frame.at(0x220);
    jal(rdram, ctx, runtime, 0x2F3988u, {i});
    if (reg64(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F3A30u, {i, path, found});
    if (reg64(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 8, 0);
    jal(rdram, ctx, runtime, 0x2F3D08u, {i, found, entry, 0u});
    uint64_t r = reg64(ctx, 2);
    if (r == sext(0x81010011u))
        r = 0;
    if (out != 0 && r == 0)
    {
        jal(rdram, ctx, runtime, 0x3129C8u, {out + 0x18, entry + 0x40});
        const uint32_t size = g.ld32(entry + 4);
        const uint16_t flags = g.ld16(entry);
        g.stu64(out, g.ldu64(entry + 8));
        g.stu64(out + 8, g.ldu64(entry + 0x18));
        g.st16(out + 0x14, flags);
        g.st32(out + 0x10, size);
    }
    setReg64(ctx, 2, r);
    retVoid(ctx);
}
} // namespace fn_002f4a30

// ===== 0x2F4B20 CreateEntry (was 002f4b20_CreateEntry.cpp) =====
// 0x2F4B20 CreateEntry (dev, path, mode) (memory card file system: a new file or, with mode flag 0x20, directory; mode 0
// means 0x8417): the path is checked (0x2F3988) and made whole (0x2F3A30 into a buffer); directories only at the top
// (0x2F2010 depth below 2, else 0x81019004); it must not exist yet (LookupPath 0x2F3D08 gives 0x81010002, the parent's
// entry); a parent below the top holds at most 0x14 entries (counted against the caller's s3: the game reads a register
// it never set); enough free clusters (0x2F2880 plus one when 0x2F4300 is positive) or 0x8101001C; a directory gets a
// cluster (0x2F2750, ended by 0x2F2620); the 0x200-byte entry (mode, count 2 / 0, cluster, created = modified = the clock
// from 0x2F7860 in BCD turned to binary, year + 2000, the name after the last "/") is added (AddDirEntry 0x2F4430); a
// directory's cluster gets "." and ".." (0x2F6D98); the parent's time is updated (0x2F4900) and the card flushed (0x2F23C8,
// 0x2F6830, else 0x8101006F)
#include "decomp_d.h"
namespace fn_002f4b20 {
PS2X_DECOMP(0x2F4B20, CreateEntry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x540);
    const uint32_t dev = arg(ctx, 0), path = arg(ctx, 1);
    uint32_t mode = arg(ctx, 2);
    const uint32_t callerS3 = reg(ctx, 19); // never set here: whatever the caller left in s3
    const uint32_t parent = frame.at(0), entry = frame.at(0x200), whole = frame.at(0x400), clock = frame.at(0x480);
    const uint32_t err = frame.at(0x490);
    uint32_t r = jal(rdram, ctx, runtime, 0x2F3988u);
    g.st32(err, r);
    if (r != 0)
    {
        ret(ctx, r);
        return;
    }
    r = jal(rdram, ctx, runtime, 0x2F3A30u, {dev, path, whole});
    g.st32(err, r);
    if (r != 0)
    {
        ret(ctx, r);
        return;
    }
    if (mode == 0)
        mode = 0x8417;
    const bool isDir = (mode & 0x20) != 0;
    if (isDir && static_cast<int32_t>(jal(rdram, ctx, runtime, 0x2F2010u, {whole})) >= 2)
    {
        ret(ctx, 0x81019004u);
        return;
    }
    const bool top = jal(rdram, ctx, runtime, 0x2F2010u, {whole}) == 1;
    setReg(ctx, 8, 0);
    r = jal(rdram, ctx, runtime, 0x2F3D08u, {dev, whole, parent, 0});
    g.st32(err, r);
    if (r != 0x81010002u)
    {
        ret(ctx, r);
        return;
    }
    if (!top && static_cast<int32_t>(g.ld32(parent + 4) - callerS3) >= 0x14)
    {
        ret(ctx, 0x81010017u);
        return;
    }
    const uint32_t freeClusters = jal(rdram, ctx, runtime, 0x2F2880u, {dev, err});
    if (g.ld32(err) != 0)
    {
        ret(ctx, g.ld32(err));
        return;
    }
    const int32_t more = static_cast<int32_t>(jal(rdram, ctx, runtime, 0x2F4300u, {dev, g.ld32(parent + 0x10), g.ld32(parent + 4), err}));
    if (g.ld32(err) != 0)
    {
        ret(ctx, g.ld32(err));
        return;
    }
    if (static_cast<int32_t>(freeClusters + (more > 0 ? 1u : 0u)) < (isDir ? 2 : 1))
    {
        ret(ctx, 0x8101001Cu);
        return;
    }
    uint32_t cluster = 0;
    if (isDir)
    {
        cluster = jal(rdram, ctx, runtime, 0x2F2750u, {dev, err});
        if (g.ld32(err) != 0)
        {
            ret(ctx, g.ld32(err));
            return;
        }
        jal(rdram, ctx, runtime, 0x2F2620u, {dev, cluster, 0xFFFFFFFFu, err});
        if (g.ld32(err) != 0)
        {
            ret(ctx, g.ld32(err));
            return;
        }
    }
    g.st32(frame.at(0x494), clock);
    jal(rdram, ctx, runtime, 0x2F7860u, {dev, clock}); // the clock in BCD: +1 seconds .. +7 year
    jal(rdram, ctx, runtime, 0x3124F4u, {entry, 0, 0x200});
    auto bcd = [&](uint32_t at) {
        const uint32_t b = g.ld8(at);
        return (b >> 4) * 10 + (b & 0xF);
    };
    auto stamp = [&](uint32_t e) { // the created time at +8
        g.st16(e + 0xE, static_cast<uint16_t>(bcd(clock + 7) + 2000));
        g.st8(e + 0xD, static_cast<uint8_t>(bcd(clock + 6)));
        g.st8(e + 0xC, static_cast<uint8_t>(bcd(clock + 5)));
        g.st8(e + 0xB, static_cast<uint8_t>(bcd(clock + 3)));
        g.st8(e + 0xA, static_cast<uint8_t>(bcd(clock + 2)));
        g.st8(e + 9, static_cast<uint8_t>(bcd(clock + 1)));
    };
    auto copyTime = [&](uint32_t e) { // modified = created
        for (uint32_t i = 0; i < 8; ++i)
            g.st8(e + 0x18 + i, g.ld8(e + 8 + i));
    };
    auto ld64any = [&](uint32_t at) { // a doubleword at any alignment (ldl / ldr)
        uint64_t v = 0;
        for (uint32_t i = 0; i < 8; ++i)
            v |= static_cast<uint64_t>(g.ld8(at + i)) << (i * 8);
        return v;
    };
    g.st16(entry, static_cast<uint16_t>(mode));
    g.st32(entry + 0x10, isDir ? cluster : 0xFFFFFFFFu);
    g.st32(entry + 4, isDir ? 2u : 0u);
    stamp(entry);
    g.st16(entry + 2, 0);
    g.st8(entry + 8, 0);
    g.st32(entry + 0x14, 0);
    copyTime(entry);
    g.st32(entry + 0x20, 0);
    // registers the time conversion leaves for the next call
    setReg(ctx, 6, g.ld8(clock + 3) & 0xF);
    setReg(ctx, 7, g.ld8(clock + 5) & 0xF);
    setReg(ctx, 8, bcd(clock + 1));
    setReg(ctx, 9, g.ld8(clock + 6) & 0xF);
    setReg(ctx, 10, bcd(clock + 5));
    setReg(ctx, 11, bcd(clock + 3));
    // the name: 32 bytes after the last "/"
    const uint32_t slash = jal(rdram, ctx, runtime, 0x317420u, {whole, 0x2F});
    for (uint32_t i = 0; i < 0x20; ++i)
        g.st8(entry + 0x40 + i, g.ld8(slash + 1 + i));
    setReg64(ctx, 9, ld64any(slash + 1));
    const uint32_t slot = jal(rdram, ctx, runtime, 0x2F4430u, {dev, entry, g.ld32(parent + 0x10), g.ld32(parent + 4), err});
    if (static_cast<int32_t>(slot) < 0)
    {
        ret(ctx, g.ld32(err));
        return;
    }
    if (isDir)
    {
        // the new directory's cluster: "." and ".."
        const uint32_t dot = 0x71C880u, dotDot = 0x71CA80u;
        jal(rdram, ctx, runtime, 0x3124F4u, {dot, 0, 0x200});
        g.st16(dot, 0x8427);
        stamp(dot);
        g.st32(dot + 0x14, slot);
        g.st32(dot + 4, 0);
        g.st16(dot + 2, 0);
        g.st32(dot + 0x10, 0);
        copyTime(dot);
        g.st8(dot + 0x40, g.ld8(0x6B0140u));
        g.st8(dot + 0x41, g.ld8(0x6B0141u));
        setReg64(ctx, 7, g.ld64(dot + 8));
        setReg(ctx, 8, 0x6B0140u);
        setReg(ctx, 9, bcd(clock + 2));
        setReg(ctx, 10, g.ld8(clock + 2) & 0xF);
        setReg(ctx, 11, bcd(clock + 6));
        jal(rdram, ctx, runtime, 0x3124F4u, {dotDot, 0, 0x200});
        g.st16(dotDot, 0x8427);
        stamp(dotDot);
        g.st32(dotDot + 4, 0);
        g.st16(dotDot + 2, 0);
        g.st8(dotDot + 8, 0);
        g.st32(dotDot + 0x10, 0);
        g.st32(dotDot + 0x14, 0);
        copyTime(dotDot);
        g.st32(dotDot + 0x20, 0);
        for (uint32_t i = 0; i < 3; ++i)
            g.st8(dotDot + 0x40 + i, g.ld8(0x6B0148u + i));
        setReg(ctx, 8, sext(static_cast<uint32_t>(static_cast<int8_t>(g.ld8(0x6B0148u)))));
        setReg(ctx, 9, sext(static_cast<uint32_t>(static_cast<int8_t>(g.ld8(0x6B0149u)))));
        setReg(ctx, 10, bcd(clock + 3));
        setReg(ctx, 11, bcd(clock + 2));
        if (jal(rdram, ctx, runtime, 0x2F6D98u, {dev, dot, g.ld32(entry + 0x10), 1}) == 0)
        {
            ret(ctx, 0x8101006Fu);
            return;
        }
    }
    r = jal(rdram, ctx, runtime, 0x2F4900u, {dev, g.ld32(parent + 0x10), g.ld32(frame.at(0x494))});
    g.st32(err, r);
    if (r != 0)
    {
        ret(ctx, r);
        return;
    }
    if (jal(rdram, ctx, runtime, 0x2F23C8u, {dev}) == 0 || jal(rdram, ctx, runtime, 0x2F6830u, {dev}) == 0)
    {
        ret(ctx, 0x8101006Fu);
        return;
    }
    ret(ctx, g.ld32(err));
}
} // namespace fn_002f4b20

// ===== 0x2F50B0 ReadFileAt (was 002f50b0_ReadFileAt.cpp) =====
// 0x2F50B0 ReadFileAt (dev, path, out, offset, size) (0x330-byte stack frame): 0x2F3988 (its error returned), the path resolved
// (0x2F3A30(dev, path, buf); its error returned) and looked up (0x2F3D08(dev, buf, &entry, 0, 0) must say 0x81010011);
// 0x8101000D for a non-file or a 0x2000 entry, 0x81010002 for a 0x20 one, 0x81010016 for an offset past the end; size 0
// or past the end reads to the end; then cluster by cluster (1 KB, read into 0x71C880 by 0x2F6D78: 0x8101006F when that
// fails; next ones from 0x2F2570: its error, or 0x81019002 at the chain's end) the bytes go to out (memcpy 0x1D7F70);
// returns the size read
#include "decomp_d.h"
namespace fn_002f50b0 {
PS2X_DECOMP(0x2F50B0, ReadFileAt, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x330);
    const uint32_t dev = arg(ctx, 0), path = arg(ctx, 1);
    uint32_t to = arg(ctx, 2);
    int64_t offset = static_cast<int64_t>(reg64(ctx, 7)), size = static_cast<int64_t>(reg64(ctx, 8));
    jal(rdram, ctx, runtime, 0x2F3988u);
    if (reg64(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F3A30u, {dev, path, frame.at(0x200)});
    if (reg64(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 8, 0);
    jal(rdram, ctx, runtime, 0x2F3D08u, {dev, frame.at(0x200), frame.at(0), 0});
    if (reg64(ctx, 2) != sext(0x81010011u))
    {
        retVoid(ctx);
        return;
    }
    const uint16_t attr = g.ld16(frame.at(0));
    if (!(attr & 1) || (attr & 0x2000))
    {
        ret(ctx, 0x8101000Du);
        return;
    }
    if (attr & 0x20)
    {
        ret(ctx, 0x81010002u);
        return;
    }
    const int64_t fileSize = static_cast<int32_t>(g.ld32(frame.at(4)));
    if (fileSize < offset)
    {
        ret(ctx, 0x81010016u);
        return;
    }
    const int64_t rest = static_cast<int32_t>(static_cast<uint32_t>(fileSize) - static_cast<uint32_t>(offset));
    if (size == 0)
        size = rest;
    if (fileSize < static_cast<int32_t>(static_cast<uint32_t>(size) + static_cast<uint32_t>(offset)))
        size = rest;
    const int64_t total = size;
    uint32_t cluster = g.ld32(frame.at(0x10));
    while (total != 0)
    {
        if (offset < 0x400)
        {
            const uint32_t got = jal(rdram, ctx, runtime, 0x2F6D78u, {dev, 0x71C880u, cluster, 1});
            g.st32(frame.at(0x280), got);
            if (reg64(ctx, 2) == 0)
            {
                ret(ctx, 0x8101006Fu);
                return;
            }
            const int64_t chunk = static_cast<int32_t>(0x400u - static_cast<uint32_t>(offset));
            if (!(chunk < size))
            {
                setReg64(ctx, 6, static_cast<uint64_t>(size));
                jal(rdram, ctx, runtime, 0x1D7F70u, {to, 0x71C880u + static_cast<uint32_t>(offset)});
                setReg64(ctx, 2, static_cast<uint64_t>(total));
                retVoid(ctx);
                return;
            }
            jal(rdram, ctx, runtime, 0x1D7F70u, {to, 0x71C880u + static_cast<uint32_t>(offset), static_cast<uint32_t>(chunk)});
            to = to + 0x400 - static_cast<uint32_t>(offset);
            size = static_cast<int32_t>(static_cast<uint32_t>(size) - 0x400u + static_cast<uint32_t>(offset));
            offset = 0;
        }
        jal(rdram, ctx, runtime, 0x2F2570u, {dev, cluster, frame.at(0x280)});
        const uint32_t err = g.ld32(frame.at(0x280));
        if (err != 0)
        {
            ret(ctx, err);
            return;
        }
        const uint64_t next = reg64(ctx, 2);
        if (next == ~0ull)
        {
            ret(ctx, 0x81019002u);
            return;
        }
        cluster = static_cast<uint32_t>(next) & 0x7FFFFFFFu;
        if (offset != 0)
            offset = static_cast<int32_t>(static_cast<uint32_t>(offset) - 0x400u);
        if (size == 0)
            break;
    }
    setReg64(ctx, 2, static_cast<uint64_t>(total));
    retVoid(ctx);
}
} // namespace fn_002f50b0

// ===== 0x2F52B8 WriteMemoryCardFile (was 002f52b8_WriteMemoryCardFile.cpp) =====
// 0x2F52B8 WriteMemoryCardFile (port, name, data, offset, size): writes size bytes of data at offset into the memory card file name.
// Finds the file's directory entry (on the stack: +0 mode, +4 length, +0x10 first cluster, +0x19 modified time, +0x60 busy) and
// checks it is a writable plain file and offset is inside it; makes sure enough free clusters exist; gives an empty file its
// first cluster; then walks the cluster chain (1 KB clusters through the buffer 0x71C880), reading a cluster first when only
// part of it changes and adding clusters to the chain as needed. Finally stamps the entry modified (mode | 0x80, the time)
// and writes it back. Returns size, or an error (0x81010002 / 0D / 16 / 1C / 6F, 0x81019002, or a callee's)
#include "decomp_d.h"
namespace fn_002f52b8 {
PS2X_DECOMP(0x2F52B8, WriteMemoryCardFile, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x350);
    const uint32_t sp = frame.at(0);
    const uint32_t port = arg(ctx, 0), name = arg(ctx, 1), data = arg(ctx, 2);
    const int32_t offset = static_cast<int32_t>(arg(ctx, 3)), size = static_cast<int32_t>(arg(ctx, 4));
    const uint32_t entry = sp;            // the file's directory entry
    const uint32_t clock = sp + 0x280;    // the time: BCD second +1, minute +2, hour +3, day +5, month +6, year +7
    const uint32_t dirInfo = sp + 0x200;
    const uint32_t error = sp + 0x298, status = sp + 0x29C;
    const uint32_t clusterBuf = 0x71C880u;

    auto fail = [&](uint32_t code) { ret(ctx, code); };
    uint32_t r = jal(rdram, ctx, runtime, 0x2F3988u, {port});
    g.st32(error, r);
    if (r != 0)
        return fail(r);
    r = jal(rdram, ctx, runtime, 0x2F3A30u, {port, name, dirInfo});
    g.st32(error, r);
    if (r != 0)
        return fail(r);
    r = jal(rdram, ctx, runtime, 0x2F3D08u, {port, dirInfo, entry, sp + 0x290, sp + 0x294});
    g.st32(error, r);
    if (r != 0x81010011u) // anything but "found"
        return fail(r);

    const uint32_t mode = g.ld16(entry);
    if (g.ld8(entry + 0x60) != 0 || ((mode & 0xF000) != 0x8000 && (mode & 0xF000) != 0xA000) ||
        ((mode & 0xF00) != 0x400 && (mode & 0xF00) != 0))
        return fail(0x81019002u);
    if ((mode & 2) == 0)
        return fail(0x8101000Du); // not writable
    if ((mode & 0x20) != 0)
        return fail(0x81010002u);
    if (static_cast<int32_t>(g.ld32(entry + 4)) < offset)
        return fail(0x81010016u);
    const int32_t clustersNeeded = (offset + size + 0x3FF) / 0x400;
    const int32_t clustersHeld = static_cast<int32_t>(jal(rdram, ctx, runtime, 0x2F2AD8u, {port, g.ld32(entry + 0x10)}));
    if (clustersHeld < 0)
        return fail(static_cast<uint32_t>(clustersHeld));
    if (clustersHeld < clustersNeeded)
    {
        const int32_t freeClusters = static_cast<int32_t>(jal(rdram, ctx, runtime, 0x2F2880u, {port, error}));
        if (g.ld32(error) != 0)
            return fail(g.ld32(error));
        if (freeClusters < clustersNeeded - clustersHeld)
            return fail(0x8101001Cu); // card full
    }

    auto bcd = [&](uint32_t at) { const uint32_t b = g.ld8(at); return (b >> 4) * 10 + (b & 15); };
    auto stamp = [&] {
        g.st16(entry + 0x1E, bcd(clock + 7) + 2000);
        g.st8(entry + 0x1D, bcd(clock + 6));
        g.st8(entry + 0x1C, bcd(clock + 5));
        g.st8(entry + 0x1B, bcd(clock + 3));
        g.st8(entry + 0x1A, bcd(clock + 2));
        g.st8(entry + 0x19, bcd(clock + 1));
    };
    if (g.ld32(entry + 0x10) == 0xFFFFFFFFu) // an empty file: give it its first cluster
    {
        const uint32_t first = jal(rdram, ctx, runtime, 0x2F2750u, {port, error});
        if (g.ld32(error) != 0)
            return fail(g.ld32(error));
        jal(rdram, ctx, runtime, 0x2F2620u, {port, first, 0xFFFFFFFFu, error}); // end of the chain
        if (g.ld32(error) != 0)
            return fail(g.ld32(error));
        jal(rdram, ctx, runtime, 0x2F7860u, {port, clock});
        // the game compares the length with s5 here before ever setting it (so with its caller's s5)
        const uint64_t callerS5 = reg64(ctx, 21);
        if (static_cast<int64_t>(static_cast<int32_t>(g.ld32(entry + 4))) < static_cast<int64_t>(callerS5))
            g.st32(entry + 4, static_cast<uint32_t>(callerS5));
        g.st32(entry + 0x10, first);
        stamp();
        r = jal(rdram, ctx, runtime, 0x2F4158u, {port, entry, g.ld32(sp + 0x290), g.ld32(sp + 0x294)});
        g.st32(error, r);
        if (r != 0)
            return fail(r);
        r = jal(rdram, ctx, runtime, 0x2F23C8u, {port});
        g.st32(status, r);
        if (r == 0)
            return fail(0x8101006Fu);
        r = jal(rdram, ctx, runtime, 0x2F6830u, {port});
        g.st32(status, r);
        if (r == 0)
            return fail(0x8101006Fu);
    }

    g.st32(sp + 0x2A0, static_cast<uint32_t>(size));
    uint32_t cluster = g.ld32(entry + 0x10);
    uint32_t from = data;
    int32_t position = offset, skip = offset, left = size;
    for (;;)
    {
        const uint32_t current = cluster;
        if (skip < 0x400) // the write reaches this cluster
        {
            if (skip > 0 || (skip + left < 0x400 && position < static_cast<int32_t>(g.ld32(entry + 4))))
            {
                // only part of the cluster changes: read it first
                r = jal(rdram, ctx, runtime, 0x2F6D78u, {port, clusterBuf, cluster, 1});
                g.st32(status, r);
                if (r == 0)
                    return fail(0x8101006Fu);
            }
            const int32_t room = 0x400 - skip;
            if (room < left)
            {
                jal(rdram, ctx, runtime, 0x1D7F70u, {clusterBuf + skip, from, static_cast<uint32_t>(room)}); // memcpy
                r = jal(rdram, ctx, runtime, 0x2F6D98u, {port, clusterBuf, cluster, 1});
                g.st32(status, r);
                if (r == 0)
                    return fail(0x8101006Fu);
                position += room;
                left -= room;
                from += room;
                skip = 0;
            }
            else
            {
                jal(rdram, ctx, runtime, 0x1D7F70u, {clusterBuf + skip, from, static_cast<uint32_t>(left)});
                r = jal(rdram, ctx, runtime, 0x2F6D98u, {port, clusterBuf, cluster, 1});
                g.st32(status, r);
                if (r == 0)
                    return fail(0x8101006Fu);
                position += left;
                jal(rdram, ctx, runtime, 0x2F7860u, {port, clock});
                if (static_cast<int32_t>(g.ld32(entry + 4)) < position)
                    g.st32(entry + 4, static_cast<uint32_t>(position));
                break;
            }
        }
        uint32_t next = jal(rdram, ctx, runtime, 0x2F2570u, {port, current, status});
        if (g.ld32(status) != 0)
            return fail(g.ld32(status));
        if (next == 0xFFFFFFFFu) // the end of the chain: add a cluster
        {
            next = jal(rdram, ctx, runtime, 0x2F2750u, {port, error});
            if (g.ld32(error) != 0)
                return fail(g.ld32(error));
            jal(rdram, ctx, runtime, 0x2F2620u, {port, next, 0xFFFFFFFFu, error});
            if (g.ld32(error) != 0)
                return fail(g.ld32(error));
            jal(rdram, ctx, runtime, 0x2F2620u, {port, current, next | 0x80000000u, error});
            if (g.ld32(error) != 0)
                return fail(g.ld32(error));
        }
        if (skip != 0)
            skip -= 0x400;
        cluster = next & 0x7FFFFFFFu;
    }

    g.st16(entry, g.ld16(entry) | 0x80); // modified
    stamp();
    r = jal(rdram, ctx, runtime, 0x2F4158u, {port, entry, g.ld32(sp + 0x290), g.ld32(sp + 0x294)});
    g.st32(error, r);
    if (r != 0)
        return fail(r);
    r = jal(rdram, ctx, runtime, 0x2F4900u, {port, g.ld32(sp + 0x290), clock});
    g.st32(error, r);
    if (r != 0)
        return fail(r);
    r = jal(rdram, ctx, runtime, 0x2F23C8u, {port});
    g.st32(status, r);
    if (r == 0)
        return fail(0x8101006Fu);
    r = jal(rdram, ctx, runtime, 0x2F6830u, {port});
    g.st32(status, r);
    ret(ctx, r != 0 ? g.ld32(sp + 0x2A0) : 0x8101006Fu);
}
} // namespace fn_002f52b8

// ===== 0x2F5898 RemoveEntry (was 002f5898_RemoveEntry.cpp) =====
// 0x2F5898 RemoveEntry (dev, path) (0x370-byte stack frame): 0x2F3988 (its error returned), the path resolved (0x2F3A30(dev, path,
// buf)) and looked up (0x2F3D08(dev, buf, &entry, &dirCluster, &dirSlot) must say 0x81010011); 0x8101000D for an entry not
// in use (bit 2); a directory (0x20) must hold under 3 entries (0x2F5BF0 on path + 0x6B01B0 counts them; else
// 0x8101005A); the entry's in-use bit 0x8000 is flipped and written back (0x2F4158); 0x8101006F when 0x2F6830(dev) fails;
// then its cluster chain is freed: each next cluster from 0x2F2570 (its error returned; -3 or a non-negative one ends it)
// is written back with bit 31 flipped (0x2F2620); afterwards 0x2F23C8(dev) and 0x2F6830(dev) (0x8101006F when either
// fails) and the device's word 0x71B748 + dev * 0x898 + 0x890 = 0; returns 0
#include "decomp_d.h"
namespace fn_002f5898 {
PS2X_DECOMP(0x2F5898, RemoveEntry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x370);
    const uint32_t dev = arg(ctx, 0), path = arg(ctx, 1);
    const uint32_t errAt = frame.at(0x31C);
    auto failed = [&]() {
        g.st32(errAt, reg(ctx, 2));
        return reg64(ctx, 2) != 0;
    };
    jal(rdram, ctx, runtime, 0x2F3988u);
    if (failed())
    {
        retVoid(ctx);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F3A30u, {dev, path, frame.at(0x210)});
    if (failed())
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 8, frame.at(0x314));
    jal(rdram, ctx, runtime, 0x2F3D08u, {dev, frame.at(0x210), frame.at(0), frame.at(0x310)});
    g.st32(errAt, reg(ctx, 2));
    if (reg64(ctx, 2) != sext(0x81010011u))
    {
        retVoid(ctx);
        return;
    }
    uint16_t attr = g.ld16(frame.at(0));
    if (!(attr & 2))
    {
        ret(ctx, 0x8101000Du);
        return;
    }
    if (attr & 0x20)
    {
        const uint32_t dirPath = frame.at(0x290);
        jal(rdram, ctx, runtime, 0x3129C8u, {dirPath, frame.at(0x210)});
        jal(rdram, ctx, runtime, 0x3125ACu, {dirPath, 0x6B01B0u});
        setReg(ctx, 8, 0);
        setReg(ctx, 9, frame.at(0x318));
        jal(rdram, ctx, runtime, 0x2F5BF0u, {dev, dirPath, 0, 0xFFFFFFFFu});
        if (failed())
        {
            retVoid(ctx);
            return;
        }
        if (static_cast<int32_t>(g.ld32(frame.at(0x318))) >= 3)
        {
            ret(ctx, 0x8101005Au);
            return;
        }
        attr = g.ld16(frame.at(0));
    }
    g.st16(frame.at(0), static_cast<uint16_t>(attr ^ 0x8000));
    jal(rdram, ctx, runtime, 0x2F4158u, {dev, frame.at(0), g.ld32(frame.at(0x310)), g.ld32(frame.at(0x314))});
    if (failed())
    {
        retVoid(ctx);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F6830u, {dev});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0x8101006Fu);
        return;
    }
    const uint32_t first = g.ld32(frame.at(0x10));
    if (first == 0xFFFFFFFFu)
    {
        ret(ctx, 0);
        return;
    }
    uint64_t cluster = sext(first);
    for (;;)
    {
        const uint64_t at = cluster;
        jal(rdram, ctx, runtime, 0x2F2570u, {dev, static_cast<uint32_t>(at), errAt});
        if (g.ld32(errAt) != 0)
        {
            ret(ctx, g.ld32(errAt));
            return;
        }
        const uint64_t next = reg64(ctx, 2);
        if (next == sext(0xFFFFFFFDu))
            break;
        // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
        if (static_cast<int32_t>(static_cast<uint32_t>(next)) >= 0)
            break;
        setReg64(ctx, 6, next ^ 0xFFFFFFFF80000000ull);
        setReg(ctx, 7, errAt);
        jal(rdram, ctx, runtime, 0x2F2620u, {dev, static_cast<uint32_t>(at)});
        if (g.ld32(errAt) != 0)
        {
            ret(ctx, g.ld32(errAt));
            return;
        }
        if (next == ~0ull)
            break;
        cluster = next & 0x7FFFFFFFu;
    }
    jal(rdram, ctx, runtime, 0x2F23C8u, {dev});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0x8101006Fu);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F6830u, {dev});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0x8101006Fu);
        return;
    }
    g.st32(0x71B748u + dev * 0x898u + 0x890u, 0);
    ret(ctx, 0);
}
} // namespace fn_002f5898

// ===== 0x2F5AC8 ChangeDirectory (was 002f5ac8_ChangeDirectory.cpp) =====
// 0x2F5AC8 ChangeDirectory (i, path, out): resolves path in channel i (0x2F3A30(i, path, &found), a 0x2E0-byte stack frame; its error is returned);
// "/" (0x6B0158, strcmp 0x31287C) becomes the channel's current directory (+0x808 of the 0x71B748 table) as is; else
// StartChannel (0x2F3988(i)) and 0x2F3D08(i, &found, &entry, 0, t0 = 0) must find it (0x81010011, else that result) as a
// directory (bit 5 of its flags, else 0x81010014), then the current directory = found + "/" (strcpy 0x3129C8, strcat
// 0x3125AC); found is copied to out when out is set; 0
#include "decomp_d.h"
namespace fn_002f5ac8 {
PS2X_DECOMP(0x2F5AC8, ChangeDirectory, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x2E0);
    const uint32_t i = arg(ctx, 0), path = arg(ctx, 1), out = arg(ctx, 2);
    const uint32_t entry = frame.at(0), found = frame.at(0x200), slash = 0x6B0158u;
    jal(rdram, ctx, runtime, 0x2F3A30u, {i, path, found});
    if (reg64(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    jal(rdram, ctx, runtime, 0x31287Cu, {found, slash});
    if (reg64(ctx, 2) == 0)
        jal(rdram, ctx, runtime, 0x3129C8u, {i * 0x898u + 0x71BF50u, found});
    else
    {
        jal(rdram, ctx, runtime, 0x2F3988u, {i});
        if (reg64(ctx, 2) != 0)
        {
            retVoid(ctx);
            return;
        }
        setReg(ctx, 8, 0);
        jal(rdram, ctx, runtime, 0x2F3D08u, {i, found, entry, 0u});
        if (reg64(ctx, 2) != sext(0x81010011u))
        {
            retVoid(ctx);
            return;
        }
        if (!(g.ld16(entry) & 0x20))
        {
            ret(ctx, 0x81010014u);
            return;
        }
        const uint32_t current = i * 0x898u + 0x71BF50u;
        jal(rdram, ctx, runtime, 0x3129C8u, {current, found});
        jal(rdram, ctx, runtime, 0x3125ACu, {current, slash});
    }
    if (out != 0)
        jal(rdram, ctx, runtime, 0x3129C8u, {out, found});
    ret(ctx, 0);
}
} // namespace fn_002f5ac8

// ===== 0x2F5BF0 ListDirectory (was 002f5bf0_ListDirectory.cpp) =====
// 0x2F5BF0 ListDirectory (dev, path, skip, max, table, countOut) (memory card file system, like sceMcGetDir): the path
// (checked by 0x2F7DE8, error 0x81010013; the device mounted at 0x71B748 + dev * 0x898 + 0x88C, else 0x8101006F; made whole
// by 0x2F2058, "/" alone is error 0x81010016) is split at its last "/" into a directory and a name pattern; the directory
// (LookupPath 0x2F3D08, flag 0x20 or error 0x81010014) must start with "." and ".." (else 0x81019002); its entries, cluster
// by cluster (0x2F6D78 into 0x71C880, the chain by 0x2F25B8) and two to a cluster, are matched against the pattern
// (0x2F1D70; hidden ones, flag 0x2000, left out); after skip matches each one fills a 0x38-byte table row (times +8 / +0x18,
// size +4, flags, name) until max rows; the root's first cluster (only "." and "..") is passed over; the row count goes
// to countOut and 0 is returned
#include "decomp_d.h"
namespace fn_002f5bf0 {
PS2X_DECOMP(0x2F5BF0, ListDirectory, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x600);
    const uint32_t dev = arg(ctx, 0), path = arg(ctx, 1), countOut = arg(ctx, 5);
    uint32_t skip = arg(ctx, 2), table = arg(ctx, 4);
    const int32_t max = static_cast<int32_t>(arg(ctx, 3));
    const uint32_t whole = frame.at(0), dirPath = frame.at(0x80), pattern = frame.at(0x100);
    const uint32_t slotCopy = frame.at(0x140), name = frame.at(0x180), dir = frame.at(0x340), err = frame.at(0x540);
    const uint32_t buffer = 0x71C880u;
    g.st32(frame.at(0x544), static_cast<uint32_t>(max));
    g.st32(frame.at(0x548), countOut);
    g.st32(frame.at(0x54C), 0);
    auto copyEntry = [&](uint32_t dst, uint32_t src) {
        for (uint32_t i = 0; i < 0x200; ++i)
            g.st8(dst + i, g.ld8(src + i));
    };
    auto ld64any = [&](uint32_t at) { // a doubleword at any alignment (ldl / ldr)
        uint64_t v = 0;
        for (uint32_t i = 0; i < 8; ++i)
            v |= static_cast<uint64_t>(g.ld8(at + i)) << (i * 8);
        return v;
    };
    auto finish = [&](uint32_t rows) {
        if (countOut != 0)
            g.st32(countOut, rows);
        ret(ctx, 0);
    };
    if (jal(rdram, ctx, runtime, 0x2F7DE8u) == 0)
    {
        ret(ctx, 0x81010013u);
        return;
    }
    if (g.ld32(0x71B748u + dev * 0x898 + 0x88C) == 0)
    {
        ret(ctx, 0x8101006Fu);
        return;
    }
    if (jal(rdram, ctx, runtime, 0x2F2058u, {dev, path, whole}) == 0 ||
        jal(rdram, ctx, runtime, 0x31287Cu, {whole, 0x6B0158u}) == 0)
    {
        ret(ctx, 0x81010016u);
        return;
    }
    // split at the last "/": the directory and the name pattern
    jal(rdram, ctx, runtime, 0x3129C8u, {dirPath, whole});
    g.st8(jal(rdram, ctx, runtime, 0x317420u, {dirPath, 0x2F}), 0);
    g.st32(frame.at(0x550), pattern);
    const uint32_t dirLength = jal(rdram, ctx, runtime, 0x312AE0u, {dirPath});
    jal(rdram, ctx, runtime, 0x3129C8u, {g.ld32(frame.at(0x550)), dirPath + dirLength + 1});
    const bool root = jal(rdram, ctx, runtime, 0x312AE0u, {dirPath}) == 0;
    setReg(ctx, 8, 0);
    const uint32_t found = jal(rdram, ctx, runtime, 0x2F3D08u, {dev, root ? 0x6B0158u : dirPath, dir, 0});
    g.st32(err, found);
    if (found != 0x81010011u)
    {
        ret(ctx, found);
        return;
    }
    if ((g.ld16(dir) & 0x20) == 0)
    {
        ret(ctx, 0x81010014u);
        return;
    }
    g.st32(frame.at(0x554), slotCopy);
    // the directory starts with "." and ".."
    auto readSlot = [&](uint32_t index) {
        const uint32_t r = jal(rdram, ctx, runtime, 0x2F2958u, {dev, g.ld32(frame.at(0x554)), g.ld32(dir + 0x10), index});
        g.st32(err, r);
        if (r == 0)
            return true;
        if (r == 0x81010002u)
        {
            g.st32(err, 0x81019002u);
            ret(ctx, 0x81019002u);
        }
        else
            ret(ctx, r);
        return false;
    };
    if (!readSlot(0))
        return;
    if ((g.ld16(slotCopy) & 0x8000) == 0)
    {
        ret(ctx, 0x81019002u);
        return;
    }
    setReg(ctx, 6, 0x6B0000u);
    if (jal(rdram, ctx, runtime, 0x31287Cu, {name, 0x6B0140u}) != 0)
    {
        ret(ctx, 0x81019002u);
        return;
    }
    if (!readSlot(1))
        return;
    if ((g.ld16(slotCopy) & 0x8000) == 0)
    {
        ret(ctx, 0x81019002u);
        return;
    }
    setReg(ctx, 7, 0x6B0000u);
    if (jal(rdram, ctx, runtime, 0x31287Cu, {name, 0x6B0148u}) != 0 || static_cast<int32_t>(g.ld32(dir + 4)) < 2)
    {
        ret(ctx, 0x81019002u);
        return;
    }
    uint32_t rows = 0;
    if (!(static_cast<int32_t>(skip) < static_cast<int32_t>(g.ld32(dir + 4))))
    {
        finish(0);
        return;
    }
    uint32_t cluster = g.ld32(dir + 0x10);
    // next cluster of the chain: false when done (the result is already set)
    auto nextCluster = [&]() {
        cluster = jal(rdram, ctx, runtime, 0x2F25B8u, {dev, cluster, err});
        const uint32_t e = g.ld32(err);
        if (e == 0x81010059u)
        {
            ret(ctx, 0x81019002u);
            return false;
        }
        if (e != 0)
        {
            ret(ctx, e);
            return false;
        }
        return true;
    };
    if (root)
    {
        // the root's first cluster holds only "." and ".."
        const uint32_t left = g.ld32(dir + 4) - 2;
        g.st32(dir + 4, left);
        if (left == 0)
        {
            finish(0);
            return;
        }
        if (!nextCluster())
            return;
    }
    while (g.ld32(dir + 4) != 0)
    {
        if (jal(rdram, ctx, runtime, 0x2F6D78u, {dev, buffer, cluster, 1}) == 0)
        {
            ret(ctx, 0x8101006Fu);
            return;
        }
        bool done = false;
        for (uint32_t i = 0; i < 2; ++i)
        {
            const uint32_t slot = buffer + i * 0x200;
            copyEntry(g.ld32(frame.at(0x554)), slot);
            setReg64(ctx, 9, g.ld64(slot + 0x1E0));
            setReg64(ctx, 5, g.ld64(slot + 0x1E8));
            setReg64(ctx, 6, g.ld64(slot + 0x1F0));
            setReg64(ctx, 7, g.ld64(slot + 0x1F8));
            const uint32_t flags = g.ld16(slotCopy);
            g.st8(name + 0x1F, 0);
            if ((flags & 0x8000) != 0 && (flags & 0x2000) == 0 &&
                jal(rdram, ctx, runtime, 0x2F1D70u, {name, g.ld32(frame.at(0x550))}) == 1)
            {
                if (skip != 0)
                    --skip;
                else
                {
                    setReg(ctx, 8, static_cast<uint32_t>(max));
                    if (table != 0 && max > 0)
                    {
                        // a row: created / modified times, size, flags and name
                        const uint32_t size = g.ld32(slotCopy + 4);
                        const uint32_t attr = g.ld16(slotCopy);
                        for (uint32_t k = 0; k < 8; ++k)
                            g.st8(table + k, g.ld8(slotCopy + 8 + k));
                        for (uint32_t k = 0; k < 8; ++k)
                            g.st8(table + 8 + k, g.ld8(slotCopy + 0x18 + k));
                        setReg64(ctx, 9, ld64any(slotCopy + 0x18));
                        g.st32(table + 0x10, size);
                        g.st16(table + 0x14, static_cast<uint16_t>(attr));
                        jal(rdram, ctx, runtime, 0x3129C8u, {table + 0x18, name});
                        setReg(ctx, 9, 0x6B0000u);
                        if (jal(rdram, ctx, runtime, 0x31287Cu, {name, 0x6B0140u}) == 0)
                            g.st16(table + 0x14, g.ld16(dir)); // "." gets the directory's own flags
                        jal(rdram, ctx, runtime, 0x31287Cu, {name, 0x6B0148u}); // its answer is not used
                        table += 0x38;
                    }
                    ++rows;
                    if (max > 0 && !(static_cast<int32_t>(rows) < max))
                    {
                        done = true;
                        break;
                    }
                }
            }
            const uint32_t left = g.ld32(dir + 4) - 1;
            g.st32(dir + 4, left);
            if (left == 0)
            {
                done = true;
                break;
            }
        }
        if (done)
            break;
        if (!nextCluster())
            return;
    }
    finish(rows);
}
} // namespace fn_002f5bf0

// ===== 0x2F6110 SetFileMode (was 002f6110_SetFileMode.cpp) =====
// 0x2F6110 SetFileMode (i, path, mode): StartChannel (0x2F3988(i)) and path resolved (0x2F3A30, into a 0x2E0-byte stack frame), the entry found
// (0x2F3D08: 0x81010011, else that result) and bit 5 of its flags set (else 0x81010014): its flags keep 0xE7F0 and take
// mode & 0x180F, its time is set from the clock (0x2F7860(i, &clock), BCD bytes) and it is written back (0x2F4158); then 0
// when the directory is flushed (0x2F6830), else 0x8101006F
#include "decomp_d.h"
namespace fn_002f6110 {
PS2X_DECOMP(0x2F6110, SetFileMode, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x2E0);
    const uint32_t i = arg(ctx, 0), path = arg(ctx, 1), mode = arg(ctx, 2) & 0xFFFF;
    const uint32_t found = frame.at(0), entry = frame.at(0x80), clock = frame.at(0x280);
    const uint32_t w0 = frame.at(0x290), w1 = frame.at(0x294);
    jal(rdram, ctx, runtime, 0x2F3988u, {i});
    if (reg64(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F3A30u, {i, path, found});
    if (reg64(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 8, w1);
    jal(rdram, ctx, runtime, 0x2F3D08u, {i, found, entry, w0});
    if (reg64(ctx, 2) != sext(0x81010011u))
    {
        retVoid(ctx);
        return;
    }
    const uint16_t flags = g.ld16(entry);
    if (!(flags & 0x20))
    {
        ret(ctx, 0x81010014u);
        return;
    }
    g.st16(entry, static_cast<uint16_t>((flags & 0xE7F0) | (mode & 0x180F)));
    jal(rdram, ctx, runtime, 0x2F7860u, {i, clock});
    auto bcd = [&](uint32_t at) { const uint32_t b = g.ld8(clock + at); return (b >> 4) * 10 + (b & 0xF); };
    const uint32_t year = bcd(7) + 2000, month = bcd(6), day = bcd(5), hours = bcd(3), minutes = bcd(2), seconds = bcd(1);
    g.st16(entry + 0x1E, static_cast<uint16_t>(year));
    g.st8(entry + 0x1D, static_cast<uint8_t>(month));
    g.st8(entry + 0x1C, static_cast<uint8_t>(day));
    g.st8(entry + 0x1B, static_cast<uint8_t>(hours));
    g.st8(entry + 0x1A, static_cast<uint8_t>(minutes));
    g.st8(entry + 0x19, static_cast<uint8_t>(seconds));
    jal(rdram, ctx, runtime, 0x2F4158u, {i, entry, g.ld32(w0), g.ld32(w1)});
    if (reg64(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F6830u, {i});
    ret(ctx, reg64(ctx, 2) != 0 ? 0u : 0x8101006Fu);
}
} // namespace fn_002f6110

// ===== 0x2F6298 RenameFile (was 002f6298_RenameFile.cpp) =====
// 0x2F6298 RenameFile (i, from, to): StartChannel (0x2F3988(i)) and from resolved (0x2F3A30, into a 0x380-byte stack frame); their errors are
// returned; 0x81010016 when to holds a '/' (strchr 0x3126DC) or is not a valid name (0x2F1D10), 0x8101005B when too long
// (0x2F1CA0); the new path (from's directory + to: strcpy 0x3129C8, strrchr 0x317420) must not exist (0x2F3D08 gives
// 0x81010002, else that result) and from must (0x81010011); the entry's name becomes to and it is written back (0x2F4158;
// its error returned); then 0 when the directory is flushed (0x2F6830), else 0x8101006F
#include "decomp_d.h"
namespace fn_002f6298 {
PS2X_DECOMP(0x2F6298, RenameFile, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x380);
    const uint32_t i = arg(ctx, 0), from = arg(ctx, 1), to = arg(ctx, 2);
    const uint32_t entry = frame.at(0), found = frame.at(0x200), newPath = frame.at(0x280);
    const uint32_t w0 = frame.at(0x300), w1 = frame.at(0x304);
    jal(rdram, ctx, runtime, 0x2F3988u, {i});
    if (reg64(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F3A30u, {i, from, found});
    if (reg64(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    jal(rdram, ctx, runtime, 0x3126DCu, {to, '/'});
    if (reg64(ctx, 2) != 0)
    {
        ret(ctx, 0x81010016u);
        return;
    }
    jal(rdram, ctx, runtime, 0x3129C8u, {newPath, found});
    const uint32_t slash = jal(rdram, ctx, runtime, 0x317420u, {newPath, '/'});
    jal(rdram, ctx, runtime, 0x3129C8u, {slash + 1, to});
    jal(rdram, ctx, runtime, 0x2F1D10u, {to});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0x81010016u);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F1CA0u, {to});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0x8101005Bu);
        return;
    }
    setReg(ctx, 8, w1);
    jal(rdram, ctx, runtime, 0x2F3D08u, {i, newPath, entry, w0});
    if (reg64(ctx, 2) != sext(0x81010002u))
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 8, w1);
    jal(rdram, ctx, runtime, 0x2F3D08u, {i, found, entry, w0});
    if (reg64(ctx, 2) != sext(0x81010011u))
    {
        retVoid(ctx);
        return;
    }
    jal(rdram, ctx, runtime, 0x3129C8u, {entry + 0x40, to});
    jal(rdram, ctx, runtime, 0x2F4158u, {i, entry, g.ld32(w0), g.ld32(w1)});
    if (reg64(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F6830u, {i});
    ret(ctx, reg64(ctx, 2) != 0 ? 0u : 0x8101006Fu);
}
} // namespace fn_002f6298

// ===== 0x2F6418 OpenFileInChannel (was 002f6418_OpenFileInChannel.cpp) =====
// 0x2F6418 OpenFileInChannel (i, path): StartChannel (0x2F3988(i)), then 0x2F3A30(i, path, &found) and 0x2F3D08(i, &found, &entry, 0, t0 = 0) (a 0x2D0-byte
// stack frame); any error but 0x81010011 (found) from those is returned; 0x81010014 unless bit 5 of entry's flags is set;
// then r = 0x2F4300(i, entry +0x10, entry +4, &err) and returns err when that set one, else r
#include "decomp_d.h"
namespace fn_002f6418 {
PS2X_DECOMP(0x2F6418, OpenFileInChannel, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x2D0);
    const uint32_t i = arg(ctx, 0), path = arg(ctx, 1);
    const uint32_t entry = frame.at(0), found = frame.at(0x200), err = frame.at(0x280);
    uint32_t r = jal(rdram, ctx, runtime, 0x2F3988u, {i});
    g.st32(err, r);
    if (reg64(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    r = jal(rdram, ctx, runtime, 0x2F3A30u, {i, path, found});
    g.st32(err, r);
    if (reg64(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 8, 0);
    r = jal(rdram, ctx, runtime, 0x2F3D08u, {i, found, entry, 0u});
    g.st32(err, r);
    if (reg64(ctx, 2) != sext(0x81010011u))
    {
        retVoid(ctx);
        return;
    }
    if (!(g.ld16(entry) & 0x20))
    {
        ret(ctx, 0x81010014u);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F4300u, {i, g.ld32(entry + 0x10), g.ld32(entry + 4), err});
    const uint32_t e = g.ld32(err);
    if (e != 0)
        setReg(ctx, 2, e);
    retVoid(ctx);
}
} // namespace fn_002f6418

// ===== 0x2F64E0 ResetChannels71CC80 (was 002f64e0_ResetChannels71CC80.cpp) =====
// 0x2F64E0 ResetChannels71CC80(): the two 0x2010-byte entries at 0x71CC80: +0 = -1, +0xC = 0; returns 1.
#include "ps2x_decomp.h"
namespace fn_002f64e0 {
PS2X_DECOMP(0x2F64E0, ResetChannels71CC80, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    for (uint32_t e = 0x71CC80u; e < 0x71CC80u + 0x4020u; e += 0x2010)
    {
        g.st32(e, 0xFFFFFFFFu);
        g.st32(e + 0xC, 0);
    }
    ret(ctx, 1);
}
} // namespace fn_002f64e0

// ===== 0x2F6518 Forward2F6518To2F7288 (was 002f6518_Forward2F6518To2F7288.cpp) =====
// 0x2F6518 Forward2F6518To2F7288 (...): calls 0x2F7288 with the same arguments and returns its v0
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002f6518 {
PS2X_DECOMP(0x2F6518, Forward2F6518To2F7288, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2F7288u)), retVoid(ctx));
}
} // namespace fn_002f6518

// ===== 0x2F6538 Forward2F6538To2F7460 (was 002f6538_Forward2F6538To2F7460.cpp) =====
// 0x2F6538 Forward2F6538To2F7460 (...): calls 0x2F7460 with the same arguments and returns its v0
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002f6538 {
PS2X_DECOMP(0x2F6538, Forward2F6538To2F7460, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2F7460u)), retVoid(ctx));
}
} // namespace fn_002f6538

// ===== 0x2F6558 Forward2F6558To2F7638 (was 002f6558_Forward2F6558To2F7638.cpp) =====
// 0x2F6558 Forward2F6558To2F7638 (...): calls 0x2F7638 with the same arguments and returns its v0
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002f6558 {
PS2X_DECOMP(0x2F6558, Forward2F6558To2F7638, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2F7638u)), retVoid(ctx));
}
} // namespace fn_002f6558

// ===== 0x2F6578 LoadChannelHeader (was 002f6578_LoadChannelHeader.cpp) =====
// 0x2F6578 LoadChannelHeader (i): reads the channel header (0x2F7968(i, 0x720CC0, 0, 1, t0 = 0)); 0 when that fails, else its 0x184 bytes are copied
// to channel i's entry of the table at 0x686340 and 1 is returned
#include "decomp_d.h"
namespace fn_002f6578 {
PS2X_DECOMP(0x2F6578, LoadChannelHeader, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint32_t i = arg(ctx, 0), from = 0x720CC0u;
    setReg(ctx, 8, 0);
    jal(rdram, ctx, runtime, 0x2F7968u, {i, from, 0u, 1u});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t to = i * 0x184u + 0x686340u;
    // copied 32 bytes at a time (four doublewords loaded, then stored), then the last word
    for (uint32_t k = 0; k < 0x180; k += 0x20)
    {
        const uint64_t d0 = g.ldu64(from + k), d1 = g.ldu64(from + k + 8), d2 = g.ldu64(from + k + 0x10),
                       d3 = g.ldu64(from + k + 0x18);
        g.stu64(to + k, d0);
        g.stu64(to + k + 8, d1);
        g.stu64(to + k + 0x10, d2);
        g.stu64(to + k + 0x18, d3);
    }
    g.st32(to + 0x180, g.ld32(from + 0x180));
    ret(ctx, 1);
}
} // namespace fn_002f6578

// ===== 0x2F6690 WriteChannelHeader (was 002f6690_WriteChannelHeader.cpp) =====
// 0x2F6690 WriteChannelHeader (i): fills the sector buffer 0x720CC0 with 0xFF (0x800 bytes, memset 0x3124F4), copies channel i's 0x184-byte entry of
// the table at 0x686340 into it and writes it (0x2F7B20(i, 0x720CC0, 0, 1)); returns whether that returned nonzero
#include "decomp_d.h"
namespace fn_002f6690 {
PS2X_DECOMP(0x2F6690, WriteChannelHeader, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t i = arg(ctx, 0), to = 0x720CC0u;
    jal(rdram, ctx, runtime, 0x3124F4u, {to, 0xFFu, 0x800u});
    const uint32_t from = i * 0x184u + 0x686340u;
    // copied 32 bytes at a time (four doublewords loaded, then stored), then the last word
    for (uint32_t k = 0; k < 0x180; k += 0x20)
    {
        const uint64_t d0 = g.ldu64(from + k), d1 = g.ldu64(from + k + 8), d2 = g.ldu64(from + k + 0x10),
                       d3 = g.ldu64(from + k + 0x18);
        g.stu64(to + k, d0);
        g.stu64(to + k + 8, d1);
        g.stu64(to + k + 0x10, d2);
        g.stu64(to + k + 0x18, d3);
    }
    g.st32(to + 0x180, g.ld32(from + 0x180));
    jal(rdram, ctx, runtime, 0x2F7B20u, {i, to, 0u, 1u});
    ret(ctx, reg64(ctx, 2) != 0 ? 1u : 0u);
}
} // namespace fn_002f6690

// ===== 0x2F67B0 ScaledCall2F7B00 (was 002f67b0_ScaledCall2F7B00.cpp) =====
// 0x2F67B0 ScaledCall2F7B00 (i, buf, count, n): with unit = the halfword at +0x2A of entry i (0x184 bytes each) of the table at 0x686340,
// returns 0x2F7B00(i, buf, count * unit, n * unit) (t0 = unit)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002f67b0 {
PS2X_DECOMP(0x2F67B0, ScaledCall2F7B00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t i = arg(ctx, 0), buf = arg(ctx, 1), count = arg(ctx, 2), n = arg(ctx, 3);
    const uint32_t unit = g.ld16(0x686340u + i * 0x184u + 0x2A);
    setReg(ctx, 8, unit);
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2F7B00u, {i, buf, count * unit, unit * n})), retVoid(ctx));
}
} // namespace fn_002f67b0

// ===== 0x2F67F0 ScaledCall2F7B20 (was 002f67f0_ScaledCall2F7B20.cpp) =====
// 0x2F67F0 ScaledCall2F7B20 (i, buf, count, n): with unit = the halfword at +0x2A of entry i (0x184 bytes each) of the table at 0x686340,
// returns 0x2F7B20(i, buf, count * unit, n * unit) (t0 = unit)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002f67f0 {
PS2X_DECOMP(0x2F67F0, ScaledCall2F7B20, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t i = arg(ctx, 0), buf = arg(ctx, 1), count = arg(ctx, 2), n = arg(ctx, 3);
    const uint32_t unit = g.ld16(0x686340u + i * 0x184u + 0x2A);
    setReg(ctx, 8, unit);
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2F7B20u, {i, buf, count * unit, unit * n})), retVoid(ctx));
}
} // namespace fn_002f67f0

// ===== 0x2F6830 CloseSlot71CC80 (was 002f6830_CloseSlot71CC80.cpp) =====
// 0x2F6830 CloseSlot71CC80 (i): slot i (0x2010 bytes each) of the table at 0x71CC80: 1 when its handle (+0) is -1; else
// 0x2F67F0(i, slot + 0x10, handle, slot->+0xC), then handle = -1 and +0xC = 0
#include "decomp_d.h"
namespace fn_002f6830 {
PS2X_DECOMP(0x2F6830, CloseSlot71CC80, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t slot = 0x71CC80u + arg(ctx, 0) * 0x2010u;
    const uint32_t handle = g.ld32(slot);
    if (handle == 0xFFFFFFFFu)
    {
        ret(ctx, 1);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F67F0u, {arg(ctx, 0), slot + 0x10, handle, g.ld32(slot + 0xC)});
    g.st32(slot, 0xFFFFFFFFu);
    g.st32(slot + 0xC, 0);
    retVoid(ctx);
}
} // namespace fn_002f6830

// ===== 0x2F68A0 CacheStreamSector (was 002f68a0_CacheStreamSector.cpp) =====
// 0x2F68A0 CacheStreamSector (channel, data, offset): sector = channel's start (+0x34 of its 0x184-byte record at 0x686340) + offset,
// block = sector * (+0x2A) / (+0x2C); the channel's cache at 0x71CC80 + channel * 0x2010 (+0 first sector, +4 last, +8 block, +0xC
// count, +0x10 eight 1 KB slots): an empty cache (first -1), or the next sector of the same block with room, takes the 1 KB of data
// in the next slot and returns 1; anything else flushes it with 0x2F6830(channel) first, starts it again with this sector and
// returns that call's result
#include "decomp_d.h"
namespace fn_002f68a0 {
PS2X_DECOMP(0x2F68A0, CacheStreamSector, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t channel = arg(ctx, 0), data = arg(ctx, 1);
    const uint32_t info = 0x686340u + channel * 0x184;
    const uint32_t sector = arg(ctx, 2) + g.ld32(info + 0x34);
    const int32_t scaled = static_cast<int32_t>(sector * g.ld16(info + 0x2A));
    const uint32_t per = g.ld16(info + 0x2C);
    // div: PS2RECOMP-QUIRK: by 0 gives lo = dividend < 0 ? 1 : -1, and the game's break 7 goes to handleBreak and the game
    // keeps going; on the PS2 the break traps first.
    int32_t block;
    if (per == 0)
    {
        runtime->handleBreak(rdram, ctx);
        block = scaled < 0 ? 1 : -1;
    }
    else
        block = scaled / static_cast<int32_t>(per);
    const uint32_t cache = 0x71CC80u + channel * 0x2010;
    const auto copyIn = [&](uint32_t to) {
        for (uint32_t k = 0; k < 0x400; k++)
            g.st8(to + k, g.ld8(data + k));
    };
    const auto start = [&] {
        g.st32(cache, sector);
        g.st32(cache + 4, sector);
        g.st32(cache + 8, static_cast<uint32_t>(block));
        g.st32(cache + 0xC, 0);
        copyIn(cache + 0x10);
        g.st32(cache + 0xC, g.ld32(cache + 0xC) + 1);
    };
    if (g.ld32(cache) == 0xFFFFFFFFu)
    {
        start();
        ret(ctx, 1);
        return;
    }
    if (sector == g.ld32(cache + 4) + 1 && static_cast<int32_t>(g.ld32(cache + 0xC)) < 8 &&
        g.ld32(cache + 8) == static_cast<uint32_t>(block))
    {
        g.st32(cache + 4, sector);
        copyIn(cache + (g.ld32(cache + 0xC) << 10) + 0x10);
        g.st32(cache + 0xC, g.ld32(cache + 0xC) + 1);
        ret(ctx, 1);
        return;
    }
    const uint32_t flushed = jal(rdram, ctx, runtime, 0x2F6830u, {channel});
    start();
    ret(ctx, flushed);
}
} // namespace fn_002f68a0

// ===== 0x2F6C38 ReadCachedSector (was 002f6c38_ReadCachedSector.cpp) =====
// 0x2F6C38 ReadCachedSector (i, out, sector): sector + the channel's first sector (+0x34 of the 0x686340 table) is copied (0x400 bytes, 32 at a time)
// from channel i's cache (0x2010 bytes each at 0x71CC80: first sector +0, count +0xC, data +0x10) when it is in there
// (returns 1), else read (0x2F67B0(i, out, sector, 1), whose result is returned)
#include "decomp_d.h"
namespace fn_002f6c38 {
PS2X_DECOMP(0x2F6C38, ReadCachedSector, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x10);
    const uint32_t i = arg(ctx, 0), out = arg(ctx, 1);
    const uint32_t cache = i * 0x2010u + 0x71CC80u;
    const uint32_t sector = arg(ctx, 2) + g.ld32(i * 0x184u + 0x686340u + 0x34);
    const uint32_t first = g.ld32(cache);
    if (static_cast<int32_t>(sector) < static_cast<int32_t>(first) ||
        !(static_cast<int32_t>(sector) < static_cast<int32_t>(first + g.ld32(cache + 0xC))))
    {
        jal(rdram, ctx, runtime, 0x2F67B0u, {i, out, sector, 1u});
        retVoid(ctx);
        return;
    }
    const uint32_t from = cache + 0x10 + ((sector - first) << 10);
    for (uint32_t k = 0; k < 0x400; k += 0x20)
    {
        const uint64_t d0 = g.ldu64(from + k), d1 = g.ldu64(from + k + 8), d2 = g.ldu64(from + k + 0x10),
                       d3 = g.ldu64(from + k + 0x18);
        g.stu64(out + k, d0);
        g.stu64(out + k + 8, d1);
        g.stu64(out + k + 0x10, d2);
        g.stu64(out + k + 0x18, d3);
    }
    ret(ctx, 1);
}
} // namespace fn_002f6c38

// ===== 0x2F6D78 Forward2F6D78To2F6C38 (was 002f6d78_Forward2F6D78To2F6C38.cpp) =====
// 0x2F6D78 Forward2F6D78To2F6C38 (...): calls 0x2F6C38 with the same arguments and returns its v0
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002f6d78 {
PS2X_DECOMP(0x2F6D78, Forward2F6D78To2F6C38, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2F6C38u)), retVoid(ctx));
}
} // namespace fn_002f6d78

// ===== 0x2F6D98 Forward2F6D98To2F68A0 (was 002f6d98_Forward2F6D98To2F68A0.cpp) =====
// 0x2F6D98 Forward2F6D98To2F68A0 (...): calls 0x2F68A0 with the same arguments and returns its v0
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002f6d98 {
PS2X_DECOMP(0x2F6D98, Forward2F6D98To2F68A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2F68A0u)), retVoid(ctx));
}
} // namespace fn_002f6d98

// ===== 0x2F6DB8 HasId686340 (was 002f6db8_HasId686340.cpp) =====
// 0x2F6DB8 HasId686340(i, id): 1 if id is one of the 32 words at +0xD0 of record i (0x184 bytes each) of the table
// at 0x686340, else 0.
#include "ps2x_decomp.h"
namespace fn_002f6db8 {
PS2X_DECOMP(0x2F6DB8, HasId686340, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t words = 0x686340u + arg(ctx, 0) * 0x184u + 0xD0, id = arg(ctx, 1);
    for (uint32_t i = 0; i < 32; ++i)
        if (g.ld32(words + i * 4) == id)
            return ret(ctx, 1);
    ret(ctx, 0);
}
} // namespace fn_002f6db8

// ===== 0x2F6E00 ScaleCall2F6DB8 (was 002f6e00_ScaleCall2F6DB8.cpp) =====
// 0x2F6E00 ScaleCall2F6DB8 (i, x): e = 0x686340 + i * 0x184 (16-bit fields +0x2A mul, +0x2C div): returns
// 0x2F6DB8(i, x * mul / div, mul) (signed divide; by 0: the game's break 7 and the EE's result)
#include "decomp_d.h"
namespace fn_002f6e00 {
PS2X_DECOMP(0x2F6E00, ScaleCall2F6DB8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t i = arg(ctx, 0), x = arg(ctx, 1);
    const uint32_t e = i * 0x184u + 0x686340u;
    const uint32_t mul = g.ld16(e + 0x2A), div = g.ld16(e + 0x2C);
    const uint32_t prod = x * mul;
    if (div == 0)
        divZeroBreak(rdram, ctx, runtime);
    const uint32_t q = divLo(ctx, prod, div);
    jal(rdram, ctx, runtime, 0x2F6DB8u, {i, q, mul});
    retVoid(ctx);
}
} // namespace fn_002f6e00

// ===== 0x2F6E48 FindUsedBlocks (was 002f6e48_FindUsedBlocks.cpp) =====
// 0x2F6E48 FindUsedBlocks (dev, info, out): info = {page size, pages per block, pages}; for each block after the first (up to 16 found) reads
// its first pages into the buffer at 0x720CC0 (0x2F7968(dev, buf, block * pages per block, 0x800 / page size)) and lists the
// block in out when any word there is not 0xFFFFFFFF (erased); returns 1
#include "decomp_d.h"
namespace fn_002f6e48 {
PS2X_DECOMP(0x2F6E48, FindUsedBlocks, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xC0);
    const uint32_t sp = reg(ctx, 29), dev = arg(ctx, 0), info = arg(ctx, 1);
    uint32_t out = arg(ctx, 2);
    const uint32_t buf = 0x720CC0u;
    const uint32_t perBlock = g.ld32(info + 4);
    if (perBlock == 0)
        divZeroBreak(rdram, ctx, runtime);
    const int32_t blocks = static_cast<int32_t>(divLo(ctx, g.ld32(info + 8), perBlock));
    g.st32(sp, dev);
    int32_t found = 0;
    for (int32_t block = 1; block < blocks && found < 16; block++)
    {
        const uint32_t pageSize = g.ld32(info), pagesPer = g.ld32(info + 4);
        const uint32_t pages = divuLo(ctx, 0x800, pageSize);
        if (pageSize == 0)
            divZeroBreak(rdram, ctx, runtime);
        setReg(ctx, 8, 0); // t0 = 0, as the game leaves it
        jal(rdram, ctx, runtime, 0x2F7968u, {g.ld32(sp), buf, static_cast<uint32_t>(block) * pagesPer, pages});
        const uint32_t words = (g.ld32(info) * pages) >> 2;
        bool used = false;
        for (uint32_t k = 0; k < words; k++)
            if (g.ld32(buf + k * 4) != 0xFFFFFFFFu)
            {
                used = true;
                break;
            }
        if (used)
        {
            g.st32(out, static_cast<uint32_t>(block));
            out += 4;
            found++;
        }
    }
    ret(ctx, 1);
}
} // namespace fn_002f6e48

// ===== 0x2F6FC0 PickNewerSector (was 002f6fc0_PickNewerSector.cpp) =====
// 0x2F6FC0 PickNewerSector (): clears the word at 0x686648 (the newest number), waits on the semaphore 0x7214C0, 0x321B90(0x7235C0, 0x7236BF)
// (cache range), then picks the newer of the two 0x80-byte copies at 0x7235C0 and 0x723640 by their first word (signed):
// the newest number goes to 0x686648; returns the copy chosen (the first copy, with +8 cleared, when neither is newer)
#include "decomp_d.h"
namespace fn_002f6fc0 {
PS2X_DECOMP(0x2F6FC0, PickNewerSector, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t newest = 0x686648u, a = 0x7235C0u, b = 0x723640u;
    g.st32(newest, 0);
    jal(rdram, ctx, runtime, 0x321360u, {g.ld32(0x7214C0u)});
    jal(rdram, ctx, runtime, 0x321B90u, {a, a + 0xFF});
    int32_t v = static_cast<int32_t>(g.ld32(a));
    if (static_cast<int32_t>(g.ld32(newest)) < v && static_cast<int32_t>(g.ld32(b)) < v)
    {
        g.st32(newest, static_cast<uint32_t>(v));
        ret(ctx, a);
        return;
    }
    v = static_cast<int32_t>(g.ld32(b));
    if (static_cast<int32_t>(g.ld32(newest)) < v && static_cast<int32_t>(g.ld32(a)) < v)
    {
        g.st32(newest, static_cast<uint32_t>(v));
        ret(ctx, b);
        return;
    }
    g.st32(a + 8, 0);
    ret(ctx, a);
}
} // namespace fn_002f6fc0

// ===== 0x2F7090 ReadInto7235C0 (was 002f7090_ReadInto7235C0.cpp) =====
// 0x2F7090 ReadInto7235C0 (): 0x321360(the word at 0x7214C0), then 0x321B90(0x7235C0, 0x72363F); clears +8 of the buffer when its
// first word is <= 0; returns 0x7235C0
#include "decomp_d.h"
namespace fn_002f7090 {
PS2X_DECOMP(0x2F7090, ReadInto7235C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t buffer = 0x7235C0u;
    jal(rdram, ctx, runtime, 0x321360u, {g.ld32(0x7214C0u)});
    jal(rdram, ctx, runtime, 0x321B90u, {buffer, buffer + 0x7F});
    if (static_cast<int32_t>(g.ld32(buffer)) <= 0)
        g.st32(buffer + 8, 0);
    ret(ctx, buffer);
}
} // namespace fn_002f7090

// ===== 0x2F70E8 Call321350OnHandleThenEi (was 002f70e8_Call321350OnHandleThenEi.cpp) =====
// 0x2F70E8 Call321350OnHandleThenEi (): 0x321350(the word at 0x7214C0), then sync and ei (interrupts on again)
#include "decomp_d.h"
namespace fn_002f70e8 {
PS2X_DECOMP(0x2F70E8, Call321350OnHandleThenEi, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x10);
    jal(rdram, ctx, runtime, 0x321350u, {g.ld32(0x7214C0u)});
    ctx->cop0_status |= 0x10000; // ei
    retVoid(ctx);
}
} // namespace fn_002f70e8

// ===== 0x2F7118 InitSlots7214C8 (was 002f7118_InitSlots7214C8.cpp) =====
// 0x2F7118 InitSlots7214C8 (): clears the word at 0x686648, creates a semaphore (0x321320, max 0x7F, init 0, attr 0x6B01B8, in a 0x30-byte stack
// frame) and keeps its id at 0x7214C0; 0 when that fails; else sets up both 0x24-byte slots at 0x7214C8 (free, 0x200,
// 0x10, 0x4000) and returns 1
#include "decomp_d.h"
namespace fn_002f7118 {
PS2X_DECOMP(0x2F7118, InitSlots7214C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint32_t param = frame.at(0);
    g.st32(0x686648u, 0);
    g.st32(param + 4, 0x7F);
    g.st32(param + 0x14, 0x6B01B8u);
    g.st32(param + 8, 0);
    const uint32_t id = jal(rdram, ctx, runtime, 0x321320u, {param});
    g.st32(0x7214C0u, id);
    // PS2RECOMP-QUIRK: bgez on the id tests only its low 32 bits here; the real EE tests the whole 64-bit register
    if (static_cast<int32_t>(id) < 0)
    {
        ret(ctx, 0);
        return;
    }
    for (uint32_t slot = 0x7214C8u; slot < 0x7214C8u + 0x48; slot += 0x24)
    {
        g.st32(slot, 0);
        g.st32(slot + 8, 0x200);
        g.st32(slot + 0xC, 0x10);
        g.st32(slot + 0x10, 0x4000);
    }
    ret(ctx, 1);
}
} // namespace fn_002f7118

// ===== 0x2F71A8 CloseAll7214C8 (was 002f71a8_CloseAll7214C8.cpp) =====
// 0x2F71A8 CloseAll7214C8 (): 0x321330(the id at 0x7214C0) when it is not negative, then for both 0x24-byte slots at 0x7214C8 that are
// in use, 0x2F8488(slot->+4) and marks them free; returns 1
#include "decomp_d.h"
namespace fn_002f71a8 {
PS2X_DECOMP(0x2F71A8, CloseAll7214C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t id = g.ld32(0x7214C0u);
    if (static_cast<int32_t>(id) >= 0)
        jal(rdram, ctx, runtime, 0x321330u, {id});
    for (uint32_t slot = 0x7214C8u; slot < 0x7214C8u + 0x48; slot += 0x24)
    {
        if (g.ld32(slot) == 0)
            continue;
        jal(rdram, ctx, runtime, 0x2F8488u, {g.ld32(slot + 4)});
        g.st32(slot, 0);
    }
    ret(ctx, 1);
}
} // namespace fn_002f71a8

// ===== 0x2F7220 SetSlot7214C8Pair (was 002f7220_SetSlot7214C8Pair.cpp) =====
// 0x2F7220 SetSlot7214C8Pair(i, a, b): entry i of the 36-byte table at 0x7214C8 gets +0x1C = a, +0x20 = b. Returns 1.
#include "ps2x_decomp.h"
namespace fn_002f7220 {
PS2X_DECOMP(0x2F7220, SetSlot7214C8Pair, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t e = 0x7214C8u + arg(ctx, 0) * 0x24u;
    g.st32(e + 0x1C, arg(ctx, 1));
    g.st32(e + 0x20, arg(ctx, 2));
    ret(ctx, 1);
}
} // namespace fn_002f7220

// ===== 0x2F7248 SetSlot7214C8Key (was 002f7248_SetSlot7214C8Key.cpp) =====
// 0x2F7248 SetSlot7214C8Key(i, key): copies the 16 bytes at key (any alignment) to +8 of entry i of the 36-byte table
// at 0x7214C8. Returns 1.
#include "ps2x_decomp.h"
namespace fn_002f7248 {
PS2X_DECOMP(0x2F7248, SetSlot7214C8Key, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t e = 0x7214C8u + arg(ctx, 0) * 0x24u, key = arg(ctx, 1);
    uint8_t buf[16];
    for (uint32_t i = 0; i < 16; ++i) // both halves read before either is written, as the original
        buf[i] = g.ld8(key + i);
    for (uint32_t i = 0; i < 16; ++i)
        g.st8(e + 8 + i, buf[i]);
    ret(ctx, 1);
}
} // namespace fn_002f7248

// ===== 0x2F7288 ReadSlotInfo (was 002f7288_ReadSlotInfo.cpp) =====
// 0x2F7288 ReadSlotInfo (i, out): as the slot directory requests with request 3 (0xB0-byte stack frame): 0 when 0x2F8550(handle) says 3; else
// the request block at 0x721540 gets +8..+0x24 = 0, memset(0x7235C0, 0, 0x100), 0x321B90(0x7235C0, 0x7236BF), the word
// at 0x68664C = 3, then 0x2F8668(handle, that word, &0x2080, 0x721540, t0 = 0x2F70E8) until it returns 1; 0 when the +8
// of the copy 0x2F6FC0 picks is 0; else the slot's +8 / +0xC (16-bit) and +0x10 (32-bit) come from its bytes +0xC..+0x13,
// +0x14 = 1, those 16 bytes from +8 are copied to out and 1 is returned
#include "decomp_d.h"
namespace fn_002f7288 {
PS2X_DECOMP(0x2F7288, ReadSlotInfo, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xB0);
    const uint32_t slot = arg(ctx, 0) * 0x24u + 0x7214C8u, handleAt = slot + 4;
    const uint32_t req = 0x721540u;
    g.st32(frame.at(4), arg(ctx, 1));
    jal(rdram, ctx, runtime, 0x2F8550u, {g.ld32(handleAt)});
    if (reg64(ctx, 2) == 3)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(req + 0x24, 0);
    g.st32(frame.at(0), 0x2080);
    for (uint32_t at = 8; at <= 0x20; at += 4)
        g.st32(req + at, 0);
    jal(rdram, ctx, runtime, 0x3124F4u, {0x7235C0u, 0u, 0x100u});
    jal(rdram, ctx, runtime, 0x321B90u, {0x7235C0u, 0x7235C0u + 0xFF});
    g.st32(0x68664Cu, 3);
    do
    {
        setReg(ctx, 8, 0x2F70E8u);
        jal(rdram, ctx, runtime, 0x2F8668u, {g.ld32(handleAt), g.ld32(0x68664Cu), frame.at(0), req});
    } while (reg64(ctx, 2) != 1);
    const uint32_t info = jal(rdram, ctx, runtime, 0x2F6FC0u);
    if (g.ld32(info + 8) == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(slot + 8, g.ld8(info + 0xC) + (g.ld8(info + 0xD) << 8));
    g.st32(slot + 0xC, g.ld8(info + 0xE) + (g.ld8(info + 0xF) << 8));
    g.st32(slot + 0x10, g.ld8(info + 0x10) + (g.ld8(info + 0x11) << 8) + (g.ld8(info + 0x12) << 16) +
                            (static_cast<uint32_t>(g.ld8(info + 0x13)) << 24));
    g.st32(slot + 0x14, 1);
    const uint32_t out = g.ld32(frame.at(4));
    for (uint32_t k = 0; k < 16; ++k)
        g.st8(out + k, g.ld8(slot + 8 + k));
    ret(ctx, 1);
}
} // namespace fn_002f7288

// ===== 0x2F7460 ReadSlotDirectory4 (was 002f7460_ReadSlotDirectory4.cpp) =====
// 0x2F7460 ReadSlotDirectory4 (i): as ReadSlotDirectory with request 4: 0 when 0x2F8550(handle) says 3; else copies the slot's +8, +0xC and +0x10 to
// 0x721548.., clears the words at 0x721558 and 0x721554, memset(0x7235C0, 0, 0x100), the word at 0x68664C = 4, then
// 0x2F8668(handle, that word, &0x2080, 0x721540, t0 = 0x2F70E8) until it returns 1; returns the +8 of the copy 0x2F6FC0 picks
#include "decomp_d.h"
namespace fn_002f7460 {
PS2X_DECOMP(0x2F7460, ReadSlotDirectory4, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t slot = arg(ctx, 0) * 0x24u + 0x7214C8u, handleAt = slot + 4;
    jal(rdram, ctx, runtime, 0x2F8550u, {g.ld32(handleAt)});
    if (reg64(ctx, 2) == 3)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t a = g.ld32(slot + 8), b = g.ld32(slot + 0xC), c = g.ld32(slot + 0x10);
    g.st32(0x721540u + 8, a);
    g.st32(0x721540u + 0xC, b);
    g.st32(0x721540u + 0x10, c);
    g.st32(0x721540u + 0x18, 0);
    g.st32(frame.at(0), 0x2080);
    g.st32(0x721540u + 0x14, 0);
    jal(rdram, ctx, runtime, 0x3124F4u, {0x7235C0u, 0u, 0x100u});
    g.st32(0x68664Cu, 4);
    do
    {
        setReg(ctx, 8, 0x2F70E8u);
        jal(rdram, ctx, runtime, 0x2F8668u, {g.ld32(handleAt), g.ld32(0x68664Cu), frame.at(0), 0x721540u});
    } while (reg64(ctx, 2) != 1);
    const uint32_t copy = jal(rdram, ctx, runtime, 0x2F6FC0u);
    ret(ctx, g.ld32(copy + 8));
}
} // namespace fn_002f7460

// ===== 0x2F7560 ReadSlotDirectory (was 002f7560_ReadSlotDirectory.cpp) =====
// 0x2F7560 ReadSlotDirectory (i): with slot i (0x24 bytes at 0x7214C8) and its handle (+4): 0 when 0x2F8550(handle) says 3; else clears the words at
// 0x721558 and 0x721554, memset(0x7235C0, 0, 0x100), the word at 0x68664C = 13, then 0x2F8668(handle, that word, &0x2080
// (a 0x70-byte stack frame), 0x721540, t0 = 0x2F70E8) until it returns 1; returns the +8 of the copy 0x2F6FC0 picks
#include "decomp_d.h"
namespace fn_002f7560 {
PS2X_DECOMP(0x2F7560, ReadSlotDirectory, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t handleAt = arg(ctx, 0) * 0x24u + 0x7214C8u + 4;
    jal(rdram, ctx, runtime, 0x2F8550u, {g.ld32(handleAt)});
    if (reg64(ctx, 2) == 3)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(0x721540u + 0x18, 0);
    g.st32(frame.at(0), 0x2080);
    g.st32(0x721540u + 0x14, 0);
    jal(rdram, ctx, runtime, 0x3124F4u, {0x7235C0u, 0u, 0x100u});
    g.st32(0x68664Cu, 13);
    do
    {
        setReg(ctx, 8, 0x2F70E8u);
        jal(rdram, ctx, runtime, 0x2F8668u, {g.ld32(handleAt), g.ld32(0x68664Cu), frame.at(0), 0x721540u});
    } while (reg64(ctx, 2) != 1);
    const uint32_t copy = jal(rdram, ctx, runtime, 0x2F6FC0u);
    ret(ctx, g.ld32(copy + 8));
}
} // namespace fn_002f7560

// ===== 0x2F7638 ReadSlotDirectory2 (was 002f7638_ReadSlotDirectory2.cpp) =====
// 0x2F7638 ReadSlotDirectory2 (i): as ReadSlotDirectory (slot i of the 0x24-byte table at 0x7214C8, handle at +4): 0 when 0x2F8550(handle) says 3;
// else clears the words at 0x721558 and 0x721554, memset(0x7235C0, 0, 0x100), 0x321B90(0x7235C0, 0x7236BF) (cache range),
// the word at 0x68664C = 12, then 0x2F8668(handle, that word, &0x2080, 0x721540, t0 = 0x2F70E8) until it returns 1;
// returns whether the +8 of the copy 0x2F6FC0 picks is set
#include "decomp_d.h"
namespace fn_002f7638 {
PS2X_DECOMP(0x2F7638, ReadSlotDirectory2, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t handleAt = arg(ctx, 0) * 0x24u + 0x7214C8u + 4;
    jal(rdram, ctx, runtime, 0x2F8550u, {g.ld32(handleAt)});
    if (reg64(ctx, 2) == 3)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(0x721540u + 0x18, 0);
    g.st32(frame.at(0), 0x2080);
    g.st32(0x721540u + 0x14, 0);
    jal(rdram, ctx, runtime, 0x3124F4u, {0x7235C0u, 0u, 0x100u});
    jal(rdram, ctx, runtime, 0x321B90u, {0x7235C0u, 0x7235C0u + 0xFF});
    g.st32(0x68664Cu, 12);
    do
    {
        setReg(ctx, 8, 0x2F70E8u);
        jal(rdram, ctx, runtime, 0x2F8668u, {g.ld32(handleAt), g.ld32(0x68664Cu), frame.at(0), 0x721540u});
    } while (reg64(ctx, 2) != 1);
    const uint32_t copy = jal(rdram, ctx, runtime, 0x2F6FC0u);
    ret(ctx, g.ld32(copy + 8) != 0 ? 1u : 0u);
}
} // namespace fn_002f7638

// ===== 0x2F7728 ReadSlotDirectory6 (was 002f7728_ReadSlotDirectory6.cpp) =====
// 0x2F7728 ReadSlotDirectory6 (i): as ReadSlotDirectory with request 6: 0 when 0x2F8550(handle) says 3; 0 with the message 0x6B01D0 (0x323AF0) unless
// the slot's +8 and +0xC are both set; else the request block at 0x721540 gets the slot's +8, +0xC, +0x10, +0x20, +0x1C at
// +8..+0x18 and +0x14 at +0x24; memset(0x7235C0, 0, 0x100), the word at 0x68664C = 6, then 0x2F8668(handle, that word,
// &0x2080, 0x721540, t0 = 0x2F70E8) until it returns 1; returns the +8 of the copy 0x2F6FC0 picks
#include "decomp_d.h"
namespace fn_002f7728 {
PS2X_DECOMP(0x2F7728, ReadSlotDirectory6, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t slot = arg(ctx, 0) * 0x24u + 0x7214C8u, handleAt = slot + 4;
    const uint32_t req = 0x721540u;
    jal(rdram, ctx, runtime, 0x2F8550u, {g.ld32(handleAt)});
    if (reg64(ctx, 2) == 3)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t a = g.ld32(slot + 8);
    if (a == 0)
    {
        setReg(ctx, 6, 0);
        jal(rdram, ctx, runtime, 0x323AF0u, {0x6B01D0u});
        ret(ctx, 0);
        return;
    }
    const uint32_t b = g.ld32(slot + 0xC);
    if (b == 0)
    {
        setReg(ctx, 6, a);
        setReg(ctx, 11, 0);
        jal(rdram, ctx, runtime, 0x323AF0u, {0x6B01D0u, slot});
        ret(ctx, 0);
        return;
    }
    const uint32_t e = g.ld32(slot + 0x20), d = g.ld32(slot + 0x1C), x = g.ld32(slot + 0x14), c = g.ld32(slot + 0x10);
    g.st32(req + 8, a);
    g.st32(req + 0x24, x);
    g.st32(req + 0xC, b);
    g.st32(req + 0x10, c);
    g.st32(req + 0x14, e);
    g.st32(req + 0x18, d);
    g.st32(frame.at(0), 0x2080);
    jal(rdram, ctx, runtime, 0x3124F4u, {0x7235C0u, 0u, 0x100u});
    g.st32(0x68664Cu, 6);
    do
    {
        setReg(ctx, 8, 0x2F70E8u);
        jal(rdram, ctx, runtime, 0x2F8668u, {g.ld32(handleAt), g.ld32(0x68664Cu), frame.at(0), req});
    } while (reg64(ctx, 2) != 1);
    const uint32_t copy = jal(rdram, ctx, runtime, 0x2F6FC0u);
    ret(ctx, g.ld32(copy + 8));
}
} // namespace fn_002f7728

// ===== 0x2F7860 ReadSlotDirectoryA (was 002f7860_ReadSlotDirectoryA.cpp) =====
// 0x2F7860 ReadSlotDirectoryA (i, out): as ReadSlotDirectory with request 10 (0x80-byte stack frame): 0 when 0x2F8550(handle) says 3; else clears the
// words at 0x721558 and 0x721554, memset(0x7235C0, 0, 0x100), the word at 0x68664C = 10, then 0x2F8668(handle, that word,
// &0x2080, 0x721540, t0 = 0x2F70E8) until it returns 1; with the copy 0x2F6FC0 picks: 0 when its +8 is 0, else the
// doubleword at its +0xC goes to *out (unaligned) and its +8 is returned
#include "decomp_d.h"
namespace fn_002f7860 {
PS2X_DECOMP(0x2F7860, ReadSlotDirectoryA, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint32_t handleAt = arg(ctx, 0) * 0x24u + 0x7214C8u + 4, out = arg(ctx, 1);
    jal(rdram, ctx, runtime, 0x2F8550u, {g.ld32(handleAt)});
    if (reg64(ctx, 2) == 3)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(0x721540u + 0x18, 0);
    g.st32(frame.at(0), 0x2080);
    g.st32(0x721540u + 0x14, 0);
    jal(rdram, ctx, runtime, 0x3124F4u, {0x7235C0u, 0u, 0x100u});
    g.st32(0x68664Cu, 10);
    do
    {
        setReg(ctx, 8, 0x2F70E8u);
        jal(rdram, ctx, runtime, 0x2F8668u, {g.ld32(handleAt), g.ld32(0x68664Cu), frame.at(0), 0x721540u});
    } while (reg64(ctx, 2) != 1);
    const uint32_t copy = jal(rdram, ctx, runtime, 0x2F6FC0u);
    if (g.ld32(copy + 8) == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.stu64(out, g.ldu64(copy + 0xC));
    ret(ctx, g.ld32(copy + 8));
}
} // namespace fn_002f7860

// ===== 0x2F7968 ReadSlotData (was 002f7968_ReadSlotData.cpp) =====
// 0x2F7968 ReadSlotData (i, out, where, n, x): as the slot directory requests with request 1 (0xA0-byte stack frame): 0 when 0x2F8550(handle)
// says 3; else the request block at 0x721540 gets where, n, the slot's +8, +0xC, +0x10, x (+0x24) and +0x14..+0x20 = 0;
// memset(0x7235C0, 0, 0x100), the word at 0x68664C = 1, then 0x2F8668(handle, that word, &0x2080, 0x721540, t0 =
// 0x2F70E8) until it returns 1; 0 when the +8 of the copy 0x2F7090 picks is 0; else the n units (of the request's +8
// bytes) at 0x723640 are copied to out (0x321B90 cache range, memcpy 0x1D7F70) and n is returned
#include "decomp_d.h"
namespace fn_002f7968 {
PS2X_DECOMP(0x2F7968, ReadSlotData, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xA0);
    const uint32_t slot = arg(ctx, 0) * 0x24u + 0x7214C8u, handleAt = slot + 4;
    const uint32_t out = arg(ctx, 1), where = arg(ctx, 2), x = arg(ctx, 4);
    const uint64_t n64 = reg64(ctx, 7);
    const uint32_t n = arg(ctx, 3), req = 0x721540u;
    jal(rdram, ctx, runtime, 0x2F8550u, {g.ld32(handleAt)});
    if (reg64(ctx, 2) == 3)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t a = g.ld32(slot + 8), b = g.ld32(slot + 0xC), c = g.ld32(slot + 0x10);
    g.st32(req + 0x24, x);
    g.st32(req, where);
    g.st32(req + 8, a);
    g.st32(req + 0xC, b);
    g.st32(req + 0x10, c);
    g.st32(frame.at(0), 0x2080);
    g.st32(req + 4, n);
    g.st32(req + 0x14, 0);
    g.st32(req + 0x18, 0);
    g.st32(req + 0x1C, 0);
    g.st32(req + 0x20, 0);
    jal(rdram, ctx, runtime, 0x3124F4u, {0x7235C0u, 0u, 0x100u});
    g.st32(0x68664Cu, 1);
    do
    {
        setReg(ctx, 8, 0x2F70E8u);
        jal(rdram, ctx, runtime, 0x2F8668u, {g.ld32(handleAt), g.ld32(0x68664Cu), frame.at(0), req});
    } while (reg64(ctx, 2) != 1);
    const uint32_t copy = jal(rdram, ctx, runtime, 0x2F7090u);
    if (g.ld32(copy + 8) == 0)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t to = out, from = 0x723640u;
    if (static_cast<int32_t>(n) > 0)
        for (uint32_t left = n; left != 0;)
        {
            --left;
            jal(rdram, ctx, runtime, 0x321B90u, {from, from + g.ld32(req + 8)});
            jal(rdram, ctx, runtime, 0x1D7F70u, {to, from, g.ld32(req + 8)});
            const uint32_t unit = g.ld32(req + 8);
            to += unit;
            from += unit;
        }
    setReg64(ctx, 2, n64);
    retVoid(ctx);
}
} // namespace fn_002f7968

// ===== 0x2F7B00 Jump2F7968Entry (was 002f7b00_Jump2F7968Entry.cpp) =====
// 0x2F7B00 Jump2F7968Entry (i): j 0x2F7968 with v1 = i * 0x24, v0 = 0x7214C8 + that (entry i) and t0 = its +0x14
#include "decomp_d.h"
namespace fn_002f7b00 {
PS2X_DECOMP(0x2F7B00, Jump2F7968Entry, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t off = arg(ctx, 0) * 0x24u, e = 0x7214C8u + off;
    setReg(ctx, 3, off);
    setReg(ctx, 2, e);
    setReg(ctx, 8, g.ld32(e + 0x14));
    tailJump(ctx, 0x2F7968u);
}
} // namespace fn_002f7b00

// ===== 0x2F7B20 WriteSlotData (was 002f7b20_WriteSlotData.cpp) =====
// 0x2F7B20 WriteSlotData (i, data, where, n): as the slot directory requests with request 2: 0 when 0x2F8550(handle) says 3; 0 with the message
// 0x6B01E0 (0x323AF0) when n units of the slot's unit size (+8) pass 0x2000 bytes; else the request block at 0x721540 gets
// where, n, the slot's +8, +0xC, +0x10, +0x20, +0x1C, +0x14 (at +8..+0x18, +0x24), +0x1C = +0x20 = 0 and the data (memcpy
// 0x1D7F70 to +0x28); memset(0x7235C0, 0, 0x100), 0x321B90(0x7235C0, 0x7236BF), the word at 0x68664C = 2, then
// 0x2F8668(handle, that word, &0x2080, 0x721540, t0 = 0x2F70E8) until it returns 1; returns n when the +8 of the copy
// 0x2F6FC0 picks is set, else 0
#include "decomp_d.h"
namespace fn_002f7b20 {
PS2X_DECOMP(0x2F7B20, WriteSlotData, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint32_t slot = arg(ctx, 0) * 0x24u + 0x7214C8u, handleAt = slot + 4;
    const uint32_t data = arg(ctx, 1), where = arg(ctx, 2), n = arg(ctx, 3);
    const uint64_t n64 = reg64(ctx, 7);
    const uint32_t req = 0x721540u;
    jal(rdram, ctx, runtime, 0x2F8550u, {g.ld32(handleAt)});
    if (reg64(ctx, 2) == 3)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t unit = g.ld32(slot + 8), bytes = unit * n;
    if (!(bytes < 0x2001))
    {
        setReg(ctx, 6, slot);
        setReg(ctx, 11, bytes); // the message's other values, as the game leaves them
        setReg(ctx, 12, unit);
        jal(rdram, ctx, runtime, 0x323AF0u, {0x6B01E0u});
        ret(ctx, 0);
        return;
    }
    const uint32_t c = g.ld32(slot + 0x10), e = g.ld32(slot + 0x20), d = g.ld32(slot + 0x1C), x = g.ld32(slot + 0x14),
                   b = g.ld32(slot + 0xC);
    g.st32(req, where);
    g.st32(req + 8, unit);
    g.st32(req + 0xC, b);
    g.st32(req + 0x10, c);
    g.st32(req + 0x14, e);
    g.st32(req + 0x18, d);
    g.st32(req + 0x24, x);
    g.st32(req + 4, n);
    g.st32(req + 0x1C, 0);
    g.st32(req + 0x20, 0);
    jal(rdram, ctx, runtime, 0x1D7F70u, {req + 0x28, data, bytes});
    g.st32(frame.at(0), 0x2080);
    jal(rdram, ctx, runtime, 0x3124F4u, {0x7235C0u, 0u, 0x100u});
    jal(rdram, ctx, runtime, 0x321B90u, {0x7235C0u, 0x7235C0u + 0xFF});
    g.st32(0x68664Cu, 2);
    do
    {
        setReg(ctx, 8, 0x2F70E8u);
        jal(rdram, ctx, runtime, 0x2F8668u, {g.ld32(handleAt), g.ld32(0x68664Cu), frame.at(0), req});
    } while (reg64(ctx, 2) != 1);
    const uint32_t copy = jal(rdram, ctx, runtime, 0x2F6FC0u);
    setReg64(ctx, 2, g.ld32(copy + 8) != 0 ? n64 : 0);
    retVoid(ctx);
}
} // namespace fn_002f7b20

// ===== 0x2F7CB8 ReadSlotDirectory9 (was 002f7cb8_ReadSlotDirectory9.cpp) =====
// 0x2F7CB8 ReadSlotDirectory9 (i, x): as ReadSlotDirectory with request 9 (0x80-byte stack frame): 0 when 0x2F8550(handle) says 3; else the request
// block at 0x721540 gets +0 = 0, +4 = 1, the slot's +8, +0xC, +0x10 at +8.., +0x14..+0x1C = 0 and +0x20 = x; memset(0x7235C0, 0,
// 0x100), 0x321B90(0x7235C0, 0x7236BF), the word at 0x68664C = 9, then 0x2F8668(handle, that word, &0x2080, 0x721540, t0
// = 0x2F70E8) until it returns 1; returns whether the +8 of the copy 0x2F6FC0 picks is set
#include "decomp_d.h"
namespace fn_002f7cb8 {
PS2X_DECOMP(0x2F7CB8, ReadSlotDirectory9, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint32_t slot = arg(ctx, 0) * 0x24u + 0x7214C8u, handleAt = slot + 4, x = arg(ctx, 1);
    const uint32_t req = 0x721540u;
    jal(rdram, ctx, runtime, 0x2F8550u, {g.ld32(handleAt)});
    if (reg64(ctx, 2) == 3)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t c = g.ld32(slot + 0x10), a = g.ld32(slot + 8), b = g.ld32(slot + 0xC);
    g.st32(req + 0x20, x);
    g.st32(req + 8, a);
    g.st32(req + 4, 1);
    g.st32(req + 0xC, b);
    g.st32(req + 0x10, c);
    g.st32(frame.at(0), 0x2080);
    g.st32(req, 0);
    g.st32(req + 0x14, 0);
    g.st32(req + 0x18, 0);
    g.st32(req + 0x1C, 0);
    jal(rdram, ctx, runtime, 0x3124F4u, {0x7235C0u, 0u, 0x100u});
    jal(rdram, ctx, runtime, 0x321B90u, {0x7235C0u, 0x7235C0u + 0xFF});
    g.st32(0x68664Cu, 9);
    do
    {
        setReg(ctx, 8, 0x2F70E8u);
        jal(rdram, ctx, runtime, 0x2F8668u, {g.ld32(handleAt), g.ld32(0x68664Cu), frame.at(0), req});
    } while (reg64(ctx, 2) != 1);
    const uint32_t copy = jal(rdram, ctx, runtime, 0x2F6FC0u);
    ret(ctx, g.ld32(copy + 8) != 0 ? 1u : 0u);
}
} // namespace fn_002f7cb8

// ===== 0x2F7DE8 IsChannelNotState3 (was 002f7de8_IsChannelNotState3.cpp) =====
// 0x2F7DE8 IsChannelNotState3 (i): 1 unless 0x2F8550(the word at 0x7214C8 + i * 0x24 + 4) returns 3
#include "decomp_d.h"
namespace fn_002f7de8 {
PS2X_DECOMP(0x2F7DE8, IsChannelNotState3, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t entry = 0x7214C8u + arg(ctx, 0) * 0x24;
    ret(ctx, jal(rdram, ctx, runtime, 0x2F8550u, {g.ld32(entry + 4)}) != 3 ? 1u : 0u);
}
} // namespace fn_002f7de8

// ===== 0x2F7E20 FreeSlot7214C8 (was 002f7e20_FreeSlot7214C8.cpp) =====
// 0x2F7E20 FreeSlot7214C8(): the number (0 or 1) of the first unused entry (+0 is 0) of the 36-byte table at
// 0x7214C8, or -1.
#include "ps2x_decomp.h"
namespace fn_002f7e20 {
PS2X_DECOMP(0x2F7E20, FreeSlot7214C8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    for (int32_t i = 0; i < 2; ++i)
        if (g.ld32(0x7214C8u + i * 0x24u) == 0)
            return ret(ctx, static_cast<uint32_t>(i));
    ret(ctx, 0xFFFFFFFFu);
}
} // namespace fn_002f7e20

// ===== 0x2F7E58 OpenSlot (was 002f7e58_OpenSlot.cpp) =====
// 0x2F7E58 OpenSlot (desc): i = 0x2F7E20(desc) (a free slot), -1 when negative; builds a request on the stack (a 0x70-byte frame): desc's four
// words at +0, +8, +0xC, +0x10, the 10 bytes of 0x6B0210 at +0x14, +4 = 2, bit 0 of +0 set; memset(0x7235C0, 0, 0x100);
// h = 0x2F8358(request, 0x7235C0, 0x723640) goes to slot i's +4 (the 0x24-byte table at 0x7214C8), -1 when negative;
// else the slot gets +0 = 1, +0x1C = +0x20 = 0, +8 = 0x200, +0xC = 0x10, +0x10 = 0x4000 and i is returned
#include "decomp_d.h"
namespace fn_002f7e58 {
PS2X_DECOMP(0x2F7E58, OpenSlot, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t desc = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2F7E20u, {desc});
    const uint64_t i = reg64(ctx, 2);
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(i) < 0)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    const uint32_t req = frame.at(0);
    const uint32_t w0 = g.ld32(desc), w2 = g.ld32(desc + 8), w3 = g.ld32(desc + 0xC), w1 = g.ld32(desc + 4);
    g.st32(req, w0);
    g.st32(req + 0xC, w2);
    g.st32(req + 8, w1);
    g.st32(req + 0x10, w3);
    g.stu64(req + 0x14, g.ldu64(0x6B0210u));
    g.st16(req + 0x1C, g.ld16(0x6B0218u));
    g.st32(req + 4, 2);
    g.st32(req, g.ld32(req) | 1);
    jal(rdram, ctx, runtime, 0x3124F4u, {0x7235C0u, 0u, 0x100u});
    const uint32_t h = jal(rdram, ctx, runtime, 0x2F8358u, {req, 0x7235C0u, 0x7235C0u + 0x80});
    const uint32_t slot = 0x7214C8u + static_cast<uint32_t>(i) * 0x24u;
    g.st32(slot + 4, h);
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(h) < 0)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    g.st32(slot, 1);
    g.st32(slot + 0x1C, 0);
    g.st32(slot + 0x20, 0);
    g.st32(slot + 8, 0x200);
    g.st32(slot + 0xC, 0x10);
    g.st32(slot + 0x10, 0x4000);
    setReg64(ctx, 2, i);
    retVoid(ctx);
}
} // namespace fn_002f7e58
