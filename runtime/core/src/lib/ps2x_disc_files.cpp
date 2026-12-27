// sho-decomp-clean port 3101: the game's files read natively (NATIVE_RUNTIME_PLAN.md step 5), not by the IOP.
//
// The game reads its files (SH.ARC, IGC.ARC and the rest; not movies, not music) through RenderWare's buffered disc
// device on the EE (CdDeviceCreate 0x2742F8, CdStreamOpen 0x273A90, CdStreamRead 0x273C90, CdStreamSeek 0x274118,
// close 0x2747C0). Those call Sony's sceSifCallRpc (0x324BB8) on the "RTF" server, 0x525446, which is RenderWare's
// rtfssiop.irx running in the emulated IOP: it looks the file up in the disc's table of contents, reads its sectors
// with the IOP's sceCdRead, DMAs them to the EE and tells the EE with SIF command 4 when a read or seek is done
// (FileReleaseSlot274A80 0x274A80 then marks the file done and wakes whoever waits).
//
// Here those calls are answered by PC code at the point the game makes them (Kernel/Syscalls/RPC.cpp SifCallRpc):
//     3 open {path}               -> reply {handle, size in bytes, size in sectors}, handle -1 when not found
//     4 close {handle}
//     5 read {handle, sectors, ee}-> the sectors go straight into EE memory, then SIF command 4 as the IOP sends it
//     6 seek {handle, sector, how}-> the sector is set, then SIF command 4 (the IOP tells the EE about seeks too)
//     8 flags {handle, ...}       -> nothing to do (the IOP's own read-ahead and semaphore)
// The game's own code (recompiled or hand-written) is not touched: it sees the same replies and the same command 4
// as before, only sooner. Handles are given out like rtfssiop does (the first free one of the count the game asked
// for in command 1), so they match the EE's own file records, which command 4 relies on.
// Still sent to the IOP (a bridge until the sound step): 1 set up (its reply carries rtfssiop's table for RWA's music
// streams), 7 device type (reads the disc's TOC there), 9-13 (HDD, and freeing at shutdown).
//
// Where a file comes from, first found wins:
//   (port 3700: the old step 1, a disc_files\ mods folder whose loose files replaced the disc's, is gone. 11-25:
//    no mods load in the game until PS2Recomp is gone completely; the mod loader comes back then. PS2X_DISC_FILES and
//    disc_files= in sho_pc.ini do nothing now.)
//   (port 13300 / 13301: mod loading is back now PS2Recomp is gone: a file in an on mod's disc_files\ folder comes
//    first, top mod first (mods\<mod>\disc_files\<disc path>); 13302: single files inside SH.ARC from mods too.)
//   1. the disc image (.iso), through ps2_iso.cpp, SH.ARC with the PSP data ps2_iso.cpp put in (sound/SH_psp_v2.pak
//      since ports 3302 / 3304: the bug fixes, PSP sounds, characters, rooms, textures) (port 3301). The
//      hospital loading loop that made 3103 serve the disc's own SH.ARC was the paks' content: the tools stored the
//      changed members plain with a full size in their table entry, and the game inflates every member that has
//      one, so it read nothing (ReadHandlerItem looped). sound_port.py / geo_port.py now compress them; a pak still
//      made the old way (only PS2X_SOUND_ARC can name one since port 3304) is not used here (the disc's SH.ARC).
//      files_pak=0 in sho_pc.ini, or PS2X_FILES_PAK=0, serves the disc's own SH.ARC, as the IOP read it (3103).
//      The EE's own CD calls (sceCdSearchFile, streaming) are unchanged.
//   2. no image: the extracted disc folder the game was started from (folder mode)
//
// files=iop in sho_pc.ini, or PS2X_FILES=iop, leaves all of this off: the IOP reads the files as before (the reference).
// [files] lines in sho_run.log say what happens (each file the first time it's opened, and anything not found).

#include "native/ps2x_rec_12600.h" // port 12600
#include "ps2_runtime.h"
#include "runtime/ps2_iso.h"
#include "runtime/ps2_memory.h"
#include "native/ps2x_disc_9850.h" // port 9850
#include "native/ps2x_cpu_9980.h" // port 9980: file reads timed
#include "native/ps2x_mods_13300.h" // port 13300: the mod loader
#include "native/ps2x_modarc_13302.h" // port 13302: single files inside SH.ARC from mods

