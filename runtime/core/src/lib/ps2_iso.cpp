// sho patch 0072: the disc read from its .iso image; see runtime/ps2_iso.h.
#include <atomic> // port 11026
#include "native/ps2x_rec_12600.h" // port 12600
#include "runtime/ps2_iso.h"
#include "runtime/ps2_pak_v2.h"
#include "native/ps2x_mem_9700.h" // port 9702
#include "native/ps2x_drive_13200.h" // port 13200
#include "native/ps2x_live_12700.h" // port 12700
#include "ps2x_mem_5900.h"          // port 12700: the room-load count (5908)

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

std::string ps2xUserDir();                                                         // ps2_runtime.cpp (0112)
std::string ps2xIniGet(const std::filesystem::path &ini, const std::string &key); // ps2x_isopick.cpp (0134)

namespace
{
    constexpr uint32_t kSector = 2048u;

    struct IsoState
    {
        bool enabled = false;
        std::filesystem::path image;
        std::FILE *file = nullptr;
        uint64_t size = 0;
        std::mutex mutex;
        std::unordered_map<std::string, Ps2IsoEntry> byPath; // "modules/sio2man.irx"
        std::unordered_map<std::string, Ps2IsoEntry> byLeaf; // "sio2man.irx" (first one found)
        // sho patch 0150: a replacement SH.ARC (the sound port's, tools/recomp/sound_port.py), served at sectors
        // past the end of the image
        std::FILE *overrideFile = nullptr;
        uint64_t overrideBase = 0; // byte offset of its first sector
        Ps2IsoEntry discArc;       // sho-decomp-clean port 3103: the disc's own SH.ARC entry, before it was remapped
        bool discArcKept = false;
        uint64_t overrideSize = 0;
        // sho patch 0153: or a sound pak (sound_port.py): the disc's SH.ARC with the pak's header + table and the
        // pak's members appended (see readOverride)
        bool pak = false;
        uint64_t discArcOffset = 0; // the disc's SH.ARC in the image
        uint32_t discArcSize = 0, pakPrefix = 0, pakBase = 0;
        int soundPak = 0;           // 0 the disc's sound, 1 the sound fixes, 2 the PSP's sound, 3 PS2X_SOUND_ARC
        bool pspSoundsAvailable = false;
        // sho patch 0155: PSP GEOMETRY -- the pak used is the sound pak with the PSP version's extra level props
        // added (port 3304: from sound/SH_psp_v2.pak alone; before, sound/SH_fixes_geo.pak and the like), or the disc's SH.ARC with them (when no
        // sound pak is used); made by geo_port.py from a PSP copy
        bool pspGeometryAvailable = false;
        bool pspGeometry = false;
        bool pspRooms = false; // sho patch 0158: the geometry pak in use holds the PSP's whole rooms
        uint32_t pspContent = 0u; // sho patch 0161: what the geometry pak in use holds (1 props, 2 rooms, 4 models)
        bool fixesAvailable = false; // sho patch 0156: the sound fixes for this disc are there (SH_psp_v2.pak)
        // sho-decomp-clean port 3302: the PSP data in one file (sound/SH_psp_v2.pak), in place of the 0153 paks
        ps2_pak_v2::PakPtr v2;
        // port 13200: the disc is a PS2 disc in the PC's DVD drive (file stays null; readFile reads the drive)
        Ps2xDisc13200 *drive = nullptr;
        // port 12700: what a PSP setting switched while playing needs: the disc's own header + table, what the PSP
        // data file holds, the mix laid out now, and the room-load count when a switch was last put in
        std::vector<uint8_t> discHead12700;
        uint32_t has12700 = 0;
        ps2_pak_v2::Combo combo12700;
        uint64_t appliedLoads12700 = ~0ull;
    };

    // port 13200: the drive in use, for readFile's reads of the disc (its callers hand it state().file, null then)
    Ps2xDisc13200 *g_drive13200 = nullptr;

    std::string lowerAscii(std::string s)
    {
        for (char &c : s)
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        return s;
    }

    // "cdrom0:\\A\\B.BIN;1" -> "a/b.bin"
    std::string normalizeDiscPath(std::string_view path)
    {
        const size_t colon = path.find(':');
        if (colon != std::string_view::npos && colon < 8u)
            path.remove_prefix(colon + 1u);
        std::string out;
        out.reserve(path.size());
        for (char c : path)
        {
            if (c == ';')
                break; // version
            out.push_back(c == '\\' ? '/' : c);
        }
        size_t start = 0;
        while (start < out.size() && out[start] == '/')
            ++start;
        out.erase(0, start);
        // collapse "./" and "//"
        std::string clean;
        size_t i = 0;
        while (i <= out.size())
        {
            const size_t slash = out.find('/', i);
            const std::string part = out.substr(i, slash == std::string::npos ? std::string::npos : slash - i);
            if (!part.empty() && part != ".")
            {
                if (!clean.empty())
                    clean.push_back('/');
                clean += part;
            }
            if (slash == std::string::npos)
                break;
            i = slash + 1u;
        }
        if (!clean.empty() && clean.back() == '.')
            clean.pop_back(); // "FILE." (no extension) on the disc is "FILE"
        return lowerAscii(clean);
    }

    bool readFile(std::FILE *file, uint64_t offset, void *dst, size_t n, size_t *got);
    bool readOverride(IsoState &s, uint64_t o, uint8_t *dst, size_t n, size_t *got);

    bool readAt(IsoState &s, uint64_t offset, void *dst, size_t n, size_t *got)
    {
        if (got)
            *got = 0u;
        if (!s.file && !s.drive) // (port 13200: or the drive)
            return false;
        if ((s.overrideFile || s.v2) && offset + n > s.size) // (port 13200: v2 alone too; on a drive there is no FILE)
        {
            // sho patch 0150: past the image: the gap reads as zeros, then the replacement SH.ARC
            uint8_t *out = static_cast<uint8_t *>(dst);
            size_t done = 0;
            if (offset < s.size)
            {
                size_t g = 0;
                if (!readFile(s.file, offset, out, static_cast<size_t>(s.size - offset), &g))
                    return false;
                done = g;
                offset += g;
            }
            if (offset < s.overrideBase && done < n)
            {
                const size_t z = static_cast<size_t>(std::min<uint64_t>(s.overrideBase - offset, n - done));
                std::memset(out + done, 0, z);
                done += z;
                offset += z;
            }
            if (done < n && offset >= s.overrideBase && offset < s.overrideBase + s.overrideSize)
            {
                size_t g = 0;
                const size_t want = static_cast<size_t>(std::min<uint64_t>(n - done, s.overrideBase + s.overrideSize - offset));
                if (!readOverride(s, offset - s.overrideBase, out + done, want, &g))
                    return false;
                done += g;
            }
            if (got)
                *got = done;
            return true;
        }
        return readFile(s.file, offset, dst, n, got);
    }

