// sho-decomp-clean port 4800: the IOP decomp in the game. The clean project's hand-written IOP functions
// (decomp/iop/<module>/*.cpp, IOP_DECOMP(...)) run in place of the disc modules' own code: iop's interpreter
// calls them when it reaches one of those functions (ps2x/iop/iop_native.h), and IOP code they call runs in the
// interpreter as before. A thread that waits inside a hand-written function waits like an IOP thread (a fiber).
//
// Only the disc's own modules are matched (name, size and a hash of the bytes, the ones decomp/iop was written
// from: disc-modules/SHA1SUMS.txt); any other file runs as it is.
//
// On for 8 verified modules (port 4854), else as asked. decomp.ini next to sho.exe (the same file as the game's decomp):
//     (no iop line: port 4855's default, all, rwa included; PS2X_4855_OFF=1: 4854's 8 modules without rwa)
//     iop = none                 nothing changes: every module runs in the interpreter (port 4854 off: the default)
//     iop = all                  every module that has hand-written functions
//     iop = rtfssiop, cdvdstm    only those modules
//     iop_off = rwa:0x1234, RwFSReadFile    leave these out (module:offset or the function's name)
// PS2X_IOP_DECOMP / PS2X_IOP_DECOMP_OFF override them (test_iop_decomp.bat sets PS2X_IOP_DECOMP).
// Log: "[iop decomp] <module>: N hand-written functions run in place of the module's own" per module loaded.
#include "iop_decomp.h"
#include "ps2x/iop/iop_native.h"

#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <string>
#include <unordered_map>
#include <vector>

std::string ps2xUserDir(); // ps2_runtime.cpp (0112)

namespace
{
    struct DiscModule
    {
        const char *name;
        uint32_t size;
        uint64_t fnv; // FNV-1a 64 of the whole file
    };
    // decomp/iop was written from these (disc-modules/, SLUS_217.31)
    constexpr DiscModule kDiscModules[] = {
        {"cdvdstm", 33521u, 0x6086ec562fb44093ull}, {"dbcman", 15653u, 0x1fe49e03122198fbull},
        {"libsd", 30085u, 0x5c984764da994f25ull},   {"mc2_d", 20269u, 0x3433a3536b130b77ull},
        {"padman", 45925u, 0x4589697f2f1d4069ull},  {"rtfssiop", 32048u, 0x13bdfdcac331bbb9ull},
        {"rwa", 164352u, 0x2ba528e1f8766ac1ull},    {"sdrdrv", 9161u, 0xaf976f84d6063521ull},
        {"sio2d", 11289u, 0x2ef1fe9d3209c0f2ull},   {"sio2man", 6641u, 0x47f770c8a7916c8cull},
    };

    std::string lower(std::string s)
    {
        for (char &c : s)
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        return s;
    }

    std::string trim(const std::string &s)
    {
        size_t a = 0, b = s.size();
        while (a < b && std::isspace(static_cast<unsigned char>(s[a])))
            ++a;
        while (b > a && std::isspace(static_cast<unsigned char>(s[b - 1])))
            --b;
        return s.substr(a, b - a);
    }

    std::vector<std::string> words(const std::string &s)
    {
        std::vector<std::string> out;
        std::string cur;
        for (char c : s)
        {
            if (c == ',' || std::isspace(static_cast<unsigned char>(c)))
            {
                if (!cur.empty())
                    out.push_back(lower(cur));
                cur.clear();
            }
            else
                cur.push_back(c);
        }
        if (!cur.empty())
            out.push_back(lower(cur));
        return out;
    }

    struct Config
    {
        bool loaded = false;
        bool all = false;
        std::vector<std::string> modules; // when not all
        std::vector<std::string> off;
    };