#include <algorithm>
#include <atomic>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <memory>
#include <mutex>
#include <set>
#include <string>
#include <system_error>
#include <vector>

std::string ps2xUserDir();                                                         // ps2_runtime.cpp (0112)
std::string ps2xIniGet(const std::filesystem::path &ini, const std::string &key); // ps2x_isopick.cpp (0134)
bool ps2xSndNative9500();                                                          // ps2x_snd_glue_9500.cpp (port 9500)
extern std::atomic<uint64_t> g_ps2xEeCdSectors;                                   // Kernel/Stubs/CD.cpp: FAST LOADING counts it
namespace ps2_stubs
{
    // Kernel/Stubs/SIF.cpp: runs the EE handler the game registered for a SIF command, as the IOP's would arrive
    bool dispatchSifCommand(uint8_t *rdram, PS2Runtime *runtime, uint32_t commandId, const void *packet, size_t packetSize) noexcept;
}

// port 13300: the mods in mods\ next to sho.exe (Linux: PS2X_HOME), read once, at the first file the game or our PC
// code asks for (ps2x_mods_13300.h). Every user of mod files (13301 disc files, 13302 archive files, 13303 HD files)
// calls this first.
void ps2xModsReady13300()
{
    static std::once_flag s_once;
    std::call_once(s_once, [] { ps2xMods13300Init(ps2xUserDir().c_str()); });
}

namespace
{
    namespace fs = std::filesystem;
    constexpr uint32_t kSector = 2048u;
    constexpr uint32_t kMaxHandles = 64u; // rtfssiop's table is as big as the game asks (the game asks for fewer)

    struct File
    {
        bool open = false;
        std::string discPath;   // as the disc names it, for the log
        // the source: a loose file, or a run of bytes of the disc image
        std::unique_ptr<std::ifstream> loose;
        uint64_t isoBase = 0;
        bool fromIso = false;
        uint64_t size = 0;      // bytes
        uint32_t sectors = 0;   // size rounded up
        uint32_t sector = 0;    // where the next read starts
        // port 13302: an archive (SH.ARC) with files from mods in it: its table changed, the mods' files past its end
        std::shared_ptr<void> modArc13302;
        uint64_t baseSize13302 = 0; // the archive's own size (size is the one with the mods' files)
    };

    struct State
    {
        std::once_flag once;
        bool on = false;
        bool pak = false;       // port 3103 / 3301: SH.ARC with the sound / PSP pak (unless files_pak=0), else the disc's own
        fs::path folder;        // folder mode: the extracted disc
        uint32_t device = 2;    // the last device type the game set (command 7): 2 = the disc
        uint32_t handles = 0;   // how many the game asked for (command 1); 0 until then
        std::mutex mutex;
        File files[kMaxHandles];
        std::set<std::string> logged;
        int notFoundLogged = 0;
        uint64_t opens = 0, reads = 0, bytes = 0;
    };

    State &state()
    {
        static State s;
        return s;
    }

    // port 13302: the archive's own bytes (the disc image's, the PSP data's in it, or a mod's whole copy), for 13302
    int readBase13302(void *user, unsigned long long off, void *dst, size_t n)
    {
        File &f = *static_cast<File *>(user);
        if (off + n > f.baseSize13302)
            return 0;
        if (f.fromIso)
        {
            size_t got = 0;
            return ps2IsoRead(f.isoBase + off, dst, n, &got) && got == n ? 1 : 0;
        }
        if (!f.loose)
            return 0;
        f.loose->clear();
        f.loose->seekg(static_cast<std::streamoff>(off));
        f.loose->read(static_cast<char *>(dst), static_cast<std::streamsize>(n));
        return static_cast<size_t>(f.loose->gcount()) == n ? 1 : 0;
    }

    std::string lower(std::string s)
    {
        for (char &c : s)
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        return s;
    }

