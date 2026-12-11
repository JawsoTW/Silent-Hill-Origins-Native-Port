#pragma once

// sho-decomp-clean port 3302: the PSP data in one file (sound\SH_psp_v2.pak, tools\psp\pak_v2.py). Every PSP
// option's changes to the disc's SH.ARC, each changed piece stored once (zstd). ps2_iso.cpp serves SH.ARC as the disc's
// with the changed files of the chosen combination of PSP settings put together here as they are first read: the
// disc's file (unpacked) and the stored pieces, by the file's recipe for that combination. They reach the game as
// zlib streams of stored blocks (what the game's archive reader inflates, OpenFile 0x205110), so nothing is packed
// again and each file's size is known before it is put together. See pak_v2.py for the file layout.

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <memory>
#include <string>
#include <vector>

namespace ps2_pak_v2
{
    // the PSP settings, as pak_v2.py's dims: sound 0 the disc's / 1 the bug fixes / 2 PSP sounds; geo 0 none / 1 props
    // (PSP GEOMETRY) / 2 PSP ROOMS; sky, items, chars, textures 0 / 1; port 3307: travis (TRAVIS MODEL), monsters
    // (MONSTER MODELS), anims (ANIMATIONS: the PSP's on the PS2's skeletons) 0 / 1 (a file made before them has none)
    struct Combo
    {
        int sound = 0, geo = 0, sky = 0, items = 0, chars = 0, textures = 0;
        int travis = 0, monsters = 0, anims = 0;
    };

    class Pak;
    struct PakDelete
    {
        void operator()(Pak *p) const;
    };
    using PakPtr = std::unique_ptr<Pak, PakDelete>;

    // reads the disc's SH.ARC (its bytes in the image, through readDisc) when its files are put together
    using ReadDisc = bool (*)(void *user, uint64_t offset, void *dst, size_t n);

    // opens path for this disc's SH.ARC (its size and entry count must be the ones the file was made for); nullptr
    // and why when it can't be used
    PakPtr open(const std::filesystem::path &path, uint32_t discArcSize, std::string &why);

    // what the file holds: bit n = pak_v2.py ORDER[n] (sound 1, sound 2, geo 1, geo 2, sky, items, chars, textures;
    // port 3307: travis, monsters, anims)
    uint32_t present(const Pak &p);
    // whether it was made for an SH.ARC of that many entries (its size open() checks)
    bool matches(const Pak &p, uint32_t discArcEntries);

    // the SH.ARC the game sees for a combination: the disc's header and table (header + 16 bytes per entry, read
    // from the disc) with the changed files moved past the disc's archive. Returns its size; files changed in *changed.
    uint64_t layout(Pak &p, const Combo &c, const std::vector<uint8_t> &discHeadAndTable, uint32_t *changed);

    // bytes [o, o + n) of that SH.ARC past the disc's part (o >= the appended part's start); false on a read error
    bool readAppended(Pak &p, uint64_t o, uint8_t *dst, size_t n, size_t *got, ReadDisc readDisc, void *user,
                      uint64_t discArcOffset);
    uint64_t appendedBase(const Pak &p);           // where the appended part starts in the archive
    const std::vector<uint8_t> &prefix(const Pak &p); // the archive's new header + table

    // (for tests) the zlib stream of a file as the game gets it
    bool fileStream(Pak &p, uint32_t entry, std::vector<uint8_t> &out, ReadDisc readDisc, void *user, uint64_t discArcOffset);
}
