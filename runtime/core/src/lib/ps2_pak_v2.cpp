// sho-decomp-clean port 3302: the PSP data in one file; see runtime/ps2_pak_v2.h and tools/psp/pak_v2.py.
#include "runtime/ps2_pak_v2.h"

#include <algorithm>
#include <cstring>
#include <list>
#include <memory>
#include <unordered_map>

#include <cstdio>
#include <cstdlib>
#include <zlib.h>
#include <zstd.h>

#include "ps2x_mem_5700.h" // port 5701

namespace ps2_pak_v2
{
    namespace
    {
        constexpr uint32_t kNone = 0xFFFFFFFFu;
        constexpr int kDims = 9; // port 3307: + travis, monsters, anims
        constexpr int kRadix[kDims] = {3, 3, 2, 2, 2, 2, 2, 2, 2};
        constexpr size_t kCacheBytes = 256u << 20; // files put together, kept for the next reads (most recent first)
        // port 5701: SMALLER PSP FILE CACHE. 12-02 (thread "Cut audio memory use"). With the PSP sounds or the
        // sound fixes on, every SH.ARC file the game reads that SH_psp_v2.pak changes is put together in RAM and kept
        // for the next reads, up to 256 MB: after a few rooms most of that sat there, read once (the game keeps its
        // own copy in its RAM). The game reads a file from start to end in pieces, so only the file being read needs
        // to stay; now the cache keeps 32 MB (the newest file is always kept, however big). A file read again later
        // (going back to a room) is put together again from the same bytes, on the loading screen, as on the first
        // visit. PS2X_5701_OFF=1: 256 MB as before; PS2X_5701_MB=n: n MB.
        size_t cacheBudget5701()
        {
            static const size_t v = [] {
                size_t mb = 32u;
                if (const char *e = std::getenv("PS2X_5701_OFF"); e && *e == '1')
                    mb = kCacheBytes >> 20;
                else if (const char *n = std::getenv("PS2X_5701_MB"); n && *n)
                    mb = static_cast<size_t>(std::max(1L, std::strtol(n, nullptr, 10)));
                std::fprintf(stderr, "[iso] port 5701: PSP file cache %zu MB (PS2X_5701_OFF=1: 256 MB)\n", mb);
                return mb << 20;
            }();
            return v;
        }

        struct Member
        {
            uint32_t entry = 0;
            uint16_t dims = 0;
            std::vector<uint32_t> slots;
        };
        struct Recipe
        {
            uint32_t first = 0, count = 0;
            uint64_t size = 0;
        };
        struct Run
        {
            uint32_t blob = 0, offset = 0, length = 0;
        };
        struct Blob
        {
            uint64_t offset = 0;
            uint32_t stored = 0, size = 0;
        };
        struct Slot
        {
            uint32_t entry = 0;     // SH.ARC entry
            uint32_t recipe = 0;
            uint64_t at = 0;        // where its zlib stream starts in the archive
            uint64_t stored = 0;    // the stream's size
        };

        uint32_t rd32(const uint8_t *p) { return p[0] | (p[1] << 8) | (p[2] << 16) | (static_cast<uint32_t>(p[3]) << 24); }
        uint64_t rd64(const uint8_t *p) { return rd32(p) | (static_cast<uint64_t>(rd32(p + 4)) << 32); }
        void wr32(uint8_t *p, uint32_t v)
        {
            p[0] = static_cast<uint8_t>(v);
            p[1] = static_cast<uint8_t>(v >> 8);
            p[2] = static_cast<uint8_t>(v >> 16);
            p[3] = static_cast<uint8_t>(v >> 24);
        }

        bool readAt(std::FILE *f, uint64_t o, void *dst, size_t n)
        {
#if defined(_WIN32)
            if (_fseeki64(f, static_cast<int64_t>(o), SEEK_SET) != 0)
#else
            if (fseeko(f, static_cast<off_t>(o), SEEK_SET) != 0)
#endif
                return false;
            return std::fread(dst, 1u, n, f) == n;
        }

        // a zlib stream of stored blocks: 2 header bytes, per 65535 bytes a 5-byte block header, the Adler-32 at the end
        uint64_t storedSize(uint64_t n) { return 2u + n + 5u * std::max<uint64_t>(1u, (n + 65534u) / 65535u) + 4u; }

        // port 5704: BUILT ONLY AS READ. 12-02 (thread "Cut audio memory use"): "Anyway to reduce it further? I
        // want less for future ports". A changed SH.ARC file was put together whole in RAM (twice over while it was
        // made: its bytes, then its zlib stream), and 5701 still kept 32 MB of them. Now only the bytes the game asks
        // for are made, at the moment it asks: the zlib stream's framing is worked out from the size alone, and the
        // file's bytes come from the disc's file (inflated as it goes) and the pak's pieces (decoded as they go), each
        // through a small decoder that moves forward with the game's reads (it starts again from the beginning if a
        // read goes back). The Adler-32 at the end is summed as the bytes go out (or in one pass if the reads skipped
        // about). The bytes are the same ones; RAM is a few small decoders instead of whole files.
        // PS2X_5704_OFF=1: whole files put together and kept as 5701 does.
        bool builtAsRead5704()
        {
            static const bool on = [] {
                const char *e = std::getenv("PS2X_5704_OFF");
                const bool v = !(e && *e == '1');
                std::fprintf(stderr, "[iso] port 5704: %s\n", v ? "PSP files made only as the game reads them (PS2X_5704_OFF=1: whole files, kept)" : "off: PSP files put together whole and kept (5701)");
                return v;
            }();
            return on;
        }