    // the disc path's parts: "\DATA\X.BIN;1", "cdrom0:\data\x.bin" -> {"DATA", "X.BIN"}
    std::vector<std::string> discParts(std::string path)
    {
        if (const size_t colon = path.find(':'); colon != std::string::npos)
            path = path.substr(colon + 1u);
        if (const size_t semi = path.find(';'); semi != std::string::npos)
            path = path.substr(0, semi);
        std::vector<std::string> parts;
        std::string cur;
        for (char c : path)
        {
            if (c == '\\' || c == '/')
            {
                if (!cur.empty())
                    parts.push_back(cur);
                cur.clear();
            }
            else
                cur += c;
        }
        if (!cur.empty())
            parts.push_back(cur);
        return parts;
    }

    // a file under root at those parts, case not mattering; empty when there is none
    fs::path findLoose(const fs::path &root, const std::vector<std::string> &parts)
    {
        std::error_code ec;
        if (root.empty() || parts.empty() || !fs::is_directory(root, ec))
            return {};
        fs::path at = root;
        for (size_t i = 0; i < parts.size(); ++i)
        {
            if (parts[i] == "." || parts[i] == "..")
                return {};
            fs::path next = at / parts[i];
            if (!fs::exists(next, ec))
            {
                next.clear();
                const std::string want = lower(parts[i]);
                for (const auto &e : fs::directory_iterator(at, ec))
                    if (lower(e.path().filename().string()) == want)
                    {
                        next = e.path();
                        break;
                    }
                if (next.empty())
                    return {};
            }
            at = next;
        }
        return fs::is_regular_file(at, ec) ? at : fs::path{};
    }

    void setUp()
    {
        State &s = state();
        std::string how;
        if (const char *e = std::getenv("PS2X_FILES"); e && *e)
            how = lower(e);
        else
            how = lower(ps2xIniGet(fs::path(ps2xUserDir()) / "sho_pc.ini", "files"));
        s.on = how != "iop";
        if (!s.on)
        {
            std::fprintf(stderr, "[files] files=iop: the game's files are read by the IOP's rtfssiop, as before (port 3101)\n");
            return;
        }
        if (!ps2IsoEnabled())
            s.folder = PS2Runtime::getIoPaths().cdRoot;
        // port 3103 / 3301: the pak's SH.ARC unless files_pak=0 (3103 had it off unless files_pak=1)
        std::string pak;
        if (const char *e = std::getenv("PS2X_FILES_PAK"); e && *e)
            pak = e;
        else
            pak = ps2xIniGet(fs::path(ps2xUserDir()) / "sho_pc.ini", "files_pak");
        s.pak = pak.empty() || pak[0] != '0';
        Ps2IsoEntry disc;
        if (ps2IsoEnabled() && ps2IsoDiscArc(disc))
        {
            std::string first;
            const uint32_t plain = s.pak ? ps2IsoPakPlainMembers(first) : 0u;
            if (plain)
            {
                s.pak = false;
                std::fprintf(stderr, "[files] SH.ARC: the disc's own: the sound / PSP pak was made by the old tools (%u of its files, "
                                     "first %s, are stored in a way the game can't read: the hospital loading loop) (port 3301)\n", plain, first.c_str());
            }
            else if (s.pak)
                std::fprintf(stderr, "[files] SH.ARC: the sound / PSP pak's (%s; files_pak=0 serves the disc's own) (port 3301)\n",
                             ps2IsoSoundPak() == 2 ? (ps2IsoPspGeometry() ? "PSP sounds and PSP content" : "PSP sounds")
                             : ps2IsoSoundPak() == 1 ? (ps2IsoPspGeometry() ? "the sound fixes and PSP content" : "the sound fixes")
                             : ps2IsoSoundPak() == 3 ? "PS2X_SOUND_ARC" : "PSP content");
            else
                std::fprintf(stderr, "[files] SH.ARC: the disc's own, as the IOP read it, files_pak=0; the sound / PSP pak is not used "
                                     "for it (port 3301)\n");
        }
        ps2xModsReady13300(); // port 13300 (3700's "no mods folder" is over: mods load again, PS2Recomp is gone)
        std::fprintf(stderr, "[files] the game's files are read natively, not by the IOP (port 3101): %s%s; %d mod(s) (port 13300)\n",
                     ps2IsoEnabled() ? "from the disc image " : "from the folder ",
                     ps2IsoEnabled() ? ps2IsoImage().string().c_str() : s.folder.string().c_str(), ps2xMods13300Count());
    }