    Config &config()
    {
        static Config c;
        if (c.loaded)
            return c;
        c.loaded = true;
        // port 4854: 11-27 7:10 PM CT ("can we replace more PS2Recomp stuff?"). The eight modules the tester has played
        // hand-written (11-26 / 11-27: sdrdrv, cdvdstm, rtfssiop, sio2man, sio2d, dbcman, mc2_d, libsd; movies, saves,
        // loading and sound all fine) now run hand-written by default, so the IOP interpreter no longer runs their code.
        // rwa (the game's sound engine) stays in the interpreter until it is played hand-written without the street
        // stutter. decomp.ini's iop = and PS2X_IOP_DECOMP still win; PS2X_4854_OFF=1: none by default, as before.
        static const bool off4854 = [] { const char *e = std::getenv("PS2X_4854_OFF"); return e && *e == '1'; }();
        // port 4855: 11-27 7:18 PM CT, after test_iop_decomp.bat (all, rwa too) on the street: "no sound stuttering".
        // So the default is now every module with hand-written functions, rwa included, the setting he played.
        // PS2X_4855_OFF=1: 4854's eight (rwa in the interpreter).
        static const bool off4855 = [] { const char *e = std::getenv("PS2X_4855_OFF"); return e && *e == '1'; }();
        std::string use = off4854 ? "none" : off4855 ? "sdrdrv cdvdstm rtfssiop sio2man sio2d dbcman mc2_d libsd" : "all", off;
        std::ifstream in(ps2xUserDir() + "decomp.ini");
        for (std::string line; std::getline(in, line);)
        {
            if (const size_t hash = line.find('#'); hash != std::string::npos)
                line.erase(hash);
            const size_t eq = line.find('=');
            if (eq == std::string::npos)
                continue;
            const std::string k = lower(trim(line.substr(0, eq))), v = trim(line.substr(eq + 1));
            if (k == "iop")
                use = v;
            else if (k == "iop_off")
                off = v;
        }
        if (const char *e = std::getenv("PS2X_IOP_DECOMP"))
            use = e;
        if (const char *e = std::getenv("PS2X_IOP_DECOMP_OFF"))
            off = e;
#if PS2X_IOP_NO_INTERPRETER
        // port 5501: no IOP interpreter is built, so every module must run hand-written: iop = none or a list is ignored
        // (it would stop those modules' code: a black screen at boot, as on the Ally 11-28 before 4899)
        if (lower(trim(use)) != "all")
        {
            std::fprintf(stderr, "[iop decomp] port 5501: iop = %s ignored: no IOP interpreter is built, so every module runs hand-written\n", use.c_str());
            use = "all";
        }
        if (!trim(off).empty())
        {
            std::fprintf(stderr, "[iop decomp] port 5501: iop_off = %s ignored (no IOP interpreter to run them in)\n", off.c_str());
            off.clear();
        }
#endif
        const std::vector<std::string> w = words(use);
        c.all = w.size() == 1 && w[0] == "all";
        if (!c.all && !(w.size() == 1 && w[0] == "none"))
            c.modules = w;
        c.off = words(off);
        return c;
    }

    bool wanted(const Config &c, const std::string &module)
    {
        if (c.all)
            return true;
        for (const std::string &m : c.modules)
            if (m == module)
                return true;
        return false;
    }

    bool leftOut(const Config &c, const iop_decomp::Entry &e)
    {
        const std::string name = lower(e.name), module = e.module;
        for (const std::string &w : c.off)
        {
            if (w == name)
                return true;
            const size_t colon = w.find(':');
            if (colon == std::string::npos || w.substr(0, colon) != module)
                continue;
            char *end = nullptr;
            const unsigned long offset = std::strtoul(w.c_str() + colon + 1, &end, 16);
            if (end && *end == '\0' && offset == e.offset)
                return true;
        }
        return false;
    }

    // The game's Machine for a hand-written function: iop's NativeMachine
    struct Bridge final : iop_decomp::Machine
    {
        ps2x::iop::NativeMachine &m;
        explicit Bridge(ps2x::iop::NativeMachine &machine) : m(machine) {}
        uint8_t r8(uint32_t a) override { return m.r8(a); }
        uint16_t r16(uint32_t a) override { return m.r16(a); }
        uint32_t r32(uint32_t a) override { return m.r32(a); }
        void w8(uint32_t a, uint8_t v) override { m.w8(a, v); }
        void w16(uint32_t a, uint16_t v) override { m.w16(a, v); }
        void w32(uint32_t a, uint32_t v) override { m.w32(a, v); }
        uint32_t call(uint32_t address, const uint32_t *args, int count, uint32_t sp, uint32_t v0) override
        {
            return m.call(address, args, count, sp, v0);
        }
        void breakpoint(uint32_t code) override { m.breakpoint(code); }
    };

    void runEntry(void *user, ps2x::iop::NativeCall &call)
    {
        const iop_decomp::Entry &e = *static_cast<const iop_decomp::Entry *>(user);
        Bridge machine(call.machine);
        iop_decomp::Ctx c{machine, call.base, call.gp, {call.a[0], call.a[1], call.a[2], call.a[3]}, call.sp, call.sp,
                          call.v0, call.ra};
        e.fn(c);
        call.v0 = c.v0;
    }

    // port 6905: THE DISC'S FILE LOOKUP IN ONE GO (12-06: outdoor blinking like lag hitches, the sound lagging
    // too, doors stalling; "loading should be in the background"). The 12-06 laptop log: every few seconds in town
    // rtfssiop's file thread took ~175 ms of PC time in one go (RtFsThreadFunc 174-183 ms, 2.08 million IOP memory
    // accesses, against ~10 ms normally), the IOP ran 2.2 million cycles past the EE's targets, the game thread waited
    // on the IOP (2.2 ms a vsync instead of 0.8: 55 vsyncs/s) and the sound ran dry (played slower by 40-94 ms). The
    // IOP runs on the game thread, so its file thread's work is the game's stall. The work is RwFSSearchTOC (0x214C):
    // each file the game opens is looked up in the disc's table (up to 0x351 entries) with sysclib strcpy + strcat +
    // strcmp per entry, each an import call reading IOP memory a byte at a time. Here the same search runs as plain
    // C++: the same entries in the same order, the same match (directory path + name equal to the path), the same
    // writes to the file (first sector, byte size), the same result (1 / 0), and the names built left in the stack
    // frame's buffer as the original leaves it. PS2X_6905_OFF=1: the hand-written function as before
    bool on6905()
    {
        static const bool v = [] { const char *e = std::getenv("PS2X_6905_OFF"); return !(e && *e == '1'); }();
        return v;
    }