    bool readFile(std::FILE *file, uint64_t offset, void *dst, size_t n, size_t *got)
    {
        if (got)
            *got = 0u;
        if (!file) // port 13200: the disc's own bytes from the DVD drive (the image's FILE is null then)
        {
            if (!g_drive13200)
                return false;
            ps2xMemOpen9702(dst, n);
            return ps2xDisc13200Read(g_drive13200, offset, dst, n, got) != 0;
        }
#if defined(_WIN32)
        if (_fseeki64(file, static_cast<int64_t>(offset), SEEK_SET) != 0)
#else
        if (fseeko(file, static_cast<off_t>(offset), SEEK_SET) != 0)
#endif
            return false;
        ps2xMemOpen9702(dst, n); // port 9702: pages a memory check locked are opened first
        ps2xRecRead12600(offset, n); // port 12600 (nothing while the recorder is off)
        const size_t r = n ? std::fread(dst, 1u, n, file) : 0u;
        if (got)
            *got = r;
        if (r < n && std::ferror(file))
        {
            std::clearerr(file);
            return false;
        }
        return true;
    }

    // sho patch 0153: byte o of the SH.ARC the game sees. A sound pak: "SHOP", version, the disc SH.ARC's size, the
    // prefix's size, where the appended part starts, its size, the archive's size, 4 reserved (48 bytes); then the
    // prefix (the archive's header + table), then the appended members. The archive: the prefix, then the disc's
    // SH.ARC from there on, zeros up to the appended part, the appended part.
    // port 3302: the disc's SH.ARC bytes for SH_psp_v2.pak (its files are put together from them)
    bool readDiscForV2(void *user, uint64_t offset, void *dst, size_t n)
    {
        size_t got = 0;
        return readFile(static_cast<IsoState *>(user)->file, offset, dst, n, &got) && got == n;
    }

}
extern std::atomic<uint32_t> g_ps2xStack7637[128]; // ps2_runtime.cpp (port 7637: the game thread's calls)
extern std::atomic<int> g_ps2xDepth7637;
std::string ps2xGuestNameText(uint32_t addr);      // ps2x_names.cpp (0128)
namespace
{
    // port 11023 (12-23: "a test against all of the assets that we have that are getting used on PSP mode
    // actually that are getting overwritten by the PS2 ones"): a read of the disc's own copy of a file that the PSP
    // settings in use serve from SH_psp_v2.pak (the game should only ever reach the PSP version, through the new
    // table) is logged once per file: "[iso] port 11023: PS2 COPY READ: <name> (entry N), PSP copy for <settings>
    // in use". At most 100 lines. PS2X_11023_OFF=1: not checked
    void check11023(IsoState &s, uint64_t o, size_t n)
    {
        // port 11026 (PSP Vulkan run 023: 9-10 PS2 COPY READ lines at start-up, GlobalStream, IntroRoad, AudioPlayer ...,
        // and one sound file in a room; who reads them wasn't known): the line also gives the read's size and what
        // the game thread was running then (its last 8 calls, port 7637's stack), and the file's own disc range. A read
        // that STARTS before the file (a buffered read of the file before it running on into it: the PSP thread's
        // reading of run 023, the pairs 16 / 17 and 487 / 489 sit side by side) is a spill-over the game never uses:
        // not a PS2 COPY READ, only counted ("[iso] port 11026: ... spill-over"). PS2X_11026_OFF=1: as 11023's
        static const bool off = [] { const char *e = std::getenv("PS2X_11023_OFF"); return e && *e == '1'; }();
        // port 11028 (PSP thread, run 030: five reads still started INSIDE a moved file's disc copy): a buffered read
        // of the file before it can end exactly at the moved file's start, and the NEXT buffer then starts inside it.
        // So a read that starts where the last disc read ended, when that chain of reads began before this file, is
        // a read-ahead spill-over too. PS2X_11028_OFF=1: as 11026
        static const bool off11028 = [] { const char *e = std::getenv("PS2X_11028_OFF"); return e && *e == '1'; }();
        static uint64_t s_lastEnd11028 = ~0ull, s_chainStart11028 = 0;
        const uint64_t chainStart = (o == s_lastEnd11028) ? s_chainStart11028 : o;
        s_lastEnd11028 = o + n;
        s_chainStart11028 = chainStart;
        uint32_t entry = 0, dims = 0, nameOff = 0;
        if (off || !s.v2 || n == 0u || !ps2_pak_v2::psp11023Replaced(*s.v2, o, n, entry, dims, nameOff))
            return;
        static const bool off11026a = [] { const char *e = std::getenv("PS2X_11026_OFF"); return e && *e == '1'; }();
        uint64_t fOff = 0, fEnd = 0;
        if (!off11026a && ps2_pak_v2::psp11026Range(*s.v2, entry, fOff, fEnd) && (o < fOff || (!off11028 && chainStart < fOff)))
        {
            static int s_spill = 0;
            if (++s_spill <= 20)
                std::cerr << "[iso] port 11026: a read from " << o << " (" << n << " bytes) ran on into entry " << entry << "'s disc copy at "
                          << fOff << ": a spill-over of the file before it, not used (" << s_spill << " so far)" << std::endl;
            return;
        }
        static std::vector<uint32_t> s_seen;
        static int s_lines = 0;
        if (s_lines >= 100 || std::find(s_seen.begin(), s_seen.end(), entry) != s_seen.end())
            return;
        s_seen.push_back(entry);
        ++s_lines;
        const std::vector<uint8_t> &head = ps2_pak_v2::prefix(*s.v2);
        char name[65] = {};
        size_t got = 0;
        if (head.size() >= 16u)
        {
            const uint8_t *h = head.data() + 12; const uint32_t namesOff = h[0] | (h[1] << 8) | (h[2] << 16) | (static_cast<uint32_t>(h[3]) << 24);
            if (readFile(s.file, s.discArcOffset + namesOff + nameOff, name, 64, &got))
                name[std::min<size_t>(got, 64u)] = '\0';
        }
        std::string what;
        for (int d = 0; d < 9; ++d)
            if (dims >> d & 1u)
                what += (what.empty() ? "" : ", ") + std::string(ps2_pak_v2::psp11023DimName(d));
        std::string more11026;
        static const bool off11026 = [] { const char *e = std::getenv("PS2X_11026_OFF"); return e && *e == '1'; }();
        if (!off11026)
        {
            int d = g_ps2xDepth7637.load(std::memory_order_relaxed);
            d = d < 0 ? 0 : d > 128 ? 128 : d;
            more11026 = ", " + std::to_string(n) + " bytes, the file's disc copy " + std::to_string(fOff) + ".." + std::to_string(fEnd) +
                        "; the game thread in:";
            for (int i = d > 8 ? d - 8 : 0; i < d; ++i)
            {
                char b[16];
                const uint32_t pc = g_ps2xStack7637[i].load(std::memory_order_relaxed) & ~3u;
                std::snprintf(b, sizeof b, " 0x%X", pc);
                more11026 += b + ps2xGuestNameText(pc);
            }
            if (d == 0)
                more11026 += " (nothing: not inside game code)";
        }
        std::cerr << "[iso] port 11023: PS2 COPY READ: " << (name[0] ? name : "?") << " (entry " << entry << ", bytes at " << o
                  << more11026 << "): its PSP copy (" << what << ") is the one in use" << std::endl;
    }