    bool on()
    {
        State &s = state();
        std::call_once(s.once, setUp);
        return s.on;
    }

    // port 9850: disc=iop in sho_pc.ini or PS2X_9850_OFF=1 keeps RTFSSIOP / CDVDSTM on the IOP
    bool off9850()
    {
        if (const char *e = std::getenv("PS2X_9850_OFF"); e && e[0] == '1')
            return true;
        return lower(ps2xIniGet(fs::path(ps2xUserDir()) / "sho_pc.ini", "disc")) == "iop";
    }

    uint32_t ld32(uint8_t *rdram, uint32_t addr)
    {
        uint32_t v = 0;
        if (const uint8_t *p = getConstMemPtr(rdram, addr))
            std::memcpy(&v, p, 4);
        return v;
    }

    void st32(uint8_t *rdram, uint32_t addr, uint32_t v)
    {
        if (uint8_t *p = getMemPtr(rdram, addr))
            std::memcpy(p, &v, 4);
    }

    std::string guestString(uint8_t *rdram, uint32_t addr, uint32_t max)
    {
        std::string out;
        for (uint32_t i = 0; i < max; ++i)
        {
            const uint8_t *p = getConstMemPtr(rdram, addr + i);
            if (!p || *p == 0)
                break;
            out += static_cast<char>(*p);
        }
        return out;
    }

    // SIF command 4 to the EE, as rtfssiop's RwFSEETransferNotifyCompletion sends it: word +0xC = file index (handle - 1)
    // in the low byte, the sectors left unsent (a read) or the file's sector (a seek) above it
    void notifyDone(uint8_t *rdram, PS2Runtime *runtime, uint32_t handle, uint32_t high)
    {
        uint32_t packet[4] = {0x10u, 0u, 4u, ((handle - 1u) & 0xFFu) | (high << 8)};
        if (!ps2_stubs::dispatchSifCommand(rdram, runtime, 4u, packet, sizeof packet))
            std::fprintf(stderr, "[files] the game has no handler for SIF command 4: file %u's reader may wait forever (port 3101)\n",
                         handle);
    }

