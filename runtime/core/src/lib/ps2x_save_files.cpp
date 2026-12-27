// sho-decomp-clean port 2400: saves as files on disk (1.sav, 2.sav, ...) in place of the emulated memory card.
//
// The game saves through Sony's libmc2 on the EE. Its server thread (0x2F1888) takes one request at a time and runs
// one of these file system functions, which then reach the card through SIF RPC, MC2_D/DBCMAN/SIO2D/SIO2MAN on the IOP
// and the SIO2 + 8 MB card image of port 1003:
//     2 check 0x2F2BC0   3 format 0x2F2F58   4 erase 0x2F3888   5 read 0x2F50B0   6 write 0x2F52B8
//     7 / 11 create a file / folder 0x2F4B20   8 remove 0x2F5898   9 rename 0x2F6298   10 list 0x2F5BF0
//     12 change folder 0x2F5AC8
// This puts native versions of those 10 in the function table. They answer exactly as the card's do (the same
// results, error codes, listing rows), but keep the card's folders in memory and in files:
//     <saves folder>/N.sav   the folder BASLUS-21731N (save slot N) with all its files (the save, icon.sys, save.ico)
//     <saves folder>/<name>.sav   any other folder; root.sav: files outside a folder (the game makes none)
// so the game's own save code (decomp, untouched) sees a formatted card with plenty of room, and nothing on the IOP
// or the card image is used for saving. Slot numbers are not limited to 10 (for a longer save list later).
//
// N.sav (little-endian):
//     "SH0SAVE1", u32 version 1, u32 file count,
//     the folder: u16 mode, u16 0, created[8], modified[8], name[32],
//     each file in the folder's order: name[32], u16 mode, u16 0, created[8], modified[8], u32 size, the bytes.
// Times are the card's sceMcStDateTime (unused, sec, min, hour, day, month, u16 year).
//
// The saves folder: PS2X_SAVE_DIR, else PS2X_MC_ROOT (gamedata\saves when sho.exe starts on its own), else
// gamedata/saves next to sho_pc.ini. The first time it has no .sav file and no imported_from_card.txt, the saves on
// the card image (PS2X_MEMCARD, gamedata\saves\Mcd001.ps2) are copied into .sav files; the image is only read.
// A removed folder's file is kept as N.sav.bak.
//
// saves=card in sho_pc.ini (or PS2X_SAVES=card) leaves all of this off: the emulated card as before (the reference).
// [saves] lines in sho_run.log say what happens.

#include <atomic> // port 11021
#include "ps2_runtime.h"
#include "runtime/ps2_memory.h"
#include "native/ps2x_savebak_12500.h" // port 12500: SAVE BACKUPS (plain C setting)

#include <algorithm>
#include <cctype>
#include <chrono> // port 12500
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <map>
#include <string>
#include <system_error>
#include <vector>

std::string ps2xUserDir();                                                         // ps2_runtime.cpp (0112)
std::string ps2xIniGet(const std::filesystem::path &ini, const std::string &key); // ps2x_isopick.cpp (0134)
bool ps2xLibrwPreconvertWait7606(); // ps2x_librw_bridge.cpp (port 7606)
void ps2xWarmWait7608(); // gfx/ps2x_gfx_ogl.cpp (port 7608)
// port 9318 (12-19 with 9317: "Still skipping"; the first loading screen is "the first full picture that shows
// up", the red stained wall, before the save check): 7608's wait was in mcCheck below, but that runs on libmc2's
// server thread (0x2F1888), so the game's own thread went on, started the save check step and drew the save check
// screen while the card answer was held back: the loading screen was up about 1 s and the building happened on the save
// check screen (Ally runs 85 / 86). The boot step list at 0x338500 (from the disc: 0 language, 1 save check (kind 3),
// 2 aspect, 3 "Logo" movie, 4 end) starts the save check with RestartState13_1521C0 (0x1521C0) on the game's thread
// (RunSteps_1515F8 / CheckState_151C28). Its first call now waits first (7606's pre-convert, then 7608's shaders), so
// the game stays on its loading screen with 9312's bar while they build; mcCheck's wait then finds nothing left.
// PS2X_9318_OFF=1: as before (the wait in mcCheck only)
// port 11021 (test runs 013-015, 12-23: every spot logged one "[hang] no frame for 5-10 s" at boot, its call chain
// ending in 0x1521C0 = this wait): set while the game is held here on purpose, so the hang watchdog (ps2_runtime.cpp)
// doesn't count it as a hang. PS2X_11021_OFF=1: counted as before
std::atomic<int> g_ps2xBootHold11021{0};
namespace
{
    PS2Runtime::GameFunction g_saveCheckStart9318 = nullptr;
    void saveCheckStart9318(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        static bool s_held = false;
        if (!s_held)
        {
            s_held = true;
            std::fprintf(stderr, "[saves] port 9318: the game waits on its loading screen, before the save check starts\n");
            g_ps2xBootHold11021.store(1, std::memory_order_relaxed); // (port 11021)
            const char *e = std::getenv("PS2X_7606_WAIT_OFF");
            if (!(e && *e == '1'))
                ps2xLibrwPreconvertWait7606();
            ps2xWarmWait7608();
            g_ps2xBootHold11021.store(0, std::memory_order_relaxed);
        }
        g_saveCheckStart9318(rdram, ctx, rt);
    }
}

namespace
{
    namespace fs = std::filesystem;

    // the card's answers (libmc2 error codes)
    constexpr uint32_t kOk = 0u;
    constexpr uint32_t kNotFound = 0x81010002u;
    constexpr uint32_t kNoAccess = 0x8101000Du;
    constexpr uint32_t kExists = 0x81010011u;
    constexpr uint32_t kNotFolder = 0x81010014u;
    constexpr uint32_t kBadArgument = 0x81010016u;
    constexpr uint32_t kFolderNotEmpty = 0x8101005Au;
    constexpr uint32_t kNameTooLong = 0x8101005Bu;
    constexpr uint32_t kNewCard = 0x81019003u;
    constexpr uint32_t kTooDeep = 0x81019004u;

    constexpr uint16_t kModeFile = 0x8417u;   // what libmc2 makes a file with
    constexpr uint16_t kModeFolder = 0x8427u; // and a folder
    constexpr uint16_t kModeWritten = 0x0080u;
    constexpr uint32_t kFreeClusters = 7900u; // 1 KB each: an empty 8 MB card has about 8000
    constexpr const char *kSlotPrefix = "BASLUS-21731";

    struct File
    {
        std::string name;
        uint16_t mode = kModeFile;
        uint8_t created[8] = {};
        uint8_t modified[8] = {};
        std::vector<uint8_t> data;
    };

    struct Folder
    {
        std::string name; // "" = the root's own files
        uint16_t mode = kModeFolder;
        uint8_t created[8] = {};
        uint8_t modified[8] = {};
        std::vector<File> files;
        uint64_t order = 0; // when it was made (listing order)
    };

    struct State
    {
        bool loaded = false;
        bool newCard = true; // the first check answers "a new card", as the card does once after it is put in
        fs::path dir;
        std::map<std::string, Folder> folders; // by name; "" holds files outside a folder
        std::vector<std::string> cwd;          // the current folder (empty = "/")
        uint64_t nextOrder = 1;
    };