    void searchToc6905(void *, ps2x::iop::NativeCall &call)
    {
        ps2x::iop::NativeMachine &m = call.machine;
        constexpr uint32_t kTocCount = 0x41F8, kToc = 0x420C, kEntry = 0x1C; // rtfssiop.h: g_tocCount, g_toc, TocEntry
        constexpr uint32_t kName = 0x00, kDir = 0x10, kSector = 0x14, kSize = 0x18;
        constexpr uint32_t kFileSector = 0x14, kFileBytes = 0x28; // rtfssiop.h: file::sector, file::bytes
        auto readStr = [&m](uint32_t a, std::string &out)
        {
            out.clear();
            for (uint32_t i = 0; i < 4096u; ++i)
            {
                const char ch = static_cast<char>(m.r8(a + i));
                if (ch == '\0')
                    break;
                out.push_back(ch);
            }
        };
        const uint32_t path = call.a[0], f = call.a[1];
        std::string want, dir, name, full, buf; // buf: fullName's bytes as every strcpy + strcat left them
        readStr(path, want);
        std::unordered_map<uint32_t, std::string> dirs; // (each directory's path read once)
        uint32_t entry = call.base + kToc;
        uint32_t result = 0u;
        bool built = false;
        for (int32_t i = 0; i < static_cast<int32_t>(m.r32(call.base + kTocCount)); i++, entry += kEntry)
        {
            const uint32_t dirAt = m.r32(entry + kDir);
            auto it = dirs.find(dirAt);
            if (it == dirs.end())
            {
                readStr(dirAt, dir);
                it = dirs.emplace(dirAt, dir).first;
            }
            readStr(entry + kName, name);
            full = it->second;
            full += name;
            if (buf.size() < full.size() + 1u)
                buf.resize(full.size() + 1u);
            std::memcpy(buf.data(), full.c_str(), full.size() + 1u);
            built = true;
            if (full == want)
            {
                m.w32(f + kFileSector, m.r32(entry + kSector));
                m.w32(f + kFileBytes, m.r32(entry + kSize));
                result = 1u;
                break;
            }
        }
        if (built) // char fullName[256] at frame(0x128) + 0x28, as strcpy / strcat left it
        {
            const uint32_t at = call.sp - 0x128u + 0x28u;
            for (size_t i = 0; i < buf.size(); ++i)
                m.w8(at + static_cast<uint32_t>(i), static_cast<uint8_t>(buf[i]));
        }
        call.v0 = result;
    }

    ps2x::iop::NativeModule provide(std::string_view fileName, std::span<const uint8_t> image)
    {
        ps2x::iop::NativeModule out;
        // which disc module this is: its size and bytes (the name only for the log; buffer loads have none)
        uint64_t h = 0xcbf29ce484222325ull;
        for (const uint8_t b : image)
        {
            h ^= b;
            h *= 0x100000001b3ull;
        }
        const DiscModule *found = nullptr;
        for (const DiscModule &d : kDiscModules)
            if (d.size == image.size() && d.fnv == h)
                found = &d;
        if (!found)
            return out;
        const Config &c = config();
        if (!wanted(c, found->name))
            return out;
        int skipped = 0;
        for (const iop_decomp::Entry *e = iop_decomp::entries(); e; e = e->next)
        {
            if (std::strcmp(e->module, found->name) != 0)
                continue;
            if (leftOut(c, *e))
            {
                ++skipped;
                continue;
            }
            if (on6905() && std::strcmp(e->module, "rtfssiop") == 0 && e->offset == 0x214Cu) // port 6905
            {
                out.functions.push_back({e->offset, e->name, &searchToc6905, const_cast<iop_decomp::Entry *>(e)});
                std::fprintf(stderr, "[iop decomp] port 6905: rtfssiop RwFSSearchTOC looks files up in plain C++ (no import call per entry)\n");
                continue;
            }
            out.functions.push_back({e->offset, e->name, &runEntry, const_cast<iop_decomp::Entry *>(e)});
        }
        out.name = found->name;
        if (skipped)
            std::fprintf(stderr, "[iop decomp] %s: %d hand-written functions left out (iop_off) (port 4800)\n", found->name,
                         skipped);
        (void)fileName;
        return out;
    }

    const bool s_installed = []
    {
        ps2x::iop::setNativeProvider(&provide);
        return true;
    }();
}