    int32_t openFile(const std::string &rawPath)
    {
        ps2xRecEvent12600(PS2X_REC_OPEN, rawPath.c_str(), 0u, 0u); // port 12600 (nothing while the recorder is off)
        State &s = state();
        if (s.handles == 0u)
            s.handles = 16u; // command 1 not seen: rtfssiop's table would be there by now; any number works for the EE
        uint32_t slot = 0;
        while (slot < s.handles && slot < kMaxHandles && s.files[slot].open)
            ++slot;
        if (slot >= s.handles || slot >= kMaxHandles)
        {
            std::fprintf(stderr, "[files] no free file for %s (all %u open) (port 3101)\n", rawPath.c_str(), s.handles);
            return -1;
        }
        File &f = s.files[slot];
        f = File{};
        f.discPath = rawPath;
        const std::vector<std::string> parts = discParts(rawPath);
        const char *from = nullptr;
        // port 13301: a whole disc file from the top on mod that has it (mods\<mod>\disc_files\<disc path>), in place of
        // the disc's: served as a loose file, as the folder mode serves one. PS2X_13301_OFF=1: the disc's files only
        static const bool off13301 = [] { const char *e = std::getenv("PS2X_13301_OFF"); return e && *e == '1'; }();
        std::string fromMod13301;
        ps2xModsReady13300();
        if (!off13301 && ps2xMods13300Count() > 0 && !parts.empty())
        {
            std::string rel;
            for (const std::string &p : parts)
                rel += (rel.empty() ? "" : "/") + p;
            char found[1024];
            const int m = ps2xMods13300Find("disc_files", rel.c_str(), found, sizeof found);
            if (m >= 0)
            {
                const std::string u = found;
                const fs::path p(std::u8string(u.begin(), u.end()));
                f.loose = std::make_unique<std::ifstream>(p, std::ios::binary);
                std::error_code ec;
                f.size = fs::file_size(p, ec);
                if (*f.loose && !ec)
                {
                    fromMod13301 = std::string("mod ") + ps2xMods13300Id(m) + " (" + u + ")";
                    from = fromMod13301.c_str();
                    if (s.logged.find("mod13301|" + lower(rawPath)) == s.logged.end())
                    {
                        s.logged.insert("mod13301|" + lower(rawPath));
                        std::fprintf(stderr, "[mods] port 13301: %s from mod %s: %s (%llu bytes)\n", rawPath.c_str(), ps2xMods13300Id(m), u.c_str(),
                                     static_cast<unsigned long long>(f.size));
                    }
                }
                else
                {
                    f.loose.reset();
                    f.size = 0;
                }
            }
        }
        if (!from && ps2IsoEnabled())
        {
            Ps2IsoEntry entry;
            if (ps2IsoFind(rawPath, entry) && !entry.directory)
            {
                // port 3103 / 3301: the disc's own SH.ARC when files_pak=0 (or the pak is an old one)
                Ps2IsoEntry disc;
                if (!s.pak && !parts.empty() && lower(parts.back()) == "sh.arc" && ps2IsoDiscArc(disc))
                    entry = disc;
                f.fromIso = true;
                f.isoBase = static_cast<uint64_t>(entry.lbn) * kSector;
                f.size = entry.size;
                from = "the disc image";
            }
        }
        if (!from && !ps2IsoEnabled())
            if (const fs::path p = findLoose(s.folder, parts); !p.empty())
            {
                f.loose = std::make_unique<std::ifstream>(p, std::ios::binary);
                std::error_code ec;
                f.size = fs::file_size(p, ec);
                if (*f.loose && !ec)
                    from = "the disc folder";
                else
                    f.loose.reset();
            }
        if (!from)
        {
            if (s.notFoundLogged++ < 50)
                std::fprintf(stderr, "[files] not found: %s (the game gets -1, as from the disc) (port 3101)\n", rawPath.c_str());
            return -1;
        }
        // port 13302: an archive (.ARC): single files inside it from mods (mods\<mod>\disc_files\SH.ARC\<name>);
        // PS2X_13302_LIST=1 also writes its file names to mods\<archive>_names.txt (once a run)
        if (!parts.empty() && parts.back().size() > 4u && lower(parts.back()).compare(parts.back().size() - 4u, 4u, ".arc") == 0)
        {
            static const bool list13302 = [] { const char *e = std::getenv("PS2X_13302_LIST"); return e && *e == '1'; }();
            std::string listPath;
            std::error_code ec;
            if (list13302 && fs::is_directory(fs::path(ps2xUserDir()) / "mods", ec) && s.logged.insert("list13302|" + lower(parts.back())).second)
                listPath = (fs::path(ps2xUserDir()) / "mods" / (parts.back() + "_names.txt")).string();
            f.baseSize13302 = f.size;
            unsigned long long newSize = f.size;
            if (void *arc = ps2xModArc13302Build(parts.back().c_str(), f.size, readBase13302, &f, listPath.empty() ? nullptr : listPath.c_str(), &newSize))
            {
                f.modArc13302 = std::shared_ptr<void>(arc, ps2xModArc13302Free);
                f.size = newSize;
            }
        }
        f.open = true;
        f.sectors = static_cast<uint32_t>((f.size + kSector - 1u) / kSector);
        ++s.opens;
        if (s.logged.insert(lower(rawPath)).second && s.logged.size() <= 200u)
            std::fprintf(stderr, "[files] open %s: %llu bytes from %s (handle %u) (port 3101)\n", rawPath.c_str(),
                         static_cast<unsigned long long>(f.size), from, slot + 1u);
        return static_cast<int32_t>(slot + 1u);
    }

    File *fileFor(uint32_t handle)
    {
        State &s = state();
        if (handle == 0u || handle > kMaxHandles || !s.files[handle - 1u].open)
            return nullptr;
        return &s.files[handle - 1u];
    }