    bool readOverride(IsoState &s, uint64_t o, uint8_t *dst, size_t n, size_t *got)
    {
        if (s.v2)
        {
            // port 3302: the new header + table, the disc's SH.ARC, zeros, then the changed files (ps2_pak_v2.cpp)
            const std::vector<uint8_t> &head = ps2_pak_v2::prefix(*s.v2);
            if (!s.discHead12700.empty()) // port 12700: which files the game has read, and when
                ps2_pak_v2::noteRead12700(*s.v2, o, n, ps2xRoomLoadCount5908());
            const uint64_t base = ps2_pak_v2::appendedBase(*s.v2);
            size_t done = 0;
            while (done < n && o < s.overrideSize)
            {
                size_t k = 0, g = 0;
                bool ok = true;
                if (o < head.size())
                {
                    k = g = static_cast<size_t>(std::min<uint64_t>(n - done, head.size() - o));
                    std::memcpy(dst + done, head.data() + o, k);
                }
                else if (o < s.discArcSize)
                {
                    ok = readFile(s.file, s.discArcOffset + o, dst + done, k = static_cast<size_t>(std::min<uint64_t>(n - done, s.discArcSize - o)), &g);
                    check11023(s, o, k); // port 11023
                }
                else if (o < base)
                {
                    k = g = static_cast<size_t>(std::min<uint64_t>(n - done, base - o));
                    std::memset(dst + done, 0, k);
                }
                else
                    ok = ps2_pak_v2::readAppended(*s.v2, o, dst + done, k = static_cast<size_t>(std::min<uint64_t>(n - done, s.overrideSize - o)),
                                                  &g, readDiscForV2, &s, s.discArcOffset);
                if (!ok)
                    return false;
                done += g;
                o += g;
                if (g < k)
                    break;
            }
            if (got)
                *got = done;
            return true;
        }
        if (!s.pak)
            return readFile(s.overrideFile, o, dst, n, got);
        constexpr uint64_t kHead = 48u;
        size_t done = 0;
        while (done < n && o < s.overrideSize)
        {
            size_t k = 0, g = 0;
            bool ok = true;
            if (o < s.pakPrefix)
                ok = readFile(s.overrideFile, kHead + o, dst + done, k = static_cast<size_t>(std::min<uint64_t>(n - done, s.pakPrefix - o)), &g);
            else if (o < s.discArcSize)
                ok = readFile(s.file, s.discArcOffset + o, dst + done, k = static_cast<size_t>(std::min<uint64_t>(n - done, s.discArcSize - o)), &g);
            else if (o < s.pakBase)
            {
                k = g = static_cast<size_t>(std::min<uint64_t>(n - done, s.pakBase - o));
                std::memset(dst + done, 0, k);
            }
            else
                ok = readFile(s.overrideFile, kHead + s.pakPrefix + (o - s.pakBase), dst + done,
                              k = static_cast<size_t>(std::min<uint64_t>(n - done, s.overrideSize - o)), &g);
            if (!ok)
                return false;
            done += g;
            o += g;
            if (g < k)
                break;
        }
        if (got)
            *got = done;
        return true;
    }

    uint32_t le32(const uint8_t *p) { return p[0] | (p[1] << 8) | (p[2] << 16) | (static_cast<uint32_t>(p[3]) << 24); }

    void indexDirectory(IsoState &s, uint32_t lbn, uint32_t bytes, const std::string &prefix, int depth)
    {
        if (depth > 32 || bytes == 0u || bytes > 64u * 1024u * 1024u)
            return;
        std::vector<uint8_t> dir(bytes);
        size_t got = 0;
        if (!readAt(s, static_cast<uint64_t>(lbn) * kSector, dir.data(), bytes, &got) || got != bytes)
            return;
        size_t pos = 0;
        while (pos < bytes)
        {
            const uint8_t len = dir[pos];
            if (len == 0u)
            {
                pos = (pos / kSector + 1u) * kSector; // records don't cross sectors: next sector
                continue;
            }
            if (len < 34u || pos + len > bytes)
                break;
            const uint8_t *r = &dir[pos];
            const uint32_t extent = le32(r + 2);
            const uint32_t size = le32(r + 10);
            const bool isDir = (r[25] & 2u) != 0u;
            const uint8_t nameLen = r[32];
            pos += len;
            if (nameLen == 0u || 33u + nameLen > len)
                continue;
            if (nameLen == 1u && (r[33] == 0u || r[33] == 1u))
                continue; // "." and ".."
            std::string name(reinterpret_cast<const char *>(r + 33), nameLen);
            const size_t semi = name.find(';');
            if (semi != std::string::npos)
                name.erase(semi);
            if (!name.empty() && name.back() == '.')
                name.pop_back();
            name = lowerAscii(name);
            const std::string full = prefix.empty() ? name : prefix + "/" + name;
            Ps2IsoEntry e;
            e.lbn = extent;
            e.size = size;
            e.directory = isDir;
            s.byPath.emplace(full, e);
            if (!isDir)
                s.byLeaf.emplace(name, e);
            else
                indexDirectory(s, extent, size, full, depth + 1);
        }
    }

    std::FILE *openRead(const std::filesystem::path &p)
    {
#if defined(_WIN32)
        return ::_wfopen(p.c_str(), L"rb");
#else
        return std::fopen(p.string().c_str(), "rb");
#endif
    }

    // sho patch 0153: a sound pak made for this disc's SH.ARC (its size, prefix and parts agree), or nullptr
    std::FILE *openPak(const std::filesystem::path &p, uint32_t discArcSize, uint32_t h[8], std::string &why)
    {
        std::error_code ec;
        if (!std::filesystem::is_regular_file(p, ec))
        {
            why = "not there";
            return nullptr;
        }
        std::FILE *f = openRead(p);
        uint8_t head[48] = {};
        size_t got = 0;
        if (!f || !readFile(f, 0, head, 48, &got) || got != 48 || std::memcmp(head, "SHOP", 4) != 0)
        {
            why = "isn't a sound pak";
            if (f)
                std::fclose(f);
            return nullptr;
        }
        for (int i = 0; i < 8; ++i)
            std::memcpy(&h[i], head + 4 + 4 * i, 4); // version, disc size, prefix, base, blob, archive size (twice),
                                                     // what a geometry pak holds (sho patch 0158)
        const uint64_t fileSize = std::filesystem::file_size(p, ec);
        if (h[0] != 1u || h[1] != discArcSize || h[2] < 20u || h[2] > h[1] || h[3] < h[1] || h[6] != h[3] + h[4] ||
            ec || fileSize < 48ull + h[2] + h[4])
        {
            why = h[1] != discArcSize ? "was made from another disc (SH.ARC " + std::to_string(h[1]) + " bytes, this disc's " +
                                            std::to_string(discArcSize) + "): build it again (play.bat does)"
                                      : "is damaged";
            std::fclose(f);
            return nullptr;
        }
        return f;
    }