        // one compressed source read forward: the disc's file (zlib, or stored as it is) or one of the pak's pieces
        // (zstd or zlib)
        struct Src5704
        {
            enum Mode { kRaw, kZlib, kZstd } mode = kRaw;
            bool fromDisc = false;
            uint32_t key = 0xFFFFFFFFu; // the disc entry, or the piece's id
            uint64_t inBase = 0, inSize = 0, outSize = 0;
            uint64_t inPos = 0, outPos = 0;
            std::unique_ptr<uint8_t[]> in;
            size_t inHave = 0, inUsed = 0;
            z_stream z{};
            bool zOn = false;
            ZSTD_DStream *zs = nullptr;
            bool bad = false;
            static constexpr size_t kIn = 64u << 10;

            ~Src5704() { end(); }
            void end()
            {
                if (zOn)
                    inflateEnd(&z);
                zOn = false;
                if (zs)
                    ZSTD_freeDStream(zs);
                zs = nullptr;
            }
            size_t bytes() const { return (in ? kIn : 0u) + (zOn ? 48u << 10 : 0u) + (zs ? ZSTD_sizeof_DStream(zs) : 0u); }
        };
    }

    class Pak
    {
    public:
        std::FILE *f = nullptr;
        uint32_t discSize = 0, count = 0, comp = 0, presentBits = 0;
        std::vector<Member> members;
        std::vector<Recipe> recipes;
        std::vector<Run> runs;
        std::vector<Blob> blobs;
        // the layout for the combination in use
        std::vector<uint8_t> head;      // the archive's header + table
        uint64_t base = 0, total = 0;
        std::vector<Slot> slots;        // by `at`
        std::vector<uint8_t> discTable; // the disc's entries (16 bytes each)
        // files put together (their zlib streams), most recent first
        std::list<std::pair<uint32_t, std::vector<uint8_t>>> cache;
        size_t cacheBytes = 0;
        // port 5704: the file being read: its runs' starts, its decoders, its Adler-32 so far
        uint64_t actAt = ~0ull; // the slot's `at`
        uint32_t actRecipe = 0xFFFFFFFFu;
        std::vector<uint64_t> runStart;
        Src5704 disc5704, blob5704[2];
        int blobNext5704 = 0;
        uint64_t adlerPos = 0;
        uint32_t adlerNow = 1u;
        std::unordered_map<uint32_t, uint32_t> adlers; // entry -> its file's Adler-32, once worked out (this layout)
        std::unique_ptr<uint8_t[]> scratch;
        struct Moved11023 // port 11023: a disc file this layout serves from the PSP data (sorted by off)
        {
            uint64_t off = 0, end = 0;
            uint32_t entry = 0, dims = 0, nameOff = 0;
        };
        std::vector<Moved11023> moved11023;
        struct Span12700 // port 12700: every entry's bytes in the layout in use (sorted by off), for the read record
        {
            uint64_t off = 0, end = 0;
            uint32_t entry = 0;
        };
        std::vector<Span12700> spans12700;
        std::vector<uint64_t> lastRead12700; // by entry: the room-load count + 1 when the game last read it (0 = never)
        bool warned5704 = false;
        // (speed) a file whose reads went back, or skipped ahead past its end check, is put together whole the old
        // way from then on (5701's cache), so no read is ever slower than before
        std::unordered_map<uint32_t, bool> whole5704;
        uint64_t lastAt5704 = ~0ull, lastEnd5704 = 0;
        Ps2xMemTracked5900 memCache{PS2X_MEM_CACHES}; // port 5701: counted in the RAM counter (5900)
        ~Pak()
        {
            if (f)
                std::fclose(f);
        }
    };

    void PakDelete::operator()(Pak *p) const { delete p; }