    // count sectors of the file from its current sector into dest (zeros past its end, as a loose file has no
    // disc data after it); the image is read in whole sectors like the disc
    bool readSectors(File &f, uint8_t *dest, uint32_t count)
    {
        const uint64_t start = static_cast<uint64_t>(f.sector) * kSector;
        const uint64_t want = static_cast<uint64_t>(count) * kSector;
        if (f.modArc13302) // port 13302: the archive with the mods' files (zeros past its end)
            return ps2xModArc13302Read(f.modArc13302.get(), start, dest, static_cast<size_t>(want), readBase13302, &f) != 0;
        if (f.fromIso)
        {
            size_t got = 0;
            const bool ok = ps2IsoRead(f.isoBase + start, dest, static_cast<size_t>(want), &got);
            if (got < want)
                std::memset(dest + got, 0, static_cast<size_t>(want - got));
            return ok || got != 0u;
        }
        std::memset(dest, 0, static_cast<size_t>(want));
        if (!f.loose || start >= f.size)
            return true;
        const uint64_t have = std::min<uint64_t>(want, f.size - start);
        f.loose->clear();
        f.loose->seekg(static_cast<std::streamoff>(start));
        f.loose->read(reinterpret_cast<char *>(dest), static_cast<std::streamsize>(have));
        return static_cast<uint64_t>(f.loose->gcount()) == have;
    }
}

// port 9850 (12-17: disc reading fully native): true when the game's files are native (3101), the sound is
// native (9500, the only user of RTFSSIOP / CDVDSTM on the IOP) and PS2X_9850_OFF / disc=iop are not set. Then
// RPC.cpp does not load RTFSSIOP.IRX / CDVDSTM.IRX, binds the RTF server without them and drops the EE's stop
// command, and the calls below that 3101 still sent on are answered here (native/ps2x_disc_9850.c).
bool ps2xDiscNative9850()
{
    static const bool s_on = [] { return ps2xDisc9850Setup(on() ? 1 : 0, ps2xSndNative9500() ? 1 : 0, off9850() ? 1 : 0) != 0; }();
    return s_on;
}