    bool pspSoundsWanted()
    {
        // PC SETTINGS > AUDIO > PSP SOUNDS (psp_sounds= in sho_pc.ini, on unless 0)
        const std::string v = ps2xIniGet(ps2xUserDir() + "sho_pc.ini", "psp_sounds");
        return v.empty() || v != "0";
    }

    bool ps2FixesWanted()
    {
        // sho patch 0156: PC SETTINGS > AUDIO > PS2 BUG FIXES (ps2_fixes= in sho_pc.ini, on unless 0)
        const std::string v = ps2xIniGet(ps2xUserDir() + "sho_pc.ini", "ps2_fixes");
        return v.empty() || v != "0";
    }

    bool pspGeometryWanted()
    {
        // sho patch 0155: PC SETTINGS > GRAPHICS > PSP GEOMETRY (psp_geometry= in sho_pc.ini, off unless 1)
        const std::string v = ps2xIniGet(ps2xUserDir() + "sho_pc.ini", "psp_geometry");
        return !v.empty() && v[0] == '1';
    }

    // sho patch 0158: what the geometry pak should hold for PC SETTINGS > PSP: 2 = the PSP's rooms (PSP ROOMS,
    // psp_rooms=1; they hold its props), 1 = its extra props (PSP GEOMETRY), 0 = none (geo_port.py's CONTENT_*)
    uint32_t pspGeometryContentWanted()
    {
        const std::string v = ps2xIniGet(ps2xUserDir() + "sho_pc.ini", "psp_rooms");
        uint32_t c = !v.empty() && v[0] == '1' ? 2u : pspGeometryWanted() ? 1u : 0u;
        // port 3030: PC SETTINGS > PSP > CHARACTER MODELS (psp_character_models=1): + 64, the PSP's whole characters
        // (Travis, the monsters, the cutscene people: models, skeletons, faces, animations; the rooms' cutscene
        // animations with them); ITEM MODELS (psp_item_models=1): + 128, the items' and the rooms' objects' models.
        // They take the place of 0161's PSP MODELS (+ 4) and 0167's PSP ANIMATIONS (+ 8); the old keys are read when
        // the new ones aren't there (an older sho_pc.ini)
        auto on = [](const char *key, const char *old)
        {
            std::string v = ps2xIniGet(ps2xUserDir() + "sho_pc.ini", key);
            if (v.empty())
                v = ps2xIniGet(ps2xUserDir() + "sho_pc.ini", old);
            return !v.empty() && v[0] == '1';
        };
        if (on("psp_character_models", "psp_animations"))
            c |= 64u;
        if (on("psp_item_models", "psp_models"))
            c |= 128u;
        // port 3307: TRAVIS MODEL (psp_travis_model=1): + 256, MONSTER MODELS (psp_monster_models=1): + 512, apart from
        // CHARACTER MODELS (now the cutscene people and the rooms' animated objects); an older sho_pc.ini without them:
        // both follow CHARACTER MODELS. ANIMATIONS (psp_character_animations=1): + 1024, the PSP's animations on the
        // PS2's skeletons (psp_animations= is the old name of CHARACTER MODELS, so not that)
        auto onOr = [](const char *key, const char *was)
        {
            std::string v = ps2xIniGet(ps2xUserDir() + "sho_pc.ini", key);
            if (v.empty())
                v = ps2xIniGet(ps2xUserDir() + "sho_pc.ini", was);
            if (v.empty())
                v = ps2xIniGet(ps2xUserDir() + "sho_pc.ini", "psp_animations");
            return !v.empty() && v[0] == '1';
        };
        if (onOr("psp_travis_model", "psp_character_models"))
            c |= 256u;
        if (onOr("psp_monster_models", "psp_character_models"))
            c |= 512u;
        const std::string an = ps2xIniGet(ps2xUserDir() + "sho_pc.ini", "psp_character_animations");
        if (!an.empty() && an[0] == '1')
            c |= 1024u;
        // port 11607 (12-24: "Monster animations actually have a noticeable difference"): MONSTER ANIMATIONS
        // (psp_monster_animations=1): + 2048, the monsters' and bosses' PSP animations apart from the rest; an older
        // sho_pc.ini without it: as ANIMATIONS
        std::string am = ps2xIniGet(ps2xUserDir() + "sho_pc.ini", "psp_monster_animations");
        if (am.empty())
            am = an;
        if (!am.empty() && am[0] == '1')
            c |= 2048u;
        // sho patch 0169: PSP SKY DOMES (psp_skydomes=1): + 16
        const std::string k = ps2xIniGet(ps2xUserDir() + "sho_pc.ini", "psp_skydomes");
        if (!k.empty() && k[0] == '1')
            c |= 16u;
        // sho patch 0183: TEXTURES PSP (psp_textures=1): + 32
        const std::string t = ps2xIniGet(ps2xUserDir() + "sho_pc.ini", "psp_textures");
        if (!t.empty() && t[0] == '1')
            c |= 32u;
        return c;
    }

    // port 12700: the mix of PSP files the settings in sho_pc.ini want, of what the PSP data file holds (has)
    ps2_pak_v2::Combo comboWanted12700(uint32_t has)
    {
        const uint32_t content = pspGeometryContentWanted();
        ps2_pak_v2::Combo c;
        c.sound = (has & 2u) && pspSoundsWanted() ? 2 : (has & 1u) && ps2FixesWanted() ? 1 : 0;
        c.geo = (has & 8u) && (content & 2u) ? 2 : (has & 4u) && (content & 1u) ? 1 : 0;
        c.sky = (has & 16u) && (content & 16u) ? 1 : 0;
        c.items = (has & 32u) && (content & 128u) ? 1 : 0;
        c.chars = (has & 64u) && (content & 64u) ? 1 : 0;
        c.textures = (has & 128u) && (content & 32u) ? 1 : 0;
        c.travis = (has & 256u) && (content & 256u) ? 1 : 0;     // port 3307
        c.monsters = (has & 512u) && (content & 512u) ? 1 : 0;
        c.anims = (has & 1024u) && (content & 1024u) ? 1 : 0;
        return c;
    }
    bool sameCombo12700(const ps2_pak_v2::Combo &a, const ps2_pak_v2::Combo &b)
    {
        return a.sound == b.sound && a.geo == b.geo && a.sky == b.sky && a.items == b.items && a.chars == b.chars &&
               a.textures == b.textures && a.travis == b.travis && a.monsters == b.monsters && a.anims == b.anims;
    }
    // what the layout holds, as ps2IsoPspContent() gives it (sho patch 0161 / port 3307 bits)
    uint32_t contentOf12700(const ps2_pak_v2::Combo &c)
    {
        return (c.geo == 2 ? 2u : c.geo == 1 ? 1u : 0u) | (c.sky ? 16u : 0u) | (c.textures ? 32u : 0u) | (c.chars ? 64u : 0u) |
               (c.items ? 128u : 0u) | (c.travis ? 256u : 0u) | (c.monsters ? 512u : 0u) | (c.anims ? 1024u : 0u);
    }