    PakPtr open(const std::filesystem::path &path, uint32_t discArcSize, std::string &why)
    {
        std::error_code ec;
        if (!std::filesystem::is_regular_file(path, ec))
        {
            why = "not there";
            return nullptr;
        }
#if defined(_WIN32)
        std::FILE *f = ::_wfopen(path.c_str(), L"rb");
#else
        std::FILE *f = std::fopen(path.string().c_str(), "rb");
#endif
        PakPtr p(new Pak);
        p->f = f;
        uint8_t h[96] = {};
        if (!f || !readAt(f, 0, h, sizeof(h)) || std::memcmp(h, "SHP2", 4) != 0 || rd32(h + 4) != 1u)
        {
            why = "isn't a v2 PSP file";
            return nullptr;
        }
        p->discSize = rd32(h + 8);
        p->count = rd32(h + 12);
        p->comp = rd32(h + 16);
        const uint32_t nm = rd32(h + 20), nr = rd32(h + 24), nrun = rd32(h + 28), nb = rd32(h + 32);
        p->presentBits = rd32(h + 36);
        const uint64_t offMembers = rd64(h + 40), offRecipes = rd64(h + 48), offRuns = rd64(h + 56), offBlobs = rd64(h + 64);
        if (p->discSize != discArcSize)
        {
            why = "was made from another disc (SH.ARC " + std::to_string(p->discSize) + " bytes, this disc's " +
                  std::to_string(discArcSize) + "): build it again (Import PSP Files does)";
            return nullptr;
        }
        if ((p->comp != 1u && p->comp != 2u) || nm > p->count || nr > 0x1000000u || nrun > 0x4000000u || nb > 0x1000000u)
        {
            why = "is damaged";
            return nullptr;
        }
        // members
        {
            const uint64_t end = offRecipes;
            if (end < offMembers || end - offMembers > (256u << 20))
            {
                why = "is damaged";
                return nullptr;
            }
            std::vector<uint8_t> b(static_cast<size_t>(end - offMembers));
            if (!readAt(f, offMembers, b.data(), b.size()))
            {
                why = "can't be read";
                return nullptr;
            }
            size_t o = 0;
            for (uint32_t i = 0; i < nm; ++i)
            {
                if (o + 8u > b.size())
                {
                    why = "is damaged";
                    return nullptr;
                }
                Member m;
                m.entry = rd32(&b[o]);
                m.dims = static_cast<uint16_t>(b[o + 4] | (b[o + 5] << 8));
                const uint32_t ns = b[o + 6] | (b[o + 7] << 8);
                o += 8u;
                if (o + 4u * ns > b.size() || m.entry >= p->count)
                {
                    why = "is damaged";
                    return nullptr;
                }
                for (uint32_t k = 0; k < ns; ++k)
                {
                    const uint32_t r = rd32(&b[o + 4u * k]);
                    if (r != kNone && r >= nr)
                    {
                        why = "is damaged";
                        return nullptr;
                    }
                    m.slots.push_back(r);
                }
                o += 4u * ns;
                p->members.push_back(std::move(m));
            }
        }
        std::vector<uint8_t> b(static_cast<size_t>(std::max<uint64_t>({16ull * nr, 12ull * nrun, 16ull * nb, 1ull})));
        if (!readAt(f, offRecipes, b.data(), 16u * nr))
        {
            why = "can't be read";
            return nullptr;
        }
        for (uint32_t i = 0; i < nr; ++i)
        {
            Recipe r{rd32(&b[16u * i]), rd32(&b[16u * i + 4]), rd64(&b[16u * i + 8])};
            if (static_cast<uint64_t>(r.first) + r.count > nrun || r.size > 0x7FFFFFFFu)
            {
                why = "is damaged";
                return nullptr;
            }
            p->recipes.push_back(r);
        }
        if (!readAt(f, offRuns, b.data(), 12u * nrun))
        {
            why = "can't be read";
            return nullptr;
        }
        for (uint32_t i = 0; i < nrun; ++i)
        {
            Run r{rd32(&b[12u * i]), rd32(&b[12u * i + 4]), rd32(&b[12u * i + 8])};
            if (r.blob != kNone && r.blob >= nb)
            {
                why = "is damaged";
                return nullptr;
            }
            p->runs.push_back(r);
        }
        if (!readAt(f, offBlobs, b.data(), 16u * nb))
        {
            why = "can't be read";
            return nullptr;
        }
        for (uint32_t i = 0; i < nb; ++i)
            p->blobs.push_back(Blob{rd64(&b[16u * i]), rd32(&b[16u * i + 8]), rd32(&b[16u * i + 12])});
        for (const Run &r : p->runs)
            if (r.blob != kNone && static_cast<uint64_t>(r.offset) + r.length > p->blobs[r.blob].size)
            {
                why = "is damaged";
                return nullptr;
            }
        return p;
    }

    uint32_t present(const Pak &p) { return p.presentBits; }
    const char *psp11023DimName(int dim)
    {
        static const char *const k[kDims] = {"sound", "rooms / props", "sky domes", "item models", "characters", "textures", "Travis", "monsters", "animations"};
        return dim >= 0 && dim < kDims ? k[dim] : "?";
    }
    bool psp11026Range(const Pak &p, uint32_t entry, uint64_t &off, uint64_t &end)
    {
        for (const Pak::Moved11023 &m : p.moved11023)
            if (m.entry == entry)
            {
                off = m.off, end = m.end;
                return true;
            }
        return false;
    }
    bool psp11023Replaced(const Pak &p, uint64_t o, uint64_t n, uint32_t &entry, uint32_t &dims, uint32_t &nameOff)
    {
        const auto &v = p.moved11023;
        auto it = std::upper_bound(v.begin(), v.end(), o, [](uint64_t x, const Pak::Moved11023 &m) { return x < m.off; });
        if (it != v.begin())
            --it;
        for (; it != v.end() && it->off < o + n; ++it)
            if (o < it->end)
            {
                entry = it->entry, dims = it->dims, nameOff = it->nameOff;
                return true;
            }
        return false;
    }
    bool matches(const Pak &p, uint32_t discArcEntries) { return p.count == discArcEntries; }
    // port 12700: the biggest the archive can be for any mix of PSP settings (each changed file at its largest
    // version), so the size the game is told at the start never has to grow when a setting is switched while playing
    uint64_t maxTotal12700(const Pak &p)
    {
        uint64_t at = p.base;
        for (const Member &m : p.members)
        {
            uint64_t most = 0;
            for (uint32_t slot : m.slots)
                if (slot != kNone && slot < p.recipes.size())
                    most = std::max<uint64_t>(most, storedSize(p.recipes[slot].size));
            if (most)
                at = (at + most + 2047u) & ~2047ull;
        }
        return at;
    }
    // port 12700: the game read bytes o .. o + n of the archive: every file they fall in is marked as read now
    void noteRead12700(Pak &p, uint64_t o, uint64_t n, uint64_t roomLoads)
    {
        const auto &v = p.spans12700;
        if (v.empty() || n == 0u)
            return;
        auto it = std::upper_bound(v.begin(), v.end(), o, [](uint64_t x, const Pak::Span12700 &sp) { return x < sp.off; });
        if (it != v.begin())
            --it;
        for (; it != v.end() && it->off < o + n; ++it)
            if (o < it->end && it->entry < p.lastRead12700.size())
                p.lastRead12700[it->entry] = roomLoads + 1u;
    }
    uint64_t lastRead12700(const Pak &p, uint32_t entry) { return entry < p.lastRead12700.size() ? p.lastRead12700[entry] : 0u; }
    uint64_t appendedBase(const Pak &p) { return p.base; }
    const std::vector<uint8_t> &prefix(const Pak &p) { return p.head; }