// sho-decomp-clean port 3101: Kernel/Syscalls/RPC.cpp SifCallRpc asks this first for every call on the RTF server
// (sid 0x525446). true: answered here (the reply is written), the call is done and the IOP never sees it. false:
// send it on to the IOP as before.
bool ps2xDiscFilesRpc(uint8_t *rdram, PS2Runtime *runtime, uint32_t function, uint32_t send, uint32_t sendSize,
                      uint32_t reply, uint32_t replySize)
{
    if (!rdram || !on())
        return false;
    const bool native9850 = ps2xDiscNative9850();
    State &s = state();
    std::lock_guard<std::mutex> lock(s.mutex);
    // port 9850: the calls 3101 sent on are answered here instead (no RTFSSIOP on the IOP to send them to)
    auto answer9850 = [&]() -> bool {
        uint32_t out[8] = {};
        uint32_t words = 0;
        if (!ps2xDisc9850Answer(function, sendSize >= 4u ? ld32(rdram, send) : 0u, out, &words))
            return false;
        for (uint32_t i = 0; i < words && reply && (i + 1u) * 4u <= replySize; ++i)
            st32(rdram, reply + i * 4u, out[i]);
        return true;
    };
    // 3101: a file of another device (not the disc) went to the IOP; with 9850 there is no IOP module: native
    const bool toIop = s.device != 2u && !native9850;
    switch (function)
    {
    case 1: // set up {count, ...}: the IOP makes its table of count files; noted, then sent on (9850: answered)
        s.handles = std::min(ld32(rdram, send), kMaxHandles);
        return native9850 && answer9850();
    case 7: // device type: noted, then sent on (rtfssiop reads the TOC for RWA's streams) (9850: answered)
    {
        const uint32_t was = s.device;
        s.device = ld32(rdram, send);
        if (s.device != 2u && s.device != was && !native9850)
            std::fprintf(stderr, "[files] the game set device %u (not the disc): those files go to the IOP (port 3101)\n", s.device);
        return native9850 && answer9850();
    }
    case 3:
    {
        if (toIop)
            return false;
        // the path as rtfssiop gets it: only the bytes sent (the game sends 0x40)
        const std::string path = guestString(rdram, send, std::max<uint32_t>(1u, std::min<uint32_t>(sendSize, 0x100u)));
        const int32_t handle = openFile(path);
        if (reply && replySize >= 12u)
        {
            const File *f = handle > 0 ? fileFor(static_cast<uint32_t>(handle)) : nullptr;
            st32(rdram, reply, static_cast<uint32_t>(handle));
            st32(rdram, reply + 4u, f ? static_cast<uint32_t>(f->size) : 0u);
            st32(rdram, reply + 8u, f ? f->sectors : 0u);
        }
        return true;
    }
    case 4:
    {
        const uint32_t handle = ld32(rdram, send);
        if (File *f = fileFor(handle))
        {
            *f = File{};
            return true;
        }
        return !toIop;
    }
    case 5:
    {
        const uint32_t handle = ld32(rdram, send), sectors = ld32(rdram, send + 4u), ee = ld32(rdram, send + 8u);
        File *f = fileFor(handle);
        if (!f)
            return !toIop;
        const uint32_t left = f->sector < f->sectors ? f->sectors - f->sector : 0u;
        const uint32_t count = std::min(sectors, left);
        const uint32_t bytes = count * kSector;
        uint8_t *first = bytes ? getMemPtr(rdram, ee) : nullptr;
        uint8_t *last = bytes ? getMemPtr(rdram, ee + bytes - 1u) : nullptr;
        if (bytes && (!first || !last || static_cast<uint32_t>(last - first) != bytes - 1u))
        {
            // not one run of EE memory (crosses the end of RAM): through a buffer, byte by byte
            std::vector<uint8_t> buffer(bytes);
            Ps2xCpuScope9980 cpu9980(PS2X_9980_G_FILES); // port 9980
            readSectors(*f, buffer.data(), count);
            for (uint32_t i = 0; i < bytes; ++i)
                if (uint8_t *p = getMemPtr(rdram, ee + i))
                    *p = buffer[i];
        }
        else if (bytes)
        {
            Ps2xCpuScope9980 cpu9980(PS2X_9980_G_FILES); // port 9980
            if (!readSectors(*f, first, count))
                std::fprintf(stderr, "[files] read error: %s, sector %u (port 3101)\n", f->discPath.c_str(), f->sector);
            ps2TraceGuestRangeWrite(rdram, ee, bytes, "native file read (port 3101)", nullptr);
            ps2NoteHostWrite(ee, bytes, first, "native file read (port 3101)");
        }
        f->sector += count;
        ++s.reads;
        s.bytes += bytes;
        g_ps2xEeCdSectors.fetch_add(count, std::memory_order_relaxed);
        notifyDone(rdram, runtime, handle, sectors - count);
        return true;
    }
    case 6:
    {
        const uint32_t handle = ld32(rdram, send), whence = ld32(rdram, send + 8u);
        const int32_t offset = static_cast<int32_t>(ld32(rdram, send + 4u));
        File *f = fileFor(handle);
        if (!f)
            return !toIop;
        int64_t target = 0; // rtfssiop's RwFSSeekEE: 0 from the start, 1 from here, 2 back from the end, else 0
        if (whence == 0u)
            target = offset;
        else if (whence == 1u)
            target = static_cast<int64_t>(f->sector) + offset;
        else if (whence == 2u)
            target = static_cast<int64_t>(f->sectors) - offset;
        f->sector = static_cast<uint32_t>(std::clamp<int64_t>(target, 0, f->sectors)); // RwFSSeekFile's clamp
        if (reply && replySize >= 4u)
            st32(rdram, reply, 1u);
        notifyDone(rdram, runtime, handle, f->sector);
        return true;
    }
    case 8: // read-ahead / async flags: the IOP's own business; a native file needs neither
        return fileFor(ld32(rdram, send)) != nullptr || !toIop;
    case 13: // shutdown: the native files are closed; the IOP frees its table as before
        for (File &f : s.files)
            f = File{};
        std::fprintf(stderr, "[files] closed: %llu opens, %llu reads, %.1f MB read natively (port 3101)\n",
                     static_cast<unsigned long long>(s.opens), static_cast<unsigned long long>(s.reads),
                     static_cast<double>(s.bytes) / 1048576.0);
        return native9850 && answer9850();
    default: // 9-12 (HDD): the IOP's (9850: answered with 0s)
        return native9850 && answer9850();
    }
}