    // sho-decomp-clean port 3302: SH.ARC from sound/SH_psp_v2.pak (tools/psp/pak_v2.py, Import PSP Files): every PSP
    // option in one file, the changed files put together for the PC SETTINGS as they are read, so a PSP setting only
    // needs a restart, never a rebuild. PS2X_SOUND_ARC: that file instead; no such file: the disc's SH.ARC (port 3304).
    bool useV2(IsoState &s, const Ps2IsoEntry &disc, const std::filesystem::path &dir)
    {
        const char *arc = std::getenv("PS2X_SOUND_ARC");
        if (arc && *arc)
            return false;
        const uint32_t discArcSize = static_cast<uint32_t>(disc.size);
        std::string why;
        ps2_pak_v2::PakPtr p = ps2_pak_v2::open(dir / "SH_psp_v2.pak", discArcSize, why);
        if (!p)
        {
            if (why != "not there")
                std::cerr << "[iso] psp/SH_psp_v2.pak " << why << std::endl;
            return false;
        }
        // the disc's SH.ARC header and table
        const uint64_t at = static_cast<uint64_t>(disc.lbn) * kSector;
        uint8_t h20[20] = {};
        size_t got = 0;
        if (!readFile(s.file, at, h20, 20, &got) || got != 20 || std::memcmp(h20, "A2.0", 4) != 0)
            return false;
        const uint32_t count = le32(h20 + 4);
        if (20ull + 16ull * count > discArcSize)
            return false;
        std::vector<uint8_t> head(20u + 16u * static_cast<size_t>(count));
        if (!readFile(s.file, at, head.data(), head.size(), &got) || got != head.size())
            return false;
        if (!ps2_pak_v2::matches(*p, count))
        {
            std::cerr << "[iso] psp/SH_psp_v2.pak was made for another SH.ARC: build it again (play.bat does)" << std::endl;
            return false;
        }
        // what the file holds (bit n = pak_v2.py ORDER[n]), and the PC SETTINGS
        const uint32_t has = ps2_pak_v2::present(*p);
        s.fixesAvailable = s.fixesAvailable || (has & 1u);
        s.pspSoundsAvailable = s.pspSoundsAvailable || (has & 2u);
        s.pspGeometryAvailable = s.pspGeometryAvailable || (has & 0x7FCu); // (port 3307: + Travis, monsters, animations)
        const ps2_pak_v2::Combo c = comboWanted12700(has); // (port 12700: the same mix, from one place)
        uint32_t changed = 0;
        uint64_t size = ps2_pak_v2::layout(*p, c, head, &changed);
        if (size > 0xFFFFFFFFull)
        {
            std::cerr << "[iso] psp/SH_psp_v2.pak: the archive would pass 4 GB; not used" << std::endl;
            return false;
        }
        // port 12700: the game is told the archive's size for its largest mix of PSP files, so a setting switched
        // while playing never needs a bigger archive than the one the game opened (the part past this layout's end
        // reads as zeros); the disc's header + table kept for the new layouts
        if (!ps2xLive12700Off())
        {
            const uint64_t most = ps2_pak_v2::maxTotal12700(*p);
            if (most > size && most <= 0xFFFFFFFFull)
                size = most;
            s.discHead12700 = head;
            s.has12700 = has;
            s.combo12700 = c;
        }
        const uint64_t base = ((s.size + kSector - 1u) / kSector + 16u) * kSector;
        Ps2IsoEntry e;
        e.lbn = static_cast<uint32_t>(base / kSector);
        e.size = size;
        int replaced = 0;
        for (auto &kv : s.byPath)
        {
            const size_t slash = kv.first.rfind('/');
            if (!kv.second.directory && (slash == std::string::npos ? kv.first : kv.first.substr(slash + 1u)) == "sh.arc")
            {
                kv.second = e;
                ++replaced;
            }
        }
        if (!replaced)
            return false;
        s.byLeaf["sh.arc"] = e;
        s.discArc = disc; // port 3103
        s.discArcKept = true;
        s.overrideBase = base;
        s.overrideSize = size;
        s.pak = true;
        s.discArcOffset = at;
        s.discArcSize = discArcSize;
        s.soundPak = c.sound;
        s.pspContent = contentOf12700(c); // port 3307 (port 12700: the same bits, from one place)
        s.pspGeometry = s.pspContent != 0u;
        s.pspRooms = c.geo == 2;
        s.v2 = std::move(p);
        if (ps2IsoPspMonsterAnims11607(c)) // port 11607: MONSTER ANIMATIONS in this mix: + 2048
        {
            s.pspContent |= 2048u;
            s.pspGeometry = true;
        }
        s.overrideFile = s.file; // (readAt goes to readOverride past the image; ps2_pak_v2.cpp reads the v2 file itself)
        static const char *const kSound[] = {"the disc's sound", "the sound fixes", "the PSP's sound"};
        std::cerr << "[iso] SH.ARC with " << kSound[c.sound]
                  << (c.geo == 2 ? " and the PSP's rooms" : c.geo == 1 ? " and the PSP's extra props" : "")
                  << (c.sky ? " and sky domes" : "") << (c.textures ? " and textures" : "") << (c.chars ? " and characters" : "")
                  << (c.travis ? " and Travis" : "") << (c.monsters ? " and monsters" : "") << (c.anims ? " and animations" : "")
                  << (c.items ? " and item models" : "") << " from psp/SH_psp_v2.pak (" << changed
                  << " files put together as they are read; a PSP setting needs only a restart) (port 3302)"
                  << std::endl;
        return true;
    }