    uint64_t layout(Pak &p, const Combo &c, const std::vector<uint8_t> &disc, uint32_t *changed)
    {
        const int v[kDims] = {c.sound, c.geo, c.sky, c.items, c.chars, c.textures, c.travis, c.monsters, c.anims};
        p.head = disc;
        p.discTable.assign(disc.begin() + 20, disc.begin() + 20 + 16u * p.count);
        p.slots.clear();
        p.cache.clear();
        p.cacheBytes = 0;
        p.memCache.set(0); // port 5701
        p.actAt = ~0ull;  // port 5704
        p.actRecipe = 0xFFFFFFFFu;
        p.adlers.clear();
        p.whole5704.clear();
        p.lastAt5704 = ~0ull;
        p.lastEnd5704 = 0;
        p.disc5704.end();
        p.disc5704.key = 0xFFFFFFFFu;
        for (Src5704 &b : p.blob5704)
        {
            b.end();
            b.key = 0xFFFFFFFFu;
        }
        p.base = (static_cast<uint64_t>(p.discSize) + 2047u) & ~2047ull;
        uint64_t at = p.base;
        uint32_t n = 0;
        uint32_t kept11023 = 0, byDim11023[kDims] = {}; // port 11023
        p.moved11023.clear();
        const int am11607 = ps2IsoPspMonsterAnims11607(c); // port 11607: MONSTER ANIMATIONS (ps2_iso.cpp)
        for (const Member &m : p.members)
        {
            // port 11607: a monster's file (it has PSP animations but no Travis or character version: dims bit 8
            // anims, bits 6 travis / 4 chars) takes MONSTER ANIMATIONS instead of CHARACTER ANIMATIONS
            int vm11607[kDims];
            for (int d = 0; d < kDims; ++d)
                vm11607[d] = v[d];
            if ((m.dims >> 8 & 1u) && !(m.dims >> 6 & 1u) && !(m.dims >> 4 & 1u))
                vm11607[8] = am11607;
            uint32_t k = 0, mul = 1;
            for (int d = 0; d < kDims; ++d)
                if (m.dims >> d & 1u)
                {
                    k += static_cast<uint32_t>(std::clamp(vm11607[d], 0, kRadix[d] - 1)) * mul;
                    mul *= static_cast<uint32_t>(kRadix[d]);
                }
            // port 11023: the PSP settings that change this file in this layout (on, and the file has a version for them)
            uint32_t wanted11023 = 0;
            for (int d = 0; d < kDims; ++d)
                if ((m.dims >> d & 1u) && vm11607[d] > 0) // (port 11607: the monster animations setting for a monster's)
                    wanted11023 |= 1u << d;
            if (k >= m.slots.size() || m.slots[k] == kNone)
            {
                if (wanted11023)
                    ++kept11023;
                continue;
            }
            if (wanted11023 && 20u + 16u * m.entry + 16u <= disc.size())
            {
                const uint8_t *de = &disc[20u + 16u * m.entry];
                Pak::Moved11023 mv;
                mv.off = rd32(de + 4);
                mv.end = mv.off + rd32(de + 8);
                mv.entry = m.entry, mv.dims = wanted11023, mv.nameOff = rd32(de);
                if (mv.end > mv.off)
                    p.moved11023.push_back(mv);
                for (int d = 0; d < kDims; ++d)
                    if (wanted11023 >> d & 1u)
                        ++byDim11023[d];
            }
            const Recipe &r = p.recipes[m.slots[k]];
            Slot s{m.entry, m.slots[k], at, storedSize(r.size)};
            p.slots.push_back(s);
            uint8_t *e = &p.head[20u + 16u * m.entry];
            wr32(e + 4, static_cast<uint32_t>(at));
            wr32(e + 8, static_cast<uint32_t>(s.stored));
            wr32(e + 12, static_cast<uint32_t>(r.size));
            at = (at + s.stored + 2047u) & ~2047ull;
            ++n;
        }
        p.total = at;
        if (changed)
            *changed = n;
        // port 12700: where each entry is in this layout, so a read is known by its file (the PSP settings switched
        // while playing tell which files the game had already read in their old version)
        p.spans12700.clear();
        p.spans12700.reserve(p.count);
        for (uint32_t i = 0; i < p.count && 20u + 16u * i + 16u <= p.head.size(); ++i)
        {
            const uint8_t *e = &p.head[20u + 16u * i];
            Pak::Span12700 sp;
            sp.off = rd32(e + 4);
            sp.end = sp.off + rd32(e + 8);
            sp.entry = i;
            if (sp.end > sp.off)
                p.spans12700.push_back(sp);
        }
        std::sort(p.spans12700.begin(), p.spans12700.end(), [](const Pak::Span12700 &a, const Pak::Span12700 &b) { return a.off < b.off; });
        if (p.lastRead12700.size() < p.count)
            p.lastRead12700.resize(p.count, 0u);
        std::sort(p.moved11023.begin(), p.moved11023.end(), [](const Pak::Moved11023 &a, const Pak::Moved11023 &b) { return a.off < b.off; });
        std::string by;
        for (int d = 0; d < kDims; ++d)
            if (byDim11023[d])
                by += (by.empty() ? "" : ", ") + std::string(psp11023DimName(d)) + " " + std::to_string(byDim11023[d]);
        std::fprintf(stderr, "[iso] port 11023: PSP check: %zu files served from the PSP data (%s); %u files kept as the disc's for this mix of "
                             "settings; a read of one of their disc copies is logged as \"PS2 COPY READ\"\n",
                     p.moved11023.size(), by.empty() ? "none" : by.c_str(), kept11023);
        return p.total;
    }