    State &state()
    {
        static State s;
        return s;
    }

    void log(const std::string &text)
    {
        std::fprintf(stderr, "[saves] %s\n", text.c_str());
        std::fflush(stderr);
    }

    // --- guest memory and registers ---
    uint32_t reg(const R5900Context *ctx, int n)
    {
        uint32_t v;
        std::memcpy(&v, &ctx->r[n], 4);
        return v;
    }
    uint32_t arg(const R5900Context *ctx, int i) { return reg(ctx, 4 + i); }
    void retU32(R5900Context *ctx, uint32_t v0)
    {
        const int64_t v = static_cast<int32_t>(v0);
        std::memcpy(&ctx->r[2], &v, 8);
        ctx->pc = reg(ctx, 31);
    }
    std::string guestString(uint8_t *rdram, uint32_t addr, size_t max = 0x100)
    {
        std::string s;
        for (size_t i = 0; i < max; ++i)
        {
            const uint8_t *p = getMemPtr(rdram, addr + static_cast<uint32_t>(i));
            if (!p || !*p)
                break;
            s += static_cast<char>(*p);
        }
        return s;
    }
    void guestWrite(uint8_t *rdram, uint32_t addr, const void *src, size_t n)
    {
        const auto *b = static_cast<const uint8_t *>(src);
        for (size_t i = 0; i < n; ++i)
            if (uint8_t *p = getMemPtr(rdram, addr + static_cast<uint32_t>(i)))
                *p = b[i];
    }
    void guestRead(uint8_t *rdram, uint32_t addr, void *dst, size_t n)
    {
        auto *b = static_cast<uint8_t *>(dst);
        for (size_t i = 0; i < n; ++i)
        {
            const uint8_t *p = getMemPtr(rdram, addr + static_cast<uint32_t>(i));
            b[i] = p ? *p : 0u;
        }
    }
    void guestPut32(uint8_t *rdram, uint32_t addr, uint32_t v) { guestWrite(rdram, addr, &v, 4); }
    void guestPut16(uint8_t *rdram, uint32_t addr, uint16_t v) { guestWrite(rdram, addr, &v, 2); }

    void now(uint8_t out[8])
    {
        const std::time_t t = std::time(nullptr);
        std::tm tm{};
#if defined(_WIN32)
        localtime_s(&tm, &t);
#else
        localtime_r(&t, &tm);
#endif
        out[0] = 0;
        out[1] = static_cast<uint8_t>(tm.tm_sec);
        out[2] = static_cast<uint8_t>(tm.tm_min);
        out[3] = static_cast<uint8_t>(tm.tm_hour);
        out[4] = static_cast<uint8_t>(tm.tm_mday);
        out[5] = static_cast<uint8_t>(tm.tm_mon + 1);
        const uint16_t year = static_cast<uint16_t>(tm.tm_year + 1900);
        std::memcpy(out + 6, &year, 2);
    }

    // --- the host files ---
    // the folder BASLUS-21731N is N.sav; anything else <name>.sav (letters, digits, - and _ kept); the root's files root.sav
    std::string hostName(const std::string &folder)
    {
        if (folder.empty())
            return "root.sav";
        const size_t plen = std::strlen(kSlotPrefix);
        if (folder.size() > plen && folder.compare(0, plen, kSlotPrefix) == 0 &&
            std::all_of(folder.begin() + static_cast<long>(plen), folder.end(), [](char c) { return c >= '0' && c <= '9'; }))
            return folder.substr(plen) + ".sav";
        std::string s;
        for (char c : folder)
            s += (std::isalnum(static_cast<unsigned char>(c)) || c == '-' || c == '_') ? c : '_';
        return s + ".sav";
    }

    void put32(std::vector<uint8_t> &out, uint32_t v)
    {
        for (int i = 0; i < 4; ++i)
            out.push_back(static_cast<uint8_t>(v >> (8 * i)));
    }
    void put16(std::vector<uint8_t> &out, uint16_t v)
    {
        out.push_back(static_cast<uint8_t>(v));
        out.push_back(static_cast<uint8_t>(v >> 8));
    }
    void putName(std::vector<uint8_t> &out, const std::string &name)
    {
        char b[32] = {};
        std::memcpy(b, name.data(), std::min<size_t>(name.size(), 31));
        out.insert(out.end(), b, b + 32);
    }

    bool writeFileAtomic(const fs::path &path, const std::vector<uint8_t> &bytes)
    {
        const fs::path tmp = path.string() + ".tmp";
        {
            std::ofstream out(tmp, std::ios::binary | std::ios::trunc);
            if (!out)
                return false;
            out.write(reinterpret_cast<const char *>(bytes.data()), static_cast<std::streamsize>(bytes.size()));
            if (!out)
                return false;
        }
        std::error_code ec;
        fs::rename(tmp, path, ec);
        if (ec)
        {
            fs::remove(path, ec);
            fs::rename(tmp, path, ec);
        }
        return !ec;
    }

    // port 12500 (12-24: "save backups"): SAVE BACKUPS. Before a save file is written over, the one there now
    // is copied to <saves>\backups\<name>_1.sav, the older copies moved down one (_2 .. _<keep>), the oldest past
    // <keep> dropped. A save writes its file several times in a row (the save, its icon.sys, its icon): only the
    // first write in 60 s keeps a copy, so the copy is the save as it was before this save. root.sav, a new file and
    // OFF keep nothing. Copies, never moves: the save itself is written as before.
    void backupBefore12500(const fs::path &path)
    {
        const int keep = ps2xSaveBak12500Keep();
        std::error_code ec;
        if (keep <= 0 || path.filename() == "root.sav" || !fs::is_regular_file(path, ec))
            return;
        const fs::path dir = path.parent_path() / "backups";
        const std::string stem = path.stem().string();
        auto nth = [&](int i) { return dir / (stem + "_" + std::to_string(i) + ".sav"); };
        const fs::path first = nth(1);
        if (fs::exists(first, ec))
        {
            const auto age = fs::file_time_type::clock::now() - fs::last_write_time(first, ec);
            if (!ec && age < std::chrono::seconds(60) && age > -std::chrono::seconds(60))
                return; // the same save's next file: its backup is already kept
        }
        fs::create_directories(dir, ec);
        fs::remove(nth(keep), ec); // the oldest kept one goes (only the count asked for is ever moved)
        for (int i = keep - 1; i >= 1; --i)
            if (fs::exists(nth(i), ec))
                fs::rename(nth(i), nth(i + 1), ec);
        ec.clear();
        fs::copy_file(path, first, fs::copy_options::overwrite_existing, ec);
        if (!ec)
            fs::last_write_time(first, fs::file_time_type::clock::now(), ec); // (the copy's age = when it was kept)
        log(std::string("port 12500: ") + (ec ? "could not keep a backup of " + path.filename().string() + " (" + ec.message() + ")"
                                                : "kept " + path.filename().string() + " as backups\\" + first.filename().string() +
                                                      " (" + std::to_string(keep) + " copies kept)"));
    }