    // sho patch 0150 / 0153: the game's SH.ARC with the sound fixes, the PSP's sound and the PSP options: since port
    // 3304 from sound/SH_psp_v2.pak (useV2) alone, else the disc's own.
    // PS2X_SOUND_ARC=<file> names a pak or a whole SH.ARC instead, PS2X_SOUND_ARC=0 keeps the disc's. The disc's
    // SH.ARC entry then points at sectors past the end of the image, which read from there: file opens,
    // sceCdSearchFile and every sector read (streaming included) see it as the disc's own SH.ARC.
    void useSoundArc(IsoState &s)
    {
        auto it = s.byLeaf.find("sh.arc");
        if (it == s.byLeaf.end() || it->second.directory || it->second.size > 0xFFFFFFFFull)
            return;
        const Ps2IsoEntry disc = it->second;
        const uint32_t discArcSize = static_cast<uint32_t>(disc.size);
        // port 3305: the PSP files are in psp\ next to the disc image (Import PSP Files moves older ones there)
        const std::filesystem::path dir = s.image.parent_path() / "psp";
        uint32_t h[8] = {};
        std::string why;
        // port 3304: the PSP data is sound/SH_psp_v2.pak alone (the per-setting paks of 0153-0183 are gone);
        // PS2X_SOUND_ARC=<file> still tests a pak or a whole SH.ARC, PS2X_SOUND_ARC=0 keeps the disc's
        const char *arcEnv = std::getenv("PS2X_SOUND_ARC");
        if (!(arcEnv && *arcEnv))
        {
            if (useV2(s, disc, dir)) // port 3302
                return;
            std::cerr << "[iso] no psp/SH_psp_v2.pak for this disc: the disc's SH.ARC as it is, no PS2 bug fixes or PSP "
                         "options (play.bat makes the file: the bug fixes from the PS2 disc, everything with a PSP copy "
                         "imported) (port 3304)" << std::endl;
            return;
        }
        std::filesystem::path p;
        std::FILE *f = nullptr;
        bool pak = true;
        const char *env = std::getenv("PS2X_SOUND_ARC");
        if (env && std::strcmp(env, "0") == 0)
        {
            std::cerr << "[iso] PS2X_SOUND_ARC=0: the disc's SH.ARC as it is (no sound fixes, no PSP sounds)" << std::endl;
            return;
        }
        if (env && *env)
        {
            p = std::filesystem::path(env);
            f = openPak(p, discArcSize, h, why);
            if (!f)
            {
                // a whole SH.ARC (0150's)
                std::error_code ec;
                const uint64_t size = std::filesystem::is_regular_file(p, ec) ? std::filesystem::file_size(p, ec) : 0u;
                f = size >= 20u && size <= 0xFFFFFFFFull ? openRead(p) : nullptr;
                uint8_t magic[4] = {};
                size_t got = 0;
                if (f && (!readFile(f, 0, magic, 4, &got) || got != 4 || std::memcmp(magic, "A2.0", 4) != 0))
                {
                    std::fclose(f);
                    f = nullptr;
                }
                if (!f)
                {
                    std::cerr << "[iso] PS2X_SOUND_ARC: " << p.string() << " is neither a sound pak for this disc nor an SH.ARC"
                              << "; the disc's SH.ARC is used" << std::endl;
                    return;
                }
                pak = false;
                h[6] = static_cast<uint32_t>(size);
            }
            s.soundPak = 3;
        }
        s.pspRooms = s.pspGeometry && (h[7] & 2u) != 0u; // sho patch 0158
        s.pspContent = s.pspGeometry ? (h[7] == 0u ? 1u : h[7]) : 0u; // sho patch 0161
        int replaced = 0;
        const uint64_t base = ((s.size + kSector - 1u) / kSector + 16u) * kSector;
        Ps2IsoEntry e;
        e.lbn = static_cast<uint32_t>(base / kSector);
        e.size = h[6];
        for (auto &kv : s.byPath)
        {
            const size_t slash = kv.first.rfind('/');
            if (!kv.second.directory && (slash == std::string::npos ? kv.first : kv.first.substr(slash + 1u)) == "sh.arc")
            {
                kv.second = e;
                ++replaced;
            }
        }
        if (!replaced)
        {
            std::fclose(f);
            s.soundPak = 0;
            s.pspGeometry = false;
            s.pspRooms = false;
            s.pspContent = 0u;
            return;
        }
        s.byLeaf["sh.arc"] = e;
        s.discArc = disc; // port 3103
        s.discArcKept = true;
        s.overrideFile = f;
        s.overrideBase = base;
        s.overrideSize = h[6];
        s.pak = pak;
        s.discArcOffset = static_cast<uint64_t>(disc.lbn) * kSector;
        s.discArcSize = discArcSize;
        s.pakPrefix = h[2];
        s.pakBase = h[3];
        static const char *const kWhat[] = {"the disc's sound", "the sound fixes", "the PSP's sound", "PS2X_SOUND_ARC"};
        std::cerr << "[iso] SH.ARC with " << kWhat[s.soundPak] << (s.pspRooms ? " and the PSP's rooms" : (s.pspContent & 1u) ? " and the PSP's extra props" : "") << ((s.pspContent & 4u) ? " and models" : "") << ((s.pspContent & 8u) ? " with their skeletons and animations" : "") << ((s.pspContent & 16u) ? " and sky domes" : "") << ((s.pspContent & 32u) ? " and textures" : "") << ((s.pspContent & 64u) ? " and characters" : "") << ((s.pspContent & 128u) ? " and item models" : "") << " (" << p.string() << ", " << (pak ? h[4] / 1024u : h[6] / 1048576u)
                  << (pak ? " KB of changes" : " MB") << "; PS2X_SOUND_ARC=0 uses the disc's as it is)" << std::endl;
    }