    namespace
    {
        bool blobBytes(Pak &p, uint32_t id, std::vector<uint8_t> &out)
        {
            const Blob &b = p.blobs[id];
            std::vector<uint8_t> c(b.stored);
            if (!readAt(p.f, b.offset, c.data(), c.size()))
                return false;
            out.resize(b.size);
            if (p.comp == 1u)
            {
                const size_t r = ZSTD_decompress(out.data(), out.size(), c.data(), c.size());
                return !ZSTD_isError(r) && r == b.size;
            }
            uLongf n = b.size;
            return uncompress(out.data(), &n, c.data(), static_cast<uLong>(c.size())) == Z_OK && n == b.size;
        }

        bool discFile(Pak &p, uint32_t entry, std::vector<uint8_t> &out, ReadDisc readDisc, void *user, uint64_t discArcOffset)
        {
            const uint8_t *e = &p.discTable[16u * entry];
            const uint32_t off = rd32(e + 4), stored = rd32(e + 8), full = rd32(e + 12);
            std::vector<uint8_t> c(stored);
            if (!readDisc(user, discArcOffset + off, c.data(), c.size()))
                return false;
            if (!full)
            {
                out = std::move(c);
                return true;
            }
            out.resize(full);
            uLongf n = full;
            return uncompress(out.data(), &n, c.data(), static_cast<uLong>(c.size())) == Z_OK && n == full;
        }

        bool build(Pak &p, const Slot &s, std::vector<uint8_t> &z, ReadDisc readDisc, void *user, uint64_t discArcOffset)
        {
            const Recipe &r = p.recipes[s.recipe];
            std::vector<uint8_t> data;
            data.reserve(static_cast<size_t>(r.size));
            std::vector<uint8_t> disc, blob;
            bool haveDisc = false;
            uint32_t blobId = kNone;
            for (uint32_t i = r.first; i < r.first + r.count; ++i)
            {
                const Run &run = p.runs[i];
                const std::vector<uint8_t> *src = nullptr;
                if (run.blob == kNone)
                {
                    if (!haveDisc && !discFile(p, s.entry, disc, readDisc, user, discArcOffset))
                        return false;
                    haveDisc = true;
                    src = &disc;
                }
                else
                {
                    if (blobId != run.blob && !blobBytes(p, run.blob, blob))
                        return false;
                    blobId = run.blob;
                    src = &blob;
                }
                if (static_cast<uint64_t>(run.offset) + run.length > src->size())
                    return false;
                data.insert(data.end(), src->begin() + run.offset, src->begin() + run.offset + run.length);
            }
            if (data.size() != r.size)
                return false;
            // the zlib stream: stored blocks
            z.clear();
            z.reserve(static_cast<size_t>(storedSize(data.size())));
            z.push_back(0x78);
            z.push_back(0x01);
            size_t o = 0;
            do
            {
                const size_t k = std::min<size_t>(65535u, data.size() - o);
                const bool last = o + k == data.size();
                z.push_back(last ? 1u : 0u);
                z.push_back(static_cast<uint8_t>(k));
                z.push_back(static_cast<uint8_t>(k >> 8));
                z.push_back(static_cast<uint8_t>(~k));
                z.push_back(static_cast<uint8_t>(~k >> 8));
                z.insert(z.end(), data.begin() + o, data.begin() + o + k);
                o += k;
            } while (o < data.size());
            const uint32_t a = static_cast<uint32_t>(adler32(adler32(0L, Z_NULL, 0), data.data(), static_cast<uInt>(data.size())));
            z.push_back(static_cast<uint8_t>(a >> 24));
            z.push_back(static_cast<uint8_t>(a >> 16));
            z.push_back(static_cast<uint8_t>(a >> 8));
            z.push_back(static_cast<uint8_t>(a));
            return z.size() == s.stored;
        }

        const std::vector<uint8_t> *stream(Pak &p, const Slot &s, ReadDisc readDisc, void *user, uint64_t discArcOffset)
        {
            for (auto it = p.cache.begin(); it != p.cache.end(); ++it)
                if (it->first == s.entry)
                {
                    p.cache.splice(p.cache.begin(), p.cache, it);
                    return &p.cache.front().second;
                }
            std::vector<uint8_t> z;
            if (!build(p, s, z, readDisc, user, discArcOffset))
            {
                std::fprintf(stderr, "[iso] SH_psp_v2.pak: SH.ARC file %u couldn't be put together (its bytes read as zeros)\n", s.entry);
                return nullptr;
            }
            p.cacheBytes += z.size();
            p.cache.emplace_front(s.entry, std::move(z));
            while (p.cacheBytes > cacheBudget5701() && p.cache.size() > 1u) // port 5701: (was kCacheBytes)
            {
                p.cacheBytes -= p.cache.back().second.size();
                p.cache.pop_back();
            }
            p.memCache.set(static_cast<int64_t>(p.cacheBytes)); // port 5701
            return &p.cache.front().second;
        }
    }