    void saveFolder(const Folder &f)
    {
        std::vector<uint8_t> out;
        const char magic[8] = {'S', 'H', '0', 'S', 'A', 'V', 'E', '1'};
        out.insert(out.end(), magic, magic + 8);
        put32(out, 1u);
        put32(out, static_cast<uint32_t>(f.files.size()));
        put16(out, f.mode);
        put16(out, 0);
        out.insert(out.end(), f.created, f.created + 8);
        out.insert(out.end(), f.modified, f.modified + 8);
        putName(out, f.name);
        for (const File &file : f.files)
        {
            putName(out, file.name);
            put16(out, file.mode);
            put16(out, 0);
            out.insert(out.end(), file.created, file.created + 8);
            out.insert(out.end(), file.modified, file.modified + 8);
            put32(out, static_cast<uint32_t>(file.data.size()));
            out.insert(out.end(), file.data.begin(), file.data.end());
        }
        const fs::path path = state().dir / hostName(f.name);
        backupBefore12500(path); // port 12500: the copy there now kept first (SAVE BACKUPS)
        if (writeFileAtomic(path, out))
            log("wrote " + path.filename().string() + " (" + (f.name.empty() ? "/" : f.name) + ", " +
                std::to_string(f.files.size()) + " files, " + std::to_string(out.size()) + " bytes)");
        else
            log("could not write " + path.string() + ": the save is kept until the game closes");
    }

    void dropFolderFile(const Folder &f)
    {
        const fs::path path = state().dir / hostName(f.name);
        std::error_code ec;
        if (!fs::exists(path, ec))
            return;
        const fs::path bak = path.string() + ".bak";
        fs::remove(bak, ec);
        fs::rename(path, bak, ec);
        log("removed " + f.name + ": " + path.filename().string() + " kept as " + bak.filename().string());
    }

    bool parseSav(const std::vector<uint8_t> &b, const std::string &fileName, Folder &out)
    {
        size_t at = 0;
        auto need = [&](size_t n) { return at + n <= b.size(); };
        auto get32 = [&]() { uint32_t v; std::memcpy(&v, &b[at], 4); at += 4; return v; };
        auto get16 = [&]() { uint16_t v; std::memcpy(&v, &b[at], 2); at += 2; return v; };
        auto getName = [&]() { std::string s(reinterpret_cast<const char *>(&b[at]), 32); at += 32; return s.substr(0, s.find('\0')); };
        if (!need(16) || std::memcmp(b.data(), "SH0SAVE1", 8) != 0)
            return false;
        at = 8;
        if (get32() != 1u)
            return false;
        const uint32_t count = get32();
        if (!need(4 + 16 + 32))
            return false;
        out.mode = get16();
        get16();
        std::memcpy(out.created, &b[at], 8);
        std::memcpy(out.modified, &b[at + 8], 8);
        at += 16;
        out.name = getName();
        // N.sav is the folder BASLUS-21731N whatever name it holds, so a renamed or copied file is that slot
        const std::string stem = fs::path(fileName).stem().string();
        if (!stem.empty() && stem.size() <= 9 && std::all_of(stem.begin(), stem.end(), [](char c) { return c >= '0' && c <= '9'; }))
            out.name = kSlotPrefix + std::to_string(std::stoul(stem));
        else if (stem == "root")
            out.name.clear();
        for (uint32_t i = 0; i < count; ++i)
        {
            if (!need(32 + 4 + 16 + 4))
                return false;
            File f;
            f.name = getName();
            f.mode = get16();
            get16();
            std::memcpy(f.created, &b[at], 8);
            std::memcpy(f.modified, &b[at + 8], 8);
            at += 16;
            const uint32_t size = get32();
            if (!need(size))
                return false;
            f.data.assign(b.begin() + static_cast<long>(at), b.begin() + static_cast<long>(at + size));
            at += size;
            out.files.push_back(std::move(f));
        }
        return true;
    }