    IsoState &state()
    {
        static IsoState s;
        static std::once_flag once;
        std::call_once(once, []
        {
            const char *env = std::getenv("PS2X_ISO");
            if (!env || !*env)
                return;
            std::error_code ec;
            if (ps2xDrive13200IsDrivePath(env)) // port 13200: a PS2 disc in the PC's DVD drive
            {
                char why[700] = "";
                s.drive = ps2xDisc13200Open(env, why, sizeof why);
                if (!s.drive)
                {
                    std::cerr << "[iso] port 13200: can't read the disc drive " << env << ": " << why << std::endl;
                    return;
                }
                char name[512] = "", tag[64] = "";
                ps2xDrive13200Normalize(env, name, sizeof name);
                ps2xDrive13200Tag(name, tag, sizeof tag);
                // the image's name is a made-up file in gamedata, so everything kept next to the disc image (psp\,
                // hd_fonts\, the PSP light files) is looked for in gamedata; nothing opens this name (a drive is
                // read through ps2IsoRead)
                std::filesystem::path side;
                if (const char *g = std::getenv("PS2X_DISC_SIDE_13200"); g && *g)
                    side = std::filesystem::path(std::u8string(reinterpret_cast<const char8_t *>(g)));
                else
                    side = std::filesystem::path(ps2xUserDir()) / "gamedata";
                s.image = (std::filesystem::absolute(side, ec) / (std::string("disc drive ") + tag + ".drive")).lexically_normal();
                s.size = ps2xDisc13200Size(s.drive);
                g_drive13200 = s.drive;
                std::cerr << "[iso] port 13200: reading the disc in the DVD drive " << name << " (" << s.size / 1048576u
                          << " MB); files kept next to the disc are looked for in " << s.image.parent_path().string()
                          << " (PS2X_13200_OFF=1: drives are never read)" << std::endl;
            }
            else
            {
                s.image = std::filesystem::path(env);
                s.image = std::filesystem::absolute(s.image, ec).lexically_normal();
#if defined(_WIN32)
                s.file = ::_wfopen(s.image.c_str(), L"rb");
#else
                s.file = std::fopen(s.image.string().c_str(), "rb");
#endif
                if (!s.file)
                {
                    std::cerr << "[iso] can't open " << s.image.string() << std::endl;
                    return;
                }
                s.size = std::filesystem::file_size(s.image, ec);
            }
            uint8_t pvd[kSector];
            size_t got = 0;
            if (!readAt(s, 16u * kSector, pvd, kSector, &got) || got != kSector || pvd[0] != 1u || std::memcmp(pvd + 1, "CD001", 5) != 0)
            {
                std::cerr << "[iso] " << s.image.string() << " isn't an ISO 9660 disc image" << std::endl;
                if (s.file)
                    std::fclose(s.file);
                s.file = nullptr;
                ps2xDisc13200Close(s.drive); // port 13200
                s.drive = nullptr;
                g_drive13200 = nullptr;
                return;
            }
            const uint8_t *root = pvd + 156;
            indexDirectory(s, le32(root + 2), le32(root + 10), std::string(), 0);
            Ps2IsoEntry rootEntry;
            rootEntry.lbn = le32(root + 2);
            rootEntry.size = le32(root + 10);
            rootEntry.directory = true;
            s.byPath.emplace(std::string(), rootEntry);
            s.enabled = true;
            std::cerr << "[iso] reading the disc from " << s.image.string() << " (" << s.byPath.size() - 1u
                      << " files and folders)" << std::endl;
            useSoundArc(s);
        });
        return s;
    }
}

bool ps2IsoEnabled() { return state().enabled; }
bool ps2IsoIsDrive() { return state().drive != nullptr; } // port 13200
int ps2IsoSoundPak() { return state().soundPak; }                         // sho patch 0153
bool ps2IsoPspSoundsAvailable() { return state().pspSoundsAvailable; }    // sho patch 0153
bool ps2IsoPspGeometryAvailable() { return state().pspGeometryAvailable; } // sho patch 0155
bool ps2IsoPspGeometry() { return state().pspGeometry; }                   // sho patch 0155
bool ps2IsoPspRooms() { return state().pspRooms; }                         // sho patch 0158
uint32_t ps2IsoPspContent() { return state().pspContent; }                 // sho patch 0161
bool ps2IsoFixesAvailable() { return state().fixesAvailable; }             // sho patch 0156

// port 11607 (12-24: "Monster animations actually have a noticeable difference"): MONSTER ANIMATIONS apart
// from CHARACTER ANIMATIONS. Asked by ps2_pak_v2::layout() each time it lays the PSP data out (so a mix put together
// anywhere, also one switched while playing, gets it), unless the mix already says. PS2X_11607_OFF=1: the monsters'
// animations follow ANIMATIONS, as before
int ps2IsoPspMonsterAnims11607(const ps2_pak_v2::Combo &c)
{
    static const bool off = []
    {
        const char *e = std::getenv("PS2X_11607_OFF");
        return e && *e == '1';
    }();
    if (c.animsMonsters >= 0)
        return c.animsMonsters;
    if (off)
        return c.anims;
    return (pspGeometryContentWanted() & 2048u) ? 1 : 0;
}
// sho-decomp-clean port 3103: the disc's own SH.ARC (its real sectors and size), when a pak replaced it
bool ps2IsoDiscArc(Ps2IsoEntry &out)
{
    const IsoState &s = state();
    if (!s.enabled || !s.discArcKept)
        return false;
    out = s.discArc;
    return true;
}
// sho-decomp-clean port 3301: the pak's appended members that OpenFile 0x205110 would inflate (the entry's last word,
// the full size, isn't 0) but that don't start with a zlib header (0x78): the old tools stored them plain
uint32_t ps2IsoPakPlainMembers(std::string &first)
{
    first.clear();
    IsoState &s = state();
    if (!s.enabled || !s.discArcKept || !s.overrideFile || !s.pak || s.v2) // port 3302: v2's files are always zlib streams
        return 0u;
    std::lock_guard<std::mutex> lock(s.mutex);
    uint8_t h[20] = {};
    size_t got = 0;
    if (!readOverride(s, 0, h, sizeof(h), &got) || got != sizeof(h) || std::memcmp(h, "A2.0", 4) != 0)
        return 0u;
    const uint32_t count = le32(h + 4), namesOff = le32(h + 12);
    if (count == 0u || count > 1000000u || 20ull + 16ull * count > s.pakPrefix)
        return 0u;
    std::vector<uint8_t> table(16u * static_cast<size_t>(count));
    if (!readOverride(s, 20, table.data(), table.size(), &got) || got != table.size())
        return 0u;
    uint32_t plain = 0u;
    for (uint32_t i = 0; i < count; ++i)
    {
        const uint8_t *e = &table[16u * i];
        const uint32_t nameOff = le32(e), dataOff = le32(e + 4), full = le32(e + 12);
        if (dataOff < s.pakBase || full == 0u)
            continue; // the disc's own member, or one stored plain on purpose
        uint8_t b = 0;
        if (!readOverride(s, dataOff, &b, 1, &got) || got != 1u || b == 0x78u)
            continue;
        if (plain++ == 0u)
        {
            char name[65] = {};
            if (readOverride(s, static_cast<uint64_t>(namesOff) + nameOff, reinterpret_cast<uint8_t *>(name), 64, &got))
                first.assign(name, std::find(name, name + std::min<size_t>(got, 64u), '\0'));
        }
    }
    return plain;
}

// sho patch 0163: PSP CUTSCENES
namespace
{
    const char *const kPspMovieNames[] = {"STATGN.PSS", "STATGW.PSS", "STATBN.PSS", "STATBW.PSS", "STATUN.PSS", "STATUW.PSS"};

    std::filesystem::path pspMovieDir()
    {
        return state().image.empty() ? std::filesystem::path() : state().image.parent_path() / "psp" / "movies"; // port 3305
    }
}

bool ps2IsoPspMoviesAvailable()
{
    static const bool available = []
    {
        if (!ps2IsoEnabled())
            return false;
        std::error_code ec;
        for (const char *n : kPspMovieNames)
            if (!std::filesystem::is_regular_file(pspMovieDir() / n, ec))
                return false;
        std::cerr << "[iso] PSP CUTSCENES: the PSP's ending pictures are in " << pspMovieDir().string() << std::endl;
        return true;
    }();
    return available;
}