    namespace
    {
        // ---- port 5704: the bytes of a changed file, made as they are read
        struct Ctx5704
        {
            ReadDisc readDisc;
            void *user;
            uint64_t discArcOffset;
        };

        bool readIn5704(Pak &p, const Src5704 &s, uint64_t o, void *dst, size_t n, const Ctx5704 &c)
        {
            return s.fromDisc ? c.readDisc(c.user, c.discArcOffset + s.inBase + o, dst, n) : readAt(p.f, s.inBase + o, dst, n);
        }

        void restart5704(Src5704 &s)
        {
            s.end();
            s.inPos = s.outPos = 0;
            s.inHave = s.inUsed = 0;
            s.bad = false;
            if (s.mode == Src5704::kRaw)
                return;
            if (!s.in)
                s.in = std::make_unique<uint8_t[]>(Src5704::kIn);
            if (s.mode == Src5704::kZlib)
            {
                s.z = z_stream{};
                s.zOn = inflateInit(&s.z) == Z_OK;
                s.bad = !s.zOn;
            }
            else
            {
                s.zs = ZSTD_createDStream();
                s.bad = !s.zs || ZSTD_isError(ZSTD_initDStream(s.zs));
            }
        }

        // the next n decoded bytes into dst (null: thrown away, into scratch)
        bool decode5704(Pak &p, Src5704 &s, uint8_t *dst, size_t n, const Ctx5704 &c)
        {
            while (n && !s.bad)
            {
                if (s.inUsed == s.inHave && s.inPos < s.inSize)
                {
                    const size_t k = static_cast<size_t>(std::min<uint64_t>(Src5704::kIn, s.inSize - s.inPos));
                    if (!readIn5704(p, s, s.inPos, s.in.get(), k, c))
                        return s.bad = true, false;
                    s.inPos += k;
                    s.inHave = k;
                    s.inUsed = 0;
                }
                uint8_t *out = dst ? dst : p.scratch.get();
                const size_t want = dst ? n : std::min<size_t>(n, Src5704::kIn);
                size_t made = 0;
                if (s.mode == Src5704::kZlib)
                {
                    s.z.next_in = s.in.get() + s.inUsed;
                    s.z.avail_in = static_cast<uInt>(s.inHave - s.inUsed);
                    s.z.next_out = out;
                    s.z.avail_out = static_cast<uInt>(want);
                    const int r = inflate(&s.z, Z_NO_FLUSH);
                    s.inUsed = s.inHave - s.z.avail_in;
                    made = want - s.z.avail_out;
                    if (r != Z_OK && r != Z_STREAM_END && !(r == Z_BUF_ERROR && made))
                        s.bad = true;
                    if (r == Z_STREAM_END && made < want)
                        s.bad = true;
                }
                else
                {
                    ZSTD_inBuffer ib{s.in.get(), s.inHave, s.inUsed};
                    ZSTD_outBuffer ob{out, want, 0};
                    const size_t r = ZSTD_decompressStream(s.zs, &ob, &ib);
                    s.inUsed = ib.pos;
                    made = ob.pos;
                    if (ZSTD_isError(r) || (r == 0 && made < want && s.inUsed == s.inHave && s.inPos >= s.inSize))
                        s.bad = true;
                }
                if (!made && s.inUsed == s.inHave && s.inPos >= s.inSize)
                    s.bad = true; // (the source ended early)
                s.outPos += made;
                n -= made;
                if (dst)
                    dst += made;
            }
            return !s.bad;
        }

        // bytes [o, o + n) of a source's decoded data
        bool srcRead5704(Pak &p, Src5704 &s, uint64_t o, uint8_t *dst, size_t n, const Ctx5704 &c)
        {
            if (o + n > s.outSize)
                return false;
            if (s.mode == Src5704::kRaw)
                return readIn5704(p, s, o, dst, n, c);
            if (s.bad || o < s.outPos || (s.outPos == 0 && s.inPos == 0 && !s.zOn && !s.zs))
                restart5704(s);
            if (s.outPos < o && !decode5704(p, s, nullptr, static_cast<size_t>(o - s.outPos), c))
                return false;
            return decode5704(p, s, dst, n, c);
        }

        Src5704 &blobSrc5704(Pak &p, uint32_t id)
        {
            for (Src5704 &b : p.blob5704)
                if (b.key == id)
                    return b;
            Src5704 &b = p.blob5704[p.blobNext5704];
            p.blobNext5704 ^= 1;
            b.end();
            const Blob &bl = p.blobs[id];
            b.key = id;
            b.mode = p.comp == 1u ? Src5704::kZstd : Src5704::kZlib;
            b.fromDisc = false;
            b.inBase = bl.offset;
            b.inSize = bl.stored;
            b.outSize = bl.size;
            b.inPos = b.outPos = 0;
            b.inHave = b.inUsed = 0;
            b.bad = false;
            return b;
        }

        Src5704 &discSrc5704(Pak &p, uint32_t entry)
        {
            Src5704 &d = p.disc5704;
            if (d.key == entry)
                return d;
            d.end();
            const uint8_t *e = &p.discTable[16u * entry];
            const uint32_t off = rd32(e + 4), stored = rd32(e + 8), full = rd32(e + 12);
            d.key = entry;
            d.mode = full ? Src5704::kZlib : Src5704::kRaw;
            d.fromDisc = true;
            d.inBase = off;
            d.inSize = stored;
            d.outSize = full ? full : stored;
            d.inPos = d.outPos = 0;
            d.inHave = d.inUsed = 0;
            d.bad = false;
            return d;
        }

