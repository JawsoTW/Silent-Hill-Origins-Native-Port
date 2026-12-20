// sho patch 0072: the disc read from its .iso image; see runtime/ps2_iso.h.
#include "runtime/ps2_iso.h"
#include "runtime/ps2_pak_v2.h"
#include "native/ps2x_mem_9700.h" // port 9702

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
    };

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
        if (!s.file)
            return false;
        if (s.overrideFile && offset + n > s.size)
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
#if defined(_WIN32)
        if (_fseeki64(file, static_cast<int64_t>(offset), SEEK_SET) != 0)
#else
        if (fseeko(file, static_cast<off_t>(offset), SEEK_SET) != 0)
#endif
            return false;
        ps2xMemOpen9702(dst, n); // port 9702: pages a memory check locked are opened first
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

    bool readOverride(IsoState &s, uint64_t o, uint8_t *dst, size_t n, size_t *got)
    {
        if (s.v2)
        {
            // port 3302: the new header + table, the disc's SH.ARC, zeros, then the changed files (ps2_pak_v2.cpp)
            const std::vector<uint8_t> &head = ps2_pak_v2::prefix(*s.v2);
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
                    ok = readFile(s.file, s.discArcOffset + o, dst + done, k = static_cast<size_t>(std::min<uint64_t>(n - done, s.discArcSize - o)), &g);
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
        uint32_t changed = 0;
        const uint64_t size = ps2_pak_v2::layout(*p, c, head, &changed);
        if (size > 0xFFFFFFFFull)
        {
            std::cerr << "[iso] psp/SH_psp_v2.pak: the archive would pass 4 GB; not used" << std::endl;
            return false;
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
        s.pspContent = (c.geo == 2 ? 2u : c.geo == 1 ? 1u : 0u) | (c.sky ? 16u : 0u) | (c.textures ? 32u : 0u) |
                       (c.chars ? 64u : 0u) | (c.items ? 128u : 0u) | (c.travis ? 256u : 0u) | (c.monsters ? 512u : 0u) |
                       (c.anims ? 1024u : 0u); // port 3307
        s.pspGeometry = s.pspContent != 0u;
        s.pspRooms = c.geo == 2;
        s.v2 = std::move(p);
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
            s.image = std::filesystem::path(env);
            std::error_code ec;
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
            uint8_t pvd[kSector];
            size_t got = 0;
            if (!readAt(s, 16u * kSector, pvd, kSector, &got) || got != kSector || pvd[0] != 1u || std::memcmp(pvd + 1, "CD001", 5) != 0)
            {
                std::cerr << "[iso] " << s.image.string() << " isn't an ISO 9660 disc image" << std::endl;
                std::fclose(s.file);
                s.file = nullptr;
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
int ps2IsoSoundPak() { return state().soundPak; }                         // sho patch 0153
bool ps2IsoPspSoundsAvailable() { return state().pspSoundsAvailable; }    // sho patch 0153
bool ps2IsoPspGeometryAvailable() { return state().pspGeometryAvailable; } // sho patch 0155
bool ps2IsoPspGeometry() { return state().pspGeometry; }                   // sho patch 0155
bool ps2IsoPspRooms() { return state().pspRooms; }                         // sho patch 0158
uint32_t ps2IsoPspContent() { return state().pspContent; }                 // sho patch 0161
bool ps2IsoFixesAvailable() { return state().fixesAvailable; }             // sho patch 0156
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
    return s.overrideFile ? s.overrideBase + s.overrideSize : s.size; // sho patch 0150: with the replacement SH.ARC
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
