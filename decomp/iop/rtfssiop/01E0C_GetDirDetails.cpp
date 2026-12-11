// rtfssiop 0x1E0C _GetDirDetails(rootSector, rootSectors): reads the disc's ISO 9660 directory tree into the TOC,
// breadth first. Each directory's records are read a sector at a time; "." and ".." are skipped, subdirectories go
// on the queue (their path is the parent's path + name + "\"), files go into g_toc with their directory's path.
// Counts are clamped (0x9F directories, 0x351 files) but not stopped: past the limit the last slot is overwritten.
// Quirk kept: the directory queue holds 8-bit indexes into a stack array and dirNames, and the directory count
// clamp doesn't stop new queue entries. Returns nothing (v0 is the last call's result).
#include "rtfssiop.h"
using namespace rtfssiop;

static constexpr uint32_t TOCRead = 0x1D5C, makeInt = 0x1D00, catString = 0x1DBC;

IOP_DECOMP(rtfssiop, 0x1E0C, GetDirDetails)
{
    const uint32_t fr = frame(c, 0x850);
    // locals the original keeps in its frame
    const uint32_t dirName = fr + 0x3C, size = fr + 0x40, extent = fr + 0x44, nameLast = fr + 0x48,
                   nameFirst = fr + 0x4C;
    const uint32_t queue = fr + 0x50; // struct { u32 sector, sectors; } queue[256]

    st32(c, mod(c, g_dirCount), 1);
    st32(c, queue + 0, arg(c, 0));
    st32(c, queue + 4, arg(c, 1));
    uint32_t queued = 1, next = 0, dirIndex = 0;
    call(c, mod(c, stub::strcpy), mod(c, g_dirNames), mod(c, s_backslash));
    st32(c, mod(c, g_tocCount), 0);

    while (next != queued)
    {
        const uint32_t sector = ld32(c, queue + next * 8 + 0);
        const int32_t sectors = static_cast<int32_t>(ld32(c, queue + next * 8 + 4));
        next++;
        st32(c, dirName, mod(c, g_dirNames) + (dirIndex << 7));
        for (int32_t s = 0; s < sectors; s++)
        {
            call(c, mod(c, TOCRead), 1, sector + s, mod(c, g_sectorBuffer));
            uint32_t at = 0; // offset of this record in the sector
            for (uint32_t record = mod(c, g_sectorBuffer); ld8(c, record) != 0; record = mod(c, g_sectorBuffer) + at)
            {
                st32(c, extent, call(c, mod(c, makeInt), at + 2));
                st32(c, size, call(c, mod(c, makeInt), at + 10));
                const uint32_t nameLen = ld8(c, record + 0x20);
                const bool dot = nameLen == 1 && ld8(c, record + 0x21) == 0;
                const bool dotDot = nameLen == 1 && ld8(c, record + 0x21) == 1;
                if (!dot && !dotDot)
                {
                    st32(c, nameFirst, at + 0x21);
                    st32(c, nameLast, at + 0x20 + nameLen);
                    if (ld8(c, record + 0x19) & 2) // directory
                    {
                        const uint32_t path = mod(c, g_dirNames) + (queued << 7);
                        call(c, mod(c, stub::strcpy), path, ld32(c, dirName));
                        call(c, mod(c, catString), path, ld32(c, nameFirst), ld32(c, nameLast));
                        call(c, mod(c, stub::strcat), path, mod(c, s_backslash));
                        st32(c, queue + queued * 8 + 0, ld32(c, extent));
                        st32(c, queue + queued * 8 + 4, (ld32(c, size) + 0x7FF) >> 11);
                        queued = (queued + 1) & 0xFF;
                        st32(c, mod(c, g_dirCount), ld32(c, mod(c, g_dirCount)) + 1);
                        if (static_cast<int32_t>(ld32(c, mod(c, g_dirCount))) >= 0xA0)
                            st32(c, mod(c, g_dirCount), 0x9F);
                    }
                    else // file
                    {
                        const uint32_t entry = mod(c, g_toc) + ld32(c, mod(c, g_tocCount)) * 0x1C;
                        st32(c, entry + toc::dir, ld32(c, dirName));
                        st32(c, entry + toc::sector, ld32(c, extent));
                        st32(c, entry + toc::size, ld32(c, size));
                        st8(c, entry + toc::name, 0);
                        call(c, mod(c, catString), entry, ld32(c, nameFirst), ld32(c, nameLast));
                        st32(c, mod(c, g_tocCount), ld32(c, mod(c, g_tocCount)) + 1);
                        if (static_cast<int32_t>(ld32(c, mod(c, g_tocCount))) >= 0x352)
                            st32(c, mod(c, g_tocCount), 0x351);
                    }
                }
                at += ld8(c, record);
            }
        }
        dirIndex++;
    }
}