        // the file's bytes [o, o + n) (its recipe's runs), with the Adler-32 kept up when they follow on
        bool dataRead5704(Pak &p, const Slot &s, uint64_t o, uint8_t *dst, size_t n, const Ctx5704 &c)
        {
            const Recipe &r = p.recipes[s.recipe];
            if (p.actRecipe != s.recipe || p.actAt != s.at)
            {
                p.actRecipe = s.recipe;
                p.actAt = s.at;
                p.runStart.assign(1u, 0u);
                for (uint32_t i = r.first; i < r.first + r.count; ++i)
                    p.runStart.push_back(p.runStart.back() + p.runs[i].length);
                p.adlerPos = 0;
                p.adlerNow = 1u;
                if (p.runStart.back() != r.size)
                    return false;
            }
            const uint64_t o0 = o;
            uint8_t *d0 = dst;
            const size_t n0 = n;
            size_t i = static_cast<size_t>(std::upper_bound(p.runStart.begin(), p.runStart.end(), o) - p.runStart.begin()) - 1u;
            while (n)
            {
                if (i >= r.count)
                    return false;
                const Run &run = p.runs[r.first + i];
                const uint64_t in = o - p.runStart[i];
                const size_t k = static_cast<size_t>(std::min<uint64_t>(n, run.length - in));
                Src5704 &src = run.blob == kNone ? discSrc5704(p, s.entry) : blobSrc5704(p, run.blob);
                if (!srcRead5704(p, src, run.offset + in, dst, k, c))
                    return false;
                o += k;
                dst += k;
                n -= k;
                ++i;
            }
            if (o0 == p.adlerPos && n0)
            {
                p.adlerNow = static_cast<uint32_t>(adler32(p.adlerNow, d0, static_cast<uInt>(n0)));
                p.adlerPos += n0;
            }
            return true;
        }

        uint32_t adler5704(Pak &p, const Slot &s, const Ctx5704 &c)
        {
            const Recipe &r = p.recipes[s.recipe];
            if (p.actRecipe == s.recipe && p.actAt == s.at && p.adlerPos == r.size)
                return p.adlers[s.entry] = p.adlerNow;
            if (auto it = p.adlers.find(s.entry); it != p.adlers.end())
                return it->second;
            // the reads skipped about: one pass over the whole file
            p.actRecipe = 0xFFFFFFFFu;
            std::vector<uint8_t> tmp(Src5704::kIn);
            for (uint64_t o = 0; o < r.size;)
            {
                const size_t k = static_cast<size_t>(std::min<uint64_t>(tmp.size(), r.size - o));
                if (!dataRead5704(p, s, o, tmp.data(), k, c))
                    return 0u;
                o += k;
            }
            if (r.size == 0u)
                p.adlerNow = static_cast<uint32_t>(adler32(0L, Z_NULL, 0));
            return p.adlers[s.entry] = p.adlerNow;
        }

        // bytes [zo, zo + n) of the file's zlib stream (stored blocks), as build() would have made it
        bool zRead5704(Pak &p, const Slot &s, uint64_t zo, uint8_t *dst, size_t n, const Ctx5704 &c)
        {
            if (!p.scratch)
                p.scratch = std::make_unique<uint8_t[]>(Src5704::kIn);
            const uint64_t size = p.recipes[s.recipe].size;
            const uint64_t chunks = std::max<uint64_t>(1u, (size + 65534u) / 65535u);
            const uint64_t adlerAt = 2u + 5u * chunks + size;
            while (n)
            {
                size_t k = 1;
                if (zo < 2u)
                {
                    const uint8_t h[2] = {0x78, 0x01};
                    k = static_cast<size_t>(std::min<uint64_t>(n, 2u - zo));
                    std::memcpy(dst, h + zo, k);
                }
                else if (zo >= adlerAt)
                {
                    if (zo >= adlerAt + 4u)
                        return false;
                    const uint32_t a = adler5704(p, s, c);
                    const uint8_t b[4] = {static_cast<uint8_t>(a >> 24), static_cast<uint8_t>(a >> 16), static_cast<uint8_t>(a >> 8), static_cast<uint8_t>(a)};
                    k = static_cast<size_t>(std::min<uint64_t>(n, adlerAt + 4u - zo));
                    std::memcpy(dst, b + (zo - adlerAt), k);
                }
                else
                {
                    const uint64_t rel = zo - 2u, ch = rel / 65540u, within = rel % 65540u;
                    const uint64_t len = std::min<uint64_t>(65535u, size - ch * 65535u);
                    if (within < 5u)
                    {
                        const uint8_t h[5] = {static_cast<uint8_t>(ch + 1u == chunks ? 1u : 0u), static_cast<uint8_t>(len), static_cast<uint8_t>(len >> 8),
                                              static_cast<uint8_t>(~len), static_cast<uint8_t>(~len >> 8)};
                        k = static_cast<size_t>(std::min<uint64_t>(n, 5u - within));
                        std::memcpy(dst, h + within, k);
                    }
                    else
                    {
                        const uint64_t at = ch * 65535u + (within - 5u);
                        k = static_cast<size_t>(std::min<uint64_t>(n, len - (within - 5u)));
                        if (!dataRead5704(p, s, at, dst, k, c))
                            return false;
                    }
                }
                zo += k;
                dst += k;
                n -= k;
            }
            return true;
        }
    }