std::filesystem::path ps2IsoPspMovie(std::string_view discPath)
{
    if (!ps2xPcPspMovies() || !ps2IsoPspMoviesAvailable())
        return {};
    std::string leaf(discPath.substr(discPath.find_last_of("\\/:") == std::string_view::npos ? 0 : discPath.find_last_of("\\/:") + 1));
    leaf = leaf.substr(0, leaf.find(';'));
    for (char &c : leaf)
        c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    for (const char *n : kPspMovieNames)
        if (leaf == n)
            return pspMovieDir() / n;
    return {};
}
const std::filesystem::path &ps2IsoImage() { return state().image; }
uint64_t ps2IsoSize()
{
    const IsoState &s = state();
    return (s.overrideFile || s.v2) ? s.overrideBase + s.overrideSize : s.size; // sho patch 0150: with the replacement SH.ARC (13200: v2 on a drive)
}

bool ps2IsoFind(std::string_view discPath, Ps2IsoEntry &out, bool leafFallback)
{
    IsoState &s = state();
    if (!s.enabled)
        return false;
    const std::string key = normalizeDiscPath(discPath);
    if (auto it = s.byPath.find(key); it != s.byPath.end())
    {
        out = it->second;
        return true;
    }
    if (leafFallback)
    {
        const size_t slash = key.rfind('/');
        const std::string leaf = slash == std::string::npos ? key : key.substr(slash + 1u);
        if (auto it = s.byLeaf.find(leaf); it != s.byLeaf.end())
        {
            out = it->second;
            return true;
        }
    }
    return false;
}

bool ps2IsoRead(uint64_t offset, void *destination, size_t size, size_t *bytesRead)
{
    IsoState &s = state();
    if (!s.enabled || (!destination && size))
        return false;
    std::lock_guard<std::mutex> lock(s.mutex);
    return readAt(s, offset, destination, size, bytesRead);
}

// port 12700 (12-24: "All settings should be right away except for a few like renderer swap and GPU swap"): the
// PSP settings and BUG FIXES in sho_pc.ini laid out now, while the game runs. SH.ARC is laid out again for the new mix
// and the game's own copy of its table (read once at boot) gets the new places and sizes, so every file it loads from
// now on (the next room's) is the new version. Files the game already holds stay as they are until it loads them
// again; the log names those it read before (whose old version it may keep). Returns 0 when nothing changed, the
// copies of the table changed (1 or more), or -1 when it can't be done now (off, no PSP data file, the game's table
// not found, or the new mix bigger than the archive the game opened): then the setting waits for the next start.
int ps2IsoPspApplyNow12700(uint8_t *ram, uint32_t ramBytes)
{
    IsoState &s = state();
    if (ps2xLive12700Off() || !s.v2 || s.discHead12700.empty())
        return -1;
    std::lock_guard<std::mutex> lock(s.mutex);
    const ps2_pak_v2::Combo want = comboWanted12700(s.has12700);
    if (sameCombo12700(want, s.combo12700))
        return 0;
    const ps2_pak_v2::Combo was = s.combo12700;
    const std::vector<uint8_t> oldHead = ps2_pak_v2::prefix(*s.v2);
    const uint32_t count = oldHead.size() >= 8u ? (oldHead[4] | (oldHead[5] << 8) | (oldHead[6] << 16) | (static_cast<uint32_t>(oldHead[7]) << 24)) : 0u;
    uint32_t changed = 0;
    const uint64_t total = ps2_pak_v2::layout(*s.v2, want, s.discHead12700, &changed);
    const std::vector<uint8_t> &newHead = ps2_pak_v2::prefix(*s.v2);
    uint32_t at = 0;
    const int copies = total <= s.overrideSize && newHead.size() == oldHead.size() && 20u + 16ull * count <= oldHead.size()
                           ? ps2xLiveArcTable12700(ram, ramBytes, oldHead.data(), newHead.data(), count, &at)
                           : 0;
    if (copies <= 0)
    {
        ps2_pak_v2::layout(*s.v2, was, s.discHead12700, nullptr); // (back to the mix the game's table has)
        std::cerr << "[iso] port 12700: the new PSP settings can't be put in while playing ("
                  << (total > s.overrideSize ? "the archive would be bigger than the one the game opened" : "the game's SH.ARC table wasn't found in its memory")
                  << "): they wait for the next start" << std::endl;
        return -1;
    }
    s.combo12700 = want;
    s.soundPak = want.sound;
    s.pspContent = contentOf12700(want);
    s.pspGeometry = s.pspContent != 0u;
    s.pspRooms = want.geo == 2;
    const uint64_t loads = ps2xRoomLoadCount5908();
    s.appliedLoads12700 = loads;
    // the files whose place changed that the game read before (it may hold their old version until it loads them
    // again: most belong to rooms, read again on entering them; a file read only at the start may need a restart)
    const uint32_t namesOff = oldHead[12] | (oldHead[13] << 8) | (oldHead[14] << 16) | (static_cast<uint32_t>(oldHead[15]) << 24);
    uint32_t moved = 0, readBefore = 0, readAtStart = 0;
    std::string names;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (std::memcmp(&oldHead[20u + 16u * i + 4u], &newHead[20u + 16u * i + 4u], 12) == 0)
            continue;
        ++moved;
        const uint64_t last = ps2_pak_v2::lastRead12700(*s.v2, i);
        if (last == 0u)
            continue;
        ++readBefore;
        if (last == 1u)
            ++readAtStart;
        if (readBefore <= 12u)
        {
            const uint32_t nameOff = oldHead[20u + 16u * i] | (oldHead[21u + 16u * i] << 8) | (oldHead[22u + 16u * i] << 16) |
                                     (static_cast<uint32_t>(oldHead[23u + 16u * i]) << 24);
            char name[49] = {};
            size_t got = 0;
            if (readFile(s.file, s.discArcOffset + namesOff + nameOff, name, 48, &got))
                name[std::min<size_t>(got, 48u)] = '\0';
            names += std::string(names.empty() ? "" : ", ") + (name[0] ? name : "?") + (last == 1u ? " (start)" : "");
        }
    }
    std::cerr << "[iso] port 12700: PSP settings put in while playing: " << changed << " PSP files in the new layout, "
              << moved << " files moved, the game's table changed at 0x" << std::hex << at << std::dec << " (" << copies
              << (copies == 1 ? " copy" : " copies") << "); the next files the game loads are the new ones. Read before "
              << "in their old version: " << readBefore << " (" << readAtStart << " only before the first room)"
              << (names.empty() ? "" : ": ") << names << (readBefore > 12u ? ", ..." : "") << std::endl;
    return copies;
}

// port 12700: the room-load count when PSP settings were last put in while playing (~0 = never this run)
uint64_t ps2IsoPspAppliedLoads12700() { return state().appliedLoads12700; }