    // --- the card image (port 1003's Mcd001.ps2, PCSX2's layout): its folders, read once to import them ---
    std::vector<Folder> readCardImage(const fs::path &path)
    {
        std::vector<Folder> found;
        std::ifstream in(path, std::ios::binary);
        if (!in)
            return found;
        std::vector<uint8_t> img((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
        constexpr size_t kRaw = 528, kPage = 512;
        if (img.size() < kRaw * 16 || std::memcmp(img.data(), "Sony PS2 Memory Card Format ", 28) != 0)
        {
            log(path.filename().string() + " is not a formatted PS2 memory card image: nothing to import");
            return found;
        }
        auto rd32 = [&](size_t off) { uint32_t v = 0; if (off + 4 <= img.size()) std::memcpy(&v, &img[off], 4); return v; };
        auto rd16 = [&](size_t off) { uint16_t v = 0; if (off + 2 <= img.size()) std::memcpy(&v, &img[off], 2); return v; };
        const uint32_t pagesPerCluster = rd16(0x2A), allocOffset = rd32(0x34), root = rd32(0x3C), ifc = rd32(0x50);
        if (pagesPerCluster != 2)
            return found;
        // a cluster's 1 KB (its two pages, without their ECC)
        auto cluster = [&](uint32_t c, std::vector<uint8_t> &out) {
            out.assign(1024, 0xFF);
            for (uint32_t p = 0; p < 2; ++p)
            {
                const size_t off = (static_cast<size_t>(c) * 2 + p) * kRaw;
                if (off + kPage <= img.size())
                    std::memcpy(&out[p * kPage], &img[off], kPage);
            }
        };
        std::vector<uint8_t> indirect, fatc;
        cluster(ifc, indirect);
        auto fat = [&](uint32_t n) {
            uint32_t fc;
            std::memcpy(&fc, &indirect[(n / 256) * 4 % 1024], 4);
            cluster(fc, fatc);
            uint32_t e;
            std::memcpy(&e, &fatc[(n % 256) * 4], 4);
            return e;
        };
        auto readChain = [&](uint32_t first, size_t length) {
            std::vector<uint8_t> out, c;
            uint32_t at = first;
            for (int guard = 0; guard < 9000 && out.size() < length; ++guard)
            {
                cluster(at + allocOffset, c);
                out.insert(out.end(), c.begin(), c.end());
                const uint32_t e = fat(at);
                if ((e & 0x80000000u) == 0 || (e & 0x7FFFFFFFu) == 0x7FFFFFFFu)
                    break;
                at = e & 0x7FFFFFFFu;
            }
            out.resize(std::min(out.size(), length));
            return out;
        };
        struct Entry
        {
            uint16_t mode;
            uint32_t length, first;
            uint8_t created[8], modified[8];
            std::string name;
        };
        auto entries = [&](uint32_t first, uint32_t count) {
            std::vector<Entry> list;
            const std::vector<uint8_t> raw = readChain(first, static_cast<size_t>(count) * 512);
            for (size_t i = 0; i + 512 <= raw.size(); i += 512)
            {
                Entry e{};
                std::memcpy(&e.mode, &raw[i], 2);
                std::memcpy(&e.length, &raw[i + 4], 4);
                std::memcpy(e.created, &raw[i + 8], 8);
                std::memcpy(&e.first, &raw[i + 0x10], 4);
                std::memcpy(e.modified, &raw[i + 0x18], 8);
                const char *n = reinterpret_cast<const char *>(&raw[i + 0x40]);
                e.name.assign(n, strnlen(n, 32));
                if ((e.mode & 0x8000) && e.name != "." && e.name != "..")
                    list.push_back(e);
            }
            return list;
        };
        std::vector<uint8_t> rootCluster;
        cluster(root + allocOffset, rootCluster);
        uint32_t rootCount;
        std::memcpy(&rootCount, &rootCluster[4], 4);
        for (const Entry &d : entries(root, rootCount))
        {
            if (!(d.mode & 0x20))
                continue; // a file in the root: the game makes none
            Folder f;
            f.name = d.name;
            f.mode = d.mode;
            std::memcpy(f.created, d.created, 8);
            std::memcpy(f.modified, d.modified, 8);
            for (const Entry &e : entries(d.first, d.length))
            {
                if (!(e.mode & 0x10))
                    continue;
                File file;
                file.name = e.name;
                file.mode = e.mode;
                std::memcpy(file.created, e.created, 8);
                std::memcpy(file.modified, e.modified, 8);
                file.data = readChain(e.first, e.length);
                f.files.push_back(std::move(file));
            }
            found.push_back(std::move(f));
        }
        return found;
    }

    fs::path savesDir()
    {
        for (const char *name : {"PS2X_SAVE_DIR", "PS2X_MC_ROOT"})
            if (const char *e = std::getenv(name); e && *e)
                return fs::path(e);
        return fs::path(ps2xUserDir()) / "gamedata" / "saves";
    }

    void load()
    {
        State &s = state();
        if (s.loaded)
            return;
        s.loaded = true;
        s.dir = savesDir();
        std::error_code ec;
        fs::create_directories(s.dir, ec);
        std::vector<fs::path> savs;
        for (const auto &it : fs::directory_iterator(s.dir, ec))
            if (it.is_regular_file(ec) && it.path().extension() == ".sav")
                savs.push_back(it.path());
        // first time: the saves on the emulated card become .sav files
        const fs::path marker = s.dir / "imported_from_card.txt";
        if (savs.empty() && !fs::exists(marker, ec))
        {
            const char *e = std::getenv("PS2X_MEMCARD");
            const fs::path card = (e && *e) ? fs::path(e) : s.dir / "Mcd001.ps2";
            if (fs::exists(card, ec))
            {
                const std::vector<Folder> folders = readCardImage(card);
                std::string list;
                for (const Folder &f : folders)
                {
                    saveFolder(f);
                    savs.push_back(s.dir / hostName(f.name));
                    list += (list.empty() ? "" : ", ") + hostName(f.name);
                }
                log("imported " + std::to_string(folders.size()) + " saves from " + card.string() +
                    (list.empty() ? std::string() : " (" + list + ")") + "; the card image is not changed");
                std::ofstream(marker) << "The saves on " << card.string() << " were copied into .sav files here ("
                                      << folders.size() << " saves). The card image was not changed.\n"
                                      << "Delete this file to copy them again the next time no .sav file is here.\n";
            }
        }
        std::sort(savs.begin(), savs.end(), [](const fs::path &a, const fs::path &b) {
            const std::string x = a.stem().string(), y = b.stem().string();
            const auto number = [](const std::string &t) {
                return !t.empty() && t.size() <= 9 && std::all_of(t.begin(), t.end(), [](char c) { return c >= '0' && c <= '9'; });
            };
            const bool nx = number(x), ny = number(y);
            if (nx && ny)
                return std::stoul(x) < std::stoul(y);
            if (nx != ny)
                return nx;
            return x < y;
        });
        for (const fs::path &p : savs)
        {
            std::ifstream in(p, std::ios::binary);
            std::vector<uint8_t> bytes((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
            Folder f;
            if (!parseSav(bytes, p.filename().string(), f))
            {
                log("skipped " + p.filename().string() + ": not a save file of this game");
                continue;
            }
            if (s.folders.count(f.name))
            {
                log("skipped " + p.filename().string() + ": " + f.name + " is already loaded from another file");
                continue;
            }
            f.order = s.nextOrder++;
            s.folders[f.name] = std::move(f);
        }
        log("save files in " + s.dir.string() + ": " + std::to_string(s.folders.size()) + " loaded (the memory card is not used)");
    }

    // --- paths, as libmc2 makes them whole (MakeFullPath 0x2F2058) and checks them (0x2F3A30) ---
    // false: an invalid path (error in *err); out = the parts below "/"
    bool resolve(const std::string &path, std::vector<std::string> &out, uint32_t *err, bool allowWildcards = false)
    {
        if (path.size() >= 0x80)
        {
            *err = kBadArgument;
            return false;
        }
        out = (!path.empty() && path[0] == '/') ? std::vector<std::string>{} : state().cwd;
        size_t i = 0;
        while (i <= path.size())
        {
            const size_t j = std::min(path.find('/', i), path.size());
            const std::string part = path.substr(i, j - i);
            i = j + 1;
            if (part.empty() || part == ".")
                continue;
            if (part == "..")
            {
                if (out.empty())
                {
                    *err = kBadArgument;
                    return false;
                }
                out.pop_back();
                continue;
            }
            for (unsigned char c : part)
                if (c < 0x20 || c >= 0x80 || (!allowWildcards && (c == '?' || c == '*')))
                {
                    *err = kBadArgument;
                    return false;
                }
            out.push_back(part);
        }
        if (!out.empty() && out.back().size() >= 32)
        {
            *err = kNameTooLong;
            return false;
        }
        return true;
    }

    Folder *findFolder(const std::string &name)
    {
        auto it = state().folders.find(name);
        return it == state().folders.end() ? nullptr : &it->second;
    }

    // the folder a path's file lives in ("" = the root) and the file in it, or nullptr
    File *findFile(const std::vector<std::string> &parts, Folder **inFolder = nullptr)
    {
        if (parts.empty() || parts.size() > 2)
            return nullptr;
        Folder *f = findFolder(parts.size() == 2 ? parts[0] : std::string());
        if (inFolder)
            *inFolder = f;
        if (!f)
            return nullptr;
        for (File &file : f->files)
            if (file.name == parts.back())
                return &file;
        return nullptr;
    }

    bool isFolderPath(const std::vector<std::string> &parts) { return parts.size() == 1 && !parts[0].empty() && findFolder(parts[0]); }

    Folder &rootFiles()
    {
        Folder &f = state().folders[std::string()];
        if (f.order == 0)
        {
            f.order = state().nextOrder++;
            now(f.created);
            std::memcpy(f.modified, f.created, 8);
        }
        return f;
    }

    // '?' is one character or the end, '*' any run (MatchWildcard 0x2F1D70)
    bool matches(const char *name, const char *pattern)
    {
        if (*pattern == '\0')
            return *name == '\0';
        if (*pattern == '*')
        {
            for (const char *n = name;; ++n)
            {
                if (matches(n, pattern + 1))
                    return true;
                if (*n == '\0')
                    return false;
            }
        }
        if (*pattern == '?')
            return *name == '\0' ? matches(name, pattern + 1) : matches(name + 1, pattern + 1);
        return *name == *pattern && matches(name + 1, pattern + 1);
    }

    // --- the native file system functions (the server's callees) ---
    using Ctx = R5900Context;

    // 2: check (port, info): info {type 2, formatted 1, free 1 KB clusters}; the first answer is "a new card"
    void mcCheck(uint8_t *rdram, Ctx *ctx, PS2Runtime *)
    {
        // port 7606 (12-06: "it could have been done behind the initial loading screen before it hits the
        // checking save files screen"): the game's first card check waits for port 7606's pre-convert (every model
        // and level converted before play; the first time only takes long). PS2X_7606_WAIT_OFF=1: no wait (the
        // pre-convert then runs whenever no level is on screen)
        static bool s_held7606 = false;
        if (!s_held7606)
        {
            s_held7606 = true;
            const char *e = std::getenv("PS2X_7606_WAIT_OFF");
            if (!(e && *e == '1'))
                ps2xLibrwPreconvertWait7606();
            else
                log("port 7606 wait off: the first card check doesn't wait for the pre-convert");
            // port 7608 (12-06: shader compiles before the save check too): every program built in earlier
            // runs is built again before play (PS2X_7608_OFF=1: off)
            ps2xWarmWait7608();
        }
        load();
        const uint32_t info = arg(ctx, 1);
        if (info)
        {
            guestPut32(rdram, info + 0, 2u);
            guestPut32(rdram, info + 4, 1u);
            guestPut32(rdram, info + 8, kFreeClusters);
        }
        if (state().newCard)
        {
            state().newCard = false;
            state().cwd.clear();
            log("check: a formatted card (the save files), " + std::to_string(state().folders.size()) + " folders");
            retU32(ctx, kNewCard);
            return;
        }
        retU32(ctx, kOk);
    }

    // 3: format, 4: erase. The save files are always "formatted"; neither deletes them (the game only offers to
    // format an unformatted card, which this never is)
    void mcFormat(uint8_t *, Ctx *ctx, PS2Runtime *)
    {
        load();
        state().cwd.clear();
        log("format asked for: the save files are kept");
        retU32(ctx, kOk);
    }
    void mcErase(uint8_t *, Ctx *ctx, PS2Runtime *)
    {
        load();
        state().cwd.clear();
        log("erase asked for: the save files are kept");
        retU32(ctx, kOk);
    }

    // 5: read (port, name, out, offset, size): size 0 or past the end reads to the end; the bytes read
    void mcRead(uint8_t *rdram, Ctx *ctx, PS2Runtime *)
    {
        load();
        const std::string path = guestString(rdram, arg(ctx, 1));
        const uint32_t out = arg(ctx, 2);
        const int32_t offset = static_cast<int32_t>(arg(ctx, 3));
        int32_t size = static_cast<int32_t>(arg(ctx, 4));
        std::vector<std::string> parts;
        uint32_t err = 0;
        if (!resolve(path, parts, &err))
            return retU32(ctx, err);
        if (isFolderPath(parts))
            return retU32(ctx, kNotFound);
        File *f = findFile(parts);
        if (!f)
            return retU32(ctx, kNotFound);
        if (!(f->mode & 1u) || (f->mode & 0x2000u))
            return retU32(ctx, kNoAccess);
        const int32_t length = static_cast<int32_t>(f->data.size());
        if (offset < 0 || length < offset)
            return retU32(ctx, kBadArgument);
        if (size == 0 || length < size + offset)
            size = length - offset;
        if (size > 0)
            guestWrite(rdram, out, f->data.data() + offset, static_cast<size_t>(size));
        log("read " + path + " (" + std::to_string(size) + " bytes at " + std::to_string(offset) + ")");
        retU32(ctx, static_cast<uint32_t>(size));
    }

    // 6: write (port, name, data, offset, size): offset inside the file (it grows past its end); the size written
    void mcWrite(uint8_t *rdram, Ctx *ctx, PS2Runtime *)
    {
        load();
        const std::string path = guestString(rdram, arg(ctx, 1));
        const uint32_t data = arg(ctx, 2);
        const int32_t offset = static_cast<int32_t>(arg(ctx, 3)), size = static_cast<int32_t>(arg(ctx, 4));
        std::vector<std::string> parts;
        uint32_t err = 0;
        if (!resolve(path, parts, &err))
            return retU32(ctx, err);
        if (isFolderPath(parts))
            return retU32(ctx, kNotFound);
        Folder *folder = nullptr;
        File *f = findFile(parts, &folder);
        if (!f)
            return retU32(ctx, kNotFound);
        if (!(f->mode & 0x10u) || !(f->mode & 2u) || (f->mode & 0x2000u))
            return retU32(ctx, kNoAccess);
        if (offset < 0 || size < 0 || static_cast<int32_t>(f->data.size()) < offset)
            return retU32(ctx, kBadArgument);
        if (f->data.size() < static_cast<size_t>(offset) + static_cast<size_t>(size))
            f->data.resize(static_cast<size_t>(offset) + static_cast<size_t>(size));
        if (size > 0)
            guestRead(rdram, data, f->data.data() + offset, static_cast<size_t>(size));
        f->mode |= kModeWritten;
        now(f->modified);
        log("write " + path + " (" + std::to_string(size) + " bytes at " + std::to_string(offset) + ")");
        saveFolder(*folder);
        retU32(ctx, static_cast<uint32_t>(size));
    }

    // 7 / 11: create (port, name, mode): mode 0x20 makes a folder (only in the root), else a file
    void mcCreate(uint8_t *rdram, Ctx *ctx, PS2Runtime *)
    {
        load();
        const std::string path = guestString(rdram, arg(ctx, 1));
        uint32_t mode = arg(ctx, 2) & 0xFFFFu;
        if (mode == 0)
            mode = kModeFile;
        std::vector<std::string> parts;
        uint32_t err = 0;
        if (!resolve(path, parts, &err))
            return retU32(ctx, err);
        if (parts.empty())
            return retU32(ctx, kExists);
        const bool folder = (mode & 0x20u) != 0;
        if (parts.size() > (folder ? 1u : 2u))
            return retU32(ctx, folder ? kTooDeep : kNotFound);
        if (isFolderPath(parts) || findFile(parts))
            return retU32(ctx, kExists);
        uint8_t t[8];
        now(t);
        if (folder)
        {
            Folder f;
            f.name = parts[0];
            f.mode = static_cast<uint16_t>(mode);
            std::memcpy(f.created, t, 8);
            std::memcpy(f.modified, t, 8);
            f.order = state().nextOrder++;
            log("create folder " + f.name);
            saveFolder(state().folders[f.name] = std::move(f));
            return retU32(ctx, kOk);
        }
        Folder *in = parts.size() == 2 ? findFolder(parts[0]) : &rootFiles();
        if (!in)
            return retU32(ctx, kNotFound);
        File file;
        file.name = parts.back();
        file.mode = static_cast<uint16_t>(mode);
        std::memcpy(file.created, t, 8);
        std::memcpy(file.modified, t, 8);
        in->files.push_back(std::move(file));
        std::memcpy(in->modified, t, 8);
        log("create " + path);
        saveFolder(*in);
        retU32(ctx, kOk);
    }

    // 8: remove (port, name): a folder must be empty
    void mcRemove(uint8_t *rdram, Ctx *ctx, PS2Runtime *)
    {
        load();
        const std::string path = guestString(rdram, arg(ctx, 1));
        std::vector<std::string> parts;
        uint32_t err = 0;
        if (!resolve(path, parts, &err))
            return retU32(ctx, err);
        if (isFolderPath(parts))
        {
            Folder *f = findFolder(parts[0]);
            if (!f->files.empty())
                return retU32(ctx, kFolderNotEmpty);
            dropFolderFile(*f);
            if (state().cwd == parts)
                state().cwd.clear();
            state().folders.erase(parts[0]);
            return retU32(ctx, kOk);
        }
        Folder *in = nullptr;
        File *file = findFile(parts, &in);
        if (!file)
            return retU32(ctx, kNotFound);
        in->files.erase(in->files.begin() + (file - in->files.data()));
        now(in->modified);
        log("remove " + path);
        saveFolder(*in);
        retU32(ctx, kOk);
    }

    // 9: rename (port, from, to): to is a plain name in from's folder
    void mcRename(uint8_t *rdram, Ctx *ctx, PS2Runtime *)
    {
        load();
        const std::string from = guestString(rdram, arg(ctx, 1)), to = guestString(rdram, arg(ctx, 2));
        std::vector<std::string> parts;
        uint32_t err = 0;
        if (!resolve(from, parts, &err))
            return retU32(ctx, err);
        if (to.empty() || to.find('/') != std::string::npos || to.find_first_of("?*") != std::string::npos)
            return retU32(ctx, kBadArgument);
        if (to.size() >= 32)
            return retU32(ctx, kNameTooLong);
        std::vector<std::string> target = parts;
        if (target.empty())
            return retU32(ctx, kBadArgument);
        target.back() = to;
        if (isFolderPath(target) || findFile(target))
            return retU32(ctx, kExists);
        if (isFolderPath(parts))
        {
            Folder f = std::move(*findFolder(parts[0]));
            dropFolderFile(f);
            state().folders.erase(parts[0]);
            f.name = to;
            log("rename folder " + from + " to " + to);
            saveFolder(state().folders[to] = std::move(f));
            return retU32(ctx, kOk);
        }
        Folder *in = nullptr;
        File *file = findFile(parts, &in);
        if (!file)
            return retU32(ctx, kNotFound);
        file->name = to;
        log("rename " + from + " to " + to);
        saveFolder(*in);
        retU32(ctx, kOk);
    }

    // one 0x38-byte listing row: created, modified, size, mode, name
    void putRow(uint8_t *rdram, uint32_t row, const uint8_t created[8], const uint8_t modified[8], uint32_t size,
                uint16_t mode, const std::string &name)
    {
        guestWrite(rdram, row + 0x00, created, 8);
        guestWrite(rdram, row + 0x08, modified, 8);
        guestPut32(rdram, row + 0x10, size);
        guestPut16(rdram, row + 0x14, mode);
        char b[32] = {};
        std::memcpy(b, name.data(), std::min<size_t>(name.size(), 31));
        guestWrite(rdram, row + 0x18, b, 32);
    }

    // 10: list (port, path, skip, max, table, count): path = folder + "/" + pattern; rows after skip matches, up to max
    // (max <= 0: only counted); the root lists no "." / ".."
    void mcList(uint8_t *rdram, Ctx *ctx, PS2Runtime *)
    {
        load();
        const std::string path = guestString(rdram, arg(ctx, 1));
        uint32_t skip = arg(ctx, 2);
        const int32_t max = static_cast<int32_t>(arg(ctx, 3));
        uint32_t table = arg(ctx, 4);
        const uint32_t countOut = arg(ctx, 5);
        std::vector<std::string> parts;
        uint32_t err = 0;
        if (!resolve(path, parts, &err, true))
            return retU32(ctx, err);
        if (parts.empty())
            return retU32(ctx, kBadArgument); // "/" alone
        const std::string pattern = parts.back();
        parts.pop_back();
        for (const std::string &p : parts)
            if (p.find_first_of("?*") != std::string::npos)
                return retU32(ctx, kBadArgument);
        struct Row
        {
            const uint8_t *created, *modified;
            uint32_t size;
            uint16_t mode;
            std::string name;
        };
        std::vector<Row> rows;
        if (parts.empty())
        {
            std::vector<const Folder *> list;
            for (const auto &it : state().folders)
                if (!it.first.empty())
                    list.push_back(&it.second);
            std::sort(list.begin(), list.end(), [](const Folder *a, const Folder *b) { return a->order < b->order; });
            for (const Folder *f : list)
                rows.push_back({f->created, f->modified, static_cast<uint32_t>(f->files.size() + 2), f->mode, f->name});
            if (const Folder *r = findFolder(std::string()))
                for (const File &file : r->files)
                    rows.push_back({file.created, file.modified, static_cast<uint32_t>(file.data.size()), file.mode, file.name});
        }
        else
        {
            if (parts.size() != 1)
                return retU32(ctx, kNotFound);
            const Folder *f = findFolder(parts[0]);
            if (!f)
            {
                std::vector<std::string> asFile = parts;
                return retU32(ctx, findFile(asFile) ? kNotFolder : kNotFound);
            }
            rows.push_back({f->created, f->modified, 0u, f->mode, "."});
            rows.push_back({f->created, f->modified, 0u, kModeFolder, ".."});
            for (const File &file : f->files)
                rows.push_back({file.created, file.modified, static_cast<uint32_t>(file.data.size()), file.mode, file.name});
        }
        uint32_t written = 0;
        for (const Row &r : rows)
        {
            if ((r.mode & 0x2000u) || !matches(r.name.substr(0, 31).c_str(), pattern.c_str()))
                continue;
            if (skip != 0)
            {
                --skip;
                continue;
            }
            if (table != 0 && max > 0)
            {
                putRow(rdram, table, r.created, r.modified, r.size, r.mode, r.name);
                table += 0x38;
            }
            ++written;
            if (max > 0 && static_cast<int32_t>(written) >= max)
                break;
        }
        if (countOut)
            guestPut32(rdram, countOut, written);
        log("list " + path + ": " + std::to_string(written));
        retU32(ctx, kOk);
    }

    // 12: change folder (port, path, out): out gets the whole path when set
    void mcChangeFolder(uint8_t *rdram, Ctx *ctx, PS2Runtime *)
    {
        load();
        const std::string path = guestString(rdram, arg(ctx, 1));
        const uint32_t out = arg(ctx, 2);
        std::vector<std::string> parts;
        uint32_t err = 0;
        if (!resolve(path, parts, &err))
            return retU32(ctx, err);
        std::string whole = "/";
        if (!parts.empty())
        {
            if (!isFolderPath(parts))
                return retU32(ctx, findFile(parts) ? kNotFolder : kNotFound);
            whole += parts[0];
        }
        state().cwd = parts;
        if (out)
            guestWrite(rdram, out, whole.c_str(), whole.size() + 1);
        retU32(ctx, kOk);
    }

    // --- port 9400 (12-16: "finishing the saving system to make it all native"): the rest of libmc2 ---
    // 13: set mode (port, name, mode): only a folder (SetFileMode 0x2F6110 answers 0x81010014 for a file); its mode
    // keeps 0xE7F0 and takes mode & 0x180F, and its time becomes now
    void mcSetMode9400(uint8_t *rdram, Ctx *ctx, PS2Runtime *)
    {
        load();
        const std::string path = guestString(rdram, arg(ctx, 1));
        const uint16_t mode = static_cast<uint16_t>(arg(ctx, 2) & 0xFFFFu);
        std::vector<std::string> parts;
        uint32_t err = 0;
        if (!resolve(path, parts, &err))
            return retU32(ctx, err);
        if (!isFolderPath(parts))
            return retU32(ctx, findFile(parts) ? kNotFolder : kNotFound);
        Folder &f = *findFolder(parts[0]);
        f.mode = static_cast<uint16_t>((f.mode & 0xE7F0u) | (mode & 0x180Fu));
        now(f.modified);
        log("port 9400: set mode of " + path);
        saveFolder(f);
        retU32(ctx, kOk);
    }

    // 14: stat (port, name, out): out gets created (+0), modified (+8), size (+0x10), mode (+0x14), name (+0x18), the
    // same row the list gives (StatFileInChannel 0x2F4A30); a folder's size is its entry count with "." and ".."
    void mcStat9400(uint8_t *rdram, Ctx *ctx, PS2Runtime *)
    {
        load();
        const std::string path = guestString(rdram, arg(ctx, 1));
        const uint32_t out = arg(ctx, 2);
        std::vector<std::string> parts;
        uint32_t err = 0;
        if (!resolve(path, parts, &err))
            return retU32(ctx, err);
        if (isFolderPath(parts))
        {
            const Folder &f = *findFolder(parts[0]);
            if (out)
                putRow(rdram, out, f.created, f.modified, static_cast<uint32_t>(f.files.size() + 2), f.mode, f.name);
            return retU32(ctx, kOk);
        }
        const File *file = findFile(parts);
        if (!file)
            return retU32(ctx, kNotFound);
        if (out)
            putRow(rdram, out, file->created, file->modified, static_cast<uint32_t>(file->data.size()), file->mode, file->name);
        retU32(ctx, kOk);
    }

    // 15: open folder (port, name): only a folder (else 0x81010014). OpenFileInChannel 0x2F6418 counts the folder's
    // free entries (0x2F4300): every entry here is in use, so 0, plus one when the count is odd (it ends on the first
    // half of a 1 KB cluster). The game never sends 13, 14 or 15; they are here so nothing can reach the card
    void mcOpen9400(uint8_t *rdram, Ctx *ctx, PS2Runtime *)
    {
        load();
        const std::string path = guestString(rdram, arg(ctx, 1));
        std::vector<std::string> parts;
        uint32_t err = 0;
        if (!resolve(path, parts, &err))
            return retU32(ctx, err);
        if (!isFolderPath(parts))
            return retU32(ctx, findFile(parts) ? kNotFolder : kNotFound);
        retU32(ctx, ((findFolder(parts[0])->files.size() + 2) & 1u) ? 1u : 0u);
    }

    // libmc2's talk to the IOP (0x2F7FF0..0x2F8668). The game opens the card once at start (InitSound 0x1D5B98 ->
    // OpenStreamChecked 0x2F0D28 -> OpenSlot 0x2F7E58), which asked DBCMAN on the emulated IOP for a socket through
    // SIF RPC 0x80001300; every other card call went through the server functions above. These answer as DBCMAN
    // does, with no IOP: version 0x310, sockets 0..15, the card always linked to its socket
    uint32_t g_sockets9400 = 0;   // bit s: socket s is open
    bool g_bound9400 = false;     // InitMcRpc ran (0x686660)

    // the 16-word link table (EE 0x727AC0, and the copy 0x727B40 GetSlotState reads): 1 = socket linked to the card
    void putLinks9400(uint8_t *rdram)
    {
        for (uint32_t s = 0; s < 16; ++s)
        {
            const uint32_t v = (g_sockets9400 >> s) & 1u;
            guestPut32(rdram, 0x727AC0u + s * 4, v);
            guestPut32(rdram, 0x727B40u + s * 4, v);
        }
    }

    // InitMcRpc 0x2F8048: the client is ready (no binds, no semaphore: nothing here waits)
    void mcInitRpc9400(uint8_t *rdram, Ctx *ctx, PS2Runtime *)
    {
        if (!g_bound9400)
        {
            g_bound9400 = true;
            guestPut32(rdram, 0x727B80u, 0u);
            putLinks9400(rdram);
            log("port 9400: the memory card client is native (no IOP modules, no SIF RPC)");
        }
        guestPut32(rdram, 0x686660u, 1u);
        retU32(ctx, 1u);
    }

    // 0x2F7FF0 (RPC 0x80001363): DBCMAN's version
    void mcVersion9400(uint8_t *, Ctx *ctx, PS2Runtime *) { retU32(ctx, 0x310u); }

    // 0x2F82E8 (RPC 0x80001304, where the link table goes): 1
    void mcLinkAddr9400(uint8_t *rdram, Ctx *ctx, PS2Runtime *)
    {
        putLinks9400(rdram);
        retU32(ctx, 1u);
    }

    // SendRpc1301 0x2F8358 (CreateSocket): the first free socket, linked at once (the card is always there); -21 when all
    // 16 are open, as DBCMAN
    void mcOpenSocket9400(uint8_t *rdram, Ctx *ctx, PS2Runtime *)
    {
        for (uint32_t s = 0; s < 16; ++s)
            if (!((g_sockets9400 >> s) & 1u))
            {
                g_sockets9400 |= 1u << s;
                putLinks9400(rdram);
                log("port 9400: card socket " + std::to_string(s) + " opened");
                return retU32(ctx, s);
            }
        retU32(ctx, static_cast<uint32_t>(-21));
    }

    // QueryRpc1302 0x2F8488 (DeleteSocket): 1, or -22 when it was not open
    void mcCloseSocket9400(uint8_t *rdram, Ctx *ctx, PS2Runtime *)
    {
        const uint32_t s = arg(ctx, 0);
        if (s >= 16 || !((g_sockets9400 >> s) & 1u))
            return retU32(ctx, static_cast<uint32_t>(-22));
        g_sockets9400 &= ~(1u << s);
        putLinks9400(rdram);
        retU32(ctx, 1u);
    }

    // GetSlotState 0x2F8550 (socket): 1 = the card is there (else 3)
    void mcSocketState9400(uint8_t *, Ctx *ctx, PS2Runtime *)
    {
        const uint32_t s = arg(ctx, 0);
        retU32(ctx, (s < 16 && ((g_sockets9400 >> s) & 1u)) ? 1u : 3u);
    }

    // SendRpc131C 0x2F8668 (raw page reads / writes on the card): only the card's own sector code sends it, and none
    // of it runs while the save files answer; 0 (the send failed) if anything ever does
    void mcRawPages9400(uint8_t *, Ctx *ctx, PS2Runtime *)
    {
        static bool s_said = false;
        if (!s_said)
        {
            s_said = true;
            log("port 9400: the game asked for raw card pages (0x2F8668): answered 'failed' (there is no card)");
        }
        retU32(ctx, 0u);
    }

    bool savesOff()
    {
        std::string v;
        if (const char *e = std::getenv("PS2X_SAVES"); e && *e)
            v = e;
        else
            v = ps2xIniGet(ps2xUserDir() + "sho_pc.ini", "saves");
        std::transform(v.begin(), v.end(), v.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        return v == "card";
    }
}

// port 9000: the save list's name / copy / delete work on these files (only while they replace the card)
namespace
{
    bool g_filesOn9000 = false;
    bool g_native9400 = false; // port 9400: the whole of libmc2 answered here
}

// called once at start, after the decomp's functions are put in (so these win)
void ps2xSaveFilesInstall(PS2Runtime &runtime)
{
    if (savesOff())
    {
        log("saves=card: the game saves on the emulated memory card (gamedata\\saves\\Mcd001.ps2) as before");
        return;
    }
    struct Fn
    {
        uint32_t addr;
        PS2Runtime::GameFunction fn;
    };
    const Fn fns[] = {
        {0x2F2BC0u, &mcCheck},  {0x2F2F58u, &mcFormat}, {0x2F3888u, &mcErase},  {0x2F50B0u, &mcRead},
        {0x2F52B8u, &mcWrite},  {0x2F4B20u, &mcCreate}, {0x2F5898u, &mcRemove}, {0x2F6298u, &mcRename},
        {0x2F5BF0u, &mcList},   {0x2F5AC8u, &mcChangeFolder},
    };
    if (const char *e9318 = std::getenv("PS2X_9318_OFF"); !(e9318 && *e9318 == '1')) // (port 9318)
    {
        g_saveCheckStart9318 = runtime.lookupFunction(0x1521C0u);
        if (!g_saveCheckStart9318 || !runtime.replaceFunction(0x1521C0u, &saveCheckStart9318))
            std::fprintf(stderr, "[saves] port 9318: the save check's start (0x1521C0) not found: the shaders wait at the first card check\n");
    }
    int ok = 0;
    for (const Fn &f : fns)
        ok += runtime.replaceFunction(f.addr, f.fn) ? 1 : 0;
    g_filesOn9000 = ok == 10; // port 9000
    // port 9400: the rest of libmc2 native too (server calls 13-15, the IOP client), so the card's IOP modules
    // (SIO2MAN, SIO2D, DBCMAN, MC2_D) need not load (RPC.cpp) and the card image is never opened.
    // PS2X_9400_OFF=1: as before (those 4 still load on the emulated IOP and the card is opened at start)
    if (ok == 10)
    {
        const char *off9400 = std::getenv("PS2X_9400_OFF");
        if (off9400 && *off9400 == '1')
            log("port 9400 off: libmc2 still talks to the emulated IOP's card modules");
        else
        {
            const Fn more[] = {
                {0x2F6110u, &mcSetMode9400},  {0x2F4A30u, &mcStat9400},        {0x2F6418u, &mcOpen9400},
                {0x2F8048u, &mcInitRpc9400},  {0x2F7FF0u, &mcVersion9400},     {0x2F82E8u, &mcLinkAddr9400},
                {0x2F8358u, &mcOpenSocket9400}, {0x2F8488u, &mcCloseSocket9400}, {0x2F8550u, &mcSocketState9400},
                {0x2F8668u, &mcRawPages9400},
            };
            int more9400 = 0;
            for (const Fn &f : more)
                more9400 += runtime.replaceFunction(f.addr, f.fn) ? 1 : 0;
            g_native9400 = more9400 == 10;
            log("port 9400: " + std::to_string(more9400) + " of 10 more libmc2 functions native" +
                (g_native9400 ? std::string("; the IOP card modules are not loaded") : std::string("; the IOP card modules still load")));
        }
    }
    log("the memory card's file system is replaced by save files (" + std::to_string(ok) + " of 10 functions; folder " +
        savesDir().string() + ", read at the first save menu); saves=card in sho_pc.ini goes back to the card");
}

// port 9000 (12-12: delete, name and copy a save from the save list). Only while the save files replace the
// card (2400); the game's own card code is never asked, so its folders here are changed directly, as it would see them.
bool ps2xSaveFilesOn9000() { return g_filesOn9000; }

// port 9400: the save files answer every libmc2 call, so the memory card's IOP modules are not needed (RPC.cpp)
bool ps2xSaveFilesNative9400() { return g_native9400; }

std::string ps2xSaveFilesDir9000()
{
    load();
    return state().dir.string();
}

// the save N.sav is there (the folder BASLUS-21731N)
bool ps2xSaveFilesHas9000(uint32_t number)
{
    load();
    return state().folders.count(kSlotPrefix + std::to_string(number)) != 0;
}

// N.sav copied as M.sav (the folder BASLUS-21731M, the same files and times); false when N is gone or M is taken
bool ps2xSaveFilesCopy9000(uint32_t from, uint32_t to)
{
    load();
    State &s = state();
    const auto it = s.folders.find(kSlotPrefix + std::to_string(from));
    const std::string name = kSlotPrefix + std::to_string(to);
    if (it == s.folders.end() || s.folders.count(name) != 0)
    {
        log("port 9000: could not copy " + std::to_string(from) + ".sav to " + std::to_string(to) + ".sav (not there / taken)");
        return false;
    }
    Folder f = it->second;
    f.name = name;
    f.order = s.nextOrder++;
    saveFolder(f);
    std::error_code ec;
    if (!fs::exists(s.dir / hostName(name), ec))
        return false;
    s.folders[name] = std::move(f);
    log("port 9000: copied " + std::to_string(from) + ".sav to " + std::to_string(to) + ".sav");
    return true;
}

// N.sav moved to <saves>/deleted/N_<stamp>.sav and gone from the card's folders; nothing is erased
bool ps2xSaveFilesDelete9000(uint32_t number, const std::string &stamp)
{
    load();
    State &s = state();
    const std::string name = kSlotPrefix + std::to_string(number);
    const auto it = s.folders.find(name);
    if (it == s.folders.end())
        return false;
    const fs::path from = s.dir / hostName(name), dir = s.dir / "deleted";
    std::error_code ec;
    fs::create_directories(dir, ec);
    fs::path to = dir / (std::to_string(number) + "_" + stamp + ".sav");
    for (int i = 2; fs::exists(to, ec) && i < 100; ++i)
        to = dir / (std::to_string(number) + "_" + stamp + "_" + std::to_string(i) + ".sav");
    if (fs::exists(from, ec))
    {
        fs::rename(from, to, ec);
        if (ec)
        {
            log("port 9000: could not move " + from.string() + " to " + to.string() + " (" + ec.message() + "): the save is kept");
            return false;
        }
    }
    if (!s.cwd.empty() && s.cwd[0] == name)
        s.cwd.clear();
    s.folders.erase(it);
    log("port 9000: deleted " + std::to_string(number) + ".sav: moved to " + to.string());
    return true;
}