    namespace
    {
        // port 5705: FREED WHEN A FILE IS READ. 12-02: free anything unused at room loading screens. The game reads
        // a room's files behind its loading screen, each start to end. When a file made as read (5704) has been read to
        // its end, its decoders and their buffers (about 1 MB) are let go at once, and the whole files kept for reads out
        // of order (5701's cache) are trimmed to the newest one. Nothing is kept from room to room; a file read again
        // is made again (as 5704 does). This doesn't wait for a loading screen count, so it works the same before and
        // after port 5908. PS2X_5705_OFF=1: kept until the next file, as 5704 did.
        bool trimAtFileEnd5705()
        {
            static const bool on = [] { const char *e = std::getenv("PS2X_5705_OFF"); return !(e && *e == '1'); }();
            return on;
        }

        void release5705(Pak &p)
        {
            p.disc5704.end();
            p.disc5704.in.reset();
            p.disc5704.key = 0xFFFFFFFFu;
            for (Src5704 &b : p.blob5704)
            {
                b.end();
                b.in.reset();
                b.key = 0xFFFFFFFFu;
            }
            p.scratch.reset();
            std::vector<uint64_t>().swap(p.runStart);
            p.actRecipe = 0xFFFFFFFFu; // (its Adler-32 stays known in p.adlers: 4 bytes a file)
            p.actAt = ~0ull;
            while (p.cache.size() > 1u)
            {
                p.cacheBytes -= p.cache.back().second.size();
                p.cache.pop_back();
            }
        }
    }

    bool readAppended(Pak &p, uint64_t o, uint8_t *dst, size_t n, size_t *got, ReadDisc readDisc, void *user,
                      uint64_t discArcOffset)
    {
        size_t done = 0;
        while (done < n && o < p.total)
        {
            // the slot holding o (or the gap after one: zeros)
            auto it = std::upper_bound(p.slots.begin(), p.slots.end(), o, [](uint64_t x, const Slot &s) { return x < s.at; });
            size_t k;
            if (it == p.slots.begin())
            {
                k = static_cast<size_t>(std::min<uint64_t>(n - done, (p.slots.empty() ? p.total : p.slots.front().at) - o));
                std::memset(dst + done, 0, k);
            }
            else
            {
                const Slot &s = *(it - 1);
                const uint64_t next = it == p.slots.end() ? p.total : it->at;
                bool asRead = o < s.at + s.stored && builtAsRead5704() && !p.whole5704.count(s.entry);
                if (asRead) // port 5704: speed first: back to whole files where reading as it goes would cost more
                {
                    const uint64_t zo = o - s.at, kk = std::min<uint64_t>(n - done, s.at + s.stored - o);
                    const bool same = p.lastAt5704 == s.at;
                    const bool back = same && zo < p.lastEnd5704 && zo != 0u; // (from its start again: fine)
                    const bool skipped = same ? zo > p.lastEnd5704 : zo != 0u; // (bytes left out: its end check needs them)
                    if (back || skipped)
                    {
                        p.whole5704[s.entry] = true;
                        asRead = false;
                        std::fprintf(stderr, "[iso] port 5704: SH.ARC file %u read out of order: put together whole (as before)\n", s.entry);
                    }
                    else
                    {
                        p.lastAt5704 = s.at;
                        p.lastEnd5704 = zo + kk;
                    }
                }
                if (asRead)
                {
                    k = static_cast<size_t>(std::min<uint64_t>(n - done, s.at + s.stored - o));
                    if (!zRead5704(p, s, o - s.at, dst + done, k, Ctx5704{readDisc, user, discArcOffset}))
                    {
                        std::memset(dst + done, 0, k);
                        p.actRecipe = 0xFFFFFFFFu;
                        if (!p.warned5704)
                            std::fprintf(stderr, "[iso] port 5704: SH.ARC file %u couldn't be made (its bytes read as zeros)\n", s.entry);
                        p.warned5704 = true;
                    }
                    if (p.lastAt5704 == s.at && p.lastEnd5704 >= s.stored && trimAtFileEnd5705())
                        release5705(p); // port 5705: the file is read: its decoders go, and older whole files
                    size_t mem = p.scratch ? Src5704::kIn : 0u;
                    mem += p.disc5704.bytes() + p.blob5704[0].bytes() + p.blob5704[1].bytes() + p.runStart.capacity() * 8u + p.cacheBytes;
                    p.memCache.set(static_cast<int64_t>(mem));
                }
                else if (o < s.at + s.stored)
                {
                    const std::vector<uint8_t> *z = stream(p, s, readDisc, user, discArcOffset);
                    k = static_cast<size_t>(std::min<uint64_t>(n - done, s.at + s.stored - o));
                    if (z)
                        std::memcpy(dst + done, z->data() + (o - s.at), k);
                    else
                        std::memset(dst + done, 0, k);
                }
                else
                {
                    k = static_cast<size_t>(std::min<uint64_t>(n - done, next - o));
                    std::memset(dst + done, 0, k);
                }
            }
            done += k;
            o += k;
        }
        if (got)
            *got = done;
        return true;
    }

    bool fileStream(Pak &p, uint32_t entry, std::vector<uint8_t> &out, ReadDisc readDisc, void *user, uint64_t discArcOffset)
    {
        for (const Slot &s : p.slots)
            if (s.entry == entry)
            {
                const std::vector<uint8_t> *z = stream(p, s, readDisc, user, discArcOffset);
                if (!z)
                    return false;
                out = *z;
                return true;
            }
        return false;
    }
}
