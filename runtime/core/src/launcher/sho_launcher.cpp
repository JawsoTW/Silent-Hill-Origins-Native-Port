// port 3000: launcher.exe -- the game's PC settings before it starts, laid out in tabs like the in-game PC SETTINGS
// screen (ports 2700-2706: Display & Graphics / PSP / Game), plus a Disc tab that finds or asks for the game's disc
// image. It reads and writes the same build\pc\sho_pc.ini as the game (only the lines it changes; every other line,
// comment and the resolution lists kept), then Play starts sho.exe beside it.
//
// Built with the game by build.bat (CMake target sho_launcher, which sho_game depends on) and copied next to
// sho.exe as launcher.exe. Port 6613: the game's own window layer (SDL3) + Dear ImGui on imgui's SDL3 / OpenGL 3
// backends, as the debug panel (raylib + rlImGui before). Mouse, keyboard and controller: D-pad / stick move,
// A / Cross picks, B / Circle backs out,
// L1 / R1 (LB / RB, or Page Up / Page Down) change tab, Start plays.
//
//   launcher.exe            the window
//   launcher.exe --check    no window: print what it found (disc, PSP files, every setting) and exit (for testing)
//   launcher --ask          port 3801 (the Linux AppImage starts it so): first a small "Launcher or Play?" window,
//                           unless WHEN THE APP STARTS (start_choice.txt beside it) says LAUNCHER or PLAY
//   launcher --launcher     port 3801: straight to the launcher (never asks)
//   launcher --play         port 3801: the game at once when the disc is found (else the launcher, on its Disc tab)
#include "../lib/native/ps2x_help_12311.h" // port 12311: one short help line per choice (plain C, header only)
#include "../lib/native/ps2x_layout_12312.h" // port 12312: PS2 SOFTENING to Effects, one WEATHER line, DISPLAY tab (plain C, header only)
#include <algorithm>
#include <array>
#include <cctype>
#include <cstdarg>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <map>
#include <optional>
#include <set>
#include <atomic> // port 10603
#include <thread> // port 10603
#include <chrono> // port 10603
#include <string>
#include <ctime>
#include <mutex>
#include <thread>
#include <vector>
#include <random> // port 13703: the randomizer's RANDOM seed button
#include <sys/stat.h>
#include <sys/types.h>

#include "../psp_tool/versions.h" // port 4100: what psp_tool writes in its stamps
#include "../lib/ps2x_version_8800.h" // port 8800: the game's version (core/VERSION.txt) and the update note
#include "../lib/native/ps2x_preset_12503.h" // port 12503: PRESET (the game's table, plain C)
#include "sho_launcher_update.h"       // port 8801: the updater (GitHub's newest release, download, swap the files in)
#include "../lib/platform/ps2x_gpu_list.h" // port 6600: RENDERER and GPU lines (the chips found, Windows' GPU setting)

#include "imgui.h"
#include "../lib/platform/ps2x_app.h"        // port 6613: the window, keys, controllers (SDL3; was raylib)
#include "../lib/platform/ps2x_imgui_sdl3.h" // port 6613: ImGui on that window (was rlImGui)
#include "../lib/native/ps2x_mods_13300.h"   // port 13304: the Mods tab reads and writes the mods with the game's own loader
#include <SDL3/SDL_hints.h>              // port 10600: the controllers read again in the launcher

using namespace ps2x::app; // (raylib's names, as before)
using namespace ps2x::gfx;

namespace fs = std::filesystem;

// ps2x_isopick.cpp (port 1009 / old 0134), compiled into the launcher too: the disc check (Silent Hill Origins US,
// SLUS_217.31) and the system's Open dialog (Windows; zenity / kdialog on Linux)
bool ps2xIsoCheck(const fs::path &path, std::string &why);
fs::path ps2xPickIso(const fs::path &startDir, const std::string &first);
// port 13200: a PS2 disc in the PC's DVD drive ("D:", "/dev/sr0", "drive")
extern "C" int ps2xDrive13200IsDrivePath(const char *path);
static bool discIsDrive13200(const fs::path &p) { return ps2xDrive13200IsDrivePath(p.string().c_str()) != 0; }
// sho_launcher_os.cpp
fs::path shoLauncherExeDir(const char *argv0);
bool shoLauncherStartGame(const fs::path &exe, std::string &why);
// port 3010: runs a .bat (Windows; 0 elsewhere) in its own console window, always shown (port 3012: nothing is ever
// started hidden, and cmd.exe is never named: Windows opens the .bat itself); the job's handle, or 0 (why says why).
// shoLauncherJobDone: -1 while it runs, else its exit code (the handle is then closed)
intptr_t shoLauncherRunBat(const fs::path &bat, const std::vector<std::string> &args, std::string &why);
int shoLauncherJobDone(intptr_t job, bool wait);
// port 7404: Desktop / Start menu shortcuts (Linux: .desktop files) with the imported icons; how many were made
int shoLauncherMakeShortcuts(const fs::path &dir, std::string &why);
// port 13304: a folder opened in the system's file window (Explorer / xdg-open; never a console)
bool shoLauncherOpenFolder(const fs::path &dir, std::string &why);
// port 7920: Windows' own Open dialog for the PSP copy (Choose PSP Copy...); empty when cancelled (and off Windows)
fs::path shoLauncherPickPspIso(const fs::path &startDir);
// port 7920: Import PSP Files and the Play check use only this folder's tools\ (build\pc\tools): these three files,
// which build.bat puts there on every build
#if defined(_WIN32)
static const char *const kPspTool7920 = "psp_tool.exe";
#else
static const char *const kPspTool7920 = "psp_tool";
#endif
// port 11100 (12-20, the tester on Linux: "the psp tool doesn't work in the launcher like windows"): Linux had no
// import_psp.bat, so Import PSP Files stayed off; it uses tools/import_psp.sh and tools/psp_check.sh (build.sh puts them
// there) through the same steps as Windows
#if defined(_WIN32)
static const char *const kImport11100 = "import_psp.bat";
static const char *const kCheck11100 = "psp_check.bat";
#else
static const char *const kImport11100 = "import_psp.sh";
static const char *const kCheck11100 = "psp_check.sh";
#endif

namespace
{
    std::string u8(const fs::path &p)
    {
        const std::u8string s = p.u8string();
        return std::string(s.begin(), s.end());
    }
    fs::path fromU8(const std::string &s) { return fs::path(std::u8string(s.begin(), s.end())); }

    // port 4100: a psp_tool stamp ({"tool": "...", "ps2": [path, size, mtime], "psp": [...]}, psp_source.source_stamp)
    // read back: true when it's from this psp_tool (tool is one of want) and every file it lists is still there with
    // the same size and time (int seconds, as psp_tool reads them), i.e. psp_tool --quick would do nothing.
    // ps2 / psp: the PS2 disc and the PSP copy it lists (psp empty: made without one)
    bool pspStampCurrent(const fs::path &stamp, const std::vector<std::string> &want, fs::path &ps2, fs::path &psp)
    {
        ps2.clear();
        psp.clear();
        std::ifstream f(stamp, std::ios::binary);
        if (!f)
            return false;
        const std::string t((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
        size_t i = 0;
        auto ws = [&] { while (i < t.size() && std::isspace(static_cast<unsigned char>(t[i]))) ++i; };
        auto eat = [&](char c) { ws(); if (i < t.size() && t[i] == c) { ++i; return true; } return false; };
        auto str = [&](std::string &out) // a JSON string (json.dumps: \uXXXX for anything not ASCII), as UTF-8
        {
            out.clear();
            if (!eat('"'))
                return false;
            auto put = [&](uint32_t cp)
            {
                if (cp < 0x80)
                    out += static_cast<char>(cp);
                else if (cp < 0x800)
                    out += static_cast<char>(0xC0 | cp >> 6), out += static_cast<char>(0x80 | (cp & 63));
                else if (cp < 0x10000)
                    out += static_cast<char>(0xE0 | cp >> 12), out += static_cast<char>(0x80 | (cp >> 6 & 63)),
                        out += static_cast<char>(0x80 | (cp & 63));
                else
                    out += static_cast<char>(0xF0 | cp >> 18), out += static_cast<char>(0x80 | (cp >> 12 & 63)),
                        out += static_cast<char>(0x80 | (cp >> 6 & 63)), out += static_cast<char>(0x80 | (cp & 63));
            };
            auto hex4 = [&](uint32_t &v)
            {
                if (i + 4 > t.size())
                    return false;
                v = 0;
                for (int k = 0; k < 4; ++k)
                {
                    const char c = t[i++];
                    v = v << 4 | static_cast<uint32_t>(c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : c >= 'A' && c <= 'F' ? c - 'A' + 10 : 99);
                    if (v > 0xFFFF)
                        return false;
                }
                return true;
            };
            while (i < t.size() && t[i] != '"')
            {
                char c = t[i++];
                if (c != '\\')
                {
                    out += c;
                    continue;
                }
                if (i >= t.size())
                    return false;
                c = t[i++];
                uint32_t v = 0, lo = 0;
                switch (c)
                {
                case 'n': out += '\n'; break;
                case 'r': out += '\r'; break;
                case 't': out += '\t'; break;
                case 'b': out += '\b'; break;
                case 'f': out += '\f'; break;
                case 'u':
                    if (!hex4(v))
                        return false;
                    if (v >= 0xD800 && v < 0xDC00 && i + 1 < t.size() && t[i] == '\\' && t[i + 1] == 'u')
                    {
                        i += 2;
                        if (!hex4(lo))
                            return false;
                        v = 0x10000 + ((v - 0xD800) << 10) + (lo - 0xDC00);
                    }
                    put(v);
                    break;
                default: out += c; // \" \\ \/
                }
            }
            return eat('"');
        };
        auto num = [&](long long &v)
        {
            ws();
            const size_t s0 = i;
            if (i < t.size() && t[i] == '-')
                ++i;
            while (i < t.size() && std::isdigit(static_cast<unsigned char>(t[i])))
                ++i;
            if (i == s0)
                return false;
            v = std::strtoll(t.c_str() + s0, nullptr, 10);
            return true;
        };
        std::string tool;
        bool gotTool = false, gotFile = false;
        if (!eat('{'))
            return false;
        do
        {
            std::string key;
            if (!str(key) || !eat(':'))
                return false;
            if (key == "tool")
            {
                if (!str(tool))
                    return false;
                gotTool = true;
                continue;
            }
            std::string path;
            long long size = 0, mtime = 0;
            if (!eat('[') || !str(path) || !eat(',') || !num(size) || !eat(',') || !num(mtime) || !eat(']'))
                return false;
            const fs::path p = fromU8(path);
#if defined(_WIN32)
            struct _stat64 st;
            if (_wstat64(p.wstring().c_str(), &st))
                return false;
#else
            struct stat st;
            if (stat(p.c_str(), &st))
                return false;
#endif
            if (static_cast<long long>(st.st_size) != size || static_cast<long long>(st.st_mtime) != mtime)
                return false;
            gotFile = true;
            if (key == "psp")
                psp = p;
            else if (key == "ps2")
                ps2 = p;
        } while (eat(','));
        if (!eat('}') || !gotTool || !gotFile)
            return false;
        return std::find(want.begin(), want.end(), tool) != want.end();
    }
    // the same file, any spelling (Windows paths aren't case sensitive)
    bool samePath(const fs::path &x, const fs::path &y)
    {
        std::error_code ec;
        if (fs::equivalent(x, y, ec))
            return true;
        std::string a = u8(fs::absolute(x, ec).lexically_normal()), b = u8(fs::absolute(y, ec).lexically_normal());
        for (std::string *s : {&a, &b})
            for (char &c : *s)
                c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        return a == b;
    }

    std::string trim(std::string s)
    {
        while (!s.empty() && std::isspace(static_cast<unsigned char>(s.back())))
            s.pop_back();
        size_t i = 0;
        while (i < s.size() && std::isspace(static_cast<unsigned char>(s[i])))
            ++i;
        return s.substr(i);
    }
    std::string lower(std::string s)
    {
        for (char &c : s)
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        return s;
    }

    // ------------------------------------------------------------------ sho_pc.ini
    // Read as the game reads it (ps2xPcLoad: a value ends at '#', the last line of a key wins); written by changing
    // only the lines of the keys set (a line's "  # comment" kept), new keys going before the resolution lists.
    struct Ini
    {
        fs::path path;
        std::vector<std::string> lines;
        bool crlf = false; // the file's own line ends kept (the game writes CRLF on Windows)

        void load()
        {
            lines.clear();
#if defined(_WIN32)
            crlf = true;
#endif
            std::ifstream in(path, std::ios::binary);
            std::string line;
            bool first = true;
            while (std::getline(in, line))
            {
                const bool cr = !line.empty() && line.back() == '\r';
                if (first)
                    crlf = cr;
                first = false;
                if (cr)
                    line.pop_back();
                lines.push_back(line);
            }
        }
        static bool keyOf(const std::string &line, std::string &key, size_t &eq)
        {
            const std::string t = trim(line);
            if (t.empty() || t[0] == '#')
                return false;
            eq = line.find('=');
            if (eq == std::string::npos)
                return false;
            key = trim(line.substr(0, eq));
            return true;
        }
        std::optional<std::string> get(const std::string &key) const
        {
            std::optional<std::string> out;
            for (const std::string &l : lines)
            {
                std::string k;
                size_t eq;
                if (!keyOf(l, k, eq) || k != key)
                    continue;
                std::string v = l.substr(eq + 1);
                // iso= keeps a path whole (it can hold a '#'), as ps2xIniGet: up to a "  #" comment
                const size_t c = key == "iso" || key == "psp_iso" ? v.find("  #") : v.find('#');
                out = trim(c == std::string::npos ? v : v.substr(0, c));
            }
            return out;
        }
        void set(const std::string &key, const std::string &value)
        {
            bool done = false;
            for (std::string &l : lines)
            {
                std::string k;
                size_t eq;
                if (!keyOf(l, k, eq) || k != key)
                    continue;
                const std::string rest = l.substr(eq + 1);
                const size_t c = rest.find("  #");
                l = key + "=" + value + (c == std::string::npos ? std::string() : rest.substr(c));
                done = true;
            }
            if (done)
                return;
            size_t at = lines.size();
            for (size_t i = 0; i < lines.size(); ++i)
                if (lines[i].rfind("# The resolutions offered", 0) == 0)
                {
                    at = i;
                    break;
                }
            while (at > 0 && lines[at - 1].empty())
                --at;
            lines.insert(lines.begin() + static_cast<std::ptrdiff_t>(at), key + "=" + value);
        }
        bool save(std::string &why)
        {
            if (lines.empty())
                lines.push_back("# Silent Hill: Origins (recompiled) -- PC settings, changed from Options > PC SETTINGS");
            std::error_code ec;
            fs::create_directories(path.parent_path(), ec);
            fs::path tmp = path;
            tmp += ".tmp";
            {
                std::ofstream out(tmp, std::ios::binary | std::ios::trunc);
                for (const std::string &l : lines)
                    out << l << (crlf ? "\r\n" : "\n");
                if (!out)
                {
                    why = "couldn't write " + u8(tmp);
                    return false;
                }
            }
            fs::rename(tmp, path, ec);
            if (ec)
            {
                why = "couldn't replace " + u8(path) + " (" + ec.message() + "): is the game running?";
                return false;
            }
            return true;
        }
    };

    // ------------------------------------------------------------------ the settings (ps2_runtime.cpp's PC SETTINGS)
    enum Need // the PSP files an option needs (made by Import PSP Files; next to the PS2 disc image)
    {
        kNeedNone,
        kNeedSound,  // the PSP's sound, kNeedGeo the PSP geometry: both psp\SH_psp_v2.pak (ports 3302-3305)
        kNeedGeo,
        kNeedLight,  // psp_lighting.txt
        kNeedMovies, // movies\STAT*.PSS (the six)
        kNeedBeaten13119, // port 13119: the game finished once (saves\system.sav "cleared" 1 or more)
    };
    enum Kind
    {
        kPlain,
        kAspect,     // aspect_ratio (the resolution list follows it)
        kResolution, // window_width + window_height
        kGfxMode,    // GRAPHICS MODE: not stored, worked out from the switches (ps2xGfxModeNow)
        kAppStart,   // port 3801: WHEN THE APP STARTS, kept in start_choice.txt (the game rewrites sho_pc.ini)
        kApi,        // port 6600: RENDERER (graphics_api): the ones not built yet greyed, NOT READY YET
        kGpu,        // port 6600: GPU: AUTOMATIC + the chips found now
        kUpdate,     // port 8801: CHECK FOR UPDATES, kept in update.ini (the game rewrites sho_pc.ini)
        kRando,      // port 13700: RANDOMIZER lines, kept in randomizer.ini (the game rewrites sho_pc.ini)
    };
    struct Choice
    {
        std::string value, shown;
        bool operator==(const Choice &) const = default;
    };
    struct Opt
    {
        std::string key, label;
        std::vector<Choice> choices;
        std::string def; // the game's own default when the line isn't there
        Need need = kNeedNone;
        std::string help;
        Kind kind = kPlain;
    };

    const std::vector<Choice> kOnOff = {{"0", "OFF"}, {"1", "ON"}};
    const std::vector<Choice> kFullModes = {{"0", "OFF"}, {"1", "BORDERLESS"}, {"2", "EXCLUSIVE"}}; // port 6602: FULLSCREEN
    const std::vector<Choice> kPs2Psp = {{"0", "PS2"}, {"1", "PSP"}};
    const std::vector<Choice> kOrigLowMedHigh = {{"original", "PS2"}, {"low", "LOW"}, {"medium", "MEDIUM"}, {"high", "HIGH"}};
    const std::vector<Choice> kLowMedHigh = {{"ps2", "PS2"}, {"x2", "LOW"}, {"x3", "MEDIUM"}, {"x4", "HIGH"}}; // port 3070: SHADOW RESOLUTION; port 3600: PS2 first, the game's ps2 / x2 / x3 / x4 (2172)
    const std::vector<Choice> kOrigHd = {{"original", "PS2"}, {"hd", "HD"}};

    struct AspectDef
    {
        const char *name;
        std::vector<std::pair<int, int>> fallback; // kPcAspects' sizes, when the ini has no resolutions_ line
    };
    const AspectDef kAspects[] = {
        {"4:3", {{640, 480}, {800, 600}, {1024, 768}, {1280, 960}, {1440, 1080}, {1600, 1200}, {2048, 1536}}},
        {"5:4", {{1280, 1024}, {1800, 1440}}},
        {"3:2", {{1440, 960}, {1920, 1280}, {2160, 1440}, {2256, 1504}, {2496, 1664}, {3000, 2000}}},
        {"5:3", {{800, 480}, {1280, 768}, {1600, 960}, {2560, 1536}}},
        {"16:9", {{1280, 720}, {1366, 768}, {1600, 900}, {1920, 1080}, {2560, 1440}, {3840, 2160}}},
        {"16:10", {{1280, 800}, {1440, 900}, {1680, 1050}, {1920, 1200}, {2560, 1600}}},
        {"21:9", {{2560, 1080}, {3440, 1440}, {3840, 1600}, {5120, 2160}}},
        {"32:9", {{3840, 1080}, {5120, 1440}, {7680, 2160}}},
    };

    std::vector<Choice> aspectChoices()
    {
        std::vector<Choice> c;
        for (const AspectDef &a : kAspects)
            c.push_back({a.name, a.name});
        return c;
    }

    // port 6600: RENDERER's choices on this system (Windows: OPENGL, DIRECTX 9, VULKAN, DIRECTX 12; Linux: OPENGL, VULKAN)
    std::vector<Choice> apiChoices()
    {
        std::vector<Choice> c;
        for (int i = 0; i < static_cast<int>(ps2x::gpu::Api::Count); ++i)
            if (const auto api = static_cast<ps2x::gpu::Api>(i); ps2x::gpu::apiOnThisSystem(api))
                c.push_back({ps2x::gpu::apiKey(api), ps2x::gpu::apiName(api)});
        return c;
    }
    bool apiChoiceReady(const std::string &key) // port 6600: built and working in this version
    {
        const ps2x::gpu::Api api = ps2x::gpu::apiFromKey(key);
        return ps2x::gpu::apiReady(api) && key == ps2x::gpu::apiKey(api);
    }
    // port 6600: GPU's choices: AUTOMATIC, then every graphics chip found as the launcher starts, fastest first
    std::vector<Choice> gpuChoices()
    {
        std::vector<Choice> c = {{"auto", "AUTOMATIC"}};
        for (const ps2x::gpu::Chip &chip : ps2x::gpu::list())
            c.push_back({chip.key, chip.shown});
        return c;
    }

    std::vector<Choice> levelChoices() // kLsAreas
    {
        return {{"off", "OFF (NORMAL START)"}, {"start", "START OF GAME"}, {"burning_house", "BURNING HOUSE"},
                {"streets_hospital", "STREETS BEFORE HOSPITAL"}, {"hospital", "HOSPITAL"}, {"hospital_boss", "HOSPITAL BOSS"},
                {"streets_after_hospital", "STREETS AFTER HOSPITAL"}, {"butcher_shop", "BUTCHER SHOP"},
                {"streets_after_butcher", "STREETS AFTER BUTCHER SHOP"}, {"sanitarium", "SANITARIUM"},
                {"sanitarium_boss", "SANITARIUM BOSS"}, {"streets_after_sanitarium", "STREETS AFTER SANITARIUM"},
                {"lumber_yard", "LUMBER YARD"}, {"streets_after_lumber_yard", "STREETS AFTER LUMBER YARD"},
                {"apartments", "GREENFIELD APARTMENTS"}, {"streets_theater", "STREETS BEFORE THEATER"}, {"theater", "THEATER"},
                {"theater_boss", "THEATER BOSS"}, {"streets_after_theater", "STREETS AFTER THEATER"},
                {"records_office", "PUBLIC RECORDS OFFICE"}, {"andys_books", "ANDY'S BOOKS"},
                {"streets_store", "STREETS BEFORE GENERAL STORE"}, {"general_store", "GENERAL STORE"},
                {"streets_motel", "STREETS BEFORE MOTEL"}, {"motel", "RIVERSIDE MOTEL"}, {"motel_butcher", "MOTEL BUTCHER FIGHT"},
                {"motel_boss", "MOTEL BOSS"}, {"hospital_basement", "HOSPITAL BASEMENT"},
                {"central_silent_hill", "CENTRAL SILENT HILL"}, {"dark_streets", "DARK STREETS"}, {"antique_shop", "ANTIQUE SHOP"},
                {"church", "CHURCH"}, {"final_boss", "FINAL BOSS"},
                // port 4862 (temporary): the puzzle rooms, as the game's level select has them
                {"puzzle_elevator", "PUZZLE: HOSPITAL ELEVATOR"}, {"puzzle_anatomy", "PUZZLE: ANATOMY MODEL"},
                {"puzzle_organ_box", "PUZZLE: ORGAN BOX"}, {"puzzle_pill_doll", "PUZZLE: PILL DOLL"},
                {"puzzle_iron_lung", "PUZZLE: IRON LUNG"}, {"puzzle_prop", "PUZZLE: STAGE PROPS"},
                {"puzzle_circuit", "PUZZLE: CIRCUIT BREAKER"}, {"puzzle_light", "PUZZLE: LIGHT BULBS"},
                {"puzzle_cash_register", "PUZZLE: CASH REGISTER"}, {"puzzle_calendar", "PUZZLE: MOTEL CALENDAR"},
                {"puzzle_washer", "PUZZLE: WASHING MACHINE"}, {"puzzle_flauros", "PUZZLE: FLAUROS DEVICE"}};
    }

    std::vector<Opt> makeOptions()
    {
        return {
            {"aspect_ratio", "ASPECT RATIO", aspectChoices(), "16:9", kNeedNone,
             "Your screen's shape. 4:3, 5:4, 3:2 and 5:3 use the game's 4:3 picture; 16:9 and wider use its widescreen one.", kAspect},
            {"window_width", "RESOLUTION", {}, "1280", kNeedNone, "The size of the game's window, or of the screen with EXCLUSIVE, from the sizes your monitor supports. BORDERLESS always uses the screen's own size.", kResolution}, // port 6602
            {"fullscreen", "FULLSCREEN", kFullModes, "0", kNeedNone, "OFF plays in a window the size of RESOLUTION. BORDERLESS fills the screen at its own size. EXCLUSIVE switches the screen itself to RESOLUTION."}, // port 6602
            {"vsync", "VSYNC", kOnOff, "0", kNeedNone, "ON waits for the screen to refresh: no tearing, but a little more input delay."},
            {"fps_limit", "FPS LIMIT", {{"30", "30"}, {"60", "60"}, {"90", "90"}, {"120", "120"}, {"144", "144"}, {"160", "160"}, {"240", "240"}, {"unlimited", "UNLIMITED"}},
             "60", kNeedNone, "How many times a second the picture is redrawn. The game itself always runs at 60."},
            {"frame_pacing", "FRAME PACING", {{"ps2", "PS2"}, {"psp", "PSP"}}, "ps2", kNeedNone, // port 8100
             "PS2 runs the game at 30 frames a second like the PS2, with smooth in-between frames. PSP runs it at 60 like the PSP, where Travis turns faster."}, // port 8100
            {"fog_resolution", "FOG RESOLUTION", {{"full", "FULL"}, {"half", "HALF"}}, "full", kNeedNone, // port 8905
             "FULL draws thick fog and smoke at the picture's own size. HALF draws them at half size and lays them over the picture: faster on weaker GPUs, a little softer."}, // port 8905
            {"random", "RANDOM NUMBERS", {{"accurate", "ACCURATE"}}, "accurate", kNeedNone, // port 3061: not on a tab, always accurate
             "Accurate: fire, smoke and fog spread out as on a PS2 (heavier). Fast: bunched up, cheap to draw."},
            {"fast_loading", "FAST LOADING", kOnOff, "0", kNeedNone, // port 4897: not on a tab, always off
             "Loading screens finish as fast as your PC can. Gameplay speed doesn't change."},

            {"gfx_mode", "GRAPHICS MODE", {{"PS2", "PS2"}, {"PSP", "PSP"}, {"RECOMMENDED", "RECOMMENDED"}}, "", kNeedNone,
             "Sets everything at once. PS2 and PSP look like those versions. RECOMMENDED: PS2 rooms, PSP extras, ENHANCED flashlight.", kGfxMode},
            {"renderer", "RENDERER", {{"gpu", "GPU"}, {"gpu+librw", "GPU + NATIVE"}, {"librw", "NATIVE"}, {"librw-alone", "NATIVE ALONE"}, {"cpu", "CPU"}},
             "gpu", kNeedNone, // port 3076: no librw in the names; port 6600: not on a tab any more (a test switch, kept as saved)
             "NATIVE is the new PC renderer (ALONE: only it runs). GPU and CPU are the older one. GPU + NATIVE shows both (F3)."},
            // port 6600 (12-04): the graphics system that draws the game, and the graphics chip it runs on
            {"graphics_api", "RENDERER", apiChoices(), "opengl", kNeedNone,
             "Which graphics system draws the game. OPENGL works everywhere; the others come in later updates. At the next start.", kApi},
            {"gpu", "GPU", gpuChoices(), "auto", kNeedNone,
             "Which graphics chip draws the game. AUTOMATIC picks the fastest one. At the next start.", kGpu},
            {"render_distance", "RENDER DISTANCE", {{"normal", "NORMAL"}, {"x2", "X2"}, {"x3", "X3"}, {"zone", "ZONE"}}, "normal", kNeedNone, // port 6700
             "How far you can see outdoors. NORMAL is the game's own. X2 and X3 push the view and its fog out 2 and 3 times. ZONE shows the whole area."},
            {"anti_aliasing", "ANTI-ALIASING", {{"off", "OFF"}, {"fxaa", "FXAA"}, {"smaa", "SMAA"}, {"ssaa1.5", "SSAA 1.5X"}, {"ssaa2", "SSAA 2X"}}, "off", kNeedNone, // port 8000 (port 8002: + SMAA)
             "Smooths jagged edges. OFF is the plain picture. FXAA is the lightest, SMAA sharper for a little more. SSAA 1.5X and 2X are smoothest, but heavy."},
            {"fsr_sharpness", "FSR SHARPNESS", {{"off", "OFF"}, {"low", "LOW"}, {"medium", "MEDIUM"}, {"high", "HIGH"}, {"max", "MAX"}}, "high", kNeedNone, // port 8002
             "How much FSR sharpens the picture after bringing it up. OFF leaves it soft, MAX is the crispest. Only with UPSCALING on."},
            {"upscaling", "UPSCALING", {{"off", "OFF"}, {"fsr_ultra_quality", "FSR ULTRA QUALITY"} /* port 8005 */, {"fsr_quality", "FSR QUALITY"}, {"fsr_balanced", "FSR BALANCED"}, {"fsr_performance", "FSR PERFORMANCE"}}, "off", kNeedNone, // port 8000
             "Draws the 3D smaller and brings it up to the screen with AMD FSR: faster on weak PCs. QUALITY is sharpest, PERFORMANCE fastest. Turns SSAA off."},
            {"render_scale", "RENDER SCALE", {{"original", "PS2"}, {"2", "2X"}, {"3", "3X"}, {"4", "4X"}, {"5", "5X"}, {"auto", "AUTO"}},
             "auto", kNeedNone, "How much detail the 3D is drawn with: the PS2's 512 x 448, 2 to 5 times that, or AUTO to match your resolution."},
            {"flashlight", "FLASHLIGHT", {{"ps2", "PS2"}, {"psp", "PSP"}, {"enhanced", "ENHANCED"}}, "enhanced", kNeedNone, // (port 2153)
             "PS2 and PSP are those versions' flashlights. ENHANCED lights each pixel and lets every object cast a shadow."},
            {"film_grain", "FILM GRAIN", {{"on", "ON"}, {"off", "OFF"}}, "on", kNeedNone, // port 8007
             "ON shows the game's film grain over the picture, OFF turns it off. The same switch as Extra Options', always here."},
            {"ambient_occlusion", "AMBIENT OCCLUSION", {{"off", "OFF"}, {"low", "GTAO HALF"}, {"high", "GTAO FULL"}}, "off", kNeedNone, // port 11700 (port 12300: the method's name)
             "GTAO (ground-truth ambient occlusion): soft shading where surfaces meet, room corners, under furniture, around feet. GTAO HALF works it out at half size (lighter on the GPU), GTAO FULL at full size (finer and stronger)."},
            {"reflections", "REFLECTIONS", {{"off", "OFF"}, {"low", "LOW"}, {"high", "HIGH"}}, "off", kNeedNone, // port 11720
             "Wet-look reflections on floors and the ground, seen most when looking along them. LOW is lighter on the GPU, HIGH is sharper and reaches further. Fades out in fog."},
            {"color_grading", "COLOR GRADING", {{"off", "OFF"}, {"ps2tv", "PS2 TV"}, {"film", "FILM"}, {"cold", "COLD"}, {"warm", "WARM"}}, "off", kNeedNone, // port 11730
             "A colour look over the 3D. OFF is the game's own colours. PS2 TV: as on a CRT television. FILM: soft film contrast. COLD: less colour, a cold cast. WARM: an old-photo warmth. Menus keep their colours."},
            {"texture_filtering", "TEXTURE FILTERING", {{"off", "OFF"}, {"2x", "2X"}, {"4x", "4X"}, {"8x", "8X"}, {"16x", "16X"}}, "off", kNeedNone, // port 11740
             "Keeps floors, roads and walls sharp when seen at a shallow angle, further away. OFF is the game's own filtering. Higher is sharper; nearly free on most GPUs. Pixel-sharp textures keep their PS2 look."},
            {"sharpening", "CLARITY", {{"0", "OFF"}, {"10", "10"}, {"20", "20"}, {"30", "30"}, {"40", "40"}, {"50", "50"}, {"60", "60"}, {"70", "70"}, {"80", "80"}, {"90", "90"}, {"100", "100"}}, "0", kNeedNone, // port 11750 (port 12306: CLARITY, local contrast, in its place)
             "Local contrast: brings out shape and texture in the middle tones (stone, wood, cloth, faces) without making edges harsh or the picture noisy. OFF is the picture as it is drawn; higher is stronger. Bright and dark parts and film grain stay as they are."},
            {"texture_quality", "TEXTURE QUALITY", {{"original", "ORIGINAL"}, {"sharp", "SHARP"}}, "original", kNeedNone, // port 11760
             "SHARP reads the game's own textures better: crisp up close instead of smeary, and cleaner small copies so distant floors don't go muddy. ORIGINAL reads them as the game does. New small copies are made for textures loaded after the change."},
            {"surface_detail", "SURFACE DETAIL", {{"off", "OFF"}, {"low", "LOW"}, {"high", "HIGH"}}, "off", kNeedNone, // port 11770
             "Makes the level's surfaces catch the flashlight: cracks, bricks and boards get small bumps made from their own textures. OFF is the PS2's smooth light. Only the flashlight's light changes; characters and menus never."},
            {"model_rounding", "MODEL ROUNDING", {{"off", "OFF"}, {"low", "LOW"}, {"high", "HIGH"}}, "off", kNeedNone, // port 11780
             "Rounds the characters' blocky edges as they load: heads, shoulders and arms get smooth curves made from the models' own shapes, on every renderer. OFF is the PS2's shapes. HIGH is smoother and costs a little more. Takes effect from the next room."},
            {"volumetric_fog", "VOLUMETRIC FOG", {{"off", "OFF"}, {"low", "LOW"}, {"high", "HIGH"}}, "off", kNeedNone, // port 11790
             "Lets the flashlight's beam light up the fog it passes through. OFF is the game's fog. HIGH is smoother and costs more. Only where the game has fog."},
            {"fog_style", "FOG STYLE", {{"original", "ORIGINAL"}, {"drifting", "SOFT DRIFTING"}, {"modern", "MODERN"}}, "original", kNeedNone, // port 11790 (port 14405: + MODERN)
             "SOFT DRIFTING makes the outdoor fog drift and billow in thicker and thinner patches on a slow wind, around the game's own fog. ORIGINAL is the game's even fog. Its distance and colour stay the game's."},
            {"fog_amount", "FOG AMOUNT", {{"original", "ORIGINAL"}, {"medium", "MEDIUM"}, {"low", "LOW"}}, "original", kNeedNone, // port 12309
             "How many of the game's drifting fog sheets are drawn outdoors. ORIGINAL is the game's. MEDIUM draws 2/3 of them and LOW 1/3, each a little thicker so the fog looks about as deep: faster on weaker PCs."},
            {"distance_fog", "DISTANCE FOG", {{"original", "ORIGINAL"}, {"high", "HIGH"}, {"smooth", "SMOOTH"}, {"deep", "DEEP"}}, "original", kNeedNone, // port 11790 (port 12303: + SMOOTH, DEEP)
             "ORIGINAL is the game's fog. HIGH works it out for every pixel, with no bands, a little thicker low down. SMOOTH starts as a light haze close up and thickens steadily, colours fading in the middle distance first. DEEP keeps things clear close up, then thickens quickly. Its distance and colour stay the game's."},
            {"falling_ash", "FALLING ASH", {{"off", "OFF"}, {"low", "LOW"}, {"high", "HIGH"}}, "off", kNeedNone, // port 11791
             "Grey ash drifts down from the sky in the fog town's streets. OFF is the game's look. HIGH has more flakes and costs more. Only outdoors in the town, never under a roof you can see."},
            {"blood_rain", "BLOOD RAIN", {{"off", "OFF"}, {"low", "LOW"}, {"high", "HIGH"}}, "off", kNeedNone, // port 11791
             "Dark red rain falls in the Otherworld town's streets. OFF is the game's look. HIGH has more drops and costs more. Only outdoors in the Otherworld town, never under a roof you can see."},
            {"weather", "WEATHER", {{"off", "OFF"}, {"on", "ON"}}, "off", kNeedNone, // port 12312: FALLING ASH + BLOOD RAIN as one line (saved as those two)
             "Falling ash in the fog town and blood rain in the Otherworld town, outdoors. OFF is the game's look."},
            {"rain_colour", "RAIN COLOUR", {{"blood", "BLOOD"}, {"normal", "NORMAL"}, {"butcher", "BUTCHER"}}, "blood", kNeedNone, // port 13409 (port 13410: BUTCHER, was KILLS)
             "BLOOD is the dark red rain. NORMAL is ordinary grey rain. BUTCHER is normal rain, and blood rain once you have beaten the game before and killed 100 or more monsters in this game (the Butcher ending). Only in the Otherworld town, where WEATHER draws rain."},
            {"rain_style", "RAIN STYLE", {{"psp", "PSP"}, {"enhanced", "ENHANCED"}}, "enhanced", kNeedNone, // port 13402: the game's own unused rain (PSP code) or ours
             "PSP is the game's own rain, left unused in its code: 600 thin grey streaks 1.6 m long in a box round the camera, falling straight and fast, and small grey splashes, added over the picture. ENHANCED is ours: fine dark red rain that stops at the ground. Only where WEATHER draws rain."},
            {"hdr_output", "HDR OUTPUT", {{"off", "OFF"}, {"on", "ON"}, {"vivid", "VIVID"}}, "off", kNeedNone, // port 11792
             "Sends the picture to an HDR screen as HDR. ON keeps the game's own colours, VIVID also makes lamps and the flashlight brighter. Needs the VULKAN renderer and HDR turned on in Windows' display settings; shows OFF otherwise."},
            {"cutscene_dof", "CUTSCENE DEPTH OF FIELD", {{"off", "OFF"}, {"low", "LOW"}, {"high", "HIGH"}}, "off", kNeedNone, // port 11793
             "In the game's own cutscenes, what's nearer or farther than what the camera looks at goes softly out of focus, like a film camera. OFF is the game's sharp picture. HIGH blurs more and costs more. Never during play."},
            {"field_of_view", "FIELD OF VIEW", {{"100", "GAME"}, {"105", "105%"}, {"110", "110%"}, {"115", "115%"}, {"120", "120%"}, {"125", "125%"}, {"130", "130%"}}, "100", kNeedNone, // port 11794
             "How much the camera sees in play: GAME is the game's own view, higher shows more around Travis. Cutscenes and menus always keep the game's framing."},
            {"ground_fog", "GROUND FOG", {{"off", "OFF"}, {"low", "LOW"}, {"high", "HIGH"}}, "off", kNeedNone, // port 12304
             "Outdoors, thicker fog lying on the ground and thinning with height, drifting on the wind. LOW is a thin layer, HIGH is deep and thick. Only where the game has fog; its colour stays the game's."},
            {"fog_lights", "LIGHTS IN FOG", {{"off", "OFF"}, {"on", "ON"}}, "off", kNeedNone, // port 12305
             "Lit windows, lamps, screens and other bright things glow softly into the fog around them, more the foggier it is there. Only where the game has fog."},
            {"game_mode", "GAME MODE", {{"normal", "NORMAL"}, {"boss_rush", "BOSS RUSH"}, {"survival", "SURVIVAL"}}, "normal", kNeedBeaten13119, // ports 13102, 13103 (port 13119: locked until the game is finished)
             "BOSS RUSH: New Game goes straight to the six boss fights, one after another (hospital, sanitarium, theater, the butcher at the motel, the motel, the last fight), with every gun, ammo and health items. Leave a boss room after its fight and the next one starts. Your time shows in the corner and the best time is kept. SURVIVAL: New Game starts on the streets with the same guns, and more and more monsters come at once the longer you last; your time and kills show in the corner and the best time is kept. NORMAL is the game's own story. Used at the next New Game, in place of LEVEL SELECT."},
            {"difficulty", "DIFFICULTY", {{"normal", "NORMAL"}, {"nightmare", "NIGHTMARE"}}, "normal", kNeedBeaten13119, // port 13101 (port 13119: locked)
             "NIGHTMARE makes every fight harder: Travis takes twice the damage and monsters and bosses need twice the hits. NORMAL is the game's own. Changes at once, also in a game already going."},
            {"unlockables", "UNLOCKABLES", kOnOff, "1", kNeedBeaten13119, // port 13105 (port 13119: locked until the game is finished) (was 13100's new_game_plus)
             "ON gives every New Game, and every new game from a finished game's save, all the extras you have earned in any save (outfits, weapons like the butcher knife and tesla rifle, the blood options); they are kept in one system save beside your saves. OFF starts without them (they stay earned for later)."},
            {"hd_fonts", "HD FONTS", {{"original", "PS2"}, {"hd", "HD"}}, "hd", kNeedNone, // port 13108 (the game's 11902 line)
             "HD draws all the game's text, PC SETTINGS and the map's words with new sharp letters. PS2 is the game's own letters."},
            {"hd_buttons", "HD BUTTONS", {{"original", "PS2"}, {"hd", "HD"}}, "hd", kNeedNone, // port 13108 (the game's 2803 line)
             "HD draws the button pictures for BUTTON ICONS PLAYSTATION and XBOX sharp. PS2 is how the PS2 draws them."},
            {"performance_overlay", "PERFORMANCE OVERLAY", {{"off", "OFF"}, {"fps", "FPS"}, {"graph", "FPS + GRAPH"}, {"full", "FULL"}}, "off", kNeedNone, // port 12503
             "Shows how the game is running in the top left corner. FPS shows the frame rate, FPS + GRAPH adds the last few seconds of frame times, FULL also shows memory use. OFF hides it (Insert still shows the full counter)."},
            {"device_preset", "PRESET", {{"custom", "CUSTOM"}, {"handheld", "HANDHELD"}, {"balanced", "BALANCED"}, {"high", "HIGH"}}, "custom", kNeedNone, // port 12503 (not stored: worked out from the lines)
             "Sets the graphics lines at once for the kind of PC you play on. HANDHELD is light on battery (FSR, lower shadows, 60 fps), BALANCED is for most PCs, HIGH turns the extras up. CUSTOM means the lines were changed by hand."},
            {"subtitle_size", "SUBTITLE SIZE", {{"game", "GAME"}, {"125", "125%"}, {"150", "150%"}, {"175", "175%"}, {"200", "200%"}}, "game", kNeedNone, // port 12502
             "How big the cutscene subtitles are. GAME is the game's own size; bigger sizes make the letters and their lines larger and keep them at the bottom of the screen."},
            {"subtitle_background", "SUBTITLE BACKGROUND", {{"off", "OFF"}, {"light", "LIGHT"}, {"dark", "DARK"}}, "off", kNeedNone, // port 12502
             "Puts a see-through dark box behind each subtitle line so it is easier to read on bright scenes. LIGHT lets more of the picture through, DARK less. OFF is the game's own look."},
            {"colour_help", "COLOUR HELP", {{"off", "OFF"}, {"red_green", "RED-GREEN"}, {"blue_yellow", "BLUE-YELLOW"}}, "off", kNeedNone, // port 12502
             "Shows coloured words and highlights in the game's text in colours that stay easy to tell apart with red-green or blue-yellow colour blindness. White text never changes. OFF keeps the game's colours."},
            {"mute_in_background", "MUTE IN BACKGROUND", kOnOff, "0", kNeedNone, // port 12501
             "ON makes the game silent while its window isn't the one in use (another window clicked, Alt+Tab, minimized). OFF keeps the sound playing, as before."},
            {"cutscene_volume", "CUTSCENE VOLUME", {{"0", "0%"}, {"10", "10%"}, {"20", "20%"}, {"30", "30%"}, {"40", "40%"}, {"50", "50%"}, {"60", "60%"}, {"70", "70%"}, {"80", "80%"}, {"90", "90%"}, {"100", "100%"}}, "100", kNeedNone, // port 12501
             "How loud cutscenes and movies are: their voices, music and sounds together, as the game keeps them in one track. 100% is the game's own level."},
            {"effects_volume", "EFFECTS VOLUME", {{"0", "0%"}, {"10", "10%"}, {"20", "20%"}, {"30", "30%"}, {"40", "40%"}, {"50", "50%"}, {"60", "60%"}, {"70", "70%"}, {"80", "80%"}, {"90", "90%"}, {"100", "100%"}}, "100", kNeedNone, // port 12501
             "How loud everything else is during play: footsteps, monsters, the radio, doors and menus. 100% is the game's own level."},
            {"music_volume", "MUSIC VOLUME", {{"0", "0%"}, {"10", "10%"}, {"20", "20%"}, {"30", "30%"}, {"40", "40%"}, {"50", "50%"}, {"60", "60%"}, {"70", "70%"}, {"80", "80%"}, {"90", "90%"}, {"100", "100%"}}, "100", kNeedNone, // port 12501
             "How loud the game's music is. 100% is the game's own level, 0% turns the music off."},
            {"save_backups", "SAVE BACKUPS", {{"0", "OFF"}, {"3", "3"}, {"5", "5"}, {"10", "10"}}, "0", kNeedNone, // port 12500
             "Keeps copies of each save before it is saved over, in the saves folder's backups folder. OFF keeps none. 3, 5 or 10 copies of each slot, newest first."},
            {"room_lighting", "ROOM LIGHTING", {{"ps2", "PS2"}, {"psp", "PSP"}}, "ps2", kNeedNone, // port 3075 (2168's option)
             "How the dark rooms themselves are lit: the PS2's darker way, or the PSP's brighter one. The flashlight stays the same."},
            {"shadow_resolution", "SHADOW RESOLUTION", kLowMedHigh, "ps2", kNeedNone, // port 3070; port 3600: every flashlight
             "How fine the flashlight's shadows are. PS2 is the PS2's own; LOW, MEDIUM and HIGH are 2, 3 and 4 times finer."},
            {"shadow_edges", "SHADOW EDGES", {{"ps2", "PS2"}, {"soft", "SOFT"}}, "ps2", kNeedNone, // port 3600 (2173's option)
             "PS2 keeps the shadows' edges blurred as on the PS2. SOFT: sharp near the object, softer farther away. ENHANCED flashlight only."},
            {"shadow_distance", "SHADOW DISTANCE", kOrigLowMedHigh, "original", kNeedNone,
             "How far from you the flashlight's shadows stay firm. PS2 is the PS2's distance; HIGH reaches farthest."},
            {"ps2_softening", ps2xLayout12312On() ? "PS2 SOFTENING" : "SOFTENING", {{"off", "OFF"}, {"on", "ON"}}, "off", kNeedNone, // port 3021 (port 2139's option; port 12312: on Effects, with "PS2")
             "ON blurs fire, ash and other effects slightly, as on a PS2, so their thin edges fade the same way."},
            {"brightness", "BRIGHTNESS", {{"ps2", "PS2"}, {"psp1", "PSP 1"}, {"psp2", "PSP 2"}, {"psp3", "PSP 3"}, {"psp4", "PSP 4"}},
             "ps2", kNeedNone, "The picture as the PS2 draws it, or the PSP version's Brightness slider (1 a little brighter .. 4 the most)."},

            // port 3030 (11-23): the PSP tab's names without "PS2 shows the picture as the PS2 does. PSP 1 to 4 are the PSP version's brightness steps (4 is brightest)." (it's their own tab), every one ON / OFF;
            // PSP MODELS / PSP ANIMATIONS became CHARACTER MODELS (Travis too) and ITEM MODELS
            {"psp_lighting", "LIGHT COLORS", kOnOff, "0", kNeedLight, "ON uses the PSP version's light colors and lamps in every area. From the next area loaded."}, // port 3077
            {"psp_effects", "EFFECTS", kOnOff, "0", kNeedLight, "ON uses the PSP version's fog and glow (bloom). From the next area loaded."},
            {"psp_textures", "TEXTURES", kOnOff, "0", kNeedGeo, "ON uses the PSP version's redrawn textures where they fit. At the next start."},
            {"psp_shadows", "CHARACTER SHADOWS", kOnOff, "0", kNeedNone, "The round shadow under characters. ON: the PSP's, lighter with a hard edge. OFF: the PS2's soft one."},
            {"psp_skydomes", "SKY DOMES", kOnOff, "0", kNeedGeo, "ON adds the night sky domes that only the PSP version has. At the next start."},
            {"psp_movies", "CUTSCENES", kOnOff, "0", kNeedMovies, "ON plays the PSP version's longer ending movies."},
            {"psp_geometry", "GEOMETRY", kOnOff, "0", kNeedGeo, "ON adds the PSP version's extra props to the rooms. You walk through them. At the next start."},
            {"psp_rooms", "ROOMS", kOnOff, "0", kNeedGeo, "ON swaps in the PSP version's whole rooms. You still bump into the PS2's walls. At the next start."},
            // port 3307 (11-24): TRAVIS MODEL and MONSTER MODELS apart from CHARACTER MODELS; ANIMATIONS on its own
            {"psp_travis_model", "TRAVIS MODEL", kOnOff, "0", kNeedGeo, "ON uses the PSP version's Travis, in every outfit. At the next start."},
            {"psp_monster_models", "MONSTER MODELS", kOnOff, "0", kNeedGeo, "ON uses the PSP version's monsters and bosses. At the next start."},
            {"psp_character_models", "CHARACTER MODELS", kOnOff, "0", kNeedGeo, "ON uses the PSP version's cutscene people and the rooms' moving objects. At the next start."},
            {"psp_character_animations", "ANIMATIONS", kOnOff, "0", kNeedGeo, "ON plays the PSP version's animations, some reworked (attacks, runs), on any model. At the next start."},
            {"psp_item_models", "ITEM MODELS", kOnOff, "0", kNeedGeo, "ON uses the PSP version's models for items you pick up and objects in the rooms. At the next start."},
            {"psp_sounds", "SOUNDS", kOnOff, "1", kNeedSound, "The PSP version's sound effects (the PS2's music is kept). Next start."},
{"ps2_fixes", "BUG FIXES", kOnOff, "1", kNeedNone, "Fixes bugs in the PS2 version itself, like the first nurse's blood pool. No PSP files needed. At the next start."},
            // port 7910: AUTO (the default): PLAYSTATION or XBOX 360 by the controller in use (others: XBOX 360)
            {"button_icons", "BUTTON ICONS", {{"original", "PS2"}, {"playstation", "PLAYSTATION"}, {"xbox", "XBOX 360"}, {"auto", "AUTO"}}, "auto", kNeedNone,
             "The button pictures shown in the game's prompts. PS2 is the game's own. AUTO follows the controller you use: PlayStation or Xbox (others get Xbox)."},
            {"skip_intro", "START SKIPS INTRO", kOnOff, "1", kNeedNone, "ON lets Start (Enter) skip the logo movie before the main menu."},
            // port 7931: on the Controls tab (as the game's PC SETTINGS > GAME > Controls); PS2X_7931_OFF=1: not shown
            {"jp_confirm_button", "JAPANESE CONFIRM/CANCEL BUTTON", kOnOff, "0", kNeedNone, "ON: Circle (B on Xbox) confirms and interacts, Cross (A) cancels, like Japanese PlayStation games. OFF: Cross (A) confirms, in every language."},
            {"pickup_3d", "PICKUPS IN 3D", {{"0", "PS2"}, {"1", "ALL"}}, "0", kNeedNone, // port 4900
             "PS2 shows only key items in 3D when you pick them up. ALL shows every item in 3D, as key items are."},
            {"language", "LANGUAGE", [] // port 7930: JAPANESE after ESPANOL (as PC SETTINGS); PS2X_7930_OFF=1: the five
             {
                 std::vector<Choice> v = {{"ask", "ASK AT START"}, {"english", "ENGLISH"}, {"french", "FRANCAIS"}, {"italian", "ITALIANO"}, {"german", "DEUTSCH"}, {"spanish", "ESPANOL"}};
                 const char *e = std::getenv("PS2X_7930_OFF");
                 if (!(e && *e && std::atoi(e) != 0))
                     v.push_back({"japanese", "JAPANESE"});
                 return v;
             }(),
             "ask", kNeedNone, "The game's language, or ASK AT START to choose it on the language screen at boot."},
            {"level_select", "START AREA", levelChoices(), "off", kNeedNone, "For testing: a new game starts in this area. Choose New Game after setting it."},
            {"level_select_items", "STARTING ITEMS", kOnOff, "1", kNeedNone, "With a start area set, begin with the keys, weapons, ammo and health a player would have by then."},
            // port 3801 (11-25): the Linux app's first window; only shown in the Linux app (App::appStart)
            {"app_start", "WHEN THE APP STARTS", {{"ask", "ASK"}, {"launcher", "LAUNCHER"}, {"play", "PLAY"}}, "ask", kNeedNone,
             "ASK shows the Launcher / Play choice when the app starts. LAUNCHER opens these settings first. PLAY starts the game at once.", kAppStart},
            // port 8801: the updater's off switch (update.ini check=); PS2X_8801_OFF=1 turns it off as well
            {"update_check", "CHECK FOR UPDATES", kOnOff, "1", kNeedNone,
             "ON asks GitHub for a newer version when the launcher opens. Nothing is downloaded until you choose Update.", kUpdate},
            // port 13700: RANDOMIZER (randomizer.ini beside sho_pc.ini; read by the game at every New Game)
            {"rando_on", "RANDOMIZER", kOnOff, "0", kNeedNone,
             "ON randomizes every new game you start from now on: one seed per game, kept in its saves, so a save always plays the same world. A game started before stays as it was.", kRando},
            {"rando_items", "ITEMS", {{"off", "OFF"}, {"same", "SAME KIND"}, {"mixed", "MIXED"}}, "same", kNeedNone,
             "SAME KIND: every health item is a random health item, every box of ammo a random kind of ammo. MIXED: any of them can be health or ammo. Notes never move; keys only with KEYS on.", kRando},
            {"rando_weapons", "WEAPONS", {{"off", "OFF"}, {"same", "SAME KIND"}, {"mixed", "MIXED"}}, "same", kNeedNone,
             "SAME KIND: every weapon lying around is a random weapon of its kind (melee stays melee, a gun stays a gun). MIXED: any weapon can be anything, guns included.", kRando},
            {"rando_start", "STARTING WEAPON", {{"off", "OFF"}, {"melee", "MELEE"}, {"gun", "GUN"}, {"any", "ANY"}}, "off", kNeedNone,
             "Travis starts with a weapon in hand, picked by the seed: a melee weapon, a gun with a box of its ammo, or either. OFF starts empty-handed as the game does.", kRando},
            {"rando_rooms", "ROOMS", {{"off", "OFF"}, {"on", "ON"}}, "off", kNeedNone, // port 13704 (takes STARTING WEAPON's place)
             "ON: plain doors lead to other rooms, picked by the seed. Doors only trade places among rooms you can always walk between, and every room stays reachable, so the game can always be finished. Locked doors, story doors and the streets never change.", kRando},
            {"rando_enemies", "MONSTERS", {{"off", "OFF"}, {"area", "SAME AREA"}, {"any", "ANY"}}, "off", kNeedNone, // port 13701
             "SAME AREA: each monster is a random one of those its part of the town has (the hospital's, the sanitarium's...). ANY: any regular monster anywhere. Bosses and story scenes never change.", kRando},
            {"rando_keys", "KEYS", {{"off", "OFF"}, {"on", "ON"}}, "off", kNeedNone, // port 13702
             "Door keys trade places with health and ammo lying nearby, in rooms you can always walk to from where the key was, so a key is never behind its own door. The hospital's keys and the keys at the end of an area have no such spot and stay put.", kRando},
            {"rando_unlocks", "UNLOCKABLES", kOnOff, "0", kNeedNone, // port 13703
             "ON: the unlockable weapons (fire axe, butcher's great sword, Tesla rifle, Lonely Moon gauntlets) can turn up lying in the world. A randomized New Game never starts with your unlocked extras, ON or OFF.", kRando},
            {"rando_seed", "SEED", {{"", "NEW EACH GAME"}}, "", kNeedNone, // port 13703: a text box, up to 16 letters and digits
             "Type up to 16 letters and numbers to play that world (share it to play the same one), or press RANDOM for a new seed. Leave it empty for a new seed every New Game. Each game's seed is also in the spoiler file saves\\randomizer\\seed_<seed>.txt.", kRando},
        };
    }

    // the pages, as kPcBook (port 2703's layout): two columns, headings and option keys
    struct Line
    {
        const char *heading; // a heading, or nullptr
        const char *key;
    };
    struct Page
    {
        const char *name;
        std::vector<Line> cols[2];
    };
    const std::vector<Page> kPages = {
        {"Display & Graphics",
         {{{"Display", nullptr}, {nullptr, "aspect_ratio"}, {nullptr, "window_width"}, {nullptr, "anti_aliasing"}, {nullptr, "upscaling"} /* port 8001: beside RESOLUTION */, {nullptr, "fullscreen"}, {nullptr, "vsync"},
           {nullptr, "fps_limit"}, {nullptr, "frame_pacing"} /* port 8100 */, {nullptr, "fog_resolution"} /* port 8905 */, {nullptr, "brightness"}, {nullptr, "gpu"}}, // port 4897: FAST LOADING gone; port 3061: RANDOM NUMBERS gone; port 3062: + BRIGHTNESS; port 6600: + GPU
          {{"Graphics", nullptr}, {nullptr, "gfx_mode"}, {nullptr, "graphics_api"}, {nullptr, "render_scale"}, /* port 8001: 8000's two lines to Display */ {nullptr, "render_distance"} /* port 6700 */, {nullptr, "flashlight"}, // port 6600: RENDERER is graphics_api
           {nullptr, "room_lighting"}, {nullptr, "shadow_resolution"}, {nullptr, "shadow_edges"}, {nullptr, "shadow_distance"}, // port 3600: + SHADOW EDGES
           // port 3062: BRIGHTNESS to Display
           }}}, // port 3060: SOFTENING to the PS2 tab; port 3072: the HD lines gone (always HD)
        {"PSP",
         {{{"How It Looks", nullptr}, {nullptr, "psp_lighting"}, {nullptr, "psp_effects"}, // port 3077: LIGHT COLORS back
            {nullptr, "psp_textures"},
           {nullptr, "psp_shadows"}, {nullptr, "psp_skydomes"}, {nullptr, "psp_movies"}},
          {{"Rooms And Models", nullptr}, {nullptr, "psp_geometry"}, {nullptr, "psp_rooms"}, {nullptr, "psp_travis_model"},
           {nullptr, "psp_monster_models"}, {nullptr, "psp_character_models"}, {nullptr, "psp_character_animations"}, // port 3307
           {nullptr, "psp_item_models"}, {"Sound", nullptr}, {nullptr, "psp_sounds"}}}},
        {"PS2", // port 3060 (11-23): what only the PS2 version does, as in-game PC SETTINGS' PS2 page
         {{{"How It Looks", nullptr}, {nullptr, "ps2_softening"}}, {}}},
        {"Game",
         {{{"Fixes", nullptr}, {nullptr, "ps2_fixes"}, {"Controls", nullptr}, {nullptr, "button_icons"}, {nullptr, "skip_intro"},
           {"Language", nullptr}, {nullptr, "language"}},
          {{"Items", nullptr}, {nullptr, "pickup_3d"}, // port 4900
           {"Level Select", nullptr}, {nullptr, "level_select"}, {nullptr, "level_select_items"},
           {"Linux App", nullptr}, {nullptr, "app_start"}, {"Updates", nullptr}, {nullptr, "update_check"}}}}, // port 3801; port 8801
    };
    // port 8002: FSR SHARPNESS under UPSCALING. kPages above is left as it is (later ports change its lines); the
    // pages shown are this copy with the line added, and kPages from here on means the copy.
    const std::vector<Page> kPages8002 = []
    {
        std::vector<Page> pages = kPages;
        const char *off8906 = std::getenv("PS2X_8906_OFF"); // port 8906: FOG RESOLUTION gone (PS2X_8906_OFF=1: back)
        const int on8906 = !(off8906 && off8906[0] && off8906[0] != '0'); // port 8906
        for (Page &p : pages) // port 8906
            for (std::vector<Line> &col : p.cols) // port 8906
                for (size_t i = 0; i < col.size(); ++i) // port 8906
                    if (on8906 && !col[i].heading && col[i].key && std::string(col[i].key) == "fog_resolution") // port 8906
                    { // port 8906
                        col.erase(col.begin() + static_cast<std::ptrdiff_t>(i)); // port 8906
                        break; // port 8906
                    } // port 8906
        for (Page &p : pages)
            for (std::vector<Line> &col : p.cols)
                for (size_t i = 0; i < col.size(); ++i)
                    if (!col[i].heading && col[i].key && std::string(col[i].key) == "upscaling")
                    {
                        col.insert(col.begin() + static_cast<std::ptrdiff_t>(i) + 1, Line{nullptr, "fsr_sharpness"});
                        break;
                    }
        for (Page &p : pages) // port 8007: FILM GRAIN under ROOM LIGHTING
            for (std::vector<Line> &col : p.cols)
                for (size_t i = 0; i < col.size(); ++i)
                    if (!col[i].heading && col[i].key && std::string(col[i].key) == "room_lighting")
                    {
                        col.insert(col.begin() + static_cast<std::ptrdiff_t>(i) + 1, Line{nullptr, "film_grain"});
                        break;
                    }
        for (Page &p : pages) // port 11700: AMBIENT OCCLUSION under FILM GRAIN
            for (std::vector<Line> &col : p.cols)
                for (size_t i = 0; i < col.size(); ++i)
                    if (!col[i].heading && col[i].key && std::string(col[i].key) == "film_grain")
                    {
                        col.insert(col.begin() + static_cast<std::ptrdiff_t>(i) + 1, Line{nullptr, "ambient_occlusion"});
                        break;
                    }
        for (Page &p : pages) // port 11720: REFLECTIONS under AMBIENT OCCLUSION
            for (std::vector<Line> &col : p.cols)
                for (size_t i = 0; i < col.size(); ++i)
                    if (!col[i].heading && col[i].key && std::string(col[i].key) == "ambient_occlusion")
                    {
                        col.insert(col.begin() + static_cast<std::ptrdiff_t>(i) + 1, Line{nullptr, "reflections"});
                        break;
                    }
        for (Page &p : pages) // port 11730: COLOR GRADING under REFLECTIONS
            for (std::vector<Line> &col : p.cols)
                for (size_t i = 0; i < col.size(); ++i)
                    if (!col[i].heading && col[i].key && std::string(col[i].key) == "reflections")
                    {
                        col.insert(col.begin() + static_cast<std::ptrdiff_t>(i) + 1, Line{nullptr, "color_grading"});
                        break;
                    }
        for (Page &p : pages) // port 11740: TEXTURE FILTERING under COLOR GRADING
            for (std::vector<Line> &col : p.cols)
                for (size_t i = 0; i < col.size(); ++i)
                    if (!col[i].heading && col[i].key && std::string(col[i].key) == "color_grading")
                    {
                        col.insert(col.begin() + static_cast<std::ptrdiff_t>(i) + 1, Line{nullptr, "texture_filtering"});
                        break;
                    }
        for (Page &p : pages) // port 11750: SHARPENING under TEXTURE FILTERING
            for (std::vector<Line> &col : p.cols)
                for (size_t i = 0; i < col.size(); ++i)
                    if (!col[i].heading && col[i].key && std::string(col[i].key) == "texture_filtering")
                    {
                        col.insert(col.begin() + static_cast<std::ptrdiff_t>(i) + 1, Line{nullptr, "sharpening"});
                        break;
                    }
        for (Page &p : pages) // port 11760: TEXTURE QUALITY under SHARPENING
            for (std::vector<Line> &col : p.cols)
                for (size_t i = 0; i < col.size(); ++i)
                    if (!col[i].heading && col[i].key && std::string(col[i].key) == "sharpening")
                    {
                        col.insert(col.begin() + static_cast<std::ptrdiff_t>(i) + 1, Line{nullptr, "texture_quality"});
                        break;
                    }
        for (Page &p : pages) // port 11770: SURFACE DETAIL under TEXTURE QUALITY
            for (std::vector<Line> &col : p.cols)
                for (size_t i = 0; i < col.size(); ++i)
                    if (!col[i].heading && col[i].key && std::string(col[i].key) == "texture_quality")
                    {
                        col.insert(col.begin() + static_cast<std::ptrdiff_t>(i) + 1, Line{nullptr, "surface_detail"});
                        break;
                    }
        for (Page &p : pages) // port 11780: MODEL ROUNDING under SURFACE DETAIL
            for (std::vector<Line> &col : p.cols)
                for (size_t i = 0; i < col.size(); ++i)
                    if (!col[i].heading && col[i].key && std::string(col[i].key) == "surface_detail")
                    {
                        col.insert(col.begin() + static_cast<std::ptrdiff_t>(i) + 1, Line{nullptr, "model_rounding"});
                        break;
                    }
        for (Page &p : pages) // port 11790: VOLUMETRIC FOG under MODEL ROUNDING
            for (std::vector<Line> &col : p.cols)
                for (size_t i = 0; i < col.size(); ++i)
                    if (!col[i].heading && col[i].key && std::string(col[i].key) == "model_rounding")
                    {
                        col.insert(col.begin() + static_cast<std::ptrdiff_t>(i) + 1, Line{nullptr, "volumetric_fog"});
                        break;
                    }
        for (Page &p : pages) // port 11790: FOG STYLE under VOLUMETRIC FOG
            for (std::vector<Line> &col : p.cols)
                for (size_t i = 0; i < col.size(); ++i)
                    if (!col[i].heading && col[i].key && std::string(col[i].key) == "volumetric_fog")
                    {
                        col.insert(col.begin() + static_cast<std::ptrdiff_t>(i) + 1, Line{nullptr, "fog_style"});
                        break;
                    }
        for (Page &p : pages) // port 11790: DISTANCE FOG QUALITY under FOG STYLE
            for (std::vector<Line> &col : p.cols)
                for (size_t i = 0; i < col.size(); ++i)
                    if (!col[i].heading && col[i].key && std::string(col[i].key) == "fog_style")
                    {
                        col.insert(col.begin() + static_cast<std::ptrdiff_t>(i) + 1, Line{nullptr, "distance_fog"});
                        break;
                    }
        for (Page &p : pages) // port 11791: FALLING ASH under DISTANCE FOG QUALITY
            for (std::vector<Line> &col : p.cols)
                for (size_t i = 0; i < col.size(); ++i)
                    if (!col[i].heading && col[i].key && std::string(col[i].key) == "distance_fog")
                    {
                        col.insert(col.begin() + static_cast<std::ptrdiff_t>(i) + 1, Line{nullptr, "falling_ash"});
                        break;
                    }
        for (Page &p : pages) // port 11791: BLOOD RAIN under FALLING ASH
            for (std::vector<Line> &col : p.cols)
                for (size_t i = 0; i < col.size(); ++i)
                    if (!col[i].heading && col[i].key && std::string(col[i].key) == "falling_ash")
                    {
                        col.insert(col.begin() + static_cast<std::ptrdiff_t>(i) + 1, Line{nullptr, "blood_rain"});
                        break;
                    }
        for (Page &p : pages) // port 11792: HDR OUTPUT under BLOOD RAIN
            for (std::vector<Line> &col : p.cols)
                for (size_t i = 0; i < col.size(); ++i)
                    if (!col[i].heading && col[i].key && std::string(col[i].key) == "blood_rain")
                    {
                        col.insert(col.begin() + static_cast<std::ptrdiff_t>(i) + 1, Line{nullptr, "hdr_output"});
                        break;
                    }
        for (Page &p : pages) // port 11793: CUTSCENE DEPTH OF FIELD under HDR OUTPUT
            for (std::vector<Line> &col : p.cols)
                for (size_t i = 0; i < col.size(); ++i)
                    if (!col[i].heading && col[i].key && std::string(col[i].key) == "hdr_output")
                    {
                        col.insert(col.begin() + static_cast<std::ptrdiff_t>(i) + 1, Line{nullptr, "cutscene_dof"});
                        break;
                    }
        for (Page &p : pages) // port 11794: FIELD OF VIEW under CUTSCENE DEPTH OF FIELD
            for (std::vector<Line> &col : p.cols)
                for (size_t i = 0; i < col.size(); ++i)
                    if (!col[i].heading && col[i].key && std::string(col[i].key) == "cutscene_dof")
                    {
                        col.insert(col.begin() + static_cast<std::ptrdiff_t>(i) + 1, Line{nullptr, "field_of_view"});
                        break;
                    }
        for (Page &p : pages) // port 12304: GROUND FOG under FIELD OF VIEW
            for (std::vector<Line> &col : p.cols)
                for (size_t i = 0; i < col.size(); ++i)
                    if (!col[i].heading && col[i].key && std::string(col[i].key) == "field_of_view")
                    {
                        col.insert(col.begin() + static_cast<std::ptrdiff_t>(i) + 1, Line{nullptr, "ground_fog"});
                        break;
                    }
        for (Page &p : pages) // port 12305: LIGHTS IN FOG under GROUND FOG
            for (std::vector<Line> &col : p.cols)
                for (size_t i = 0; i < col.size(); ++i)
                    if (!col[i].heading && col[i].key && std::string(col[i].key) == "ground_fog")
                    {
                        col.insert(col.begin() + static_cast<std::ptrdiff_t>(i) + 1, Line{nullptr, "fog_lights"});
                        break;
                    }
        return pages;
    }();
#define kPages kPages8002
    // port 9100 (12-12): Display & Graphics split into Video and Graphics, as in-game PC SETTINGS (see
    // ps2_runtime.cpp kPcBook9100 for what goes where; a line in neither list stays, at the end of its old column).
    // PS2X_9100_OFF=1: one Display & Graphics tab, as before.
    const std::vector<Page> kPages9100 = []
    {
        const char *off = std::getenv("PS2X_9100_OFF");
        if (off && off[0] && off[0] != '0')
            return kPages8002;
        std::vector<Page> pages;
        const char *fxOff11795 = std::getenv("PS2X_11795_OFF"); // port 11795
        const bool fx11795 = !(fxOff11795 && fxOff11795[0] && fxOff11795[0] != '0');
        for (const Page &old : kPages8002)
        {
            if (fx11795 && std::string(old.name) == "PSP") // port 11795 (12-24): the Sound group to the left column
            {
                Page psp = old;
                std::vector<Line> &r = psp.cols[1];
                size_t from = r.size();
                for (size_t i = 0; i < r.size() && from == r.size(); ++i)
                    if (r[i].heading && std::string(r[i].heading) == "Sound")
                        from = i;
                size_t to = from;
                while (from < r.size() && to < r.size() && (to == from || !r[to].heading))
                    ++to;
                psp.cols[0].insert(psp.cols[0].end(), r.begin() + from, r.begin() + to);
                r.erase(r.begin() + from, r.begin() + to);
                pages.push_back(psp);
                continue;
            }
            if (std::string(old.name) != "Display & Graphics")
            {
                pages.push_back(old);
                continue;
            }
            std::vector<std::pair<const char *, int>> have; // key (kPages8002's own strings), old column
            for (int c = 0; c < 2; ++c)
                for (const Line &l : old.cols[c])
                    if (!l.heading && l.key)
                        have.push_back({l.key, c});
            std::vector<bool> used(have.size(), false);
            const auto fill = [&](std::vector<Line> &col, const char *heading, std::initializer_list<const char *> want)
            {
                col.push_back(Line{heading, nullptr});
                for (const char *k : want)
                    for (size_t i = 0; i < have.size(); ++i)
                        if (!used[i] && std::string(have[i].first) == k)
                        {
                            col.push_back(Line{nullptr, k});
                            used[i] = true;
                            break;
                        }
            };
            Page video{"Video", {}}, gfx{"Graphics", {}};
            fill(video.cols[0], "Display", {"aspect_ratio", "window_width", "fullscreen", "vsync", "fps_limit", "frame_pacing", "brightness"});
            fill(video.cols[1], "Rendering", {"graphics_api", "gpu", "render_scale", "anti_aliasing", "upscaling", "fsr_sharpness", "fog_resolution"});
            Page fx{"Effects", {}}; // port 11795
            if (fx11795)
            {
                fill(gfx.cols[0], "How It Looks", {"gfx_mode", "flashlight", "room_lighting", "film_grain", "render_distance"});
                fill(fx.cols[0], "Picture", {"color_grading", "sharpening", "hdr_output", "ambient_occlusion", "reflections"});
                fill(fx.cols[0], "Textures And Models", {"texture_filtering", "texture_quality", "surface_detail", "model_rounding"});
                fill(fx.cols[1], "Fog", {"volumetric_fog", "fog_style", "distance_fog", "ground_fog", "fog_lights"}); // (ports 12304 / 12305)
                fill(fx.cols[1], "Weather", {"falling_ash", "blood_rain"});
                fill(fx.cols[1], "Camera", {"cutscene_dof", "field_of_view"});
            }
            else
                fill(gfx.cols[0], "How It Looks", {"gfx_mode", "flashlight", "room_lighting", "film_grain", "ambient_occlusion", "reflections", "color_grading", "texture_filtering", "sharpening", "texture_quality", "surface_detail", "model_rounding", "volumetric_fog", "fog_style", "distance_fog", "falling_ash", "blood_rain", "hdr_output", "cutscene_dof", "field_of_view", "ground_fog", "fog_lights", "render_distance"}); // (port 11700: + AMBIENT OCCLUSION; 11720: + REFLECTIONS; 11730: + COLOR GRADING; 11740: + TEXTURE FILTERING; 11750: + SHARPENING; 11760: + TEXTURE QUALITY; 11770: + SURFACE DETAIL; 11780: + MODEL ROUNDING; 11790: + VOLUMETRIC FOG, FOG STYLE, DISTANCE FOG QUALITY; 11791: + FALLING ASH, BLOOD RAIN; 11792: + HDR OUTPUT; 11793: + CUTSCENE DEPTH OF FIELD; 11794: + FIELD OF VIEW)
            fill(gfx.cols[1], "Shadows", {"shadow_resolution", "shadow_edges", "shadow_distance"});
            for (size_t i = 0; i < have.size(); ++i) // a line in neither list: kept, at the end of its old column
                if (!used[i])
                    (have[i].second == 0 ? video.cols[0] : gfx.cols[0]).push_back(Line{nullptr, have[i].first});
            pages.push_back(video);
            pages.push_back(gfx);
            if (fx11795) // port 11795
                pages.push_back(fx);
        }
        for (Page &pg : pages) // port 12309: FOG AMOUNT under LIGHTS IN FOG
            for (std::vector<Line> &col : pg.cols)
                for (size_t i = 0; i < col.size(); ++i)
                    if (!col[i].heading && col[i].key && std::string(col[i].key) == "fog_lights")
                    {
                        col.insert(col.begin() + static_cast<std::ptrdiff_t>(i) + 1, Line{nullptr, "fog_amount"});
                        break;
                    }
        const char *one12307 = std::getenv("PS2X_12307_OFF"); // port 12307: no TEXTURE QUALITY line
        if (!(one12307 && one12307[0] == '1'))
            for (Page &pg : pages)
                for (std::vector<Line> &col : pg.cols)
                    for (size_t i = 0; i < col.size();)
                        if (!col[i].heading && col[i].key && std::string(col[i].key) == "texture_quality")
                            col.erase(col.begin() + static_cast<std::ptrdiff_t>(i));
                        else
                            ++i;
        if (ps2xLayout12312On()) // port 12312 (12-25), as in-game PC SETTINGS: PS2 SOFTENING last under Picture on
        {                        // Effects (the PS2 tab, then empty, goes); FALLING ASH + BLOOD RAIN are one WEATHER line
            std::vector<Page> l = pages;
            bool placed = false;
            for (Page &pg : l)
                for (std::vector<Line> &col : pg.cols)
                    for (size_t i = 0; i < col.size();)
                    {
                        const std::string k = !col[i].heading && col[i].key ? col[i].key : "";
                        if (k == "ps2_softening" || k == "blood_rain")
                        {
                            col.erase(col.begin() + static_cast<std::ptrdiff_t>(i));
                            continue;
                        }
                        if (k == "falling_ash")
                            col[i].key = "weather";
                        ++i;
                    }
            for (Page &pg : l)
                if (!placed && std::string(pg.name) == "Effects")
                    for (std::vector<Line> &col : pg.cols)
                        for (size_t i = 0; i < col.size() && !placed; ++i)
                            if (col[i].heading && std::string(col[i].heading) == "Picture")
                            {
                                size_t at = i + 1;
                                while (at < col.size() && !col[at].heading)
                                    ++at;
                                col.insert(col.begin() + static_cast<std::ptrdiff_t>(at), Line{nullptr, "ps2_softening"});
                                placed = true;
                            }
            if (placed)
            {
                std::vector<Page> kept;
                for (const Page &pg : l)
                {
                    bool any = false;
                    for (const std::vector<Line> &col : pg.cols)
                        for (const Line &ln : col)
                            any = any || !ln.heading;
                    if (any)
                        kept.push_back(pg);
                }
                pages = kept;
            }
        }
        return pages;
    }();
#undef kPages
#define kPages kPages9100
    // port 12500: the tabs shown are this copy of 9100's, with the lines the 125xx ports add (as in-game PC SETTINGS'
    // kPcBook12500): SAVE BACKUPS (12500) under its own Saves heading on the Game tab, before Linux App.
    void put12500(std::vector<Page> &pages, const char *page, int col, const char *before, const char *heading, std::initializer_list<const char *> keys)
    {
        for (Page &p : pages)
            if (std::string(p.name) == page)
            {
                std::vector<Line> &c = p.cols[col];
                size_t at = c.size();
                for (size_t i = 0; before && i < c.size(); ++i)
                    if (c[i].heading && std::string(c[i].heading) == before)
                    {
                        at = i;
                        break;
                    }
                std::vector<Line> add;
                if (heading)
                    add.push_back(Line{heading, nullptr});
                for (const char *k : keys)
                    add.push_back(Line{nullptr, k});
                c.insert(c.begin() + static_cast<std::ptrdiff_t>(at), add.begin(), add.end());
                return;
            }
    }
    const std::vector<Page> kPages12500 = []
    {
        std::vector<Page> pages = kPages9100;
        put12500(pages, "Game", 1, "Linux App", "Saves", {"save_backups"}); // port 12500
        pages.push_back(Page{"Sound", {}}); // port 12501: a Sound tab, last
        put12500(pages, "Sound", 0, nullptr, "Volume", {"music_volume", "effects_volume", "cutscene_volume", "mute_in_background"}); // port 12501
        put12500(pages, "Sound", 1, nullptr, "Subtitles", {"subtitle_size", "subtitle_background", "colour_help"}); // port 12502
        put12500(pages, "Video", 0, nullptr, "Quick Setup", {"device_preset", "performance_overlay"}); // port 12503: at the end of the first column
        pages.push_back(Page{"Extras", {}}); // port 13100: an Extras tab, last
        put12500(pages, "Extras", 0, nullptr, "Modes", {"unlockables"}); // port 13100, 13105
        if (const char *e13113 = std::getenv("PS2X_13113_OFF"); e13113 && *e13113 == '1') // port 13113: DIFFICULTY is chosen at New Game now
            put12500(pages, "Extras", 0, nullptr, nullptr, {"difficulty"}); // port 13101
        put12500(pages, "Extras", 0, nullptr, nullptr, {"game_mode"}); // port 13102
        if (const char *e = std::getenv("PS2X_13108_OFF"); !(e && *e == '1')) // port 13108: HD Art on the Extras tab
            put12500(pages, "Extras", 1, nullptr, "HD Art", {"hd_fonts", "hd_buttons"});
        {
            const char *e = std::getenv("PS2X_13109_OFF");
            if (!(e && *e == '1') && !(std::getenv("PS2X_13108_OFF") && *std::getenv("PS2X_13108_OFF") == '1')) // port 13109: BUTTON ICONS moved as it is from Game (in place of HD BUTTONS)
            {
                for (Page &p : pages)
                    for (std::vector<Line> &c : p.cols)
                        c.erase(std::remove_if(c.begin(), c.end(), [](const Line &l) { return l.key && std::string(l.key) == "button_icons"; }), c.end());
                for (Page &p : pages)
                    if (std::string(p.name) == "Extras")
                        for (Line &l : p.cols[1])
                            if (l.key && std::string(l.key) == "hd_buttons")
                                l.key = "button_icons";
            }
        }
        return pages;
    }();
#undef kPages
#define kPages kPages12500
    // port 13400 (12-24: "We need the pc settings more organized as well", then "Build it as shown" for the layout
    // in https://claude.ai/artifact/BZ1k3nekPzFDzv7fM6CMXu): the tabs built again from one list, last, as in-game PC SETTINGS
    // (ps2_runtime.cpp kPcBook13400), plus the launcher's own Linux App and Updates on Game. A line the list doesn't
    // name stays, at the end of the page it was on. PS2X_13400_OFF=1: as before.
    // port 14200: no RAIN STYLE / RAIN COLOUR lines (the rain follows your kills after beating the game); PS2X_14200_OFF=1: back
    bool rain14200Off()
    {
        const char *e = std::getenv("PS2X_14200_OFF");
        return e && *e == '1';
    }
    const std::vector<Page> kPages13400 = []
    {
        const std::vector<Page> &src = kPages12500;
        const char *off = std::getenv("PS2X_13400_OFF");
        if (off && *off == '1')
            return src;
        std::vector<std::pair<const char *, const char *>> have; // key, the page it was on (the tables' own strings)
        for (const Page &pg : src)
            for (const std::vector<Line> &col : pg.cols)
                for (const Line &ln : col)
                    if (!ln.heading && ln.key)
                        have.push_back({ln.key, pg.name});
        std::vector<bool> used(have.size(), false);
        const auto find = [&](const std::string &k) -> int
        {
            for (size_t i = 0; i < have.size(); ++i)
                if (!used[i] && k == have[i].first)
                    return static_cast<int>(i);
            return -1;
        };
        if (ps2xMerge14403On() || ps2xPresets15051Gone()) // port 14403: PRESET is GRAPHICS MODE's line now: its own line goes (port 15051: the presets gone)
            for (size_t i = 0; i < have.size(); ++i)
                if (std::string(have[i].first) == "device_preset")
                    used[i] = true;
        std::vector<Page> out;
        const auto group = [&](const char *page, int c, const char *heading, std::initializer_list<const char *> keys)
        {
            Page *pg = nullptr;
            for (Page &p : out)
                if (std::string(p.name) == page)
                    pg = &p;
            if (!pg)
            {
                out.push_back(Page{page, {}});
                pg = &out.back();
            }
            std::vector<Line> add;
            for (const char *k : keys)
            {
                const int i = find(k);
                if (i < 0 || std::string(have[static_cast<size_t>(i)].second) == "Extras") // port 13401: a line on Extras stays there (13109)
                    continue;
                used[static_cast<size_t>(i)] = true;
                add.push_back(Line{nullptr, k});
            }
            if (add.empty())
                return;
            pg->cols[c].push_back(Line{heading, nullptr});
            pg->cols[c].insert(pg->cols[c].end(), add.begin(), add.end());
        };
        const auto copy = [&](const char *name)
        {
            for (const Page &p : src)
                if (std::string(p.name) == name)
                {
                    Page pg{p.name, {}};
                    for (int c = 0; c < 2; ++c)
                    {
                        for (const Line &ln : p.cols[c])
                        {
                            if (ln.heading)
                            {
                                pg.cols[c].push_back(ln);
                                continue;
                            }
                            const int i = ln.key ? find(ln.key) : -1;
                            if (i < 0)
                                continue;
                            used[static_cast<size_t>(i)] = true;
                            pg.cols[c].push_back(ln);
                        }
                        while (!pg.cols[c].empty() && pg.cols[c].back().heading)
                            pg.cols[c].pop_back();
                    }
                    out.push_back(pg);
                    return;
                }
        };
        group("Video", 0, "Screen", {"window_width", "aspect_ratio", "fullscreen", "vsync", "fps_limit", "frame_pacing", "brightness"});
        group("Video", 1, "Performance", {"graphics_api", "gpu", "render_scale", "upscaling", "fsr_sharpness", "anti_aliasing", "performance_overlay"});
        group("Graphics", 0, "Quick Setup", {"device_preset", "gfx_mode"});
        group("Graphics", 0, "Lighting", {"flashlight", "room_lighting", "shadow_resolution", "shadow_edges", "shadow_distance"});
        group("Graphics", 1, "World", {"render_distance", "field_of_view", "texture_filtering", "texture_quality", "surface_detail", "model_rounding"});
        group("Effects", 0, "Picture", {"color_grading", "sharpening", "hdr_output", "film_grain", "ps2_softening", "ambient_occlusion", "reflections", "cutscene_dof"});
        group("Effects", 1, "Atmosphere", {"volumetric_fog", "fog_style", "distance_fog", "fog_amount", "ground_fog", "fog_lights", "weather", "falling_ash", "blood_rain"});
        if (!(std::getenv("PS2X_13402_OFF") && *std::getenv("PS2X_13402_OFF") == '1') && rain14200Off()) // port 13402: RAIN STYLE under WEATHER (or BLOOD RAIN)
            for (Page &p : out)
                if (std::string(p.name) == "Effects")
                {
                    std::vector<Line> &col = p.cols[1];
                    std::ptrdiff_t at = -1;
                    for (size_t i = 0; i < col.size(); ++i)
                        if (!col[i].heading && col[i].key && (std::string(col[i].key) == "blood_rain" || (at < 0 && std::string(col[i].key) == "weather")))
                            at = static_cast<std::ptrdiff_t>(i);
                    if (at >= 0)
                        col.insert(col.begin() + at + 1, Line{nullptr, "rain_style"});
                }
        if (!(std::getenv("PS2X_13409_OFF") && *std::getenv("PS2X_13409_OFF") == '1') && rain14200Off()) // port 13409: RAIN COLOUR under RAIN STYLE (or WEATHER / BLOOD RAIN)
            for (Page &p : out)
                if (std::string(p.name) == "Effects")
                {
                    std::vector<Line> &col = p.cols[1];
                    std::ptrdiff_t at = -1;
                    for (size_t i = 0; i < col.size(); ++i)
                        if (!col[i].heading && col[i].key && (std::string(col[i].key) == "rain_style" || std::string(col[i].key) == "blood_rain" || (at < 0 && std::string(col[i].key) == "weather")))
                            at = static_cast<std::ptrdiff_t>(i);
                    if (at >= 0)
                        col.insert(col.begin() + at + 1, Line{nullptr, "rain_colour"});
                }
        copy("PSP");
        copy("Sound");
        group("Game", 0, "Gameplay", {"ps2_fixes", "pickup_3d"});
        group("Game", 0, "Controls", {"button_icons", "skip_intro"});
        group("Game", 0, "Language", {"language"});
        group("Game", 1, "Saves", {"save_backups"}); // (port 14301: PHOTO MODE removed)
        group("Game", 1, "Level Select", {"level_select", "level_select_items"});
        group("Game", 1, "Linux App", {"app_start"});
        group("Game", 1, "Updates", {"update_check"});
        copy("Extras");
        for (const Page &p : src) // any other tab, as it was
        {
            bool known = false;
            for (const Page &q : out)
                known = known || std::string(q.name) == p.name;
            if (!known)
                copy(p.name);
        }
        for (size_t i = 0; i < have.size(); ++i) // a line the list doesn't name: kept, on the page it was on (else Graphics)
        {
            if (used[i])
                continue;
            Page *to = nullptr;
            for (Page &q : out)
                if (!to && std::string(q.name) == have[i].second)
                    to = &q;
            for (Page &q : out)
                if (!to && std::string(q.name) == "Graphics")
                    to = &q;
            if (!to && !out.empty())
                to = &out.front();
            if (!to)
                return src;
            used[i] = true;
            (to->cols[0].size() <= to->cols[1].size() ? to->cols[0] : to->cols[1]).push_back(Line{nullptr, have[i].first});
        }
        return out;
    }();
#undef kPages
#define kPages kPages13400

    // port 13700: a Randomizer tab, last (its lines kept in randomizer.ini)
    const std::vector<Page> kPages13700 = []
    {
        std::vector<Page> pages = kPages13400; // (laptop: on 13400's tabs)
        pages.push_back(Page{"Randomizer", {}});
        put12500(pages, "Randomizer", 0, nullptr, "Randomizer", {"rando_on", "rando_seed"});
        put12500(pages, "Randomizer", 1, nullptr, "What changes", {"rando_items", "rando_weapons", "rando_rooms", "rando_enemies", "rando_keys", "rando_unlocks"}); // (port 13701: MONSTERS, 13702: KEYS, 13703: UNLOCKABLES, STARTING WEAPON gone, 13704: ROOMS)
        return pages;
    }();
#undef kPages
#define kPages kPages13700

    // port 14509 (12-26: "fuse game and extras tab into just the game tab"): the Extras tab goes; its groups are
    // added under the Game tab's, column for column. PS2X_14509_OFF=1: as before
    const std::vector<Page> kPages14509 = []
    {
        std::vector<Page> pages = kPages13700;
        const char *e = std::getenv("PS2X_14509_OFF");
        if (e && *e == '1')
            return pages;
        Page *game = nullptr;
        size_t extrasAt = pages.size();
        for (size_t i = 0; i < pages.size(); ++i)
        {
            if (std::string(pages[i].name) == "Game")
                game = &pages[i];
            else if (std::string(pages[i].name) == "Extras")
                extrasAt = i;
        }
        if (!game || extrasAt == pages.size())
            return pages;
        for (int c = 0; c < 2; ++c)
            for (const Line &l : pages[extrasAt].cols[c])
                game->cols[c].push_back(l);
        pages.erase(pages.begin() + static_cast<std::ptrdiff_t>(extrasAt));
        return pages;
    }();
#undef kPages
#define kPages kPages14509

    // port 14599 (as ps2_runtime.cpp's): the PSP tab goes; its lines join Graphics (Lighting, World, a Models group),
    // Effects (Picture), Display (a Movies group) and Game (Gameplay: PSP SOUNDS). The picture lines read PS2 / PSP.
    // PS2X_14599_OFF=1: as before
    bool psp14599On()
    {
        const char *e = std::getenv("PS2X_14599_OFF");
        return !(e && *e == '1');
    }
    const std::vector<Page> kPages14599 = []
    {
        std::vector<Page> pages = kPages14509;
        if (!psp14599On())
            return pages;
        size_t pspAt = pages.size();
        for (size_t i = 0; i < pages.size(); ++i)
            if (std::string(pages[i].name) == "PSP")
                pspAt = i;
        if (pspAt == pages.size())
            return pages;
        std::vector<const char *> psp; // (the list's own keys, so the lines outlive this)
        for (int c = 0; c < 2; ++c)
            for (const Line &l : pages[pspAt].cols[c])
                if (!l.heading && l.key)
                    psp.push_back(l.key);
        pages.erase(pages.begin() + static_cast<std::ptrdiff_t>(pspAt));
        std::vector<bool> placed(psp.size(), false);
        const auto put = [&](const char *page, const char *heading, std::initializer_list<const char *> want)
        {
            std::vector<Line> add;
            for (const char *k : want)
                for (size_t i = 0; i < psp.size(); ++i)
                    if (!placed[i] && std::string(psp[i]) == k)
                    {
                        placed[i] = true;
                        add.push_back(Line{nullptr, k});
                    }
            if (add.empty())
                return;
            Page *pg = nullptr;
            for (Page &p : pages)
                if (!pg && std::string(p.name) == page)
                    pg = &p;
            if (!pg)
                pg = &pages.front();
            for (std::vector<Line> &col : pg->cols)
                for (size_t i = 0; i < col.size(); ++i)
                    if (col[i].heading && std::string(col[i].heading) == heading)
                    {
                        size_t end = i + 1;
                        while (end < col.size() && !col[end].heading)
                            ++end;
                        col.insert(col.begin() + static_cast<std::ptrdiff_t>(end), add.begin(), add.end());
                        return;
                    }
            std::vector<Line> &col = pg->cols[0].size() <= pg->cols[1].size() ? pg->cols[0] : pg->cols[1];
            col.push_back(Line{heading, nullptr});
            col.insert(col.end(), add.begin(), add.end());
        };
        put("Graphics", "Lighting", {"psp_lighting", "psp_shadows"});
        put("Graphics", "World", {"psp_geometry", "psp_rooms", "psp_textures", "psp_skydomes"});
        put("Graphics", "Models", {"psp_travis_model", "psp_monster_models", "psp_character_models", "psp_item_models", "psp_character_animations"});
        put("Effects", "Picture", {"psp_effects"});
        put("Video", "Movies", {"psp_movies"});
        put("Game", "Gameplay", {"psp_sounds"});
        for (size_t i = 0; i < psp.size(); ++i) // a PSP line not named above: under Graphics > PSP
            if (!placed[i])
                put("Graphics", "PSP", {psp[i]});
        return pages;
    }();
#undef kPages
#define kPages kPages14599

    // port 15000 (as ps2_runtime.cpp's): no RENDER DISTANCE line; sho_pc.ini gets render_distance=normal
    const std::vector<Page> kPages15000 = []
    {
        std::vector<Page> pages = kPages14599;
        if (!ps2xRenderDist15000Gone())
            return pages;
        for (Page &p : pages)
            for (std::vector<Line> &col : p.cols)
                col.erase(std::remove_if(col.begin(), col.end(), [](const Line &l) { return !l.heading && l.key && std::string(l.key) == "render_distance"; }),
                          col.end());
        return pages;
    }();
#undef kPages
#define kPages kPages15000

    // port 15001 (as ps2_runtime.cpp's): FOG EDGE first under Graphics > World, where RENDER DISTANCE was
    bool fogEdge15001On()
    {
        const char *e = std::getenv("PS2X_15001_OFF");
        return !(e && *e == '1');
    }
    const std::vector<Page> kPages15001 = []
    {
        std::vector<Page> pages = kPages15000;
        if (!fogEdge15001On())
            return pages;
        for (Page &p : pages)
            if (std::string(p.name) == "Graphics")
                for (std::vector<Line> &col : p.cols)
                    for (size_t i = 0; i < col.size(); ++i)
                        if (col[i].heading && std::string(col[i].heading) == "World")
                        {
                            col.insert(col.begin() + static_cast<std::ptrdiff_t>(i + 1), Line{nullptr, "fog_edge"});
                            return pages;
                        }
        for (Page &p : pages) // (no World group: last on Graphics)
            if (std::string(p.name) == "Graphics")
            {
                p.cols[1].push_back(Line{nullptr, "fog_edge"});
                break;
            }
        return pages;
    }();
#undef kPages
#define kPages kPages15001
    // port 14599: the moved picture lines read PS2 / PSP (same 0 / 1 in sho_pc.ini), SOUNDS is PSP SOUNDS
    void psp14599Opts(std::vector<Opt> &opts)
    {
        if (!psp14599On())
            return;
        struct Help
        {
            const char *key, *help;
        };
        static const Help kHelp[] = {
            {"psp_lighting", "PSP uses the PSP version's light colors and lamps in every area. PS2 keeps the PS2's. From the next area loaded."},
            {"psp_effects", "PSP uses the PSP version's fog and glow (bloom). PS2 keeps the PS2's. From the next area loaded."},
            {"psp_textures", "PSP uses the PSP version's redrawn textures where they fit. PS2 keeps the PS2's. At the next start."},
            {"psp_shadows", "The round shadow under characters. PSP: the PSP's, lighter with a hard edge. PS2: the PS2's soft one."},
            {"psp_skydomes", "PSP adds the night sky domes that only the PSP version has. At the next start."},
            {"psp_movies", "PSP plays the PSP version's longer ending movies. PS2 plays the PS2's."},
            {"psp_geometry", "PSP adds the PSP version's extra props to the rooms. You walk through them. At the next start."},
            {"psp_rooms", "PSP swaps in the PSP version's whole rooms. You still bump into the PS2's walls. At the next start."},
            {"psp_travis_model", "PSP uses the PSP version's Travis, in every outfit. At the next start."},
            {"psp_monster_models", "PSP uses the PSP version's monsters and bosses. At the next start."},
            {"psp_character_models", "PSP uses the PSP version's cutscene people and the rooms' moving objects. At the next start."},
            {"psp_character_animations", "PSP plays the PSP version's animations, some reworked (attacks, runs), on any model. At the next start."},
            {"psp_item_models", "PSP uses the PSP version's models for items you pick up and objects in the rooms. At the next start."},
        };
        for (Opt &o : opts)
        {
            if (o.key == "psp_sounds")
                o.label = "PSP SOUNDS";
            if (o.key == "psp_effects")
                o.label = "FOG AND GLOW";
            for (const Help &h : kHelp)
                if (o.key == h.key && o.choices == kOnOff)
                {
                    o.choices = kPs2Psp;
                    o.help = h.help;
                }
        }
    }

    // GRAPHICS MODE (ps2_runtime.cpp kGfxPresets): the switches in its order, -1 = left alone; flashlight -1 = left alone
    const std::array<const char *, 15> kGfxKeys = {"psp_sounds", "ps2_fixes", "psp_geometry", "psp_lighting", "psp_effects", "psp_rooms",
                                                   "psp_shadows", "psp_item_models", "psp_movies", "psp_character_models", "psp_skydomes", "psp_textures", // port 3030: models keys
                                                   "psp_travis_model", "psp_monster_models", "psp_character_animations"}; // port 3307
    // port 3071 (11-23): a mode sets the look as a whole (as ps2_runtime.cpp's): the PSP switches (2 = on when
    // its PSP files are there) and these other lines ("" = left alone). MIX is gone; RECOMMENDED is a first start's.
    const std::array<const char *, 5> kGfxOtherKeys = {"flashlight", "shadow_resolution", "shadow_distance", "ps2_softening", "room_lighting"}; // port 3072: no HD lines; port 3075: + room_lighting
    struct GfxPreset
    {
        const char *name;
        std::array<int, 15> v;
        std::array<const char *, 5> other;
    };
    const GfxPreset kGfxPresets[] = {
        {"PS2", {0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}, {"ps2", "ps2", "original", "on", "ps2"}},
        {"PSP", {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, {"psp", "ps2", "original", "off", "psp"}},
        // port 9613 (12-17): RECOMMENDED leaves PSP GEOMETRY (psp_geometry) off for now, as ps2_runtime.cpp's
        {"RECOMMENDED", {2, 1, 0, 0, 2, 0, 0, 0, 2, 0, 2, 0, 0, 0, 0}, {"enhanced", "x3", "high", "off", "ps2"}}, // (port 3307: + Travis, monsters, animations: the PS2's)
    };
    constexpr int kGfxNumPresets = static_cast<int>(sizeof(kGfxPresets) / sizeof(kGfxPresets[0]));
    constexpr int kGfxRecommended = kGfxNumPresets - 1;

    // ------------------------------------------------------------------ the launcher's state
    struct App
    {
        fs::path dir, ini_path, gamedata, gameExe;
        Ini ini;
        std::vector<Opt> opts;
        std::map<std::string, std::string> value; // key -> the value shown (a Choice value)
        std::set<std::string> changed;             // keys to write on Save / Play
        // the disc
        fs::path disc;           // the image the game will use ("" = none found)
        std::string discWhy;     // why it isn't usable ("" = it is)
        std::string discFrom;    // where it was found
        bool discOk = false;
        char typed[2048] = "";   // the Disc tab's path box
        // the PSP files (next to the disc)
        bool have[6] = {true, false, false, false, false, false}; // (port 13119: + kNeedBeaten13119)
        std::string status;      // the line under the buttons
        double statusAt = 0.0;
        bool quit = false;
        // port 3010: Import PSP Files and the PSP geometry pak rebuilt at Play when the PSP settings changed.
        // port 7920: both from this folder's tools\ alone (tools\import_psp.bat, tools\psp_check.bat, tools\psp_tool.exe,
        // put there by build.bat); the project folder (two up) is no longer used for them
        fs::path tools;          // <this folder>\tools
        bool pspTools = false;   // tools\import_psp.bat and tools\psp_tool.exe are there (Import PSP Files on)
        bool jobPicked = false;  // port 7920: the import running was given a PSP copy (Choose PSP Copy...)
        intptr_t job = 0;        // the import / rebuild running (0 = none); the window is locked meanwhile
        int jobThen = 0;         // when it ends: 1 look at the PSP files again, 2 also start the game, 3 icons (7401)
        // port 3800: the Controls tab (controls.ini, next to sho_pc.ini)
        std::string ctlKey[24], ctlPad[24]; // per action: names, comma-separated ("" = nothing)
        bool ctlChanged = false;
        int ctlWait = -1;                   // the line waiting for its key / button (-1 = none)
        bool ctlWaitPad = false, ctlAdd = false, ctlReleased = false;
        bool ctlSettle = false;             // a binding just ended: nothing reacts until every key / button is up
        double ctlWaitAt = 0.0;
        // port 3801: the Linux app's Launcher / Play choice
        fs::path startChoicePath; // start_choice.txt beside the launcher: ask, launcher or play
        bool appStart = false;    // WHEN THE APP STARTS shown (the Linux app: APPIMAGE set, --ask, or the file there)
        fs::path updateIniPath;   // port 8801: update.ini beside the launcher (check=, repo=)
        // port 13304: the Mods tab (mods\ beside the game, mods\mod_order.txt)
        std::vector<Ps2xModInfo13300> mods; // in load order: top wins
        bool modsLoaded = false, modsAllOff = false, modsOrderFile = false, modsChanged = false;
    };

    // port 3801: WHEN THE APP STARTS, read from / written to start_choice.txt (one word). Not in sho_pc.ini: the game
    // writes that file anew from its own settings when PC SETTINGS are saved, and would drop the line
    std::string readStartChoice(const App &a)
    {
        std::ifstream in(a.startChoicePath);
        std::string w;
        in >> w;
        w = lower(trim(w));
        return w == "launcher" || w == "play" ? w : "ask";
    }
    bool writeStartChoice(const App &a, const std::string &v, std::string &why)
    {
        std::ofstream out(a.startChoicePath, std::ios::binary | std::ios::trunc);
        out << v << "\n";
        out.close();
        if (!out)
        {
            why = "Couldn't write " + u8(a.startChoicePath);
            return false;
        }
        return true;
    }
    bool hiddenKey(const App &a, const char *key) { return key && std::strcmp(key, "app_start") == 0 && !a.appStart; }

    // port 8801: update.ini beside the launcher, its own file as start_choice.txt (the game writes sho_pc.ini anew):
    //   check=1   CHECK FOR UPDATES (0 = never asks GitHub)
    //   repo=JawsoTW/Silent-Hill-Origins-Native-Port   the GitHub repository whose releases are looked at ("" = none)
    std::map<std::string, std::string> readUpdateIni(const App &a)
    {
        std::map<std::string, std::string> m = {{"check", "1"}, {"repo", SHO_UPDATE_REPO}, {"test_source", ""}, {"test_version", ""}}; // (port 8803: test_source, 8805: test_version)
        std::ifstream in(a.updateIniPath, std::ios::binary);
        std::string line;
        while (std::getline(in, line))
        {
            line = trim(line);
            const size_t eq = line.find('=');
            if (line.empty() || line[0] == '#' || line[0] == ';' || eq == std::string::npos)
                continue;
            m[lower(trim(line.substr(0, eq)))] = trim(line.substr(eq + 1));
        }
        return m;
    }
    bool writeUpdateIni(const App &a, const std::string &check, std::string &why)
    {
        const std::map<std::string, std::string> m = readUpdateIni(a);
        std::ofstream out(a.updateIniPath, std::ios::binary | std::ios::trunc);
        out << "# port 8801: the launcher's updater. check=0: never ask GitHub for a newer version\r\n"
            << "check=" << check << "\r\n"
            << "# the GitHub repository (owner/name) whose newest release is looked at; empty = none\r\n"
            << "repo=" << m.at("repo") << "\r\n";
        if (!m.at("test_source").empty()) // port 8803: kept when there (testing only)
            out << "# port 8803: TESTING ONLY - a folder standing in for GitHub (its latest.json + zip)\r\n"
                << "test_source=" << m.at("test_source") << "\r\n";
        if (!m.at("test_version").empty()) // port 8805: kept when there (testing only)
            out << "# port 8805: TESTING ONLY - this launcher pretends to be this version (removed after an update)\r\n"
                << "test_version=" << m.at("test_version") << "\r\n";
        out.close();
        if (!out)
        {
            why = "Couldn't write " + u8(a.updateIniPath);
            return false;
        }
        return true;
    }

    // port 13700: randomizer.ini beside sho_pc.ini (the game reads it at every New Game and writes last_seed=):
    //   randomizer=0/1, items=off/same/mixed, weapons=off/same/mixed, start=off/melee/gun/any, seed=0 or a number
    fs::path randoPath13700(const App &a) { return a.ini.path.parent_path() / "randomizer.ini"; }
    // port 13703: a seed as the game keeps it: up to 16 letters A-Z and digits, upper case; "0" = none (a new one each game)
    std::string cleanSeed13703(const std::string &in)
    {
        std::string out;
        for (char c : in)
        {
            c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
            if (((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9')) && out.size() < 16u)
                out += c;
        }
        return out.find_first_not_of('0') == std::string::npos ? std::string() : out;
    }
    std::string randomSeed13703()
    {
        static const char kChars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
        std::random_device rd;
        std::mt19937_64 gen((static_cast<uint64_t>(rd()) << 32) ^ rd() ^ static_cast<uint64_t>(std::chrono::steady_clock::now().time_since_epoch().count()));
        std::string s;
        for (int i = 0; i < 16; ++i)
            s += kChars[gen() % 36u];
        return s;
    }
    std::map<std::string, std::string> readRando13700(const App &a)
    {
        std::map<std::string, std::string> m = {{"randomizer", "0"}, {"items", "same"}, {"weapons", "same"}, {"start", "off"}, {"enemies", "off"}, {"keys", "off"}, {"rooms", "off"}, {"unlockables", "off"}, {"seed", "0"}, {"last_seed", "0"}};
        std::ifstream in(randoPath13700(a), std::ios::binary);
        std::string line;
        while (std::getline(in, line))
        {
            const size_t hash = line.find('#');
            if (hash != std::string::npos)
                line = line.substr(0, hash);
            line = trim(line);
            const size_t eq = line.find('=');
            if (line.empty() || eq == std::string::npos)
                continue;
            m[lower(trim(line.substr(0, eq)))] = lower(trim(line.substr(eq + 1)));
        }
        return m;
    }
    std::string randoValue13700(const App &a, const Opt &o)
    {
        std::map<std::string, std::string> m = readRando13700(a);
        if (o.key == "rando_on")
            return m["randomizer"] == "1" || m["randomizer"] == "on" ? "1" : "0";
        if (o.key == "rando_seed") // port 13703: the seed text itself ("" = a new one every game)
            return cleanSeed13703(m["seed"]);
        if (o.key == "rando_unlocks") // port 13703
            return m["unlockables"] == "on" || m["unlockables"] == "1" ? "1" : "0";
        const std::string v = m[o.key.substr(6)]; // rando_items -> items
        for (const Choice &c : o.choices)
            if (c.value == v)
                return v;
        return o.def;
    }
    bool writeRando13700(App &a, std::string &why)
    {
        const std::map<std::string, std::string> m = readRando13700(a);
        const std::string typed = cleanSeed13703(a.value["rando_seed"]); // port 13703
        const std::string seed = typed.empty() ? "0" : typed;
        const std::string lastSeed = cleanSeed13703(m.at("last_seed"));
        std::ofstream out(randoPath13700(a), std::ios::binary | std::ios::trunc);
        const char *nl = a.ini.crlf ? "\r\n" : "\n";
        out << "# Silent Hill: Origins -- RANDOMIZER (port 13700). Read at every New Game; a game already started keeps the" << nl
            << "# seed and modes it was started with (they are in its save)." << nl
            << "randomizer=" << (a.value["rando_on"] == "1" ? "1" : "0") << "  # 1 = new games are randomized, 0 = the game as it was made" << nl
            << "items=" << a.value["rando_items"] << "  # off, same (health stays health, ammo stays ammo), mixed (any health item or ammo)" << nl
            << "weapons=" << a.value["rando_weapons"] << "  # off, same (melee stays melee, a gun stays a gun), mixed (any weapon)" << nl
            << "start=off  # (port 13703: the launcher no longer offers a starting weapon) off, melee, gun, any" << nl
            << "enemies=" << a.value["rando_enemies"] << "  # off, area (each monster a random one of those its area has), any (any regular monster); bosses never change" << nl // port 13701
            << "keys=" << a.value["rando_keys"] << "  # off, on (door keys trade places with health/ammo in rooms you can always walk to from the key's own spot)" << nl // port 13702
            << "rooms=" << a.value["rando_rooms"] << "  # off, on (plain doors lead to other rooms; only where every room can still be reached)" << nl // port 13704
            << "unlockables=" << (a.value["rando_unlocks"] == "1" ? "on" : "off") << "  # off, on (the unlocked special weapons can lie in the world; a randomized New Game never hands them over)" << nl // port 13703
            << "seed=" << seed << "  # 0 = a new seed every New Game, or up to 16 letters/digits = always this seed (share it to play the same world)" << nl
            << "last_seed=" << (lastSeed.empty() ? std::string("0") : lastSeed) << "  # written by the game: the seed of the last New Game (put it in seed= to play it again)" << nl;
        out.close();
        if (!out)
        {
            why = "Couldn't write " + u8(randoPath13700(a));
            return false;
        }
        return true;
    }

    const Opt *findOpt(const App &a, const std::string &key)
    {
        for (const Opt &o : a.opts)
            if (o.key == key)
                return &o;
        return nullptr;
    }

    // a read value as one of the option's choices: the same spellings the game accepts (numbers as the index for
    // the named ones, "1" for hd, psp1 .. psp4 or 1 .. 4 for brightness ...)
    std::string normalise(const Opt &o, const std::string &raw)
    {
        if (o.key == "render_distance" && ps2xRenderDist15000Gone()) // port 15000: always NORMAL
            return "normal";
        std::string t = lower(trim(raw));
        t.erase(std::remove_if(t.begin(), t.end(), [](unsigned char c) { return std::isspace(c); }), t.end());
        if (o.kind == kGpu) // port 6600: a chip that isn't here any more shows as AUTOMATIC (as the game uses it)
        {
            const ps2x::gpu::Chip *chip = ps2x::gpu::find(t);
            return chip ? chip->key : "auto";
        }
        if (o.kind == kApi) // port 6600: one this system doesn't have: OPENGL (as the game)
            return ps2x::gpu::apiKey(ps2x::gpu::apiFromKey(t));
        for (const Choice &c : o.choices)
            if (t == lower(c.value))
                return c.value;
        if (o.key == "color_grading" && !t.empty() && !(std::getenv("PS2X_14404_OFF") && *std::getenv("PS2X_14404_OFF") == '1')) // port 14404: any look is ENHANCED
            return t == "off" || t == "0" ? "off" : "enhanced";
        if ((o.key == "music_volume" || o.key == "effects_volume" || o.key == "cutscene_volume") && !t.empty() && std::isdigit(static_cast<unsigned char>(t[0])) &&
            !(std::getenv("PS2X_14402_OFF") && *std::getenv("PS2X_14402_OFF") == '1') && !(std::getenv("PS2X_14400_OFF") && *std::getenv("PS2X_14400_OFF") == '1')) // port 14402: any whole percent
            return std::to_string(std::clamp(std::atoi(t.c_str()), 0, 100));
        if (o.key == "fullscreen" && !t.empty()) // port 6602: on / off / borderless / exclusive written by hand, or an old 1
            return t == "exclusive" ? "2" : (t == "borderless" || t == "on") ? "1" : t == "off" ? "0" : std::to_string(std::clamp(std::atoi(t.c_str()), 0, 2));
        if (o.choices == kOnOff && !t.empty()) // (port 3030: "psp" / "on" too, for the PSP tab's old PS2 / PSP lines)
            return t == "psp" || t == "on" || std::atoi(t.c_str()) != 0 ? "1" : "0";
        if (o.choices == kPs2Psp && !t.empty()) // port 3020: "psp" / "ps2" written by hand, or any number (SHADOW STYLE, LIGHTING, ...)
            return t == "psp" || std::atoi(t.c_str()) != 0 ? "1" : "0";
        if (o.key == "flashlight" && !t.empty()) // port 2153: the old 0 .. 3 / original / bright (BRIGHT is ENHANCED now)
            return t == "0" || t == "original" ? "ps2" : t == "3" ? "psp" : "enhanced";
        if (o.key == "shadow_resolution") // port 3600: an older value (low / medium / high / original / a number) is turned over by FLASHLIGHT in loadAll
            return "ps2";
        if (o.key == "brightness" && !t.empty())
        {
            const int n = std::clamp(std::atoi(t.c_str()), 0, 4);
            return n == 0 ? "ps2" : "psp" + std::to_string(n);
        }
        if (o.key.rfind("hd_", 0) == 0)
            return t == "1" ? "hd" : "original";
        if (o.key == "button_icons" && (t == "ps"))
            return "playstation";
        if (o.key == "button_icons" && t == "3") // port 7910
            return "auto";
        if (o.key == "button_icons" && t.rfind("xbox", 0) == 0)
            return "xbox";
        if (o.key == "language" && !t.empty() && std::isdigit(static_cast<unsigned char>(t[0])))
        {
            const int n = std::atoi(t.c_str());
            return n >= 0 && n < 5 ? o.choices[static_cast<size_t>(n) + 1].value : "ask";
        }
        if (o.key == "random" && t == "original")
            return "accurate";
        if (!t.empty() && std::isdigit(static_cast<unsigned char>(t[0])))
        {
            const int n = std::atoi(t.c_str());
            if (n >= 0 && static_cast<size_t>(n) < o.choices.size())
                return o.choices[static_cast<size_t>(n)].value;
        }
        return o.def;
    }

    bool usable(const App &a, const Opt &o) { return a.have[o.need]; }

    // a switch's state as the game counts it (one without its PSP files counts as off)
    bool switchOn(const App &a, const std::string &key)
    {
        const Opt *o = findOpt(a, key);
        return o && usable(a, *o) && a.value.at(key) == "1";
    }

    bool gfxAvailable(const App &a, const GfxPreset &p)
    {
        for (size_t i = 0; i < kGfxKeys.size(); ++i)
            if (p.v[i] == 1)
                if (const Opt *o = findOpt(a, kGfxKeys[i]); o && !usable(a, *o))
                    return false;
        return true;
    }

    bool switchUsable(const App &a, const std::string &key) // port 3071
    {
        const Opt *o = findOpt(a, key);
        return o && usable(a, *o);
    }

    int gfxNow(const App &a)
    {
        for (int m = 0; m < kGfxNumPresets; ++m)
        {
            const GfxPreset &p = kGfxPresets[m];
            if (!gfxAvailable(a, p))
                continue;
            bool match = true;
            for (size_t i = 0; i < kGfxKeys.size() && match; ++i)
                match = p.v[i] < 0 || switchOn(a, kGfxKeys[i]) == (p.v[i] == 2 ? switchUsable(a, kGfxKeys[i]) : p.v[i] != 0); // port 3071
            for (size_t i = 0; i < kGfxOtherKeys.size() && match; ++i) // port 3071 (was the flashlight's old number only)
                match = !*p.other[i] || a.value.at(kGfxOtherKeys[i]) == p.other[i];
            if (match)
                return m;
        }
        return -1;
    }

    void setValue(App &a, const std::string &key, const std::string &v)
    {
        if (a.value[key] != v)
        {
            a.value[key] = v;
            a.changed.insert(key);
        }
    }

    void gfxApply(App &a, int m)
    {
        const GfxPreset &p = kGfxPresets[m];
        for (size_t i = 0; i < kGfxKeys.size(); ++i)
            if (p.v[i] >= 0)
                setValue(a, kGfxKeys[i], (p.v[i] == 2 ? switchUsable(a, kGfxKeys[i]) : p.v[i] != 0) ? "1" : "0"); // port 3071: 2 = on when usable
        for (size_t i = 0; i < kGfxOtherKeys.size(); ++i) // port 3071
            if (*p.other[i])
                setValue(a, kGfxOtherKeys[i], p.other[i]);
        // port 15052: the added graphics options back to their first choice (off / the game's own), as the game's
        // ps2xGfxExtrasOff15052; display lines and the Game tab left alone. PS2X_15052_OFF=1: left alone
        static const bool on15052 = !(std::getenv("PS2X_15052_OFF") && *std::getenv("PS2X_15052_OFF") == '1');
        static const char *const kExtras15052[] = {"ambient_occlusion", "reflections", "color_grading", "texture_filtering", "sharpening",
                                                   "texture_quality", "surface_detail", "model_rounding", "volumetric_fog", "fog_style",
                                                   "fog_amount", "distance_fog", "ground_fog", "fog_lights", "fog_edge", "falling_ash",
                                                   "blood_rain", "weather", "cutscene_dof", "field_of_view", "outdoor_light", "raytraced_shadows"};
        if (on15052)
            for (const char *k : kExtras15052)
                for (const Opt &o : a.opts)
                    if (o.key == k && !o.choices.empty())
                        setValue(a, k, o.choices[0].value);
    }

    // port 12503: PRESET: the launcher's words for each preset line's values (ps2x_preset_12503.h's fields, in the game's
    // numbers), which preset the lines now match (-1: CUSTOM), and a preset put on the lines
    std::string preset12503Word(int field, int v)
    {
        static const std::vector<std::vector<const char *>> kWords = {
            {"off", "fxaa", "ssaa1.5", "ssaa2", "smaa"},
            {"off", "fsr_quality", "fsr_balanced", "fsr_performance", "fsr_ultra_quality"},
            {"ps2", "x2", "x3", "x4"},
            {"original", "low", "medium", "high"},
            {"off", "low", "high"},
            {"off", "low", "high"},
            {"off", "low", "high"},
            {"original", "high"},
            {"off", "2x", "4x", "8x", "16x"},
            {"normal", "x2", "x3", "zone"},
        };
        if (field == kPreset12503Fps)
            return v == 0 ? "unlimited" : std::to_string(v);
        if (field < 0 || field >= static_cast<int>(kWords.size()) || v < 0 || v >= static_cast<int>(kWords[field].size()))
            return "";
        return kWords[field][v];
    }
    int preset12503Now(const App &a)
    {
        if (!ps2xPreset12503Available())
            return -1;
        for (int p = 0; p < kPreset12503Count; ++p)
        {
            bool match = true;
            for (int f = 0; f < kPreset12503Fields && match; ++f)
            {
                const int v = ps2xPreset12503Value(p, f);
                const auto it = a.value.find(ps2xPreset12503IniKey(f));
                if (v >= 0)
                    match = it != a.value.end() && it->second == preset12503Word(f, v);
            }
            if (match)
                return p;
        }
        return -1;
    }
    void preset12503Apply(App &a, int p)
    {
        for (int f = 0; f < kPreset12503Fields; ++f)
        {
            const int v = ps2xPreset12503Value(p, f);
            if (v >= 0 && a.value.count(ps2xPreset12503IniKey(f)))
                setValue(a, ps2xPreset12503IniKey(f), preset12503Word(f, v));
        }
    }
    // port 14403: PRESET = GRAPHICS MODE + the device presets (as ps2_runtime.cpp's): 0 PS2, 1 PSP, 2 .. 4 HANDHELD /
    // BALANCED / HIGH (RECOMMENDED's look with its shadow lines left to the preset, + that preset's lines); -1 CUSTOM
    bool gfxLook14403(const App &a, int m, bool shadowsFree)
    {
        const GfxPreset &p = kGfxPresets[m];
        if (!gfxAvailable(a, p))
            return false;
        for (size_t i = 0; i < kGfxKeys.size(); ++i)
            if (p.v[i] >= 0 && switchOn(a, kGfxKeys[i]) != (p.v[i] == 2 ? switchUsable(a, kGfxKeys[i]) : p.v[i] != 0))
                return false;
        for (size_t i = 0; i < kGfxOtherKeys.size(); ++i)
        {
            if (shadowsFree && (std::string(kGfxOtherKeys[i]) == "shadow_resolution" || std::string(kGfxOtherKeys[i]) == "shadow_distance"))
                continue;
            if (*p.other[i] && a.value.at(kGfxOtherKeys[i]) != p.other[i])
                return false;
        }
        return true;
    }
    int merged14403Now(const App &a)
    {
        if (gfxLook14403(a, 0, false))
            return kMerge14403Ps2;
        if (gfxLook14403(a, 1, false))
            return kMerge14403Psp;
        const int p = preset12503Now(a);
        return p >= 0 && gfxLook14403(a, kGfxRecommended, true) ? kMerge14403Handheld + p : -1;
    }
    bool merged14403Available(const App &a, int c)
    {
        return gfxAvailable(a, kGfxPresets[c < kMerge14403Handheld ? c : kGfxRecommended]);
    }
    void merged14403Apply(App &a, int c)
    {
        gfxApply(a, c < kMerge14403Handheld ? c : kGfxRecommended);
        if (c >= kMerge14403Handheld)
            preset12503Apply(a, c - kMerge14403Handheld);
    }

    // the sizes offered for an aspect ratio: the ini's resolutions_<aspect>= line (the game writes the ones the
    // screen reports), else kPcAspects' own
    std::vector<std::pair<int, int>> sizesFor(const App &a, const std::string &aspect)
    {
        std::vector<std::pair<int, int>> out;
        if (const auto line = a.ini.get("resolutions_" + aspect))
        {
            size_t at = 0;
            while (at < line->size())
            {
                size_t comma = line->find(',', at);
                if (comma == std::string::npos)
                    comma = line->size();
                const std::string item = lower(trim(line->substr(at, comma - at)));
                int w = 0, h = 0;
                if (std::sscanf(item.c_str(), "%dx%d", &w, &h) == 2 && w > 0 && h > 0 &&
                    std::find(out.begin(), out.end(), std::make_pair(w, h)) == out.end())
                    out.push_back({w, h});
                at = comma + 1;
            }
        }
        if (out.empty())
            for (const AspectDef &d : kAspects)
                if (aspect == d.name)
                    out = d.fallback;
        return out;
    }

    // ------------------------------------------------------------------ the disc and the PSP files
    // the disc the game will use, in port 1009's order (standaloneSetup): iso= in sho_pc.ini, gamedata\Silent Hill
    // Origins.iso, any .iso in gamedata
    void findDisc(App &a)
    {
        std::error_code ec;
        a.disc.clear();
        a.discFrom.clear();
        const std::string iso = a.ini.get("iso").value_or("");
        if (!iso.empty() && discIsDrive13200(fromU8(iso))) // port 13200: the PS2 disc in the DVD drive
            a.disc = fromU8(iso), a.discFrom = "the DVD drive (iso= in sho_pc.ini)";
        else if (!iso.empty() && fs::is_regular_file(fromU8(iso), ec))
            a.disc = fromU8(iso), a.discFrom = "iso= in sho_pc.ini";
        else if (fs::is_regular_file(a.gamedata / "Silent Hill Origins.iso", ec))
            a.disc = a.gamedata / "Silent Hill Origins.iso", a.discFrom = "the gamedata folder";
        else
            for (const auto &e : fs::directory_iterator(a.gamedata, ec))
                if (e.is_regular_file(ec) && lower(e.path().extension().string()) == ".iso")
                {
                    a.disc = e.path(), a.discFrom = "the gamedata folder";
                    break;
                }
        a.discOk = false;
        a.discWhy.clear();
        if (a.disc.empty())
            a.discWhy = !iso.empty() ? "the disc in sho_pc.ini (" + iso + ") isn't there any more" : "no disc image found";
        else
            a.discOk = ps2xIsoCheck(a.disc, a.discWhy);
        if (!a.disc.empty())
            std::snprintf(a.typed, sizeof a.typed, "%s", u8(a.disc).c_str());

        // the PSP files Import PSP Files makes, in psp\ next to the disc image (the game looks there: ps2_iso.cpp).
        // Port 3305: ones an older Import left next to the disc (sound\SH_psp_v2.pak, psp_lighting.txt,
        // psp_room_light.bin, movies\STAT*.PSS, with their stamps) are moved there once
        const fs::path discDir = (a.disc.empty() || discIsDrive13200(a.disc)) ? a.gamedata : a.disc.parent_path(); // (13200: a drive's are in gamedata)
        const fs::path base = discDir / "psp";
        {
            const char *const moves[][2] = {{"sound/SH_psp_v2.pak", "SH_psp_v2.pak"}, {"sound/SH_psp_v2.pak.stamp", "SH_psp_v2.pak.stamp"},
                                            {"psp_lighting.txt", "psp_lighting.txt"}, {"psp_lighting.txt.stamp", "psp_lighting.txt.stamp"},
                                            {"psp_room_light.bin", "psp_room_light.bin"}, {"psp_room_light.bin.stamp", "psp_room_light.bin.stamp"},
                                            {"movies/STATGN.PSS", "movies/STATGN.PSS"}, {"movies/STATGW.PSS", "movies/STATGW.PSS"},
                                            {"movies/STATBN.PSS", "movies/STATBN.PSS"}, {"movies/STATBW.PSS", "movies/STATBW.PSS"},
                                            {"movies/STATUN.PSS", "movies/STATUN.PSS"}, {"movies/STATUW.PSS", "movies/STATUW.PSS"},
                                            {"movies/movies.stamp", "movies/movies.stamp"}};
            for (const auto &m : moves)
            {
                std::error_code e2;
                const fs::path from = discDir / m[0], to = base / m[1];
                if (fs::is_regular_file(from, e2) && !fs::exists(to, e2))
                {
                    fs::create_directories(to.parent_path(), e2);
                    fs::rename(from, to, e2);
                    if (!e2)
                        std::printf("[launcher] moved %s to %s (port 3305)\n", u8(from).c_str(), u8(to).c_str());
                }
            }
        }
        // port 3303 / 3304: the one PSP data file with every option (psp\SH_psp_v2.pak, port 3302); its stamp says
        // whether a PSP copy went in (without one it holds only the PS2 bug fixes)
        const bool v2 = fs::is_regular_file(base / "SH_psp_v2.pak", ec);
        bool v2Psp = false;
        if (v2)
        {
            std::ifstream st(base / "SH_psp_v2.pak.stamp");
            const std::string text((std::istreambuf_iterator<char>(st)), std::istreambuf_iterator<char>());
            v2Psp = text.find("\"psp\"") != std::string::npos;
        }
        a.have[kNeedSound] = v2Psp;
        a.have[kNeedGeo] = v2Psp;
        a.have[kNeedLight] = fs::is_regular_file(base / "psp_lighting.txt", ec);
        a.have[kNeedMovies] = true;
        for (const char *n : {"STATGN.PSS", "STATGW.PSS", "STATBN.PSS", "STATBW.PSS", "STATUN.PSS", "STATUW.PSS"})
            a.have[kNeedMovies] = a.have[kNeedMovies] && fs::is_regular_file(base / "movies" / n, ec);
        { // port 13119: Extras' modes need the game finished once (13105's system save, as the game reads it)
            fs::path saves = a.dir / "gamedata" / "saves";
            for (const char *name : {"PS2X_SAVE_DIR", "PS2X_MC_ROOT"})
                if (const char *e = std::getenv(name); e && *e)
                {
                    saves = fs::path(e);
                    break;
                }
            std::ifstream sys(saves / "system.sav");
            std::string line;
            int cleared = 0;
            while (std::getline(sys, line))
                if (line.rfind("cleared ", 0) == 0)
                    cleared = std::atoi(line.c_str() + 8);
            const char *off = std::getenv("PS2X_13119_OFF");
            a.have[kNeedBeaten13119] = cleared >= 1 || (off && *off == '1');
        }
    }

    // a disc chosen in the Disc tab: checked, kept as iso= (written at once, as sho.exe's own picker does)
    void useDisc(App &a, const fs::path &p)
    {
        std::string why;
        const bool drive = discIsDrive13200(p); // port 13200: a drive is kept as it was named ("drive", "D:")
        if (!ps2xIsoCheck(p, why))
        {
            a.status = (drive ? "The disc drive " + u8(p) : u8(p.filename())) + " " + why + ".";
            a.statusAt = GetTime();
            return;
        }
        std::error_code ec;
        if (drive)
        {
            a.ini.set("iso", u8(p));
            std::string err;
            a.status = a.ini.save(err) ? "The game plays from the disc in your DVD drive (kept as iso=" + u8(p) + " in sho_pc.ini)." : err;
            a.statusAt = GetTime();
            findDisc(a);
            return;
        }
        const fs::path abs = fs::absolute(p, ec);
        a.ini.set("iso", u8(abs));
        std::string err;
        a.status = a.ini.save(err) ? "Disc chosen: " + u8(abs.filename()) + " (kept as iso= in sho_pc.ini)." : err;
        a.statusAt = GetTime();
        findDisc(a);
    }

    bool chooseDisc(App &a, const std::string &why)
    {
        fs::path start = a.disc.empty() ? a.gamedata : a.disc.parent_path();
        std::error_code ec;
        if (!fs::is_directory(start, ec))
            start = a.dir;
        const fs::path p = ps2xPickIso(start, why);
        if (p.empty())
            return false;
        useDisc(a, p);
        return a.discOk;
    }

    void loadAll(App &a)
    {
        a.ini.load();
        a.value.clear();
        a.changed.clear();
        for (const Opt &o : a.opts)
        {
            if (o.kind == kGfxMode)
                continue;
            if (o.kind == kAppStart) // port 3801
            {
                a.value[o.key] = readStartChoice(a);
                continue;
            }
            if (o.kind == kUpdate) // port 8801
            {
                a.value[o.key] = readUpdateIni(a)["check"] == "0" ? "0" : "1";
                continue;
            }
            if (o.kind == kRando) // port 13700
            {
                a.value[o.key] = randoValue13700(a, o);
                continue;
            }
            if (o.kind == kResolution)
            {
                const int w = std::atoi(a.ini.get("window_width").value_or("1280").c_str());
                const int h = std::atoi(a.ini.get("window_height").value_or("720").c_str());
                a.value[o.key] = std::to_string(w > 0 ? w : 1280) + "x" + std::to_string(h > 0 ? h : 720);
                continue;
            }
            auto raw = a.ini.get(o.key);
            if (!raw && o.key == "psp_character_models") // port 3030: an older sho_pc.ini's PSP ANIMATIONS / PSP MODELS
                raw = a.ini.get("psp_animations");
            if (!raw && (o.key == "psp_travis_model" || o.key == "psp_monster_models")) // port 3307: they follow CHARACTER MODELS
            {
                raw = a.ini.get("psp_character_models");
                if (!raw)
                    raw = a.ini.get("psp_animations");
                if (raw)
                    a.changed.insert(o.key); // written on Save / Play, so the game reads the same
            }
            if (!raw && o.key == "psp_item_models")
                raw = a.ini.get("psp_models");
            a.value[o.key] = raw ? normalise(o, *raw) : o.def;
        }
        a.value["weather"] = a.value["falling_ash"] != "off" || a.value["blood_rain"] != "off" ? "on" : "off"; // port 12312
        if (auto raw = a.ini.get("shadow_resolution")) // port 3600: as the game: before 2172 only ENHANCED used it (high = HIGH, others MEDIUM)
        {
            const std::string t = lower(trim(*raw));
            if (t != "ps2" && t != "x2" && t != "x3" && t != "x4")
                a.value["shadow_resolution"] = a.value["flashlight"] == "enhanced" ? (t == "high" || t == "3" ? "x4" : "x3") : "ps2";
        }
        findDisc(a);
    }

    bool ctlSave(App &a, std::string &why); // port 3800

    bool saveMods13304(App &a, std::string &why); // port 13304 (with the Mods tab)
    bool saveAll(App &a)
    {
        bool randoChanged = false; // port 13700
        for (const std::string &k : a.changed)
        {
            if (k == "weather") // port 12312: saved as FALLING ASH and BLOOD RAIN (11791's HIGH when on)
            {
                const char *lv = a.value[k] == "on" ? "high" : "off";
                a.ini.set("falling_ash", lv);
                a.ini.set("blood_rain", lv);
                continue;
            }
            if (k == "window_width")
            {
                int w = 0, h = 0;
                if (std::sscanf(a.value[k].c_str(), "%dx%d", &w, &h) == 2)
                {
                    a.ini.set("window_width", std::to_string(w));
                    a.ini.set("window_height", std::to_string(h));
                }
                continue;
            }
            const Opt *o = findOpt(a, k);
            if (o && !usable(a, *o)) // a switch without its files: kept as saved (0168)
                continue;
            if (o && o->kind == kAppStart) // port 3801: its own file
            {
                std::string why;
                if (!writeStartChoice(a, a.value[k], why))
                {
                    a.status = why;
                    a.statusAt = GetTime();
                    return false;
                }
                continue;
            }
            if (o && o->kind == kRando) // port 13700: its own file, written once after this loop
            {
                randoChanged = true;
                continue;
            }
            if (o && o->kind == kUpdate) // port 8801: its own file
            {
                std::string why;
                if (!writeUpdateIni(a, a.value[k], why))
                {
                    a.status = why;
                    a.statusAt = GetTime();
                    return false;
                }
                continue;
            }
            a.ini.set(k, a.value[k]);
        }
        std::string why;
        if (randoChanged && !writeRando13700(a, why)) // port 13700
        {
            a.status = why;
            a.statusAt = GetTime();
            return false;
        }
        if (!a.ini.save(why))
        {
            a.status = why;
            a.statusAt = GetTime();
            return false;
        }
        a.changed.clear();
        // port 13304: the Mods tab's choices into mods\mod_order.txt
        if (a.modsChanged && !saveMods13304(a, why))
        {
            a.status = why;
            a.statusAt = GetTime();
            return false;
        }
        // port 6600: Windows' own GPU setting for sho.exe follows the GPU line (OpenGL and DirectX 9 can't pick a
        // chip themselves). Only with two chips or more, so a one-chip PC's Windows setting is never touched
        if (ps2x::gpu::list().size() > 1 && !ps2x::gpu::off())
        {
            const ps2x::gpu::Chip *chip = ps2x::gpu::find(a.value["gpu"]);
            if (!ps2x::gpu::setWindowsPreference(a.gameExe, chip ? chip : ps2x::gpu::fastest(), why))
            {
                a.status = why;
                a.statusAt = GetTime();
                return false;
            }
        }
        if (a.ctlChanged && !ctlSave(a, why)) // port 3800
        {
            a.status = why;
            a.statusAt = GetTime();
            return false;
        }
        return true;
    }

    // ------------------------------------------------------------------ the window
    // the PC SETTINGS look (ports 2704-2706): a dark blood-red stained surface, the page as old paper-coloured ink
    void applyStyle(float scale)
    {
        ImGuiStyle &s = ImGui::GetStyle();
        ImGui::StyleColorsDark(&s);
        s.WindowRounding = 0.0f;
        s.FrameRounding = 3.0f;
        s.TabRounding = 3.0f;
        s.GrabRounding = 3.0f;
        s.FramePadding = ImVec2(10.0f, 6.0f);
        s.ItemSpacing = ImVec2(10.0f, 8.0f);
        s.WindowPadding = ImVec2(24.0f, 18.0f);
        s.ScaleAllSizes(scale);
        auto c = [](int r, int g, int b, int a = 255) { return ImVec4(r / 255.0f, g / 255.0f, b / 255.0f, a / 255.0f); };
        ImVec4 *col = s.Colors;
        col[ImGuiCol_Text] = c(232, 222, 202);
        col[ImGuiCol_TextDisabled] = c(130, 112, 100);
        col[ImGuiCol_WindowBg] = c(22, 9, 8);
        col[ImGuiCol_ChildBg] = c(34, 14, 12, 230);
        col[ImGuiCol_PopupBg] = c(30, 12, 10, 255);
        col[ImGuiCol_Border] = c(110, 40, 32, 160);
        col[ImGuiCol_FrameBg] = c(58, 20, 17);
        col[ImGuiCol_FrameBgHovered] = c(92, 28, 23);
        col[ImGuiCol_FrameBgActive] = c(120, 34, 27);
        col[ImGuiCol_Button] = c(84, 24, 20);
        col[ImGuiCol_ButtonHovered] = c(124, 34, 27);
        col[ImGuiCol_ButtonActive] = c(150, 40, 30);
        col[ImGuiCol_Header] = c(96, 28, 23);
        col[ImGuiCol_HeaderHovered] = c(124, 34, 27);
        col[ImGuiCol_HeaderActive] = c(150, 40, 30);
        col[ImGuiCol_Tab] = c(48, 17, 14);
        col[ImGuiCol_TabHovered] = c(124, 34, 27);
        col[ImGuiCol_TabSelected] = c(110, 30, 24);
        col[ImGuiCol_TabSelectedOverline] = c(210, 160, 120);
        col[ImGuiCol_TabDimmed] = c(40, 14, 12);
        col[ImGuiCol_TabDimmedSelected] = c(90, 26, 21);
        col[ImGuiCol_Separator] = c(120, 50, 40);
        col[ImGuiCol_NavCursor] = c(235, 190, 140);
        col[ImGuiCol_CheckMark] = c(235, 190, 140);
        col[ImGuiCol_SliderGrab] = c(200, 120, 90);
        col[ImGuiCol_ScrollbarBg] = c(22, 9, 8);
        col[ImGuiCol_ScrollbarGrab] = c(84, 24, 20);
    }

    // a serif font from the system for the "old book" feel; ImGui's own if none is there
    void loadFont()
    {
        ImGuiIO &io = ImGui::GetIO();
        const char *const fonts[] = {
#if defined(_WIN32)
            "C:\\Windows\\Fonts\\georgia.ttf", "C:\\Windows\\Fonts\\times.ttf", "C:\\Windows\\Fonts\\segoeui.ttf",
#else
            "/usr/share/fonts/truetype/dejavu/DejaVuSerif.ttf", "/usr/share/fonts/TTF/DejaVuSerif.ttf",
            "/usr/share/fonts/dejavu-serif-fonts/DejaVuSerif.ttf",
#endif
        };
        std::error_code ec;
        for (const char *f : fonts)
            if (fs::is_regular_file(f, ec))
                if (ImFont *font = io.Fonts->AddFontFromFileTTF(f, 20.0f))
                {
                    io.FontDefault = font;
                    return;
                }
    }

    const char *g_help = nullptr; // the help line: the option under the mouse / the controller's cursor

    // port 3065 (11-23: "Also the PC Settings isn't translating"): the launcher in the language chosen on its
    // LANGUAGE line (English for ASK AT START), at once when that line changes. Every word it shows is looked up
    // here by its English text when it's drawn (as the game's PC SETTINGS, port 3064, whose words these are too);
    // what it writes to sho_pc.ini and its --check report stay English. Not in the table: numbers, sizes, PS2 / PSP,
    // the LEVEL SELECT area names, messages with a file's name or an error in them (only their fixed start would
    // differ). The font is a Windows one (Georgia / Times / Segoe UI), which has every accented letter used here.
    struct LauncherTr
    {
        const char *en;
        const char *tr[4]; // French, Italian, German, Spanish
    };
    const LauncherTr kLauncherTr[] = {
        {"PC SETTINGS", {"RÉGLAGES PC", "IMPOSTAZIONI PC", "PC-EINSTELLUNGEN", "AJUSTES DE PC"}},
        {"DISPLAY & GRAPHICS", {"AFFICHAGE & GRAPHISMES", "SCHERMO E GRAFICA", "ANZEIGE & GRAFIK", "PANTALLA Y GRÁFICOS"}},
        {"GAME", {"JEU", "GIOCO", "SPIEL", "JUEGO"}},
        {"DISPLAY", {"AFFICHAGE", "SCHERMO", "ANZEIGE", "PANTALLA"}},
        {"GRAPHICS", {"GRAPHISMES", "GRAFICA", "GRAFIK", "GRÁFICOS"}},
        {"HOW IT LOOKS", {"APPARENCE", "ASPETTO", "AUSSEHEN", "ASPECTO"}},
        {"ROOMS AND MODELS", {"PIÈCES ET MODÈLES", "STANZE E MODELLI", "RÄUME UND MODELLE", "SALAS Y MODELOS"}},
        {"SOUND", {"SON", "AUDIO", "TON", "SONIDO"}},
        {"FIXES", {"CORRECTIFS", "CORREZIONI", "KORREKTUREN", "CORRECCIONES"}},
        {"CONTROLS", {"COMMANDES", "COMANDI", "STEUERUNG", "CONTROLES"}},
        {"LANGUAGE", {"LANGUE", "LINGUA", "SPRACHE", "IDIOMA"}},
        {"LEVEL SELECT", {"CHOIX DU NIVEAU", "SELEZIONE LIVELLO", "LEVELAUSWAHL", "SELECCIÓN DE NIVEL"}},
        {"SAVES", {"SAUVEGARDES", "SALVATAGGI", "SPIELSTÄNDE", "PARTIDAS"}}, // port 12500
        {"SOUND", {"SON", "AUDIO", "TON", "SONIDO"}}, // port 12501
        {"VOLUME", {"VOLUME", "VOLUME", "LAUTSTÄRKE", "VOLUMEN"}}, // port 12501
        {"SUBTITLES", {"SOUS-TITRES", "SOTTOTITOLI", "UNTERTITEL", "SUBTÍTULOS"}}, // port 12502
        {"QUICK SETUP", {"RÉGLAGE RAPIDE", "IMPOSTAZIONE RAPIDA", "SCHNELLEINSTELLUNG", "AJUSTE RÁPIDO"}}, // port 12503
        {"ASPECT RATIO", {"FORMAT D'IMAGE", "PROPORZIONI", "SEITENVERHÄLTNIS", "RELACIÓN DE ASPECTO"}},
        {"RESOLUTION", {"RÉSOLUTION", "RISOLUZIONE", "AUFLÖSUNG", "RESOLUCIÓN"}},
        {"RENDER SCALE", {"ÉCHELLE DE RENDU", "SCALA DI RENDERING", "RENDERSKALIERUNG", "ESCALA DE RENDERIZADO"}},
        {"FPS LIMIT", {"LIMITE DE FPS", "LIMITE FPS", "FPS-LIMIT", "LÍMITE DE FPS"}},
        {"RENDERER", {"MOTEUR DE RENDU", "MOTORE GRAFICO", "RENDERER", "RENDERIZADOR"}},
        {"AUTOMATIC", {"AUTOMATIQUE", "AUTOMATICO", "AUTOMATISCH", "AUTOMÁTICO"}}, // port 6600
        {" (NOT READY YET)", {" (PAS ENCORE PRÊT)", " (NON ANCORA PRONTO)", " (NOCH NICHT FERTIG)", " (AÚN NO DISPONIBLE)"}}, // port 6600
        {"Which graphics system draws the game. OPENGL works everywhere; the others come in later updates. At the next start.", // port 6600
         {"Le système graphique qui dessine le jeu. OPENGL marche partout ; les autres arrivent dans de prochaines mises à jour. Au prochain démarrage.",
          "Il sistema grafico che disegna il gioco. OPENGL funziona ovunque; gli altri arrivano nei prossimi aggiornamenti. Al prossimo avvio.",
          "Welches Grafiksystem das Spiel zeichnet. OPENGL läuft überall; die anderen kommen mit späteren Updates. Beim nächsten Start.",
          "El sistema gráfico que dibuja el juego. OPENGL funciona en todas partes; los demás llegan en próximas actualizaciones. En el próximo inicio."}},
        {"Which graphics chip draws the game. AUTOMATIC picks the fastest one. At the next start.", // port 6600
         {"La puce graphique qui dessine le jeu. AUTOMATIQUE prend la plus rapide. Au prochain démarrage.",
          "Il chip grafico che disegna il gioco. AUTOMATICO sceglie il più veloce. Al prossimo avvio.",
          "Welcher Grafikchip das Spiel zeichnet. AUTOMATISCH nimmt den schnellsten. Beim nächsten Start.",
          "El chip gráfico que dibuja el juego. AUTOMÁTICO elige el más rápido. En el próximo inicio."}},
        {"FULLSCREEN", {"PLEIN ÉCRAN", "SCHERMO INTERO", "VOLLBILD", "PANTALLA COMPLETA"}},
        {"FLASHLIGHT", {"LAMPE TORCHE", "TORCIA", "TASCHENLAMPE", "LINTERNA"}},
        {"SOFTENING", {"ADOUCISSEMENT", "AMMORBIDIMENTO", "WEICHZEICHNUNG", "SUAVIZADO"}},
        {"SHADOW DISTANCE", {"DISTANCE DES OMBRES", "DISTANZA OMBRE", "SCHATTENDISTANZ", "DISTANCIA DE SOMBRAS"}},
        {"ROOM LIGHTING", {"ÉCLAIRAGE DES PIÈCES", "LUCE DELLE STANZE", "RAUMLICHT", "LUZ DE LAS SALAS"}}, // port 3075
        {"SHADOW RESOLUTION", {"RÉSOLUTION DES OMBRES", "RISOLUZIONE OMBRE", "SCHATTENAUFLÖSUNG", "RESOLUCIÓN DE SOMBRAS"}},
        {"RANDOM NUMBERS", {"NOMBRES ALÉATOIRES", "NUMERI CASUALI", "ZUFALLSZAHLEN", "NÚMEROS ALEATORIOS"}},
        {"FAST LOADING", {"CHARGEMENT RAPIDE", "CARICAMENTO RAPIDO", "SCHNELLES LADEN", "CARGA RÁPIDA"}},
        {"START SKIPS INTRO", {"START PASSE L'INTRO", "START SALTA L'INTRO", "START ÜBERSPRINGT INTRO", "START SALTA LA INTRO"}},
        {"PICKUPS IN 3D", {"OBJETS RAMASSÉS EN 3D", "OGGETTI RACCOLTI IN 3D", "FUNDSTÜCKE IN 3D", "OBJETOS RECOGIDOS EN 3D"}}, // port 4900
        {"ITEMS", {"OBJETS", "OGGETTI", "GEGENSTÄNDE", "OBJETOS"}}, // port 4900: the Game page's heading
        {"ALL", {"TOUS", "TUTTI", "ALLE", "TODOS"}}, // port 4900
        {"HD FONTS", {"POLICES HD", "CARATTERI HD", "HD-SCHRIFTEN", "FUENTES HD"}},
        {"HD BUTTONS", {"BOUTONS HD", "PULSANTI HD", "HD-TASTEN", "BOTONES HD"}},
        {"HD MENU BACKGROUNDS", {"FONDS DE MENU HD", "SFONDI MENU HD", "HD-MENÜHINTERGRÜNDE", "FONDOS DE MENÚ HD"}},
        {"BRIGHTNESS", {"LUMINOSITÉ", "LUMINOSITÀ", "HELLIGKEIT", "BRILLO"}},
        {"SOUNDS", {"SONS", "SUONI", "GERÄUSCHE", "SONIDOS"}},
        {"LIGHTING", {"ÉCLAIRAGE", "ILLUMINAZIONE", "BELEUCHTUNG", "ILUMINACIÓN"}},
        {"EFFECTS", {"EFFETS", "EFFETTI", "EFFEKTE", "EFECTOS"}},
        {"GEOMETRY", {"GÉOMÉTRIE", "GEOMETRIA", "GEOMETRIE", "GEOMETRÍA"}},
        {"BUG FIXES", {"CORRECTIFS DE BUGS", "CORREZIONI DI BUG", "FEHLERKORREKTUREN", "CORRECCIÓN DE ERRORES"}},
        {"GRAPHICS MODE", {"MODE GRAPHIQUE", "MODALITÀ GRAFICA", "GRAFIKMODUS", "MODO GRÁFICO"}},
        {"ROOMS", {"PIÈCES", "STANZE", "RÄUME", "SALAS"}},
        {"SHADOWS", {"OMBRES", "OMBRE", "SCHATTEN", "SOMBRAS"}},
        {"ITEM MODELS", {"MODÈLES D'OBJETS", "MODELLI OGGETTI", "OBJEKTMODELLE", "MODELOS DE OBJETOS"}},
        {"CHARACTER MODELS", {"MODÈLES DES PERSONNAGES", "MODELLI PERSONAGGI", "FIGURENMODELLE", "MODELOS DE PERSONAJES"}},
        {"TRAVIS MODEL", {"MODÈLE DE TRAVIS", "MODELLO DI TRAVIS", "TRAVIS-MODELL", "MODELO DE TRAVIS"}},
        {"MONSTER MODELS", {"MODÈLES DES MONSTRES", "MODELLI MOSTRI", "MONSTERMODELLE", "MODELOS DE MONSTRUOS"}},
        {"ANIMATIONS", {"ANIMATIONS", "ANIMAZIONI", "ANIMATIONEN", "ANIMACIONES"}}, // port 3307
        {"SKY DOMES", {"DÔMES CÉLESTES", "VOLTE CELESTI", "HIMMELSKUPPELN", "BÓVEDAS CELESTES"}},
        {"TEXTURES", {"TEXTURES", "TEXTURE", "TEXTUREN", "TEXTURAS"}},
        {"BUTTON ICONS", {"ICÔNES DES BOUTONS", "ICONE PULSANTI", "TASTENSYMBOLE", "ICONOS DE BOTONES"}},
        {"CUTSCENES", {"CINÉMATIQUES", "FILMATI", "ZWISCHENSEQUENZEN", "CINEMÁTICAS"}},
        {"STARTING ITEMS", {"OBJETS DE DÉPART", "OGGETTI INIZIALI", "STARTGEGENSTÄNDE", "OBJETOS INICIALES"}},
        {"THEN CHOOSE NEW GAME", {"PUIS CHOISIR NOUVELLE PARTIE", "POI SCEGLI NUOVA PARTITA", "DANN NEUES SPIEL WÄHLEN", "LUEGO ELIGE PARTIDA NUEVA"}},
        {"OFF (NORMAL START)", {"NON (DÉBUT NORMAL)", "NO (INIZIO NORMALE)", "AUS (NORMALER START)", "NO (INICIO NORMAL)"}},
        {"ON", {"OUI", "SÌ", "AN", "SÍ"}},
        {"OFF", {"NON", "NO", "AUS", "NO"}},
        {"BORDERLESS", {"SANS BORDURE", "SENZA BORDI", "RAHMENLOS", "SIN BORDES"}}, // port 6602
        {"EXCLUSIVE", {"EXCLUSIF", "ESCLUSIVO", "EXKLUSIV", "EXCLUSIVO"}},
        {"  (THE SCREEN'S SIZE)", {"  (TAILLE DE L'ÉCRAN)", "  (DIMENSIONE DELLO SCHERMO)", "  (BILDSCHIRMGRÖSSE)", "  (TAMAÑO DE LA PANTALLA)"}},
        {"The size of the game's window, or of the screen with EXCLUSIVE, from the sizes your monitor supports. BORDERLESS always uses the screen's own size.",
         {"La taille de la fenêtre du jeu, ou de l'écran en EXCLUSIF, parmi celles que gère votre moniteur. SANS BORDURE prend toujours la taille de l'écran.",
          "La dimensione della finestra del gioco, o dello schermo con ESCLUSIVO, tra quelle supportate dal monitor. SENZA BORDI usa sempre la dimensione dello schermo.",
          "Die Größe des Spielfensters, oder des Bildschirms bei EXKLUSIV, aus den Größen, die dein Monitor kann. RAHMENLOS nimmt immer die Größe des Bildschirms.",
          "El tamaño de la ventana del juego, o de la pantalla con EXCLUSIVO, entre los que admite tu monitor. SIN BORDES usa siempre el tamaño de la pantalla."}},
        {"OFF plays in a window the size of RESOLUTION. BORDERLESS fills the screen at its own size. EXCLUSIVE switches the screen itself to RESOLUTION.",
         {"NON joue dans une fenêtre de la taille de RÉSOLUTION. SANS BORDURE remplit l'écran à sa propre taille. EXCLUSIF passe l'écran lui-même en RÉSOLUTION.",
          "NO gioca in una finestra grande come RISOLUZIONE. SENZA BORDI riempie lo schermo alla sua dimensione. ESCLUSIVO porta lo schermo stesso a RISOLUZIONE.",
          "AUS spielt in einem Fenster in der Größe von AUFLÖSUNG. RAHMENLOS füllt den Bildschirm in seiner eigenen Größe. EXKLUSIV stellt den Bildschirm selbst auf AUFLÖSUNG um.",
          "NO juega en una ventana del tamaño de RESOLUCIÓN. SIN BORDES llena la pantalla a su propio tamaño. EXCLUSIVO cambia la propia pantalla a RESOLUCIÓN."}},
        {"PS2", {"PS2", "PS2", "PS2", "PS2"}},
        {"ENHANCED", {"AMÉLIORÉ", "MIGLIORATO", "VERBESSERT", "MEJORADO"}},
        {"FAST", {"RAPIDE", "VELOCE", "SCHNELL", "RÁPIDO"}},
        {"ACCURATE", {"PRÉCIS", "PRECISO", "GENAU", "PRECISO"}},
        {"LOW", {"BAS", "BASSO", "NIEDRIG", "BAJO"}},
        {"MEDIUM", {"MOYEN", "MEDIO", "MITTEL", "MEDIO"}},
        {"HIGH", {"ÉLEVÉ", "ALTO", "HOCH", "ALTO"}},
        {"GTAO HALF", {"GTAO DEMI", "GTAO METÀ", "GTAO HALB", "GTAO MEDIO"}}, // port 12300
        {"GTAO FULL", {"GTAO COMPLET", "GTAO PIENO", "GTAO VOLL", "GTAO COMPLETO"}}, // port 12300
        {"IN ROOMS", {"DANS LES PIÈCES", "NELLE STANZE", "IN RÄUMEN", "EN SALAS"}},
        {"ASK AT START", {"DEMANDER AU DÉMARRAGE", "CHIEDI ALL'AVVIO", "BEIM START FRAGEN", "PREGUNTAR AL INICIAR"}},
        {"CUSTOM", {"PERSONNALISÉ", "PERSONALIZZATO", "BENUTZERDEFINIERT", "PERSONALIZADO"}},
        {"RECOMMENDED", {"RECOMMANDÉ", "CONSIGLIATO", "EMPFOHLEN", "RECOMENDADO"}},
        {"UNLIMITED", {"ILLIMITÉ", "ILLIMITATO", "UNBEGRENZT", "ILIMITADO"}},
        {"(RESTART)", {"(REDÉMARRER)", "(RIAVVIARE)", "(NEUSTART)", "(REINICIAR)"}},
        {"(ALONE THIS RUN)", {"(SEUL CETTE FOIS)", "(SOLO QUESTA VOLTA)", "(DIESMAL ALLEIN)", "(SOLO ESTA VEZ)"}},
        {" OF ", {" SUR ", " DI ", " VON ", " DE "}},
        {"FRANCAIS", {"FRANÇAIS", "FRANÇAIS", "FRANÇAIS", "FRANÇAIS"}},
        {"ESPANOL", {"ESPAÑOL", "ESPAÑOL", "ESPAÑOL", "ESPAÑOL"}},
        {"  PC SETTINGS", {"  RÉGLAGES PC", "  IMPOSTAZIONI PC", "  PC-EINSTELLUNGEN", "  AJUSTES DE PC"}},
        {"Display & Graphics", {"Affichage & graphismes", "Schermo e grafica", "Anzeige & Grafik", "Pantalla y gráficos"}},
        {"Game", {"Jeu", "Gioco", "Spiel", "Juego"}},
        {"Disc", {"Disque", "Disco", "Disc", "Disco"}},
        {"Display", {"Affichage", "Schermo", "Anzeige", "Pantalla"}},
        {"Saves", {"Sauvegardes", "Salvataggi", "Spielstände", "Partidas"}}, // port 12500
        {"Sound", {"Son", "Audio", "Ton", "Sonido"}}, // port 12501
        {"Volume", {"Volume", "Volume", "Lautstärke", "Volumen"}}, // port 12501
        {"Subtitles", {"Sous-titres", "Sottotitoli", "Untertitel", "Subtítulos"}}, // port 12502
        {"Quick Setup", {"Réglage rapide", "Impostazione rapida", "Schnelleinstellung", "Ajuste rápido"}}, // port 12503
        {"Graphics", {"Graphismes", "Grafica", "Grafik", "Gráficos"}},
        {"Video", {"Vidéo", "Video", "Video", "Vídeo"}}, // port 9100
        {"Effects", {"Effets", "Effetti", "Effekte", "Efectos"}}, // port 11795
        {"Picture", {"Image", "Immagine", "Bild", "Imagen"}}, // port 11795
        {"Textures And Models", {"Textures et modèles", "Texture e modelli", "Texturen und Modelle", "Texturas y modelos"}}, // port 11795
        {"Fog", {"Brouillard", "Nebbia", "Nebel", "Niebla"}}, // port 11795
        {"Weather", {"Météo", "Meteo", "Wetter", "Clima"}}, // port 11795
        {"WEATHER", {"MÉTÉO", "METEO", "WETTER", "CLIMA"}}, // port 12312
        {"RAIN STYLE", {"STYLE DE PLUIE", "STILE PIOGGIA", "REGENSTIL", "ESTILO DE LLUVIA"}}, // port 13402
        {"RAIN COLOUR", {"COULEUR DE LA PLUIE", "COLORE PIOGGIA", "REGENFARBE", "COLOR DE LA LLUVIA"}}, // port 13409
        {"PS2 SOFTENING", {"ADOUCISSEMENT PS2", "AMMORBIDIMENTO PS2", "PS2-WEICHZEICHNUNG", "SUAVIZADO PS2"}}, // port 12312
        {"Screen", {"Écran", "Schermo", "Bildschirm", "Pantalla"}}, // port 13400
        {"Performance", {"Performances", "Prestazioni", "Leistung", "Rendimiento"}}, // port 13400
        {"Lighting", {"Éclairage", "Illuminazione", "Beleuchtung", "Iluminación"}}, // port 13400
        {"World", {"Monde", "Mondo", "Welt", "Mundo"}}, // port 13400
        {"Atmosphere", {"Atmosphère", "Atmosfera", "Atmosphäre", "Atmósfera"}}, // port 13400
        {"Gameplay", {"Jouabilité", "Giocabilità", "Spielablauf", "Jugabilidad"}}, // port 13400
        {"Falling ash in the fog town and blood rain in the Otherworld town, outdoors. OFF is the game's look.", {"Cendres qui tombent dans la ville du brouillard et pluie de sang dans la ville de l'Autre Monde, en extérieur. NON : l'aspect du jeu.", "Cenere che cade nella città nella nebbia e pioggia di sangue nella città dell'Altro Mondo, all'aperto. NO: l'aspetto del gioco.", "Fallende Asche in der Nebelstadt und Blutregen in der Stadt der Anderswelt, im Freien. AUS: das Aussehen des Spiels.", "Ceniza que cae en el pueblo de la niebla y lluvia de sangre en el pueblo del Otro Mundo, al aire libre. NO: el aspecto del juego."}}, // port 12312
        {"Camera", {"Caméra", "Telecamera", "Kamera", "Cámara"}}, // port 11795
        {"Rendering", {"Rendu", "Rendering", "Rendering", "Renderizado"}}, // port 9100
        {"Shadows", {"Ombres", "Ombre", "Schatten", "Sombras"}}, // port 9100
        {"How It Looks", {"Apparence", "Aspetto", "Aussehen", "Aspecto"}},
        {"Rooms And Models", {"Pièces et modèles", "Stanze e modelli", "Räume und Modelle", "Salas y modelos"}},
        {"Sound", {"Son", "Audio", "Ton", "Sonido"}},
        {"Fixes", {"Correctifs", "Correzioni", "Korrekturen", "Correcciones"}},
        {"Controls", {"Commandes", "Comandi", "Steuerung", "Controles"}},
        // port 7931: JAPANESE CONFIRM/CANCEL BUTTON (under Buttons), and the cross / circle lines while it is ON
        {"Buttons", {"Boutons", "Pulsanti", "Tasten", "Botones"}},
        {"JAPANESE CONFIRM/CANCEL BUTTON", {"BOUTON CONFIRMER/ANNULER JAPONAIS", "TASTO CONFERMA/ANNULLA GIAPPONESE", "JAPANISCHE BESTÄTIGEN/ABBRECHEN-TASTE", "BOTÓN CONFIRMAR/CANCELAR JAPONÉS"}},
        {"ON: Circle (B on Xbox) confirms and interacts, Cross (A) cancels, like Japanese PlayStation games. OFF: Cross (A) confirms, in every language.", {"OUI : Rond (B sur Xbox) confirme et interagit, Croix (A) annule, comme les jeux PlayStation japonais. NON : Croix (A) confirme, dans toutes les langues.", "SÌ: Cerchio (B su Xbox) conferma e interagisce, Croce (A) annulla, come nei giochi PlayStation giapponesi. NO: Croce (A) conferma, in ogni lingua.", "AN: Kreis (B auf Xbox) bestätigt und interagiert, Kreuz (A) bricht ab, wie in japanischen PlayStation-Spielen. AUS: Kreuz (A) bestätigt, in jeder Sprache.", "SÍ: Círculo (B en Xbox) confirma e interactúa, Cruz (A) cancela, como en los juegos japoneses de PlayStation. NO: Cruz (A) confirma, en todos los idiomas."}},
        {"Cross (A on Xbox): turns the flashlight on or off, and goes back in menus (JAPANESE CONFIRM/CANCEL BUTTON is ON).", {"Croix (A sur Xbox) : allume ou éteint la lampe torche, et revient en arrière dans les menus (BOUTON CONFIRMER/ANNULER JAPONAIS sur OUI).", "Croce (A su Xbox): accende o spegne la torcia e torna indietro nei menu (TASTO CONFERMA/ANNULLA GIAPPONESE su SÌ).", "Kreuz (A auf Xbox): schaltet die Taschenlampe ein oder aus und geht in Menüs zurück (JAPANISCHE BESTÄTIGEN/ABBRECHEN-TASTE auf AN).", "Cruz (A en Xbox): enciende o apaga la linterna y vuelve atrás en los menús (BOTÓN CONFIRMAR/CANCELAR JAPONÉS en SÍ)."}},
        {"Circle (B on Xbox): examines, opens, picks up, and attacks with a weapon ready. Confirms in menus (JAPANESE CONFIRM/CANCEL BUTTON is ON).", {"Rond (B sur Xbox) : examine, ouvre, ramasse et attaque avec une arme prête. Confirme dans les menus (BOUTON CONFIRMER/ANNULER JAPONAIS sur OUI).", "Cerchio (B su Xbox): esamina, apre, raccoglie e attacca con un'arma pronta. Conferma nei menu (TASTO CONFERMA/ANNULLA GIAPPONESE su SÌ).", "Kreis (B auf Xbox): untersucht, öffnet, hebt auf und greift mit bereiter Waffe an. Bestätigt in Menüs (JAPANISCHE BESTÄTIGEN/ABBRECHEN-TASTE auf AN).", "Círculo (B en Xbox): examina, abre, recoge y ataca con un arma preparada. Confirma en los menús (BOTÓN CONFIRMAR/CANCELAR JAPONÉS en SÍ)."}},
        // port 4000: the Controls tab's lines
        {"In the Game", {"En jeu", "Nel gioco", "Im Spiel", "En el juego"}},
        {"Moving and Unused Buttons", {"Déplacement et boutons inutilisés", "Movimento e tasti non usati", "Bewegen und unbenutzte Tasten", "Movimiento y botones sin uso"}},
        {"Action", {"Action", "Azione", "Aktion", "Acción"}},
        {"Left stick", {"Stick gauche", "Levetta sinistra", "Linker Stick", "Stick izquierdo"}},
        {"Right stick", {"Stick droit", "Levetta destra", "Rechter Stick", "Stick derecho"}},
        {"Switch Weapon Type", {"Changer de type d'arme", "Cambia tipo di arma", "Waffentyp wechseln", "Cambiar tipo de arma"}},
        {"Reload", {"Recharger", "Ricarica", "Nachladen", "Recargar"}},
        {"Previous Weapon / Target", {"Arme / cible précédente", "Arma / bersaglio precedente", "Vorherige Waffe / Ziel", "Arma / objetivo anterior"}},
        {"Next Weapon / Target", {"Arme / cible suivante", "Arma / bersaglio successivo", "Nächste Waffe / Ziel", "Arma / objetivo siguiente"}},
        {"Interact / Attack", {"Interagir / Attaquer", "Interagisci / Attacca", "Interagieren / Angreifen", "Interactuar / Atacar"}},
        {"Flashlight", {"Lampe torche", "Torcia", "Taschenlampe", "Linterna"}},
        {"Run", {"Courir", "Corri", "Rennen", "Correr"}},
        {"Map", {"Carte", "Mappa", "Karte", "Mapa"}},
        {"Centre Camera", {"Centrer la caméra", "Centra la visuale", "Kamera zentrieren", "Centrar cámara"}},
        {"Ready Weapon (hold)", {"Dégainer (maintenir)", "Prepara l'arma (tieni premuto)", "Waffe bereit (halten)", "Preparar arma (mantener)"}},
        {"L2 (not used)", {"L2 (inutilisé)", "L2 (non usato)", "L2 (nicht belegt)", "L2 (sin uso)"}},
        {"R2 (not used)", {"R2 (inutilisé)", "R2 (non usato)", "R2 (nicht belegt)", "R2 (sin uso)"}},
        {"L3 (not used)", {"L3 (inutilisé)", "L3 (non usato)", "L3 (nicht belegt)", "L3 (sin uso)"}},
        {"R3 (not used)", {"R3 (inutilisé)", "R3 (non usato)", "R3 (nicht belegt)", "R3 (sin uso)"}},
        {"Pause", {"Pause", "Pausa", "Pause", "Pausa"}},
        {"Inventory", {"Inventaire", "Inventario", "Inventar", "Inventario"}},
        {"Move Forward", {"Avancer", "Avanti", "Vorwärts", "Avanzar"}},
        {"Move Back", {"Reculer", "Indietro", "Rückwärts", "Retroceder"}},
        {"Move Left", {"Aller à gauche", "Sinistra", "Links", "Izquierda"}},
        {"Move Right", {"Aller à droite", "Destra", "Rechts", "Derecha"}},
        {"Right Stick Up (not used)", {"Stick droit haut (inutilisé)", "Levetta destra su (non usata)", "Rechter Stick hoch (nicht belegt)", "Stick derecho arriba (sin uso)"}},
        {"Right Stick Down (not used)", {"Stick droit bas (inutilisé)", "Levetta destra giù (non usata)", "Rechter Stick runter (nicht belegt)", "Stick derecho abajo (sin uso)"}},
        {"Right Stick Left (not used)", {"Stick droit gauche (inutilisé)", "Levetta destra sinistra (non usata)", "Rechter Stick links (nicht belegt)", "Stick derecho izquierda (sin uso)"}},
        {"Right Stick Right (not used)", {"Stick droit droite (inutilisé)", "Levetta destra destra (non usata)", "Rechter Stick rechts (nicht belegt)", "Stick derecho derecha (sin uso)"}},
        {"Language", {"Langue", "Lingua", "Sprache", "Idioma"}},
        {"Level Select", {"Choix du niveau", "Selezione livello", "Levelauswahl", "Selección de nivel"}},
        {"START AREA", {"ZONE DE DÉPART", "AREA DI PARTENZA", "STARTGEBIET", "ZONA INICIAL"}},
        {" (needs PSP files)", {" (fichiers PSP requis)", " (servono i file PSP)", " (braucht PSP-Dateien)", " (requiere archivos de PSP)"}},
        {"  (needs PSP files)", {"  (fichiers PSP requis)", "  (servono i file PSP)", "  (braucht PSP-Dateien)", "  (requiere archivos de PSP)"}},
        {"  (ENHANCED FLASHLIGHT ONLY)", {"  (LAMPE AMÉLIORÉ SEULEMENT)", "  (SOLO TORCIA MIGLIORATO)", "  (NUR TASCHENLAMPE VERBESSERT)", "  (SOLO LINTERNA MEJORADO)"}},
        {"The picture as the PS2 draws it, or the PSP version's Brightness slider (1 a little brighter .. 4 the most).", {"L'image telle que la PS2 la dessine, ou le réglage de luminosité de la version PSP (1 un peu plus clair .. 4 le plus clair).", "L'immagine come la disegna la PS2, o il cursore Luminosità della versione PSP (1 un po' più chiaro .. 4 il massimo).", "Das Bild, wie die PS2 es zeichnet, oder der Helligkeitsregler der PSP-Version (1 etwas heller .. 4 am hellsten).", "La imagen tal como la dibuja la PS2, o el control de brillo de la versión de PSP (1 algo más claro .. 4 el máximo)."}},
        {"ON: the PSP version's light values (ambient colours, lamps). From the next area loaded.", {"OUI : les valeurs de lumière de la version PSP (couleurs ambiantes, lampes). Dès la prochaine zone chargée.", "SÌ: i valori di luce della versione PSP (colori ambientali, lampade). Dalla prossima area caricata.", "AN: die Lichtwerte der PSP-Version (Umgebungsfarben, Lampen). Ab dem nächsten geladenen Gebiet.", "SÍ: los valores de luz de la versión de PSP (colores ambientales, lámparas). Desde la próxima zona cargada."}},
        {"The PSP version's sound effects (the PS2's music is kept). Next start.", {"Les effets sonores de la version PSP (la musique de la PS2 est conservée). Au prochain démarrage.", "Gli effetti sonori della versione PSP (la musica della PS2 resta). Al prossimo avvio.", "Die Soundeffekte der PSP-Version (die Musik der PS2 bleibt). Beim nächsten Start.", "Los efectos de sonido de la versión de PSP (se mantiene la música de PS2). En el próximo inicio."}},
        {"The Game Disc", {"Le disque du jeu", "Il disco del gioco", "Die Spiel-Disc", "El disco del juego"}},
        {"The game plays straight from your Silent Hill Origins (US, SLUS-21731) disc image (.iso). It's looked for in this order: iso= in sho_pc.ini, then gamedata\\Silent Hill Origins.iso, then any .iso in gamedata. Nothing is copied or changed.", {"Le jeu tourne directement depuis votre image disque de Silent Hill Origins (US, SLUS-21731) (.iso). Elle est cherchée dans cet ordre : iso= dans sho_pc.ini, puis gamedata\\Silent Hill Origins.iso, puis tout .iso dans gamedata. Rien n'est copié ni modifié.", "Il gioco parte direttamente dalla tua immagine disco di Silent Hill Origins (US, SLUS-21731) (.iso). Viene cercata in quest'ordine: iso= in sho_pc.ini, poi gamedata\\Silent Hill Origins.iso, poi qualsiasi .iso in gamedata. Nulla viene copiato o modificato.", "Das Spiel läuft direkt von deinem Disc-Abbild von Silent Hill Origins (US, SLUS-21731) (.iso). Gesucht wird in dieser Reihenfolge: iso= in sho_pc.ini, dann gamedata\\Silent Hill Origins.iso, dann jede .iso in gamedata. Nichts wird kopiert oder geändert.", "El juego se ejecuta directamente desde tu imagen de disco de Silent Hill Origins (US, SLUS-21731) (.iso). Se busca en este orden: iso= en sho_pc.ini, luego gamedata\\Silent Hill Origins.iso y luego cualquier .iso en gamedata. No se copia ni se cambia nada."}},
        {"Found: %s", {"Trouvé : %s", "Trovato: %s", "Gefunden: %s", "Encontrado: %s"}},
        {"(from %s)", {"(depuis %s)", "(da %s)", "(aus %s)", "(desde %s)"}},
        {"No usable disc: %s.", {"Aucun disque utilisable : %s.", "Nessun disco utilizzabile: %s.", "Keine nutzbare Disc: %s.", "Ningún disco utilizable: %s."}},
        {"Choose your disc image below, or press Play and you'll be asked for it.", {"Choisissez votre image disque ci-dessous, ou appuyez sur Jouer et elle vous sera demandée.", "Scegli l'immagine disco qui sotto, o premi Gioca e ti verrà chiesta.", "Wähle unten dein Disc-Abbild oder drücke Spielen, dann wirst du danach gefragt.", "Elige tu imagen de disco abajo, o pulsa Jugar y se te pedirá."}},
        {"Choose Disc Image...", {"Choisir l'image disque...", "Scegli immagine disco...", "Disc-Abbild wählen...", "Elegir imagen de disco..."}},
        {"Opens a window to pick the .iso. It's checked to be the US disc and kept as iso= in sho_pc.ini.", {"Ouvre une fenêtre pour choisir le .iso. On vérifie que c'est le disque US et il est gardé en iso= dans sho_pc.ini.", "Apre una finestra per scegliere il .iso. Si controlla che sia il disco US e viene salvato come iso= in sho_pc.ini.", "Öffnet ein Fenster zur Auswahl der .iso. Sie wird als US-Disc geprüft und als iso= in sho_pc.ini gespeichert.", "Abre una ventana para elegir el .iso. Se comprueba que sea el disco US y se guarda como iso= en sho_pc.ini."}},
        {"Or type its path:", {"Ou tapez son chemin :", "Oppure scrivi il percorso:", "Oder gib den Pfad ein:", "O escribe su ruta:"}},
        {"Use This Path", {"Utiliser ce chemin", "Usa questo percorso", "Diesen Pfad nutzen", "Usar esta ruta"}},
        {"PSP Files", {"Fichiers PSP", "File PSP", "PSP-Dateien", "Archivos de PSP"}},
        {"The PSP options need files made from the PSP version, next to the disc image. Options whose files are missing are greyed out and left as they are saved.", {"Les options PSP nécessitent des fichiers créés à partir de la version PSP, à côté de l'image disque. Les options dont les fichiers manquent sont grisées et restent comme elles sont enregistrées.", "Le opzioni PSP richiedono file creati dalla versione PSP, accanto all'immagine disco. Le opzioni senza file sono in grigio e restano come salvate.", "Die PSP-Optionen brauchen aus der PSP-Version erstellte Dateien neben dem Disc-Abbild. Optionen ohne ihre Dateien sind ausgegraut und bleiben wie gespeichert.", "Las opciones de PSP necesitan archivos creados a partir de la versión de PSP, junto a la imagen de disco. Las opciones sin sus archivos aparecen en gris y se quedan como están guardadas."}},
        {"PSP sounds (psp\\SH_psp_v2.pak)", {"Sons PSP (psp\\SH_psp_v2.pak)", "Suoni PSP (psp\\SH_psp_v2.pak)", "PSP-Geräusche (psp\\SH_psp_v2.pak)", "Sonidos de PSP (psp\\SH_psp_v2.pak)"}},
        {"PSP rooms, models, textures, sky domes (psp\\SH_psp_v2.pak)", {"Pièces, modèles, textures, ciels PSP (psp\\SH_psp_v2.pak)", "Stanze, modelli, texture, cieli PSP (psp\\SH_psp_v2.pak)", "PSP-Räume, Modelle, Texturen, Himmel (psp\\SH_psp_v2.pak)", "Salas, modelos, texturas y cielos de PSP (psp\\SH_psp_v2.pak)"}},
        {"PSP lighting and effects (psp\\psp_lighting.txt)", {"Éclairage et effets PSP (psp\\psp_lighting.txt)", "Illuminazione ed effetti PSP (psp\\psp_lighting.txt)", "PSP-Beleuchtung und Effekte (psp\\psp_lighting.txt)", "Iluminación y efectos de PSP (psp\\psp_lighting.txt)"}},
        {"PSP cutscenes (psp\\movies\\STAT*.PSS)", {"Cinématiques PSP (psp\\movies\\STAT*.PSS)", "Filmati PSP (psp\\movies\\STAT*.PSS)", "PSP-Zwischensequenzen (psp\\movies\\STAT*.PSS)", "Cinemáticas de PSP (psp\\movies\\STAT*.PSS)"}},
        {"Found      %s", {"Trouvé      %s", "Trovato      %s", "Gefunden      %s", "Encontrado      %s"}},
        {"Missing    %s", {"Manquant    %s", "Mancante    %s", "Fehlt    %s", "Falta    %s"}},
        {"Import PSP Files: build\\pc\\tools is missing the import files (run build.bat).", {"Importer les fichiers PSP : il manque les fichiers d'importation dans build\\pc\\tools (lancez build.bat).", "Importa file PSP: in build\\pc\\tools mancano i file di importazione (esegui build.bat).", "PSP-Dateien importieren: in build\\pc\\tools fehlen die Import-Dateien (build.bat ausführen).", "Importar archivos de PSP: faltan los archivos de importación en build\\pc\\tools (ejecuta build.bat)."}},
        {"Working on the PSP files: see its window.", {"Traitement des fichiers PSP : voir sa fenêtre.", "Lavoro sui file PSP in corso: vedi la sua finestra.", "Die PSP-Dateien werden erstellt: siehe ihr Fenster.", "Trabajando en los archivos de PSP: mira su ventana."}},
        {"Import PSP Files", {"Importer les fichiers PSP", "Importa file PSP", "PSP-Dateien importieren", "Importar archivos de PSP"}},
        {"Rebuild PSP Files", {"Reconstruire les fichiers PSP", "Ricrea i file PSP", "PSP-Dateien neu erstellen", "Reconstruir archivos de PSP"}},
        {"Every PSP file is already made, so Play starts the game straight away. This builds them all again from your PSP copy (a few minutes); only needed if one looks wrong.", {"Tous les fichiers PSP sont déjà créés, donc Jouer lance le jeu tout de suite. Ceci les recrée tous depuis votre copie PSP (quelques minutes) ; utile seulement si l'un d'eux semble incorrect.", "Tutti i file PSP sono già pronti, quindi Gioca avvia subito il gioco. Questo li ricrea tutti dalla tua copia PSP (qualche minuto); serve solo se uno sembra sbagliato.", "Alle PSP-Dateien sind schon erstellt, also startet Spielen das Spiel sofort. Das erstellt sie alle neu aus deiner PSP-Kopie (ein paar Minuten); nur nötig, wenn eine falsch aussieht.", "Todos los archivos de PSP ya están creados, así que Jugar inicia el juego enseguida. Esto los vuelve a crear todos desde tu copia de PSP (unos minutos); solo hace falta si alguno se ve mal."}},
        {"Builds the missing PSP files from your PSP copy (psp_iso= in sho_pc.ini, or a PSP .iso in gamedata; asks if none). A few minutes, once: PSP settings never need it again.", {"Crée les fichiers PSP manquants depuis votre copie PSP (psp_iso= dans sho_pc.ini, ou un .iso PSP dans gamedata ; demande s'il n'y en a pas). Quelques minutes, une seule fois : les réglages PSP n'en ont plus besoin.", "Crea i file PSP mancanti dalla tua copia PSP (psp_iso= in sho_pc.ini, o un .iso PSP in gamedata; lo chiede se manca). Qualche minuto, una volta sola: le impostazioni PSP non ne hanno più bisogno.", "Erstellt die fehlenden PSP-Dateien aus deiner PSP-Kopie (psp_iso= in sho_pc.ini oder eine PSP-.iso in gamedata; fragt, wenn keine da ist). Ein paar Minuten, einmal: die PSP-Einstellungen brauchen es danach nie wieder.", "Crea los archivos de PSP que faltan desde tu copia de PSP (psp_iso= en sho_pc.ini, o un .iso de PSP en gamedata; pregunta si no hay). Unos minutos, una sola vez: los ajustes de PSP ya no lo necesitan."}},
        {"Choose PSP Copy...", {"Choisir la copie PSP...", "Scegli copia PSP...", "PSP-Kopie wählen...", "Elegir copia de PSP..."}},
        {"Opens a window to pick your Silent Hill Origins PSP .iso, keeps it as psp_iso= and imports from it.", {"Ouvre une fenêtre pour choisir votre .iso PSP de Silent Hill Origins, le garde en psp_iso= et importe depuis celui-ci.", "Apre una finestra per scegliere il tuo .iso PSP di Silent Hill Origins, lo salva come psp_iso= e importa da lì.", "Öffnet ein Fenster zur Auswahl deiner PSP-.iso von Silent Hill Origins, speichert sie als psp_iso= und importiert daraus.", "Abre una ventana para elegir tu .iso de PSP de Silent Hill Origins, lo guarda como psp_iso= e importa desde él."}},
        {"PSP copy: %s", {"Copie PSP : %s", "Copia PSP: %s", "PSP-Kopie: %s", "Copia de PSP: %s"}},
        {"L1 / R1 (LB / RB)  Tab      A / Cross  Select      B / Circle  Back      Start  Play", {"L1 / R1 (LB / RB)  Onglet      A / Croix  Choisir      B / Rond  Retour      Start  Jouer", "L1 / R1 (LB / RB)  Scheda      A / Croce  Seleziona      B / Cerchio  Indietro      Start  Gioca", "L1 / R1 (LB / RB)  Reiter      A / Kreuz  Auswählen      B / Kreis  Zurück      Start  Spielen", "L1 / R1 (LB / RB)  Pestaña      A / Cruz  Elegir      B / Círculo  Atrás      Start  Jugar"}},
        {"Changes not saved yet: Play or Save keeps them.", {"Modifications pas encore enregistrées : Jouer ou Enregistrer les garde.", "Modifiche non ancora salvate: Gioca o Salva le mantiene.", "Änderungen noch nicht gespeichert: Spielen oder Speichern behält sie.", "Cambios aún sin guardar: Jugar o Guardar los conserva."}},
        {"Play", {"Jouer", "Gioca", "Spielen", "Jugar"}},
        {"Saves, then starts the game.", {"Enregistre, puis lance le jeu.", "Salva, poi avvia il gioco.", "Speichert und startet dann das Spiel.", "Guarda y luego inicia el juego."}},
        {"Save", {"Enregistrer", "Salva", "Speichern", "Guardar"}},
        {"Saved to sho_pc.ini.", {"Enregistré dans sho_pc.ini.", "Salvato in sho_pc.ini.", "In sho_pc.ini gespeichert.", "Guardado en sho_pc.ini."}},
        {"Quit", {"Quitter", "Esci", "Beenden", "Salir"}},
        {"Closes the launcher without saving.", {"Ferme le lanceur sans enregistrer.", "Chiude il launcher senza salvare.", "Schließt den Launcher ohne zu speichern.", "Cierra el lanzador sin guardar."}},
        {"No game disc chosen: choose one in the Disc tab.", {"Aucun disque choisi : choisissez-en un dans l'onglet Disque.", "Nessun disco scelto: scegline uno nella scheda Disco.", "Keine Spiel-Disc gewählt: wähle eine im Reiter Disc.", "No se ha elegido disco: elige uno en la pestaña Disco."}},
        {"Checking the PSP files first (the PSP data file is made once, a few minutes): see its window.", {"Vérification des fichiers PSP d'abord (le fichier de données PSP est créé une fois, quelques minutes) : voir sa fenêtre.", "Prima si controllano i file PSP (il file dei dati PSP si crea una volta, pochi minuti): vedi la sua finestra.", "Zuerst werden die PSP-Dateien geprüft (die PSP-Datendatei wird einmal erstellt, ein paar Minuten): siehe ihr Fenster.", "Primero se comprueban los archivos de PSP (el archivo de datos de PSP se crea una vez, unos minutos): mira su ventana."}},
        {"PSP files checked.", {"Fichiers PSP vérifiés.", "File PSP controllati.", "PSP-Dateien geprüft.", "Archivos de PSP comprobados."}},
        {"PSP files imported.", {"Fichiers PSP importés.", "File PSP importati.", "PSP-Dateien importiert.", "Archivos de PSP importados."}},
        {"The PSP files weren't all built: see logs\\psp_import.log or its window.", {"Les fichiers PSP n'ont pas tous été créés : voir logs\\psp_import.log ou sa fenêtre.", "Non tutti i file PSP sono stati creati: vedi logs\\psp_import.log o la sua finestra.", "Nicht alle PSP-Dateien wurden erstellt: siehe logs\\psp_import.log oder ihr Fenster.", "No se crearon todos los archivos de PSP: mira logs\\psp_import.log o su ventana."}},
        {"Importing the PSP files: see its window (the log is logs\\psp_import.log).", {"Importation des fichiers PSP : voir sa fenêtre (le journal est logs\\psp_import.log).", "Importazione dei file PSP: vedi la sua finestra (il log è logs\\psp_import.log).", "Die PSP-Dateien werden importiert: siehe ihr Fenster (das Log ist logs\\psp_import.log).", "Importando los archivos de PSP: mira su ventana (el registro es logs\\psp_import.log)."}},
        {"No PSP copy chosen.", {"Aucune copie PSP choisie.", "Nessuna copia PSP scelta.", "Keine PSP-Kopie gewählt.", "No se eligió ninguna copia de PSP."}},
        {"Your screen's shape. 4:3, 5:4, 3:2 and 5:3 use the game's 4:3 picture; 16:9 and wider use its widescreen one.", {"La forme de votre écran. 4:3, 5:4, 3:2 et 5:3 utilisent l'image 4:3 du jeu ; 16:9 et plus large, son image large.", "La forma dello schermo. 4:3, 5:4, 3:2 e 5:3 usano l'immagine 4:3 del gioco; 16:9 e oltre quella panoramica.", "Die Form deines Bildschirms. 4:3, 5:4, 3:2 und 5:3 nutzen das 4:3-Bild des Spiels, 16:9 und breiter sein Breitbild.", "La forma de tu pantalla. 4:3, 5:4, 3:2 y 5:3 usan la imagen 4:3 del juego; 16:9 y más anchas, su imagen panorámica."}}, // port 3076
        {"The size of the game's window or screen, from the sizes your monitor supports.", {"La taille de la fenêtre ou de l'écran du jeu, parmi celles que gère votre moniteur.", "La dimensione della finestra o dello schermo del gioco, tra quelle supportate dal monitor.", "Die Größe des Spielfensters oder Bildschirms, aus den Größen, die dein Monitor kann.", "El tamaño de la ventana o pantalla del juego, entre los que admite tu monitor."}}, // port 3076
        {"ON fills the whole screen. OFF plays in a window.", {"OUI remplit tout l'écran. NON joue dans une fenêtre.", "SÌ riempie tutto lo schermo. NO gioca in una finestra.", "AN füllt den ganzen Bildschirm. AUS spielt in einem Fenster.", "SÍ llena toda la pantalla. NO juega en una ventana."}}, // port 3076
        {"ON waits for the screen to refresh: no tearing, but a little more input delay.", {"OUI attend le rafraîchissement de l'écran : pas de déchirure, mais un peu plus de latence.", "SÌ attende l'aggiornamento dello schermo: niente tearing, ma un po' più di ritardo.", "AN wartet auf den Bildaufbau des Bildschirms: kein Tearing, aber etwas mehr Verzögerung.", "SÍ espera al refresco de la pantalla: sin tearing, pero con algo más de retraso."}}, // port 3076
        {"How many times a second the picture is redrawn. The game itself always runs at 60.", {"Combien de fois par seconde l'image est redessinée. Le jeu lui-même tourne toujours à 60.", "Quante volte al secondo viene ridisegnata l'immagine. Il gioco gira sempre a 60.", "Wie oft pro Sekunde das Bild neu gezeichnet wird. Das Spiel selbst läuft immer mit 60.", "Cuántas veces por segundo se vuelve a dibujar la imagen. El juego siempre va a 60."}}, // port 3076
        {"PS2 shows the picture as the PS2 does. PSP 1 to 4 are the PSP version's brightness steps (4 is brightest).", {"PS2 montre l'image comme la PS2. PSP 1 à 4 sont les crans de luminosité de la version PSP (4 est le plus clair).", "PS2 mostra l'immagine come la PS2. PSP da 1 a 4 sono i livelli di luminosità della versione PSP (4 il più chiaro).", "PS2 zeigt das Bild wie die PS2. PSP 1 bis 4 sind die Helligkeitsstufen der PSP-Version (4 ist am hellsten).", "PS2 muestra la imagen como la PS2. PSP 1 a 4 son los niveles de brillo de la versión de PSP (4 es el más claro)."}}, // port 3076
        {"Loading screens finish as fast as your PC can. Gameplay speed doesn't change.", {"Les écrans de chargement finissent aussi vite que le PC le permet. La vitesse du jeu ne change pas.", "Le schermate di caricamento finiscono il prima possibile. La velocità di gioco non cambia.", "Ladebildschirme enden so schnell, wie der PC kann. Das Spieltempo bleibt gleich.", "Las pantallas de carga acaban tan rápido como pueda el PC. La velocidad del juego no cambia."}}, // port 3076
        {"Sets everything at once. PS2 and PSP look like those versions. RECOMMENDED: PS2 rooms, PSP extras, ENHANCED flashlight.", {"Règle tout d'un coup. PS2 et PSP ressemblent à ces versions. RECOMMANDÉ : pièces PS2, extras PSP, lampe AMÉLIORÉ.", "Imposta tutto in una volta. PS2 e PSP sono come quelle versioni. CONSIGLIATO: stanze PS2, extra PSP, torcia MIGLIORATO.", "Stellt alles auf einmal ein. PS2 und PSP sehen wie diese Versionen aus. EMPFOHLEN: PS2-Räume, PSP-Extras, Taschenlampe VERBESSERT.", "Lo ajusta todo a la vez. PS2 y PSP se ven como esas versiones. RECOMENDADO: salas de PS2, extras de PSP, linterna MEJORADO."}}, // port 3076
        {"NATIVE is the new PC renderer (ALONE: only it runs). GPU and CPU are the older one. GPU + NATIVE shows both (F3).", {"NATIF est le nouveau moteur PC (SEUL : lui uniquement). GPU et CPU sont l'ancien. GPU + NATIF montre les deux (F3).", "NATIVO è il nuovo motore PC (SOLO: gira solo lui). GPU e CPU sono il vecchio. GPU + NATIVO mostra entrambi (F3).", "NATIV ist der neue PC-Renderer (NUR: nur er läuft). GPU und CPU sind der alte. GPU + NATIV zeigt beide (F3).", "NATIVO es el nuevo motor de PC (SOLO: solo él). GPU y CPU son el antiguo. GPU + NATIVO muestra los dos (F3)."}}, // port 3076
        {"How much detail the 3D is drawn with: the PS2's 512 x 448, 2 to 5 times that, or AUTO to match your resolution.", {"Le niveau de détail de la 3D : le 512 x 448 de la PS2, 2 à 5 fois plus, ou AUTO pour suivre votre résolution.", "Il dettaglio con cui è disegnato il 3D: i 512 x 448 della PS2, da 2 a 5 volte tanto, o AUTO come la risoluzione.", "Wie detailliert das 3D gezeichnet wird: die 512 x 448 der PS2, das 2- bis 5-Fache oder AUTO passend zur Auflösung.", "El detalle con que se dibuja el 3D: los 512 x 448 de PS2, de 2 a 5 veces eso, o AUTO según tu resolución."}}, // port 3076
        {"PS2 and PSP are those versions' flashlights. ENHANCED lights each pixel and lets every object cast a shadow.", {"PS2 et PSP sont les lampes de ces versions. AMÉLIORÉ éclaire chaque pixel et chaque objet projette une ombre.", "PS2 e PSP sono le torce di quelle versioni. MIGLIORATO illumina ogni pixel e ogni oggetto proietta un'ombra.", "PS2 und PSP sind die Taschenlampen dieser Versionen. VERBESSERT beleuchtet jeden Pixel, jedes Objekt wirft Schatten.", "PS2 y PSP son las linternas de esas versiones. MEJORADO ilumina cada píxel y cada objeto proyecta sombra."}}, // port 3076
        {"How far from you the flashlight's shadows stay firm. PS2 is the PS2's distance; HIGH reaches farthest.", {"Jusqu'où les ombres de la lampe restent nettes. PS2 est la distance de la PS2 ; ÉLEVÉ va le plus loin.", "Fin dove le ombre della torcia restano nette. PS2 è la distanza della PS2; ALTO arriva più lontano.", "Wie weit die Schatten der Taschenlampe fest bleiben. PS2 ist die Distanz der PS2, HOCH reicht am weitesten.", "Hasta dónde las sombras de la linterna siguen firmes. PS2 es la distancia de PS2; ALTO llega más lejos."}}, // port 3076
        {"ON uses the PSP version's fog and glow (bloom). From the next area loaded.", {"OUI utilise le brouillard et la lueur (bloom) de la version PSP. Dès la zone suivante.", "SÌ usa la nebbia e il bagliore (bloom) della versione PSP. Dalla prossima area caricata.", "AN nutzt Nebel und Leuchten (Bloom) der PSP-Version. Ab dem nächsten geladenen Bereich.", "SÍ usa la niebla y el resplandor (bloom) de la versión de PSP. Desde la próxima zona."}}, // port 3076
        {"ON uses the PSP version's redrawn textures where they fit. At the next start.", {"OUI utilise les textures redessinées de la version PSP là où elles vont. Au prochain démarrage.", "SÌ usa le texture ridisegnate della versione PSP dove combaciano. Al prossimo avvio.", "AN nutzt die neu gezeichneten Texturen der PSP-Version, wo sie passen. Beim nächsten Start.", "SÍ usa las texturas redibujadas de la versión de PSP donde encajan. En el próximo inicio."}}, // port 3076
        {"The round shadow under characters. ON: the PSP's, lighter with a hard edge. OFF: the PS2's soft one.", {"L'ombre ronde sous les personnages. OUI : celle de la PSP, plus claire et nette. NON : celle, douce, de la PS2.", "L'ombra rotonda sotto i personaggi. SÌ: quella della PSP, più chiara e netta. NO: quella morbida della PS2.", "Der runde Schatten unter den Figuren. AN: der der PSP, heller und hart. AUS: der weiche der PS2.", "La sombra redonda bajo los personajes. SÍ: la de PSP, más clara y de borde duro. NO: la suave de PS2."}}, // port 3076
        {"ON adds the night sky domes that only the PSP version has. At the next start.", {"OUI ajoute les dômes de ciel nocturne propres à la version PSP. Au prochain démarrage.", "SÌ aggiunge le volte del cielo notturno che ha solo la versione PSP. Al prossimo avvio.", "AN fügt die Nachthimmel-Kuppeln hinzu, die nur die PSP-Version hat. Beim nächsten Start.", "SÍ añade las bóvedas de cielo nocturno que solo tiene la versión de PSP. En el próximo inicio."}}, // port 3076
        {"ON plays the PSP version's longer ending movies.", {"OUI lit les films de fin plus longs de la version PSP.", "SÌ riproduce i filmati finali più lunghi della versione PSP.", "AN spielt die längeren Endfilme der PSP-Version.", "SÍ reproduce los vídeos finales más largos de la versión de PSP."}}, // port 3076
        {"ON adds the PSP version's extra props to the rooms. You walk through them. At the next start.", {"OUI ajoute les décors en plus de la version PSP. On passe à travers. Au prochain démarrage.", "SÌ aggiunge gli oggetti di scena extra della versione PSP. Ci si passa attraverso. Al prossimo avvio.", "AN fügt die zusätzlichen Requisiten der PSP-Version hinzu. Man läuft durch sie hindurch. Beim nächsten Start.", "SÍ añade los objetos de decorado extra de la versión de PSP. Se atraviesan. En el próximo inicio."}}, // port 3076
        {"ON swaps in the PSP version's whole rooms. You still bump into the PS2's walls. At the next start.", {"OUI remplace les pièces par celles de la version PSP. Les murs qui bloquent restent ceux de la PS2. Au prochain démarrage.", "SÌ sostituisce le stanze con quelle della versione PSP. I muri che bloccano restano della PS2. Al prossimo avvio.", "AN ersetzt die Räume durch die der PSP-Version. Die Wände, an die man stößt, bleiben die der PS2. Beim nächsten Start.", "SÍ cambia las salas por las de la versión de PSP. Las paredes con las que chocas siguen siendo las de PS2. En el próximo inicio."}}, // port 3076
        {"ON uses the PSP version's cutscene people and the rooms' moving objects. At the next start.", {"OUI utilise les personnages des cinématiques et les objets animés des pièces de la version PSP. Au prochain démarrage.", "SÌ usa i personaggi dei filmati e gli oggetti animati delle stanze della versione PSP. Al prossimo avvio.", "AN verwendet die Figuren der Zwischensequenzen und die beweglichen Objekte der Räume der PSP-Version. Beim nächsten Start.", "SÍ usa los personajes de las cinemáticas y los objetos animados de las salas de la versión PSP. En el próximo inicio."}},
        {"ON uses the PSP version's Travis, in every outfit. At the next start.", {"OUI utilise le Travis de la version PSP, dans toutes ses tenues. Au prochain démarrage.", "SÌ usa il Travis della versione PSP, con ogni abito. Al prossimo avvio.", "AN verwendet den Travis der PSP-Version, in jedem Outfit. Beim nächsten Start.", "SÍ usa el Travis de la versión PSP, con cada atuendo. En el próximo inicio."}},
        {"ON uses the PSP version's monsters and bosses. At the next start.", {"OUI utilise les monstres et les boss de la version PSP. Au prochain démarrage.", "SÌ usa i mostri e i boss della versione PSP. Al prossimo avvio.", "AN verwendet die Monster und Bosse der PSP-Version. Beim nächsten Start.", "SÍ usa los monstruos y jefes de la versión PSP. En el próximo inicio."}},
        {"ON plays the PSP version's animations, some reworked (attacks, runs), on any model. At the next start.", {"OUI joue les animations de la version PSP, certaines refaites (attaques, courses), sur tout modèle. Au prochain démarrage.", "SÌ riproduce le animazioni della versione PSP, alcune rifatte (attacchi, corse), su ogni modello. Al prossimo avvio.", "AN spielt die Animationen der PSP-Version ab, einige überarbeitet (Angriffe, Laufen), auf jedem Modell. Beim nächsten Start.", "SÍ reproduce las animaciones de la versión PSP, algunas rehechas (ataques, carreras), en cualquier modelo. En el próximo inicio."}}, // port 3307
        {"ON uses the PSP version's models for items you pick up and objects in the rooms. At the next start.", {"OUI utilise les modèles de la version PSP pour les objets ramassés et ceux des pièces. Au prochain démarrage.", "SÌ usa i modelli della versione PSP per gli oggetti raccolti e quelli nelle stanze. Al prossimo avvio.", "AN nutzt die Modelle der PSP-Version für aufgehobene Gegenstände und Objekte in den Räumen. Beim nächsten Start.", "SÍ usa los modelos de la versión de PSP para los objetos que recoges y los de las salas. En el próximo inicio."}}, // port 3076
        {"ON uses the PSP version's sound effects. The PS2's music is kept. At the next start.", {"OUI utilise les effets sonores de la version PSP. La musique de la PS2 est gardée. Au prochain démarrage.", "SÌ usa gli effetti sonori della versione PSP. La musica della PS2 resta. Al prossimo avvio.", "AN nutzt die Soundeffekte der PSP-Version. Die Musik der PS2 bleibt. Beim nächsten Start.", "SÍ usa los efectos de sonido de la versión de PSP. Se mantiene la música de PS2. En el próximo inicio."}}, // port 3076
        {"ON blurs fire, ash and other effects slightly, as on a PS2, so their thin edges fade the same way.", {"OUI adoucit un peu le feu, les cendres et autres effets, comme sur PS2, pour que leurs bords fins s'estompent pareil.", "SÌ ammorbidisce un po' fuoco, cenere e altri effetti, come su PS2, così i bordi sottili sfumano allo stesso modo.", "AN zeichnet Feuer, Asche und andere Effekte leicht weich wie auf der PS2, sodass dünne Ränder gleich verblassen.", "SÍ suaviza un poco el fuego, la ceniza y otros efectos, como en PS2, para que sus bordes finos se difuminen igual."}}, // port 3076
        {"Fixes bugs in the PS2 version itself, like the first nurse's blood pool. No PSP files needed. At the next start.", {"Corrige des bugs de la version PS2, comme la flaque de sang de la première infirmière. Sans fichiers PSP. Au prochain démarrage.", "Corregge bug della versione PS2, come la pozza di sangue della prima infermiera. Senza file PSP. Al prossimo avvio.", "Behebt Fehler der PS2-Version, etwa die Blutlache der ersten Krankenschwester. Ohne PSP-Dateien. Beim nächsten Start.", "Corrige errores de la versión de PS2, como el charco de sangre de la primera enfermera. Sin archivos de PSP. En el próximo inicio."}}, // port 3076
        {"The button pictures shown in the game's prompts. PS2 is the game's own. AUTO follows the controller you use: PlayStation or Xbox (others get Xbox).", {"Les images de boutons des indications du jeu. PS2 est celle du jeu. AUTO suit la manette utilisée : PlayStation ou Xbox (les autres : Xbox).", "Le immagini dei pulsanti nei suggerimenti del gioco. PS2 è quella del gioco. AUTO segue il controller usato: PlayStation o Xbox (gli altri: Xbox).", "Die Tastenbilder in den Hinweisen des Spiels. PS2 ist die des Spiels. AUTO folgt dem benutzten Controller: PlayStation oder Xbox (andere: Xbox).", "Las imágenes de botones de los avisos del juego. PS2 es la del juego. AUTO sigue el mando que usas: PlayStation o Xbox (los demás: Xbox)."}}, // port 3076 (port 7910: AUTO)
        {"ON lets Start (Enter) skip the logo movie before the main menu.", {"OUI permet à Start (Entrée) de passer la vidéo des logos avant le menu principal.", "SÌ permette a Start (Invio) di saltare il filmato dei loghi prima del menu principale.", "AN lässt Start (Enter) das Logo-Video vor dem Hauptmenü überspringen.", "SÍ deja que Start (Intro) salte el vídeo de logos antes del menú principal."}}, // port 3076
        {"The game's language, or ASK AT START to choose it on the language screen at boot.", {"La langue du jeu, ou DEMANDER AU DÉMARRAGE pour la choisir sur l'écran des langues.", "La lingua del gioco, o CHIEDI ALL'AVVIO per sceglierla nella schermata delle lingue.", "Die Sprache des Spiels, oder BEIM START FRAGEN, um sie beim Start auszuwählen.", "El idioma del juego, o PREGUNTAR AL INICIAR para elegirlo en la pantalla de idiomas."}}, // port 3076
        {"For testing: a new game starts in this area. Choose New Game after setting it.", {"Pour tester : une nouvelle partie commence dans cette zone. Choisissez ensuite Nouvelle partie.", "Per i test: una nuova partita inizia in quest'area. Poi scegli Nuova partita.", "Zum Testen: ein neues Spiel beginnt in diesem Bereich. Danach Neues Spiel wählen.", "Para pruebas: una partida nueva empieza en esta zona. Luego elige Partida nueva."}}, // port 3076
        {"With a start area set, begin with the keys, weapons, ammo and health a player would have by then.", {"Avec une zone de départ choisie, commencer avec les clés, armes, munitions et soins qu'un joueur aurait alors.", "Con un'area di partenza scelta, inizia con chiavi, armi, munizioni e salute che un giocatore avrebbe a quel punto.", "Mit gewähltem Startbereich mit den Schlüsseln, Waffen, Munition und Gesundheit beginnen, die man dann hätte.", "Con una zona de inicio elegida, empieza con las llaves, armas, munición y salud que tendría un jugador entonces."}}, // port 3076
        {"CHARACTER SHADOWS", {"OMBRES DES PERSONNAGES", "OMBRE DEI PERSONAGGI", "FIGURENSCHATTEN", "SOMBRAS DE PERSONAJES"}}, // port 3076
        {"NATIVE", {"NATIF", "NATIVO", "NATIV", "NATIVO"}}, // port 3076
        {"NATIVE ALONE", {"NATIF SEUL", "SOLO NATIVO", "NUR NATIV", "SOLO NATIVO"}}, // port 3076
        {"GPU + NATIVE", {"GPU + NATIF", "GPU + NATIVO", "GPU + NATIV", "GPU + NATIVO"}}, // port 3076
        {"ON uses the PSP version's light colors and lamps in every area. From the next area loaded.", {"OUI utilise les couleurs de lumière et les lampes de la version PSP partout. Dès la zone suivante.", "SÌ usa i colori della luce e le lampade della versione PSP in ogni area. Dalla prossima area caricata.", "AN nutzt die Lichtfarben und Lampen der PSP-Version überall. Ab dem nächsten geladenen Bereich.", "SÍ usa los colores de luz y las lámparas de la versión de PSP en todas las zonas. Desde la próxima zona."}}, // port 3077
        {"How the dark rooms themselves are lit: the PS2's darker way, or the PSP's brighter one. The flashlight stays the same.", {"L'éclairage des pièces sombres : plus sombre comme sur PS2, ou plus clair comme sur PSP. La lampe ne change pas.", "Come sono illuminate le stanze buie: più scure come su PS2 o più chiare come su PSP. La torcia non cambia.", "Wie die dunklen Räume beleuchtet sind: dunkler wie auf der PS2 oder heller wie auf der PSP. Die Taschenlampe bleibt gleich.", "Cómo se iluminan las salas oscuras: más oscuras como en PS2 o más claras como en PSP. La linterna no cambia."}}, // port 3077
        {"LIGHT COLORS", {"COULEURS DE LUMIÈRE", "COLORI DELLA LUCE", "LICHTFARBEN", "COLORES DE LUZ"}}, // port 3077
        {"How fine the flashlight's shadows are. PS2 is the PS2's own; LOW, MEDIUM and HIGH are 2, 3 and 4 times finer.", {"La finesse des ombres de la lampe. PS2 est celle de la PS2 ; BAS, MOYEN et ÉLEVÉ sont 2, 3 et 4 fois plus fins.", "Quanto sono fini le ombre della torcia. PS2 è quella della PS2; BASSO, MEDIO e ALTO sono 2, 3 e 4 volte più fini.", "Wie fein die Schatten der Taschenlampe sind. PS2 ist die der PS2; NIEDRIG, MITTEL und HOCH sind 2-, 3- und 4-mal feiner.", "Lo finas que son las sombras de la linterna. PS2 es la de PS2; BAJO, MEDIO y ALTO son 2, 3 y 4 veces más finas."}}, // port 3600
        {"PS2 keeps the shadows' edges blurred as on the PS2. SOFT: sharp near the object, softer farther away. ENHANCED flashlight only.", {"PS2 garde les bords d'ombre flous comme sur PS2. DOUX : nets près de l'objet, plus doux plus loin. Lampe AMÉLIORÉ seulement.", "PS2 mantiene i bordi delle ombre sfocati come su PS2. MORBIDO: netti vicino all'oggetto, più morbidi lontano. Solo torcia MIGLIORATO.", "PS2 lässt die Schattenkanten weich wie auf der PS2. WEICH: scharf am Objekt, weicher mit Abstand. Nur Taschenlampe VERBESSERT.", "PS2 deja los bordes de sombra difuminados como en PS2. SUAVE: nítidos junto al objeto, más suaves lejos. Solo linterna MEJORADO."}}, // port 3600
        {"SHADOW EDGES", {"BORDS DES OMBRES", "BORDI DELLE OMBRE", "SCHATTENKANTEN", "BORDES DE SOMBRA"}}, // port 3600
        {"SOFT", {"DOUX", "MORBIDO", "WEICH", "SUAVE"}}, // port 3600
        {"RENDER DISTANCE", {"DISTANCE D'AFFICHAGE", "DISTANZA VISIVA", "SICHTWEITE", "DISTANCIA DE DIBUJADO"}}, // port 6700
        {"NORMAL", {"NORMAL", "NORMALE", "NORMAL", "NORMAL"}}, // port 6700
        {"ZONE", {"ZONE", "ZONA", "BEREICH", "ZONA"}}, // port 6700
        {"ANTI-ALIASING", {"ANTICRÉNELAGE", "ANTI-ALIASING", "KANTENGLÄTTUNG", "ANTIALIASING"}}, // port 8000
        {"UPSCALING", {"MISE À L'ÉCHELLE", "UPSCALING", "HOCHSKALIERUNG", "REESCALADO"}}, // port 8000
        {"FSR ULTRA QUALITY", {"FSR ULTRA QUALITÉ", "FSR ULTRA QUALITÀ", "FSR ULTRA-QUALITÄT", "FSR ULTRA CALIDAD"}}, // port 8005
        {"FILM GRAIN", {"GRAIN DE FILM", "GRANA PELLICOLA", "FILMKORN", "GRANO DE PELÍCULA"}}, // port 8007
        {"FIELD OF VIEW", {"CHAMP DE VISION", "CAMPO VISIVO", "SICHTFELD", "CAMPO DE VISIÓN"}}, // port 11794
        {"How much the camera sees in play: GAME is the game's own view, higher shows more around Travis. Cutscenes and menus always keep the game's framing.", {"Ce que la caméra montre en jeu : JEU est la vue du jeu, plus haut montre plus autour de Travis. Les cinématiques et les menus gardent toujours le cadrage du jeu.", "Quanto vede la telecamera durante il gioco: GIOCO è la vista del gioco, più alto mostra di più attorno a Travis. Filmati e menu mantengono sempre l'inquadratura del gioco.", "Wie viel die Kamera beim Spielen zeigt: SPIEL ist die Sicht des Spiels, höher zeigt mehr um Travis herum. Zwischensequenzen und Menüs behalten immer den Bildausschnitt des Spiels.", "Cuánto ve la cámara al jugar: JUEGO es la vista del juego, más alto muestra más alrededor de Travis. Las escenas y los menús siempre mantienen el encuadre del juego."}}, // port 11794
        {"OFF: no copies are kept. Saving over a slot replaces it.", {"NON : aucune copie. Sauvegarder sur un emplacement le remplace.", "NO: nessuna copia. Salvare su uno slot lo sostituisce.", "AUS: keine Kopien. Speichern auf einem Platz ersetzt ihn.", "NO: no se guardan copias. Guardar en una ranura la sustituye."}}, // port 12505
        {"Keeps the last 3 copies of each save in saves\\backups, newest first.", {"Garde les 3 dernières copies de chaque sauvegarde dans saves\\backups.", "Tiene le ultime 3 copie di ogni salvataggio in saves\\backups.", "Behält die letzten 3 Kopien jedes Spielstands in saves\\backups.", "Guarda las 3 últimas copias de cada partida en saves\\backups."}}, // port 12505
        {"Keeps the last 5 copies of each save in saves\\backups, newest first.", {"Garde les 5 dernières copies de chaque sauvegarde dans saves\\backups.", "Tiene le ultime 5 copie di ogni salvataggio in saves\\backups.", "Behält die letzten 5 Kopien jedes Spielstands in saves\\backups.", "Guarda las 5 últimas copias de cada partida en saves\\backups."}}, // port 12505
        {"Keeps the last 10 copies of each save in saves\\backups, newest first.", {"Garde les 10 dernières copies de chaque sauvegarde dans saves\\backups.", "Tiene le ultime 10 copie di ogni salvataggio in saves\\backups.", "Behält die letzten 10 Kopien jedes Spielstands in saves\\backups.", "Guarda las 10 últimas copias de cada partida en saves\\backups."}}, // port 12505
        {"How loud the music is. 100% is the game's own level, 0% is off.", {"Le volume de la musique. 100 % est le niveau du jeu, 0 % la coupe.", "Il volume della musica. 100% è il livello del gioco, 0% la spegne.", "Wie laut die Musik ist. 100 % ist die Spiellautstärke, 0 % aus.", "El volumen de la música. 100 % es el nivel del juego, 0 % la apaga."}}, // port 12505
        {"How loud footsteps, monsters, the radio, doors and menus are.", {"Le volume des pas, monstres, radio, portes et menus.", "Il volume di passi, mostri, radio, porte e menu.", "Wie laut Schritte, Monster, Radio, Türen und Menüs sind.", "El volumen de pasos, monstruos, radio, puertas y menús."}}, // port 12505
        {"How loud cutscenes and movies are: voices, music and sounds together.", {"Le volume des cinématiques et vidéos : voix, musique et sons ensemble.", "Il volume di filmati e video: voci, musica e suoni insieme.", "Wie laut Zwischensequenzen und Filme sind: Stimmen, Musik, Geräusche.", "El volumen de escenas y vídeos: voces, música y sonidos juntos."}}, // port 12505
        {"OFF: the sound keeps playing when you switch to another window.", {"NON : le son continue quand vous passez à une autre fenêtre.", "NO: il suono continua quando passi a un'altra finestra.", "AUS: der Ton läuft weiter, wenn Sie in ein anderes Fenster wechseln.", "NO: el sonido sigue al cambiar a otra ventana."}}, // port 12505
        {"ON: the game goes quiet while its window isn't the one in use.", {"OUI : le jeu se tait quand sa fenêtre n'est pas utilisée.", "SÌ: il gioco tace quando la sua finestra non è in uso.", "AN: das Spiel ist stumm, solange sein Fenster nicht benutzt wird.", "SÍ: el juego se calla mientras su ventana no se usa."}}, // port 12505
        {"GAME: cutscene subtitles at the game's own size.", {"JEU : sous-titres des cinématiques à la taille du jeu.", "GIOCO: sottotitoli dei filmati alla dimensione del gioco.", "SPIEL: Untertitel in Zwischensequenzen in Spielgröße.", "JUEGO: subtítulos de las escenas al tamaño del juego."}}, // port 12505
        {"Bigger cutscene subtitles. They stay at the bottom of the screen.", {"Sous-titres des cinématiques plus grands, toujours en bas de l'écran.", "Sottotitoli dei filmati più grandi, sempre in basso sullo schermo.", "Größere Untertitel in Zwischensequenzen, weiter unten am Bildschirm.", "Subtítulos de escenas más grandes, siempre abajo en la pantalla."}}, // port 12505
        {"OFF: subtitles as the game shows them.", {"NON : sous-titres comme le jeu les montre.", "NO: sottotitoli come li mostra il gioco.", "AUS: Untertitel, wie das Spiel sie zeigt.", "NO: subtítulos como los muestra el juego."}}, // port 12505
        {"LIGHT: a faint dark box behind each subtitle line.", {"CLAIR : un léger cadre sombre derrière chaque ligne de sous-titres.", "CHIARO: un leggero riquadro scuro dietro ogni riga.", "HELL: ein leichter dunkler Kasten hinter jeder Untertitelzeile.", "CLARO: un recuadro oscuro suave detrás de cada línea."}}, // port 12505
        {"DARK: a strong dark box behind each subtitle line, easiest to read.", {"SOMBRE : un cadre bien sombre derrière chaque ligne, le plus lisible.", "SCURO: un riquadro ben scuro dietro ogni riga, il più leggibile.", "DUNKEL: ein kräftiger dunkler Kasten, am besten lesbar.", "OSCURO: un recuadro bien oscuro detrás de cada línea, lo más legible."}}, // port 12505
        {"OFF: the game's own text colours.", {"NON : les couleurs de texte du jeu.", "NO: i colori del testo del gioco.", "AUS: die Textfarben des Spiels.", "NO: los colores de texto del juego."}}, // port 12505
        {"RED-GREEN: red words turn amber and green words turn blue.", {"ROUGE-VERT : les mots rouges deviennent ambre, les verts bleus.", "ROSSO-VERDE: le parole rosse diventano ambra, le verdi blu.", "ROT-GRÜN: rote Wörter werden bernstein, grüne blau.", "ROJO-VERDE: las palabras rojas pasan a ámbar y las verdes a azul."}}, // port 12505
        {"BLUE-YELLOW: blue words turn pink and yellow words turn orange.", {"BLEU-JAUNE : les mots bleus deviennent roses, les jaunes orange.", "BLU-GIALLO: le parole blu diventano rosa, le gialle arancioni.", "BLAU-GELB: blaue Wörter werden rosa, gelbe orange.", "AZUL-AMARILLO: las palabras azules pasan a rosa y las amarillas a naranja."}}, // port 12505
        {"CUSTOM: the graphics lines were set by hand. Pick a preset to set them all.", {"PERSONNALISÉ : réglé à la main. Choisissez un préréglage pour tout régler.", "PERSONALIZZATO: impostato a mano. Scegli un preset per impostare tutto.", "EIGENE: von Hand eingestellt. Eine Voreinstellung stellt alles ein.", "PERSONALIZADO: ajustado a mano. Elige un preajuste para ajustarlo todo."}}, // port 12505
        {"HANDHELD: light on battery: FSR, FXAA, low shadows, no extras, 60 fps.", {"PORTABLE : ménage la batterie : FSR, FXAA, ombres basses, 60 i/s.", "PORTATILE: risparmia batteria: FSR, FXAA, ombre basse, 60 fps.", "HANDHELD: schont den Akku: FSR, FXAA, niedrige Schatten, 60 fps.", "PORTÁTIL: ahorra batería: FSR, FXAA, sombras bajas, 60 fps."}}, // port 12505
        {"BALANCED: for most PCs: SMAA, medium shadows, low extras.", {"ÉQUILIBRÉ : pour la plupart des PC : SMAA, ombres moyennes, extras bas.", "BILANCIATO: per la maggior parte dei PC: SMAA, ombre medie, extra bassi.", "AUSGEWOGEN: für die meisten PCs: SMAA, mittlere Schatten, Extras niedrig.", "EQUILIBRADO: para la mayoría de PC: SMAA, sombras medias, extras bajos."}}, // port 12505
        {"HIGH: everything up: SMAA, high shadows and extras, far view.", {"ÉLEVÉ : tout au maximum : SMAA, ombres et extras hauts, vue lointaine.", "ALTO: tutto al massimo: SMAA, ombre ed extra alti, vista lontana.", "HOCH: alles hoch: SMAA, hohe Schatten und Extras, weite Sicht.", "ALTO: todo al máximo: SMAA, sombras y extras altos, vista lejana."}}, // port 12505
        {"OFF: nothing shown. Insert still shows the full counter.", {"NON : rien d'affiché. Inser montre toujours le compteur complet.", "NO: niente. Ins mostra sempre il contatore completo.", "AUS: nichts. Einfg zeigt weiter den vollen Zähler.", "NO: no se muestra nada. Insert sigue mostrando el contador."}}, // port 12505
        {"FPS: the frame rate in the top left corner.", {"I/S : les images par seconde en haut à gauche.", "FPS: i fotogrammi al secondo in alto a sinistra.", "FPS: die Bildrate oben links.", "FPS: los fotogramas por segundo arriba a la izquierda."}}, // port 12505
        {"FPS + GRAPH: the frame rate and a graph of the last frame times.", {"I/S + GRAPHIQUE : les images par seconde et un graphique des temps.", "FPS + GRAFICO: i fotogrammi e un grafico degli ultimi tempi.", "FPS + GRAFIK: die Bildrate und eine Grafik der letzten Bildzeiten.", "FPS + GRÁFICO: los fotogramas y un gráfico de los últimos tiempos."}}, // port 12505
        {"FULL: the whole counter, memory too, and the graph, always on.", {"COMPLET : tout le compteur, mémoire comprise, et le graphique.", "COMPLETO: tutto il contatore, memoria compresa, e il grafico.", "VOLL: der ganze Zähler mit Speicher und die Grafik, immer an.", "COMPLETO: todo el contador, memoria incluida, y el gráfico."}}, // port 12505
        {"OFF: P and both sticks do nothing special in play.", {"NON : P et les deux sticks ne font rien de spécial en jeu.", "NO: P ed entrambi gli stick non fanno nulla di speciale.", "AUS: P und beide Sticks tun im Spiel nichts Besonderes.", "NO: P y ambos sticks no hacen nada especial al jugar."}}, // port 12505
        {"ON: press P or both sticks in play to freeze the game and take pictures.", {"OUI : P ou les deux sticks en jeu figent le jeu pour prendre des photos.", "SÌ: P o entrambi gli stick fermano il gioco per scattare foto.", "AN: P oder beide Sticks halten das Spiel für Fotos an.", "SÍ: P o ambos sticks congelan el juego para hacer fotos."}}, // port 12505
        {"GROUND FOG", {"BROUILLARD AU SOL", "NEBBIA A TERRA", "BODENNEBEL", "NIEBLA BAJA"}}, // port 12304
        {"Outdoors, thicker fog lying on the ground and thinning with height, drifting on the wind. LOW is a thin layer, HIGH is deep and thick. Only where the game has fog; its colour stays the game's.", {"En extérieur, un brouillard plus épais posé au sol, qui s'affine avec la hauteur et dérive avec le vent. BAS est une couche fine, ÉLEVÉ est profond et épais. Seulement là où le jeu a du brouillard ; sa couleur reste celle du jeu.", "All'aperto, una nebbia più fitta posata a terra che si dirada con l'altezza e scorre col vento. BASSO è uno strato sottile, ALTO è profondo e fitto. Solo dove il gioco ha nebbia; il colore resta quello del gioco.", "Draußen dichterer Nebel, der am Boden liegt, nach oben dünner wird und im Wind treibt. NIEDRIG ist eine dünne Schicht, HOCH ist tief und dicht. Nur wo das Spiel Nebel hat; seine Farbe bleibt die des Spiels.", "En exteriores, una niebla más densa a ras de suelo que se aclara con la altura y se mueve con el viento. BAJO es una capa fina, ALTO es profunda y densa. Solo donde el juego tiene niebla; su color sigue siendo el del juego."}}, // port 12304
        {"LIGHTS IN FOG", {"LUMIÈRES DANS LE BROUILLARD", "LUCI NELLA NEBBIA", "LICHTER IM NEBEL", "LUCES EN LA NIEBLA"}}, // port 12305
        {"Lit windows, lamps, screens and other bright things glow softly into the fog around them, more the foggier it is there. Only where the game has fog.", {"Les fenêtres éclairées, les lampes, les écrans et autres choses lumineuses rayonnent doucement dans le brouillard autour d'eux, d'autant plus qu'il y est épais. Seulement là où le jeu a du brouillard.", "Finestre illuminate, lampade, schermi e altre cose luminose brillano dolcemente nella nebbia intorno, tanto più quanto è fitta. Solo dove il gioco ha nebbia.", "Beleuchtete Fenster, Lampen, Bildschirme und andere helle Dinge leuchten sanft in den Nebel um sie herum, umso mehr, je dichter er dort ist. Nur wo das Spiel Nebel hat.", "Las ventanas iluminadas, lámparas, pantallas y otras cosas brillantes resplandecen suavemente en la niebla a su alrededor, más cuanto más densa sea. Solo donde el juego tiene niebla."}}, // port 12305
        {"PERFORMANCE OVERLAY", {"AFFICHAGE DES PERFORMANCES", "INDICATORE PRESTAZIONI", "LEISTUNGSANZEIGE", "INDICADOR DE RENDIMIENTO"}}, // port 12503
        {"Shows how the game is running in the top left corner. FPS shows the frame rate, FPS + GRAPH adds the last few seconds of frame times, FULL also shows memory use. OFF hides it (Insert still shows the full counter).", {"Montre comment tourne le jeu en haut à gauche. I/S montre les images par seconde, I/S + GRAPHIQUE ajoute les temps d'image des dernières secondes, COMPLET montre aussi la mémoire. NON le cache (Inser montre toujours le compteur complet).", "Mostra come gira il gioco in alto a sinistra. FPS mostra i fotogrammi al secondo, FPS + GRAFICO aggiunge i tempi degli ultimi secondi, COMPLETO mostra anche la memoria. NO lo nasconde (Ins mostra sempre il contatore completo).", "Zeigt oben links, wie das Spiel läuft. FPS zeigt die Bildrate, FPS + GRAFIK dazu die Bildzeiten der letzten Sekunden, VOLL auch den Speicher. AUS blendet es aus (Einfg zeigt weiter den vollen Zähler).", "Muestra arriba a la izquierda cómo va el juego. FPS muestra los fotogramas por segundo, FPS + GRÁFICO añade los tiempos de los últimos segundos, COMPLETO también la memoria. NO lo oculta (Insert sigue mostrando el contador completo)."}}, // port 12503
        {"FPS + GRAPH", {"I/S + GRAPHIQUE", "FPS + GRAFICO", "FPS + GRAFIK", "FPS + GRÁFICO"}}, // port 12503
        {"PRESET", {"PRÉRÉGLAGE", "PRESET", "VOREINSTELLUNG", "PREAJUSTE"}}, // port 12503
        {"Sets the graphics lines at once for the kind of PC you play on. HANDHELD is light on battery (FSR, lower shadows, 60 fps), BALANCED is for most PCs, HIGH turns the extras up. CUSTOM means the lines were changed by hand.", {"Règle d'un coup les lignes graphiques selon votre PC. PORTABLE ménage la batterie (FSR, ombres plus basses, 60 i/s), ÉQUILIBRÉ convient à la plupart des PC, ÉLEVÉ pousse les extras. PERSONNALISÉ signifie que les lignes ont été changées à la main.", "Imposta tutte insieme le voci grafiche per il tipo di PC. PORTATILE risparmia batteria (FSR, ombre più basse, 60 fps), BILANCIATO va per la maggior parte dei PC, ALTO alza gli extra. PERSONALIZZATO vuol dire che le voci sono state cambiate a mano.", "Stellt die Grafikzeilen auf einmal für Ihren PC ein. HANDHELD schont den Akku (FSR, niedrigere Schatten, 60 fps), AUSGEWOGEN passt für die meisten PCs, HOCH dreht die Extras auf. EIGENE heißt, die Zeilen wurden von Hand geändert.", "Ajusta de una vez las líneas gráficas según tu PC. PORTÁTIL ahorra batería (FSR, sombras más bajas, 60 fps), EQUILIBRADO sirve para la mayoría de PC, ALTO sube los extras. PERSONALIZADO significa que las líneas se cambiaron a mano."}}, // port 12503
        {"HANDHELD", {"PORTABLE", "PORTATILE", "HANDHELD", "PORTÁTIL"}}, // port 12503
        {"BALANCED", {"ÉQUILIBRÉ", "BILANCIATO", "AUSGEWOGEN", "EQUILIBRADO"}}, // port 12503
        {"SUBTITLE SIZE", {"TAILLE DES SOUS-TITRES", "DIMENSIONE SOTTOTITOLI", "UNTERTITELGRÖSSE", "TAMAÑO DE SUBTÍTULOS"}}, // port 12502
        {"How big the cutscene subtitles are. GAME is the game's own size; bigger sizes make the letters and their lines larger and keep them at the bottom of the screen.", {"La taille des sous-titres des cinématiques. JEU est la taille du jeu ; plus grand agrandit les lettres et leurs lignes et les garde en bas de l'écran.", "La dimensione dei sottotitoli dei filmati. GIOCO è la dimensione del gioco; più grande ingrandisce lettere e righe e le tiene in basso sullo schermo.", "Wie groß die Untertitel der Zwischensequenzen sind. SPIEL ist die Größe des Spiels; größere Stufen machen Buchstaben und Zeilen größer und lassen sie unten am Bildschirm.", "El tamaño de los subtítulos de las escenas. JUEGO es el tamaño del juego; más grande agranda las letras y sus líneas y las mantiene abajo en la pantalla."}}, // port 12502
        {"SUBTITLE BACKGROUND", {"FOND DES SOUS-TITRES", "SFONDO SOTTOTITOLI", "UNTERTITELHINTERGRUND", "FONDO DE SUBTÍTULOS"}}, // port 12502
        {"Puts a see-through dark box behind each subtitle line so it is easier to read on bright scenes. LIGHT lets more of the picture through, DARK less. OFF is the game's own look.", {"Place un cadre sombre transparent derrière chaque ligne de sous-titres pour mieux les lire sur les scènes claires. CLAIR laisse voir plus l'image, SOMBRE moins. NON garde l'aspect du jeu.", "Mette un riquadro scuro trasparente dietro ogni riga di sottotitoli, così si leggono meglio sulle scene chiare. CHIARO lascia vedere di più l'immagine, SCURO meno. NO è l'aspetto del gioco.", "Legt einen durchsichtigen dunklen Kasten hinter jede Untertitelzeile, damit sie auf hellen Szenen besser lesbar ist. HELL lässt mehr vom Bild durch, DUNKEL weniger. AUS ist das Aussehen des Spiels.", "Pone un recuadro oscuro transparente detrás de cada línea de subtítulos para leerla mejor en escenas claras. CLARO deja ver más la imagen, OSCURO menos. NO es el aspecto del juego."}}, // port 12502
        {"LIGHT", {"CLAIR", "CHIARO", "HELL", "CLARO"}}, // port 12502
        {"DARK", {"SOMBRE", "SCURO", "DUNKEL", "OSCURO"}}, // port 12502
        {"COLOUR HELP", {"AIDE COULEURS", "AIUTO COLORI", "FARBHILFE", "AYUDA DE COLOR"}}, // port 12502
        {"Shows coloured words and highlights in the game's text in colours that stay easy to tell apart with red-green or blue-yellow colour blindness. White text never changes. OFF keeps the game's colours.", {"Affiche les mots et surlignages colorés du jeu dans des couleurs faciles à distinguer en cas de daltonisme rouge-vert ou bleu-jaune. Le texte blanc ne change jamais. NON garde les couleurs du jeu.", "Mostra parole e evidenziazioni colorate del gioco in colori facili da distinguere con daltonismo rosso-verde o blu-giallo. Il testo bianco non cambia mai. NO mantiene i colori del gioco.", "Zeigt farbige Wörter und Hervorhebungen im Spieltext in Farben, die bei Rot-Grün- oder Blau-Gelb-Farbenblindheit gut zu unterscheiden sind. Weißer Text bleibt immer gleich. AUS behält die Farben des Spiels.", "Muestra las palabras y resaltados de color del juego en colores fáciles de distinguir con daltonismo rojo-verde o azul-amarillo. El texto blanco nunca cambia. NO mantiene los colores del juego."}}, // port 12502
        {"RED-GREEN", {"ROUGE-VERT", "ROSSO-VERDE", "ROT-GRÜN", "ROJO-VERDE"}}, // port 12502
        {"BLUE-YELLOW", {"BLEU-JAUNE", "BLU-GIALLO", "BLAU-GELB", "AZUL-AMARILLO"}}, // port 12502
        {"MUTE IN BACKGROUND", {"SILENCE EN ARRIÈRE-PLAN", "MUTO IN SECONDO PIANO", "IM HINTERGRUND STUMM", "SILENCIO EN SEGUNDO PLANO"}}, // port 12501
        {"ON makes the game silent while its window isn't the one in use (another window clicked, Alt+Tab, minimized). OFF keeps the sound playing, as before.", {"OUI rend le jeu muet quand sa fenêtre n'est pas celle utilisée (autre fenêtre, Alt+Tab, réduite). NON garde le son, comme avant.", "SÌ rende il gioco muto quando la sua finestra non è quella in uso (altra finestra, Alt+Tab, ridotta). NO mantiene il suono, come prima.", "AN macht das Spiel stumm, solange sein Fenster nicht benutzt wird (anderes Fenster, Alt+Tab, minimiert). AUS lässt den Ton weiterlaufen, wie bisher.", "SÍ silencia el juego mientras su ventana no es la que se usa (otra ventana, Alt+Tab, minimizada). NO mantiene el sonido, como antes."}}, // port 12501
        {"CUTSCENE VOLUME", {"VOLUME DES CINÉMATIQUES", "VOLUME FILMATI", "LAUTSTÄRKE DER ZWISCHENSEQUENZEN", "VOLUMEN DE LAS ESCENAS"}}, // port 12501
        {"How loud cutscenes and movies are: their voices, music and sounds together, as the game keeps them in one track. 100% is the game's own level.", {"Le volume des cinématiques et des vidéos : leurs voix, musique et sons ensemble, car le jeu les garde sur une seule piste. 100 % est le niveau du jeu.", "Il volume di filmati e video: voci, musica e suoni insieme, perché il gioco li tiene in una sola traccia. 100% è il livello del gioco.", "Wie laut Zwischensequenzen und Filme sind: ihre Stimmen, Musik und Geräusche zusammen, da das Spiel sie in einer Spur hält. 100 % ist die Lautstärke des Spiels.", "El volumen de las escenas y los vídeos: sus voces, música y sonidos juntos, ya que el juego los guarda en una sola pista. 100 % es el nivel del juego."}}, // port 12501
        {"EFFECTS VOLUME", {"VOLUME DES EFFETS", "VOLUME EFFETTI", "EFFEKTLAUTSTÄRKE", "VOLUMEN DE EFECTOS"}}, // port 12501
        {"How loud everything else is during play: footsteps, monsters, the radio, doors and menus. 100% is the game's own level.", {"Le volume de tout le reste en jeu : pas, monstres, radio, portes et menus. 100 % est le niveau du jeu.", "Il volume di tutto il resto durante il gioco: passi, mostri, radio, porte e menu. 100% è il livello del gioco.", "Wie laut alles andere beim Spielen ist: Schritte, Monster, das Radio, Türen und Menüs. 100 % ist die Lautstärke des Spiels.", "El volumen de todo lo demás al jugar: pasos, monstruos, la radio, puertas y menús. 100 % es el nivel del juego."}}, // port 12501
        {"MUSIC VOLUME", {"VOLUME DE LA MUSIQUE", "VOLUME MUSICA", "MUSIKLAUTSTÄRKE", "VOLUMEN DE LA MÚSICA"}}, // port 12501
        {"How loud the game's music is. 100% is the game's own level, 0% turns the music off.", {"Le volume de la musique du jeu. 100 % est le niveau du jeu, 0 % coupe la musique.", "Il volume della musica del gioco. 100% è il livello del gioco, 0% spegne la musica.", "Wie laut die Musik des Spiels ist. 100 % ist die Lautstärke des Spiels, 0 % schaltet die Musik aus.", "El volumen de la música del juego. 100 % es el nivel del juego, 0 % apaga la música."}}, // port 12501
        {"SAVE BACKUPS", {"SAUVEGARDES DE SECOURS", "COPIE DI SICUREZZA", "SICHERUNGSKOPIEN", "COPIAS DE SEGURIDAD"}}, // port 12500
        {"Keeps copies of each save before it is saved over, in the saves folder's backups folder. OFF keeps none. 3, 5 or 10 copies of each slot, newest first.", {"Garde des copies de chaque sauvegarde avant qu'elle soit remplacée, dans le dossier backups des sauvegardes. NON n'en garde aucune. 3, 5 ou 10 copies par emplacement, la plus récente d'abord.", "Conserva copie di ogni salvataggio prima che venga sovrascritto, nella cartella backups dei salvataggi. NO non ne conserva. 3, 5 o 10 copie per slot, la più recente per prima.", "Behält Kopien jedes Spielstands, bevor er überschrieben wird, im Ordner backups der Spielstände. AUS behält keine. 3, 5 oder 10 Kopien pro Platz, die neueste zuerst.", "Guarda copias de cada partida antes de sobrescribirla, en la carpeta backups de las partidas. NO no guarda ninguna. 3, 5 o 10 copias por ranura, la más reciente primero."}}, // port 12500
        {"CUTSCENE DEPTH OF FIELD", {"PROFONDEUR DE CHAMP (CINÉMATIQUES)", "PROFONDITÀ DI CAMPO (FILMATI)", "TIEFENSCHÄRFE (ZWISCHENSEQUENZEN)", "PROFUNDIDAD DE CAMPO (ESCENAS)"}}, // port 11793
        {"In the game's own cutscenes, what's nearer or farther than what the camera looks at goes softly out of focus, like a film camera. OFF is the game's sharp picture. HIGH blurs more and costs more. Never during play.", {"Dans les cinématiques du jeu, ce qui est plus près ou plus loin que ce que regarde la caméra devient doucement flou, comme avec une caméra de cinéma. NON est l'image nette du jeu. HAUT floute plus et coûte plus. Jamais en jeu.", "Nei filmati del gioco, ciò che è più vicino o più lontano di ciò che inquadra la telecamera va dolcemente fuori fuoco, come una cinepresa. NO è l'immagine nitida del gioco. ALTO sfoca di più e costa di più. Mai durante il gioco.", "In den Zwischensequenzen des Spiels wird, was näher oder ferner ist als das, worauf die Kamera blickt, sanft unscharf, wie bei einer Filmkamera. AUS ist das scharfe Bild des Spiels. HOCH verwischt mehr und kostet mehr. Nie beim Spielen.", "En las escenas del juego, lo que está más cerca o más lejos de lo que mira la cámara se desenfoca suavemente, como una cámara de cine. NO es la imagen nítida del juego. ALTO desenfoca más y cuesta más. Nunca al jugar."}}, // port 11793
        {"HDR OUTPUT", {"SORTIE HDR", "USCITA HDR", "HDR-AUSGABE", "SALIDA HDR"}}, // port 11792
        {"Sends the picture to an HDR screen as HDR. ON keeps the game's own colours, VIVID also makes lamps and the flashlight brighter. Needs the VULKAN renderer and HDR turned on in Windows' display settings; shows OFF otherwise.", {"Envoie l'image à un écran HDR en HDR. OUI garde les couleurs du jeu, VIF rend aussi les lampes et la lampe torche plus lumineuses. Demande le rendu VULKAN et le HDR activé dans les réglages d'affichage de Windows ; sinon NON.", "Invia l'immagine a uno schermo HDR in HDR. SÌ mantiene i colori del gioco, VIVIDO rende anche più luminose le lampade e la torcia. Richiede il renderer VULKAN e l'HDR attivo nelle impostazioni dello schermo di Windows; altrimenti NO.", "Schickt das Bild als HDR an einen HDR-Bildschirm. AN behält die Farben des Spiels, LEBHAFT macht auch Lampen und die Taschenlampe heller. Braucht den VULKAN-Renderer und HDR in den Windows-Anzeigeeinstellungen; sonst AUS.", "Envía la imagen a una pantalla HDR como HDR. SÍ mantiene los colores del juego, VIVO también hace más brillantes las lámparas y la linterna. Necesita el renderizador VULKAN y el HDR activado en la configuración de pantalla de Windows; si no, NO."}}, // port 11792
        {"BLOOD RAIN", {"PLUIE DE SANG", "PIOGGIA DI SANGUE", "BLUTREGEN", "LLUVIA DE SANGRE"}}, // port 11791
        {"Dark red rain falls in the Otherworld town's streets. OFF is the game's look. HIGH has more drops and costs more. Only outdoors in the Otherworld town, never under a roof you can see.", {"Une pluie rouge sombre tombe dans les rues de la ville de l'Autre Monde. NON est l'aspect du jeu. HAUT a plus de gouttes et coûte plus. Seulement dehors dans la ville de l'Autre Monde, jamais sous un toit visible.", "Una pioggia rosso scuro cade nelle strade della città dell'Altro Mondo. NO è l'aspetto del gioco. ALTO ha più gocce e costa di più. Solo all'aperto nella città dell'Altro Mondo, mai sotto un tetto visibile.", "Dunkelroter Regen fällt in den Straßen der Stadt der Anderwelt. AUS ist das Aussehen des Spiels. HOCH hat mehr Tropfen und kostet mehr. Nur draußen in der Stadt der Anderwelt, nie unter einem sichtbaren Dach.", "Una lluvia rojo oscuro cae en las calles del pueblo del Otro Mundo. NO es el aspecto del juego. ALTO tiene más gotas y cuesta más. Solo al aire libre en el pueblo del Otro Mundo, nunca bajo un techo visible."}}, // port 11791
        {"FALLING ASH", {"CENDRES QUI TOMBENT", "CENERE CHE CADE", "FALLENDE ASCHE", "CENIZA QUE CAE"}}, // port 11791
        {"Grey ash drifts down from the sky in the fog town's streets. OFF is the game's look. HIGH has more flakes and costs more. Only outdoors in the town, never under a roof you can see.", {"De la cendre grise tombe du ciel dans les rues de la ville dans le brouillard. NON est l'aspect du jeu. HAUT a plus de flocons et coûte plus. Seulement dehors en ville, jamais sous un toit visible.", "Cenere grigia scende dal cielo nelle strade della città nella nebbia. NO è l'aspetto del gioco. ALTO ha più fiocchi e costa di più. Solo all'aperto in città, mai sotto un tetto visibile.", "Graue Asche fällt in den Straßen der Nebelstadt vom Himmel. AUS ist das Aussehen des Spiels. HOCH hat mehr Flocken und kostet mehr. Nur draußen in der Stadt, nie unter einem sichtbaren Dach.", "Ceniza gris cae del cielo en las calles del pueblo con niebla. NO es el aspecto del juego. ALTO tiene más copos y cuesta más. Solo al aire libre en el pueblo, nunca bajo un techo visible."}}, // port 11791
        {"FOG AMOUNT", {"QUANTITÉ DE BROUILLARD", "QUANTITÀ DI NEBBIA", "NEBELMENGE", "CANTIDAD DE NIEBLA"}}, // port 12309
        {"How many of the game's drifting fog sheets are drawn outdoors. ORIGINAL is the game's. MEDIUM draws 2/3 of them and LOW 1/3, each a little thicker so the fog looks about as deep: faster on weaker PCs.", {"Combien des nappes de brouillard du jeu sont dessinées en extérieur. ORIGINAL est celui du jeu. MOYEN en dessine 2/3 et BAS 1/3, chacune un peu plus épaisse pour que le brouillard paraisse aussi profond : plus rapide sur les PC modestes.", "Quanti dei banchi di nebbia del gioco vengono disegnati all'aperto. ORIGINALE è quello del gioco. MEDIO ne disegna 2/3 e BASSO 1/3, ognuno un po' più fitto perché la nebbia sembri profonda uguale: più veloce sui PC deboli.", "Wie viele der treibenden Nebelschwaden des Spiels draußen gezeichnet werden. ORIGINAL ist die des Spiels. MITTEL zeichnet 2/3 davon und NIEDRIG 1/3, jede etwas dichter, damit der Nebel ähnlich tief wirkt: schneller auf schwächeren PCs.", "Cuántas de las capas de niebla del juego se dibujan en exteriores. ORIGINAL es la del juego. MEDIO dibuja 2/3 y BAJO 1/3, cada una algo más densa para que la niebla parezca igual de profunda: más rápido en PC modestos."}}, // port 12309
        {"DISTANCE FOG QUALITY", {"QUALITÉ DU BROUILLARD LOINTAIN", "QUALITÀ NEBBIA LONTANA", "FERNNEBEL-QUALITÄT", "CALIDAD DE NIEBLA LEJANA"}}, // port 11790
        {"HIGH works the game's fog out for every pixel instead of every corner, with no bands, a little thicker low down and thinner up high. ORIGINAL is the game's fog. Its distance and colour stay the game's.", {"HAUT calcule le brouillard du jeu pour chaque pixel au lieu de chaque coin, sans bandes, un peu plus épais en bas et plus fin en haut. ORIGINAL est le brouillard du jeu. Sa distance et sa couleur restent celles du jeu.", "ALTO calcola la nebbia del gioco per ogni pixel invece che per ogni vertice, senza bande, un po' più fitta in basso e più rada in alto. ORIGINALE è la nebbia del gioco. Distanza e colore restano quelli del gioco.", "HOCH berechnet den Nebel des Spiels für jedes Pixel statt für jede Ecke, ohne Streifen, unten etwas dichter und oben dünner. ORIGINAL ist der Nebel des Spiels. Entfernung und Farbe bleiben die des Spiels.", "ALTO calcula la niebla del juego en cada píxel en lugar de en cada vértice, sin bandas, algo más densa abajo y más fina arriba. ORIGINAL es la niebla del juego. Su distancia y color siguen siendo los del juego."}}, // port 11790
        {"FOG STYLE", {"STYLE DE BROUILLARD", "STILE NEBBIA", "NEBELSTIL", "ESTILO DE NIEBLA"}}, // port 11790
        {"DISTANCE FOG", {"BROUILLARD LOINTAIN", "NEBBIA LONTANA", "FERNNEBEL", "NIEBLA LEJANA"}}, // port 12303
        {"ORIGINAL is the game's fog. HIGH works it out for every pixel, with no bands, a little thicker low down. SMOOTH starts as a light haze close up and thickens steadily, colours fading in the middle distance first. DEEP keeps things clear close up, then thickens quickly. Its distance and colour stay the game's.", {"ORIGINAL est le brouillard du jeu. HAUT le calcule pour chaque pixel, sans bandes, un peu plus épais en bas. DOUX commence par une légère brume de près et s'épaissit régulièrement, les couleurs s'estompant d'abord à mi-distance. PROFOND garde la vue nette de près, puis s'épaissit vite. Sa distance et sa couleur restent celles du jeu.", "ORIGINALE è la nebbia del gioco. ALTO la calcola per ogni pixel, senza bande, un po' più fitta in basso. MORBIDA inizia come una leggera foschia da vicino e si infittisce gradualmente, con i colori che sbiadiscono prima a media distanza. PROFONDA lascia nitido da vicino, poi si infittisce in fretta. Distanza e colore restano quelli del gioco.", "ORIGINAL ist der Nebel des Spiels. HOCH berechnet ihn für jedes Pixel, ohne Streifen, unten etwas dichter. WEICH beginnt nah als leichter Dunst und wird stetig dichter, die Farben verblassen zuerst in mittlerer Entfernung. TIEF lässt die Nähe klar und wird dann schnell dicht. Entfernung und Farbe bleiben die des Spiels.", "ORIGINAL es la niebla del juego. ALTO la calcula en cada píxel, sin bandas, algo más densa abajo. SUAVE empieza como una ligera bruma de cerca y se espesa poco a poco, con los colores apagándose primero a media distancia. PROFUNDA deja nítido lo cercano y luego se espesa rápido. Su distancia y color siguen siendo los del juego."}}, // port 12303
        {"SMOOTH", {"DOUX", "MORBIDA", "WEICH", "SUAVE"}}, // port 12303
        {"DEEP", {"PROFOND", "PROFONDA", "TIEF", "PROFUNDA"}}, // port 12303
        {"SOFT DRIFTING makes the outdoor fog drift and billow in thicker and thinner patches on a slow wind, around the game's own fog. ORIGINAL is the game's even fog. Its distance and colour stay the game's.", {"DÉRIVE DOUCE fait dériver et onduler le brouillard extérieur en nappes plus épaisses et plus fines sur un vent lent, autour du brouillard du jeu. ORIGINAL est le brouillard uniforme du jeu. Sa distance et sa couleur restent celles du jeu.", "DERIVA MORBIDA fa scorrere e ondeggiare la nebbia all'aperto in banchi più fitti e più radi su un vento lento, attorno alla nebbia del gioco. ORIGINALE è la nebbia uniforme del gioco. Distanza e colore restano quelli del gioco.", "SANFT TREIBEND lässt den Nebel draußen in dichteren und dünneren Schwaden in einem langsamen Wind treiben und wogen, um den Nebel des Spiels herum. ORIGINAL ist der gleichmäßige Nebel des Spiels. Entfernung und Farbe bleiben die des Spiels.", "DERIVA SUAVE hace que la niebla exterior se desplace y ondule en bancos más densos y más finos con un viento lento, alrededor de la niebla del juego. ORIGINAL es la niebla uniforme del juego. Su distancia y color siguen siendo los del juego."}}, // port 11790
        {"VOLUMETRIC FOG", {"BROUILLARD VOLUMÉTRIQUE", "NEBBIA VOLUMETRICA", "VOLUMETRISCHER NEBEL", "NIEBLA VOLUMÉTRICA"}}, // port 11790
        {"Lets the flashlight's beam light up the fog it passes through. OFF is the game's fog. HIGH is smoother and costs more. Only where the game has fog.", {"Le faisceau de la lampe éclaire le brouillard qu'il traverse. NON est le brouillard du jeu. HAUT est plus doux et coûte plus. Seulement là où le jeu a du brouillard.", "Il fascio della torcia illumina la nebbia che attraversa. NO è la nebbia del gioco. ALTO è più morbido e costa di più. Solo dove il gioco ha nebbia.", "Der Strahl der Taschenlampe erhellt den Nebel, durch den er geht. AUS ist der Nebel des Spiels. HOCH ist weicher und kostet mehr. Nur wo das Spiel Nebel hat.", "El haz de la linterna ilumina la niebla que atraviesa. NO es la niebla del juego. ALTO es más suave y cuesta más. Solo donde el juego tiene niebla."}}, // port 11790
        {"MODEL ROUNDING", {"ARRONDI DES MODÈLES", "ARROTONDAMENTO MODELLI", "MODELLRUNDUNG", "REDONDEO DE MODELOS"}}, // port 11780
        {"Rounds the characters' blocky edges as they load: heads, shoulders and arms get smooth curves made from the models' own shapes, on every renderer. OFF is the PS2's shapes. HIGH is smoother and costs a little more. Takes effect from the next room.", {"Arrondit les angles des personnages à leur chargement : têtes, épaules et bras reçoivent des courbes douces tirées de leurs propres formes, sur tous les moteurs de rendu. NON garde les formes de la PS2. HAUT est plus lisse et coûte un peu plus. Prend effet à la pièce suivante.", "Arrotonda gli spigoli dei personaggi al caricamento: teste, spalle e braccia ricevono curve morbide tratte dalle loro forme, con ogni renderer. NO mantiene le forme della PS2. ALTO è più liscio e costa un po' di più. Vale dalla stanza successiva.", "Rundet die kantigen Figuren beim Laden ab: Köpfe, Schultern und Arme bekommen weiche Kurven aus ihren eigenen Formen, mit jedem Renderer. AUS behält die Formen der PS2. HOCH ist glatter und kostet etwas mehr. Gilt ab dem nächsten Raum.", "Redondea las aristas de los personajes al cargarlos: cabezas, hombros y brazos reciben curvas suaves sacadas de sus propias formas, con cualquier renderizador. NO mantiene las formas de PS2. ALTO es más suave y cuesta un poco más. Se aplica desde la siguiente sala."}}, // port 11780
        {"SURFACE DETAIL", {"DÉTAIL DES SURFACES", "DETTAGLIO SUPERFICI", "OBERFLÄCHENDETAIL", "DETALLE DE SUPERFICIES"}}, // port 11770
        {"Makes the level's surfaces catch the flashlight: cracks, bricks and boards get small bumps made from their own textures. OFF is the PS2's smooth light. Only the flashlight's light changes; characters and menus never.", {"Les surfaces du niveau accrochent la lampe : fissures, briques et planches reçoivent de petits reliefs tirés de leurs propres textures. NON est la lumière douce de la PS2. Seule la lumière de la lampe change ; jamais les personnages ni les menus.", "Le superfici del livello catturano la torcia: crepe, mattoni e assi ricevono piccoli rilievi presi dalle loro texture. NO è la luce morbida della PS2. Cambia solo la luce della torcia; mai i personaggi o i menu.", "Die Oberflächen des Levels fangen die Taschenlampe ein: Risse, Ziegel und Bretter bekommen kleine Unebenheiten aus ihren eigenen Texturen. AUS ist das weiche Licht der PS2. Nur das Licht der Lampe ändert sich; nie Figuren oder Menüs.", "Las superficies del nivel captan la linterna: grietas, ladrillos y tablas reciben pequeños relieves sacados de sus propias texturas. NO es la luz suave de PS2. Solo cambia la luz de la linterna; nunca los personajes ni los menús."}}, // port 11770
        {"TEXTURE QUALITY", {"QUALITÉ DES TEXTURES", "QUALITÀ TEXTURE", "TEXTURQUALITÄT", "CALIDAD DE TEXTURAS"}}, // port 11760
        {"SHARP reads the game's own textures better: crisp up close instead of smeary, and cleaner small copies so distant floors don't go muddy. ORIGINAL reads them as the game does. New small copies are made for textures loaded after the change.", {"NET lit mieux les textures du jeu : nettes de près au lieu de baveuses, et des petites copies plus propres pour que les sols lointains ne deviennent pas boueux. ORIGINAL les lit comme le jeu. Les nouvelles petites copies sont faites pour les textures chargées après le changement.", "NITIDA legge meglio le texture del gioco: nitide da vicino invece che impastate, e copie piccole più pulite perché i pavimenti lontani non diventino fangosi. ORIGINALE le legge come il gioco. Le nuove copie piccole valgono per le texture caricate dopo il cambio.", "SCHARF liest die Texturen des Spiels besser: aus der Nähe klar statt verschmiert, und sauberere kleine Kopien, damit ferne Böden nicht matschig werden. ORIGINAL liest sie wie das Spiel. Neue kleine Kopien gibt es für Texturen, die nach der Änderung geladen werden.", "NÍTIDA lee mejor las texturas del juego: nítidas de cerca en vez de borrosas, y copias pequeñas más limpias para que los suelos lejanos no se vean turbios. ORIGINAL las lee como el juego. Las nuevas copias pequeñas son para texturas cargadas tras el cambio."}}, // port 11760
        {"SHARPENING", {"NETTETÉ", "NITIDEZZA", "SCHÄRFE", "NITIDEZ"}}, // port 11750
        {"CLARITY", {"CLARTÉ", "CHIAREZZA", "KLARHEIT", "CLARIDAD"}}, // port 12306
        {"Local contrast: brings out shape and texture in the middle tones (stone, wood, cloth, faces) without making edges harsh or the picture noisy. OFF is the picture as it is drawn; higher is stronger. Bright and dark parts and film grain stay as they are.", {"Contraste local : fait ressortir les formes et les textures dans les tons moyens (pierre, bois, tissu, visages) sans durcir les contours ni ajouter de bruit. OFF est l'image telle qu'elle est dessinée ; plus haut est plus fort. Les parties claires et sombres et le grain de film restent tels quels.", "Contrasto locale: fa risaltare forme e texture nei toni medi (pietra, legno, stoffa, volti) senza indurire i bordi né aggiungere rumore. OFF è l'immagine come viene disegnata; più alto è più forte. Le parti chiare e scure e la grana pellicola restano come sono.", "Lokaler Kontrast: hebt Formen und Texturen in den Mitteltönen hervor (Stein, Holz, Stoff, Gesichter), ohne Kanten hart oder das Bild unruhig zu machen. OFF ist das Bild, wie es gezeichnet wird; höher ist stärker. Helle und dunkle Teile und das Filmkorn bleiben, wie sie sind.", "Contraste local: resalta formas y texturas en los tonos medios (piedra, madera, tela, caras) sin endurecer los bordes ni añadir ruido. OFF es la imagen tal como se dibuja; más alto es más fuerte. Las partes claras y oscuras y el grano de película siguen igual."}}, // port 12306
        {"Brings back soft texture detail after anti-aliasing and upscaling. OFF is the picture as it is drawn; higher is sharper. Crisp edges get less, so no halos, and film grain stays as it is.", {"Ramène le détail doux des textures après l'anticrénelage et la mise à l'échelle. NON garde l'image telle qu'elle est dessinée ; plus haut est plus net. Les bords nets en reçoivent moins, donc pas de halos, et le grain de film reste tel quel.", "Riporta il dettaglio morbido delle texture dopo l'anti-aliasing e l'upscaling. NO lascia l'immagine com'è disegnata; più alto è più nitido. I bordi già netti ne ricevono meno, quindi niente aloni, e la grana resta com'è.", "Holt weiches Texturdetail nach Kantenglättung und Hochskalierung zurück. AUS lässt das Bild wie gezeichnet; höher ist schärfer. Scharfe Kanten bekommen weniger, also keine Lichthöfe, und das Filmkorn bleibt, wie es ist.", "Recupera el detalle suave de las texturas tras el antialiasing y el escalado. NO deja la imagen como se dibuja; más alto es más nítido. Los bordes ya nítidos reciben menos, así que no hay halos, y el grano sigue igual."}}, // port 11750
        {"TEXTURE FILTERING", {"FILTRAGE DES TEXTURES", "FILTRO TEXTURE", "TEXTURFILTER", "FILTRADO DE TEXTURAS"}}, // port 11740
        {"Keeps floors, roads and walls sharp when seen at a shallow angle, further away. OFF is the game's own filtering. Higher is sharper; nearly free on most GPUs. Pixel-sharp textures keep their PS2 look.", {"Garde les sols, routes et murs nets vus de biais, plus loin. NON garde le filtrage du jeu. Plus haut est plus net ; presque gratuit sur la plupart des GPU. Les textures nettes au pixel gardent leur aspect PS2.", "Mantiene nitidi pavimenti, strade e muri visti di sbieco, più lontano. NO lascia il filtro del gioco. Più alto è più nitido; quasi gratis sulla maggior parte delle GPU. Le texture nitide al pixel tengono l'aspetto PS2.", "Hält Böden, Straßen und Wände auch schräg gesehen weiter entfernt scharf. AUS behält die Filterung des Spiels. Höher ist schärfer; auf den meisten GPUs fast kostenlos. Pixelscharfe Texturen behalten ihren PS2-Look.", "Mantiene nítidos suelos, calles y paredes vistos de lado, más lejos. NO deja el filtrado del juego. Más alto es más nítido; casi gratis en la mayoría de GPU. Las texturas nítidas al píxel conservan su aspecto PS2."}}, // port 11740
        {"COLOR GRADING", {"ÉTALONNAGE", "CORREZIONE COLORE", "FARBGEBUNG", "GRADACIÓN DE COLOR"}}, // port 11730
        {"A colour look over the 3D. OFF is the game's own colours. PS2 TV: as on a CRT television. FILM: soft film contrast. COLD: less colour, a cold cast. WARM: an old-photo warmth. Menus keep their colours.", {"Un rendu des couleurs sur la 3D. NON garde les couleurs du jeu. PS2 TV : comme sur un téléviseur cathodique. FILM : contraste doux de pellicule. COLD : moins de couleur, une teinte froide. WARM : la chaleur d'une vieille photo. Les menus gardent leurs couleurs.", "Un aspetto dei colori sul 3D. NO lascia i colori del gioco. PS2 TV: come su un televisore a tubo. FILM: contrasto morbido da pellicola. COLD: meno colore, una tinta fredda. WARM: il calore di una vecchia foto. I menu tengono i loro colori.", "Ein Farblook über dem 3D-Bild. AUS behält die Farben des Spiels. PS2 TV: wie auf einem Röhrenfernseher. FILM: weicher Filmkontrast. COLD: weniger Farbe, ein kalter Stich. WARM: die Wärme eines alten Fotos. Menüs behalten ihre Farben.", "Un aspecto de color sobre el 3D. NO deja los colores del juego. PS2 TV: como en un televisor de tubo. FILM: contraste suave de película. COLD: menos color, un tono frío. WARM: la calidez de una foto antigua. Los menús conservan sus colores."}}, // port 11730
        {"REFLECTIONS", {"RÉFLEXIONS", "RIFLESSI", "SPIEGELUNGEN", "REFLEJOS"}}, // port 11720
        {"Wet-look reflections on floors and the ground, seen most when looking along them. LOW is lighter on the GPU, HIGH is sharper and reaches further. Fades out in fog.", {"Reflets mouillés sur les sols, surtout visibles en regardant le long du sol. BAS ménage la carte graphique, ÉLEVÉ est plus net et va plus loin. S'efface dans le brouillard.", "Riflessi bagnati su pavimenti e terreno, visibili soprattutto guardando lungo il suolo. BASSO pesa meno sulla scheda video, ALTO è più nitido e arriva più lontano. Svanisce nella nebbia.", "Nasse Spiegelungen auf Böden, am deutlichsten beim Blick am Boden entlang. NIEDRIG schont die Grafikkarte, HOCH ist schärfer und reicht weiter. Verblasst im Nebel.", "Reflejos mojados en suelos, sobre todo al mirar a lo largo del suelo. BAJO exige menos a la gráfica, ALTO es más nítido y llega más lejos. Se desvanece en la niebla."}}, // port 11720
        {"AMBIENT OCCLUSION", {"OCCLUSION AMBIANTE", "OCCLUSIONE AMBIENTALE", "UMGEBUNGSVERDECKUNG", "OCLUSIÓN AMBIENTAL"}}, // port 11700
        {"Soft shading where surfaces meet: room corners, under furniture, around feet. LOW is lighter on the GPU, HIGH is finer and stronger. Never darkens the flashlight or lights.", {"Ombrage doux là où les surfaces se rejoignent : coins, sous les meubles, autour des pieds. BAS ménage la carte graphique, ÉLEVÉ est plus fin et plus marqué. N'assombrit jamais la lampe ni les lumières.", "Ombreggiatura morbida dove le superfici si incontrano: angoli, sotto i mobili, intorno ai piedi. BASSO pesa meno sulla scheda video, ALTO è più fine e più forte. Non scurisce mai la torcia né le luci.", "Weiche Schatten, wo Flächen aufeinandertreffen: Ecken, unter Möbeln, um die Füße. NIEDRIG schont die Grafikkarte, HOCH ist feiner und stärker. Dunkelt nie die Taschenlampe oder Lichter ab.", "Sombreado suave donde se juntan las superficies: esquinas, bajo los muebles, alrededor de los pies. BAJO exige menos a la gráfica, ALTO es más fino y más intenso. Nunca oscurece la linterna ni las luces."}}, // port 11700
        {"ON shows the game's film grain over the picture, OFF turns it off. The same switch as Extra Options', always here.", {"ACTIVÉ affiche le grain de film du jeu sur l'image, DÉSACTIVÉ l'enlève. Le même réglage que dans les Options bonus, toujours ici.", "SÌ mostra la grana pellicola del gioco sull'immagine, NO la toglie. Lo stesso interruttore delle Opzioni extra, sempre qui.", "AN zeigt das Filmkorn des Spiels über dem Bild, AUS schaltet es ab. Derselbe Schalter wie in den Extra-Optionen, immer hier.", "SÍ muestra el grano de película del juego sobre la imagen, NO lo quita. El mismo ajuste que en Opciones extra, siempre aquí."}}, // port 8007
        {"FSR QUALITY", {"FSR QUALITÉ", "FSR QUALITÀ", "FSR QUALITÄT", "FSR CALIDAD"}}, // port 8000
        {"FSR BALANCED", {"FSR ÉQUILIBRÉ", "FSR BILANCIATO", "FSR AUSGEWOGEN", "FSR EQUILIBRADO"}}, // port 8000
        {"FSR PERFORMANCE", {"FSR PERFORMANCE", "FSR PRESTAZIONI", "FSR LEISTUNG", "FSR RENDIMIENTO"}}, // port 8000
        {"Smooths jagged edges. OFF is the plain picture. FXAA is the lightest, SMAA sharper for a little more. SSAA 1.5X and 2X are smoothest, but heavy.", {"Lisse les bords crénelés. NON : l'image telle quelle. FXAA est le plus léger, SMAA plus net pour un peu plus. SSAA 1.5X et 2X sont les plus lisses, mais lourds.", "Ammorbidisce i bordi seghettati. NO: l'immagine semplice. FXAA è il più leggero, SMAA più nitido per poco di più. SSAA 1.5X e 2X sono i più lisci, ma pesanti.", "Glättet gezackte Kanten. AUS: das einfache Bild. FXAA ist am leichtesten, SMAA schärfer für etwas mehr. SSAA 1.5X und 2X sind am glattesten, aber schwer.", "Suaviza los bordes dentados. NO: la imagen tal cual. FXAA es el más ligero, SMAA más nítido por algo más. SSAA 1.5X y 2X son los más suaves, pero pesados."}}, // port 8000 (port 8002: + SMAA)
        {"FSR SHARPNESS", {"NETTETÉ FSR", "NITIDEZZA FSR", "FSR-SCHÄRFE", "NITIDEZ FSR"}}, // port 8002
        {"MAX", {"MAX", "MAX", "MAX", "MÁX"}}, // port 8002
        {"How much FSR sharpens the picture after bringing it up. OFF leaves it soft, MAX is the crispest. Only with UPSCALING on.", {"Combien FSR rend l'image plus nette après l'agrandissement. NON la laisse douce, MAX est la plus nette. Seulement avec la MISE À L'ÉCHELLE.", "Quanto FSR rende nitida l'immagine dopo l'ingrandimento. NO la lascia morbida, MAX è la più nitida. Solo con UPSCALING attivo.", "Wie stark FSR das Bild nach dem Hochskalieren schärft. AUS lässt es weich, MAX ist am schärfsten. Nur mit HOCHSKALIERUNG.", "Cuánto enfoca FSR la imagen tras reescalarla. NO la deja suave, MÁX es la más nítida. Solo con el REESCALADO activo."}}, // port 8002
        {"Smooths jagged edges. OFF is the plain picture. FXAA is light and cheap. SSAA 1.5X and 2X draw the 3D bigger and shrink it: smoothest, but heavy.", {"Lisse les bords crénelés. NON : l'image telle quelle. FXAA est léger. SSAA 1.5X et 2X dessinent la 3D plus grande puis la réduisent : le plus lisse, mais lourd.", "Ammorbidisce i bordi seghettati. NO: l'immagine semplice. FXAA è leggero. SSAA 1.5X e 2X disegnano il 3D più grande e lo riducono: il più liscio, ma pesante.", "Glättet gezackte Kanten. AUS: das einfache Bild. FXAA ist leicht. SSAA 1.5X und 2X zeichnen das 3D größer und verkleinern es: am glattesten, aber schwer.", "Suaviza los bordes dentados. NO: la imagen tal cual. FXAA es ligero. SSAA 1.5X y 2X dibujan el 3D más grande y lo reducen: lo más suave, pero pesado."}}, // port 8000
        {"Draws the 3D smaller and brings it up to the screen with AMD FSR: faster on weak PCs. QUALITY is sharpest, PERFORMANCE fastest. Turns SSAA off.", {"Dessine la 3D plus petite et l'agrandit à l'écran avec AMD FSR : plus rapide sur les PC modestes. QUALITÉ est la plus nette, PERFORMANCE la plus rapide. Coupe le SSAA.", "Disegna il 3D più piccolo e lo porta allo schermo con AMD FSR: più veloce sui PC deboli. QUALITÀ è il più nitido, PRESTAZIONI il più veloce. Spegne l'SSAA.", "Zeichnet das 3D kleiner und skaliert es mit AMD FSR auf den Bildschirm: schneller auf schwachen PCs. QUALITÄT ist am schärfsten, LEISTUNG am schnellsten. Schaltet SSAA aus.", "Dibuja el 3D más pequeño y lo lleva a la pantalla con AMD FSR: más rápido en PC modestos. CALIDAD es lo más nítido, RENDIMIENTO lo más rápido. Apaga el SSAA."}}, // port 8000
        {"How far you can see outdoors. NORMAL is the game's own. X2 and X3 push the view and its fog out 2 and 3 times. ZONE shows the whole area.", {"Jusqu'où vous voyez dehors. NORMAL est celle du jeu. X2 et X3 repoussent la vue et son brouillard 2 et 3 fois plus loin. ZONE montre toute la zone.", "Quanto lontano vedi all'aperto. NORMALE è quella del gioco. X2 e X3 spingono la vista e la sua nebbia 2 e 3 volte più lontano. ZONA mostra tutta l'area.", "Wie weit du draußen siehst. NORMAL ist die des Spiels. X2 und X3 schieben die Sicht und ihren Nebel 2- und 3-mal weiter hinaus. BEREICH zeigt den ganzen Bereich.", "Hasta dónde ves en exteriores. NORMAL es la del juego. X2 y X3 alejan la vista y su niebla 2 y 3 veces. ZONA muestra toda la zona."}}, // port 6700
        {"FRAME PACING", {"CADENCE D'IMAGES", "CADENZA FOTOGRAMMI", "BILDTAKT", "RITMO DE FOTOGRAMAS"}}, // port 8100
        {"FOG RESOLUTION", {"RÉSOLUTION DU BROUILLARD", "RISOLUZIONE NEBBIA", "NEBELAUFLÖSUNG", "RESOLUCIÓN DE LA NIEBLA"}}, // port 8905
        {"FULL", {"PLEINE", "PIENA", "VOLL", "COMPLETA"}}, // port 8905
        {"HALF", {"DEMI", "METÀ", "HALB", "MITAD"}}, // port 8905
        {"FULL draws thick fog and smoke at the picture's own size. HALF draws them at half size and lays them over the picture: faster on weaker GPUs, a little softer.", {"PLEINE dessine le brouillard épais et la fumée à la taille de l'image. DEMI les dessine à moitié taille et les pose sur l'image : plus rapide sur les cartes graphiques modestes, un peu plus doux.", "PIENA disegna la nebbia fitta e il fumo alla dimensione dell'immagine. METÀ li disegna a metà dimensione e li stende sull'immagine: più veloce sulle schede video deboli, un po' più morbido.", "VOLL zeichnet dichten Nebel und Rauch in der Größe des Bildes. HALB zeichnet sie in halber Größe und legt sie über das Bild: schneller auf schwächeren Grafikkarten, etwas weicher.", "COMPLETA dibuja la niebla espesa y el humo al tamaño de la imagen. MITAD los dibuja a la mitad y los pone sobre la imagen: más rápido en tarjetas gráficas modestas, algo más suave."}}, // port 8905
        {"PS2 runs the game at 30 frames a second like the PS2, with smooth in-between frames. PSP runs it at 60 like the PSP, where Travis turns faster.", {"PS2 fait tourner le jeu à 30 images par seconde comme sur PS2, avec des images intermédiaires fluides. PSP le fait tourner à 60 comme sur PSP, où Travis tourne plus vite.", "PS2 fa girare il gioco a 30 fotogrammi al secondo come su PS2, con fotogrammi intermedi fluidi. PSP lo fa girare a 60 come su PSP, dove Travis si gira più in fretta.", "PS2 lässt das Spiel mit 30 Bildern pro Sekunde laufen wie auf der PS2, mit flüssigen Zwischenbildern. PSP lässt es mit 60 laufen wie auf der PSP, wo Travis sich schneller dreht.", "PS2 ejecuta el juego a 30 fotogramas por segundo como en PS2, con fotogramas intermedios fluidos. PSP lo ejecuta a 60 como en PSP, donde Travis gira más rápido."}}, // port 8100
        // port 3801: the Linux app's Launcher / Play choice
        {"Linux App", {"Appli Linux", "App Linux", "Linux-App", "App de Linux"}},
        {"WHEN THE APP STARTS", {"AU LANCEMENT DE L'APPLI", "ALL'AVVIO DELL'APP", "BEIM START DER APP", "AL INICIAR LA APP"}},
        {"ASK", {"DEMANDER", "CHIEDI", "FRAGEN", "PREGUNTAR"}},
        {"LAUNCHER", {"LANCEUR", "LAUNCHER", "LAUNCHER", "LANZADOR"}},
        {"PLAY", {"JOUER", "GIOCA", "SPIELEN", "JUGAR"}},
        {"ASK shows the Launcher / Play choice when the app starts. LAUNCHER opens these settings first. PLAY starts the game at once.", {"DEMANDER affiche le choix Lanceur / Jouer au lancement de l'appli. LANCEUR ouvre d'abord ces réglages. JOUER lance le jeu tout de suite.", "CHIEDI mostra la scelta Launcher / Gioca all'avvio dell'app. LAUNCHER apre prima queste impostazioni. GIOCA avvia subito il gioco.", "FRAGEN zeigt beim Start der App die Wahl Launcher / Spielen. LAUNCHER öffnet zuerst diese Einstellungen. SPIELEN startet das Spiel sofort.", "PREGUNTAR muestra la elección Lanzador / Jugar al iniciar la app. LANZADOR abre primero estos ajustes. JUGAR inicia el juego al momento."}},
        {"Launcher", {"Lanceur", "Launcher", "Launcher", "Lanzador"}},
        {"Open the launcher (settings and the game disc) or play right away?", {"Ouvrir le lanceur (réglages et disque du jeu) ou jouer tout de suite ?", "Aprire il launcher (impostazioni e disco del gioco) o giocare subito?", "Den Launcher öffnen (Einstellungen und Spiel-Disc) oder gleich spielen?", "¿Abrir el lanzador (ajustes y disco del juego) o jugar ya?"}},
        {"Settings, the game disc, PSP files.", {"Réglages, disque du jeu, fichiers PSP.", "Impostazioni, disco del gioco, file PSP.", "Einstellungen, Spiel-Disc, PSP-Dateien.", "Ajustes, disco del juego, archivos de PSP."}},
        {"Starts the game with the saved settings.", {"Lance le jeu avec les réglages enregistrés.", "Avvia il gioco con le impostazioni salvate.", "Startet das Spiel mit den gespeicherten Einstellungen.", "Inicia el juego con los ajustes guardados."}},
        {"Don't ask again", {"Ne plus demander", "Non chiedere più", "Nicht mehr fragen", "No volver a preguntar"}},
        {"Remembers this choice. Change it in the launcher: Game tab, WHEN THE APP STARTS.", {"Retient ce choix. À changer dans le lanceur : onglet Jeu, AU LANCEMENT DE L'APPLI.", "Ricorda questa scelta. Si cambia nel launcher: scheda Gioco, ALL'AVVIO DELL'APP.", "Merkt sich diese Wahl. Ändern im Launcher: Reiter Spiel, BEIM START DER APP.", "Recuerda esta elección. Se cambia en el lanzador: pestaña Juego, AL INICIAR LA APP."}},
        {"A / Cross  Select      Start  Play      B / Circle  Quit", {"A / Croix  Choisir      Start  Jouer      B / Rond  Quitter", "A / Croce  Scegli      Start  Gioca      B / Cerchio  Esci", "A / Kreuz  Wählen      Start  Spielen      B / Kreis  Beenden", "A / Cruz  Elegir      Start  Jugar      B / Círculo  Salir"}},
    };
    int g_lang = 0; // 0 English, 1 French, 2 Italian, 3 German, 4 Spanish (the LANGUAGE line's value)
    int langIndex(const std::string &v)
    {
        return v == "french" ? 1 : v == "italian" ? 2 : v == "german" ? 3 : v == "spanish" ? 4 : 0;
    }
    // port 12311 (12-24: "Make the descriptions fit ... in the launcher ... explain ... when highlighted"): when
    // the help line is a graphics line of ports 11700-12309, show only the line for the choice now picked (short, one
    // line). English only for now: the other languages keep their whole translated line.
    const char *help12311(const App &a, const char *help)
    {
        if (!help || g_lang != 0)
            return help;
        for (const Opt &o : a.opts)
            if (o.help == help)
            {
                const auto v = a.value.find(o.key);
                const std::string &cur = v != a.value.end() ? v->second : o.def;
                for (const Choice &c : o.choices)
                    if (c.value == cur)
                    {
                        const char *line = ps2xHelp12311(o.key.c_str(), c.shown.c_str());
                        return line ? line : help;
                    }
                return help;
            }
        return help;
    }
    const char *tr(const char *en)
    {
        if (g_lang == 0 || !en)
            return en;
        static const std::map<std::string, const LauncherTr *> table = []
        {
            std::map<std::string, const LauncherTr *> m;
            for (const LauncherTr &t : kLauncherTr)
                m[t.en] = &t;
            return m;
        }();
        const auto it = table.find(en);
        return it == table.end() ? en : it->second->tr[g_lang - 1];
    }
    std::string trs(const std::string &en) { return tr(en.c_str()); }

    // port 13106: the Extras lines explain the choice now picked (short, one line), not every choice at once
    const char *valueHelp13106(const std::string &key, const std::string &v)
    {
        if (key == "game_mode")
            return v == "boss_rush" ? "BOSS RUSH: New Game is all six boss fights in a row, with every gun. Timed, best time kept." : v == "survival" ? "SURVIVAL: New Game puts you on the streets as more and more monsters come. Time and kills kept." : "NORMAL: New Game plays the story as usual.";
        if (key == "difficulty")
            return v == "nightmare" ? "NIGHTMARE: Travis takes twice the damage, and monsters and bosses take twice the hits." : "NORMAL: the game's own difficulty.";
        if (key == "hd_fonts") // port 13108
            return v == "original" ? "PS2: the game's own letters everywhere." : "HD: sharp new letters in menus, subtitles, notes, PC SETTINGS and the map.";
        if (key == "hd_buttons") // port 13108
            return v == "original" ? "PS2: the button pictures as the PS2 draws them." : "HD: sharp button pictures for BUTTON ICONS PLAYSTATION and XBOX.";
        if (key == "unlockables")
            return v == "0" ? "OFF: New Games start without your unlocked outfits and weapons. They stay unlocked for later." : "ON: every New Game starts with the outfits and weapons you have unlocked in any save.";
        return nullptr;
    }

    void noteHelp(App &a, const Opt &o)
    {
        if (ImGui::IsItemHovered() || ImGui::IsItemFocused())
        {
            const char *v13106 = valueHelp13106(o.key, a.value.count(o.key) ? a.value[o.key] : o.def); // port 13106
            g_help = tr(v13106 ? v13106 : o.help.c_str()); // port 3065
            if (o.kind == kRando && o.key == "rando_seed") // port 13702: the last game's seed shown with it
            {
                static std::string seedHelp13702;
                const std::map<std::string, std::string> m = readRando13700(a);
                const auto last = m.find("last_seed");
                const std::string lastText = last != m.end() ? cleanSeed13703(last->second) : std::string(); // port 13703: as text
                seedHelp13702 = std::string(g_help) + "  Last game's seed: " + (!lastText.empty() ? lastText : std::string("none yet")) + ".";
                g_help = seedHelp13702.c_str();
            }
        }
    }

    void drawOption(App &a, const Opt &o, float labelW, float valueW)
    {
        ImGui::PushID(o.key.c_str());
        const bool ok = usable(a, o);
        ImGui::AlignTextToFramePadding();
        if (!ok)
            ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
        ImGui::TextUnformatted(tr(o.kind == kGfxMode && ps2xMerge14403On() ? "PRESET" : o.label.c_str())); // port 3065 (port 14403: GRAPHICS MODE is PRESET)
        if (!ok)
            ImGui::PopStyleColor();
        ImGui::SameLine(labelW);
        ImGui::SetNextItemWidth(valueW);

        if (o.kind == kRando && o.key == "rando_seed") // port 13703: the seed typed in (16 letters / digits) + RANDOM
        {
            char buf[17] = {};
            std::snprintf(buf, sizeof buf, "%s", a.value[o.key].c_str());
            const float button = ImGui::CalcTextSize(tr("RANDOM")).x + ImGui::GetStyle().FramePadding.x * 2.0f;
            ImGui::SetNextItemWidth(std::max(60.0f, valueW - button - ImGui::GetStyle().ItemSpacing.x));
            struct Filter
            {
                static int only(ImGuiInputTextCallbackData *d)
                {
                    const ImWchar c = d->EventChar;
                    if ((c >= 'a' && c <= 'z'))
                        d->EventChar = static_cast<ImWchar>(c - 'a' + 'A');
                    else if (!((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9')))
                        return 1; // anything else is not typed
                    return 0;
                }
            };
            if (ImGui::InputTextWithHint("##v", tr("NEW EACH GAME"), buf, sizeof buf, ImGuiInputTextFlags_CallbackCharFilter, &Filter::only))
                setValue(a, o.key, cleanSeed13703(buf));
            noteHelp(a, o);
            ImGui::SameLine();
            if (ImGui::Button(tr("RANDOM")))
                setValue(a, o.key, randomSeed13703());
            noteHelp(a, o);
            ImGui::PopID();
            return;
        }
        if (o.key == "device_preset") // port 12503: PRESET: worked out from the lines, picking one sets them
        {
            const int now = preset12503Now(a);
            if (ImGui::BeginCombo("##v", tr(ps2xPreset12503MenuName(now))))
            {
                for (int m = 0; m < kPreset12503Count; ++m)
                    if (ImGui::Selectable(tr(ps2xPreset12503MenuName(m)), m == now))
                        preset12503Apply(a, m);
                ImGui::EndCombo();
            }
        }
        else if (o.kind == kGfxMode && ps2xMerge14403On()) // port 14403: PS2, PSP, HANDHELD, BALANCED, HIGH
        {
            const int now = merged14403Now(a);
            if (ImGui::BeginCombo("##v", tr(ps2xMerge14403Name(now))))
            {
                for (int c = 0; c < kMerge14403Count; ++c)
                {
                    const bool avail = merged14403Available(a, c);
                    std::string name = tr(ps2xMerge14403Name(c));
                    if (!avail)
                        name += tr(" (needs PSP files)");
                    if (ImGui::Selectable((name + "##m14403_" + std::to_string(c)).c_str(), c == now, avail ? 0 : ImGuiSelectableFlags_Disabled))
                        merged14403Apply(a, c);
                }
                ImGui::EndCombo();
            }
        }
        else if (o.kind == kGfxMode)
        {
            const int now = gfxNow(a);
            if (ImGui::BeginCombo("##v", now < 0 ? tr("CUSTOM") : tr(kGfxPresets[now].name)))
            {
                for (int m = 0; m < kGfxNumPresets; ++m)
                {
                    const bool avail = gfxAvailable(a, kGfxPresets[m]);
                    std::string name = tr(kGfxPresets[m].name);
                    if (!avail)
                        name += tr(" (needs PSP files)");
                    if (ImGui::Selectable(name.c_str(), m == now, avail ? 0 : ImGuiSelectableFlags_Disabled))
                        gfxApply(a, m);
                }
                ImGui::EndCombo();
            }
        }
        else if (o.kind == kResolution)
        {
            const auto sizes = sizesFor(a, a.value["aspect_ratio"]);
            int w = 0, h = 0;
            std::sscanf(a.value[o.key].c_str(), "%dx%d", &w, &h);
            char now[64];
            std::snprintf(now, sizeof now, "%d X %d", w, h);
            // port 6602: BORDERLESS draws at the screen's own size: that is shown, grey (the saved size is kept for OFF /
            // EXCLUSIVE)
            const bool borderless = a.value["fullscreen"] == "1";
            if (borderless)
            {
                const int mon = GetCurrentMonitor();
                std::snprintf(now, sizeof now, "%d X %d", GetMonitorWidth(mon), GetMonitorHeight(mon));
                ImGui::BeginDisabled();
                if (ImGui::BeginCombo("##v", (std::string(now) + tr("  (THE SCREEN'S SIZE)")).c_str(), ImGuiComboFlags_NoArrowButton))
                    ImGui::EndCombo();
                ImGui::EndDisabled();
            }
            else if (ImGui::BeginCombo("##v", now))
            {
                for (const auto &[sw, sh] : sizes)
                {
                    char item[64];
                    std::snprintf(item, sizeof item, "%d X %d", sw, sh);
                    if (ImGui::Selectable(item, sw == w && sh == h))
                        setValue(a, o.key, std::to_string(sw) + "x" + std::to_string(sh));
                }
                ImGui::EndCombo();
            }
        }
        else
        {
            const std::string &v = a.value[o.key];
            const Choice *cur = &o.choices[0];
            for (const Choice &c : o.choices)
                if (c.value == v)
                    cur = &c;
            // port 3070: grey unless FLASHLIGHT is ENHANCED (its value kept, shown); port 3600: SHADOW EDGES, not SHADOW RESOLUTION
            const bool flashOnly = o.key == "shadow_edges" && a.value["flashlight"] != "enhanced";
            std::string preview = !ok ? trs(o.choices[0].shown) + tr(o.need == kNeedBeaten13119 ? "  (finish the game to unlock)" : "  (needs PSP files)") // port 3065 (port 13119)
                                      : flashOnly ? trs(cur->shown) + tr("  (ENHANCED FLASHLIGHT ONLY)") : trs(cur->shown);
            if (o.kind == kApi && !apiChoiceReady(cur->value)) // port 6600: saved by hand, not built yet: the game uses OPENGL
                preview += tr(" (NOT READY YET)");
            if (!ok || flashOnly)
                ImGui::BeginDisabled();
            // port 13413 (12-25: "can you make sliders for volume and clarity."): CLARITY is a slider (its choices in
            // order, OFF .. 100); a line whose key is in kSliders13413 gets one. PS2X_13413_OFF=1: the list as before
            static const char *const kSliders13413[] = {"sharpening", "music_volume", "effects_volume", "cutscene_volume"}; // (port 14300: the volumes too)
            bool slider13413 = false;
            if (!(std::getenv("PS2X_13413_OFF") && *std::getenv("PS2X_13413_OFF") == '1'))
                for (const char *k : kSliders13413)
                    slider13413 = slider13413 || o.key == k;
            if (slider13413 && o.key != "sharpening" && std::getenv("PS2X_14300_OFF") && *std::getenv("PS2X_14300_OFF") == '1') // port 14300: off: the lists
                slider13413 = false;
            // port 14400: CLARITY and the volumes as four steps, OFF / LOW / MEDIUM / HIGH (0, 30, 60, 100; the nearest
            // shown for a value between). PS2X_14400_OFF=1: the ten-step sliders
            // port 14402: the volumes 0 .. 100 in steps of 1; CLARITY a normal list of OFF / LOW / MEDIUM / HIGH.
            // PS2X_14402_OFF=1: 14400's four-step sliders
            const bool fine14402 = slider13413 && !(std::getenv("PS2X_14400_OFF") && *std::getenv("PS2X_14400_OFF") == '1') &&
                                   !(std::getenv("PS2X_14402_OFF") && *std::getenv("PS2X_14402_OFF") == '1');
            const bool grade14404 = o.key == "color_grading" && !(std::getenv("PS2X_14404_OFF") && *std::getenv("PS2X_14404_OFF") == '1'); // port 14404: OFF / ENHANCED
            if (grade14404)
            {
                const bool enh = a.value[o.key] != "off" && !a.value[o.key].empty();
                if (ImGui::BeginCombo("##v", tr(enh ? "ENHANCED" : "OFF")))
                {
                    if (ImGui::Selectable((std::string(tr("OFF")) + "##off").c_str(), !enh))
                        setValue(a, o.key, "off");
                    if (ImGui::Selectable((std::string(tr("ENHANCED")) + "##enhanced").c_str(), enh))
                        setValue(a, o.key, "enhanced");
                    ImGui::EndCombo();
                }
            }
            else if (fine14402 && o.key != "sharpening")
            {
                int pct = std::clamp(std::atoi(a.value[o.key].c_str()), 0, 100);
                if (ImGui::SliderInt("##v", &pct, 0, 100, "%d%%", ImGuiSliderFlags_AlwaysClamp))
                    setValue(a, o.key, std::to_string(std::clamp(pct, 0, 100)));
            }
            else if (fine14402)
            {
                static const char *const kVal14402[4] = {"0", "30", "60", "100"};
                static const char *const kName14402[4] = {"OFF", "LOW", "MEDIUM", "HIGH"};
                const int now = std::atoi(cur->value.c_str());
                int at = 0;
                for (int i = 1; i < 4; ++i)
                    if (std::abs(std::atoi(kVal14402[i]) - now) < std::abs(std::atoi(kVal14402[at]) - now))
                        at = i;
                if (ImGui::BeginCombo("##v", tr(kName14402[at])))
                {
                    for (int i = 0; i < 4; ++i)
                        if (ImGui::Selectable((std::string(tr(kName14402[i])) + "##" + kVal14402[i]).c_str(), i == at))
                            setValue(a, o.key, kVal14402[i]);
                    ImGui::EndCombo();
                }
            }
            else if (slider13413 && !(std::getenv("PS2X_14400_OFF") && *std::getenv("PS2X_14400_OFF") == '1'))
            {
                static const char *const kVal14400[4] = {"0", "30", "60", "100"};
                static const char *const kName14400[4] = {"OFF", "LOW", "MEDIUM", "HIGH"};
                const int now = std::atoi(cur->value.c_str());
                int at = 0;
                for (int i = 1; i < 4; ++i)
                    if (std::abs(std::atoi(kVal14400[i]) - now) < std::abs(std::atoi(kVal14400[at]) - now))
                        at = i;
                if (ImGui::SliderInt("##v", &at, 0, 3, tr(kName14400[at]), ImGuiSliderFlags_AlwaysClamp | ImGuiSliderFlags_NoInput))
                    setValue(a, o.key, kVal14400[std::clamp(at, 0, 3)]);
            }
            else if (slider13413)
            {
                int at = static_cast<int>(cur - &o.choices[0]);
                if (ImGui::SliderInt("##v", &at, 0, static_cast<int>(o.choices.size()) - 1, trs(cur->shown).c_str(), ImGuiSliderFlags_AlwaysClamp | ImGuiSliderFlags_NoInput))
                    setValue(a, o.key, o.choices[static_cast<size_t>(std::clamp(at, 0, static_cast<int>(o.choices.size()) - 1))].value);
            }
            else if (ImGui::BeginCombo("##v", preview.c_str(), o.choices.size() > 12 ? ImGuiComboFlags_HeightLarge : 0))
            {
                for (const Choice &c : o.choices)
                    if (const bool notReady = o.kind == kApi && !apiChoiceReady(c.value); // port 6600: greyed until its port makes it work
                        ImGui::Selectable((trs(c.shown) + (notReady ? tr(" (NOT READY YET)") : "") + "##" + c.value).c_str(), &c == cur,
                                          notReady ? ImGuiSelectableFlags_Disabled : 0)) // port 3065 (the id stays the value)
                    {
                        setValue(a, o.key, c.value);
                        if (o.kind == kAspect) // a new aspect ratio: the nearest size of its list
                        {
                            const auto sizes = sizesFor(a, c.value);
                            int w = 0, h = 0;
                            std::sscanf(a.value["window_width"].c_str(), "%dx%d", &w, &h);
                            if (!sizes.empty())
                            {
                                auto best = sizes[0];
                                for (const auto &s : sizes)
                                    if (std::abs(s.second - h) < std::abs(best.second - h))
                                        best = s;
                                setValue(a, "window_width", std::to_string(best.first) + "x" + std::to_string(best.second));
                            }
                        }
                    }
                ImGui::EndCombo();
            }
            if (!ok || flashOnly)
                ImGui::EndDisabled();
        }
        noteHelp(a, o);
        ImGui::PopID();
    }

    void fitBegin(const char *id, ImVec2 size); // port 3800
    void fitEnd();

    // port 12505: the 12500s lines' help says what the choice now shown does (one short line; launcher words)
    const char *help12505(const App &a, const Opt &o)
    {
        const auto v = [&](const char *k) { const auto it = a.value.find(k); return it == a.value.end() ? std::string() : it->second; };
        const std::string &k = o.key;
        if (k == "save_backups") { const std::string x = v("save_backups"); return x == "3" ? "Keeps the last 3 copies of each save in saves\\backups, newest first." : x == "5" ? "Keeps the last 5 copies of each save in saves\\backups, newest first." : x == "10" ? "Keeps the last 10 copies of each save in saves\\backups, newest first." : "OFF: no copies are kept. Saving over a slot replaces it."; }
        if (k == "music_volume") return "How loud the music is. 100% is the game's own level, 0% is off.";
        if (k == "effects_volume") return "How loud footsteps, monsters, the radio, doors and menus are.";
        if (k == "cutscene_volume") return "How loud cutscenes and movies are: voices, music and sounds together.";
        if (k == "mute_in_background") return v("mute_in_background") == "1" ? "ON: the game goes quiet while its window isn't the one in use." : "OFF: the sound keeps playing when you switch to another window.";
        if (k == "subtitle_size") return v("subtitle_size") == "game" || v("subtitle_size").empty() ? "GAME: cutscene subtitles at the game's own size." : "Bigger cutscene subtitles. They stay at the bottom of the screen.";
        if (k == "subtitle_background") { const std::string x = v("subtitle_background"); return x == "dark" ? "DARK: a strong dark box behind each subtitle line, easiest to read." : x == "light" ? "LIGHT: a faint dark box behind each subtitle line." : "OFF: subtitles as the game shows them."; }
        if (k == "colour_help") { const std::string x = v("colour_help"); return x == "blue_yellow" ? "BLUE-YELLOW: blue words turn pink and yellow words turn orange." : x == "red_green" ? "RED-GREEN: red words turn amber and green words turn blue." : "OFF: the game's own text colours."; }
        if (k == "gfx_mode" && ps2xMerge14403On()) return ps2xMerge14403Help(merged14403Now(a)); // port 14403
        if (k == "fog_style" && v("fog_style") == "modern") // port 14405
            return "MODERN: real fog as modern games draw it: thicker low down and thinner up high, building up smoothly with distance, colours fading first. Indoors and out, in the game's own fog colour and distance.";
        if (k == "color_grading" && !(std::getenv("PS2X_14404_OFF") && *std::getenv("PS2X_14404_OFF") == '1')) // port 14404
            return v("color_grading") == "off" || v("color_grading").empty() ? "OFF: the game's own colours. ENHANCED gives a little more colour and contrast while keeping the greys."
                                                                             : "ENHANCED: a little more colour and contrast. Grey things stay grey, so the fog and the town keep their look. Menus keep their colours.";
        if (k == "device_preset") { const int p = preset12503Now(a); return p == 0 ? "HANDHELD: light on battery: FSR, FXAA, low shadows, no extras, 60 fps." : p == 1 ? "BALANCED: for most PCs: SMAA, medium shadows, low extras." : p == 2 ? "HIGH: everything up: SMAA, high shadows and extras, far view." : "CUSTOM: the graphics lines were set by hand. Pick a preset to set them all."; }
        if (k == "performance_overlay") { const std::string x = v("performance_overlay"); return x == "full" ? "FULL: the whole counter, memory too, and the graph, always on." : x == "graph" ? "FPS + GRAPH: the frame rate and a graph of the last frame times." : x == "fps" ? "FPS: the frame rate in the top left corner." : "OFF: nothing shown. Insert still shows the full counter."; }
        return nullptr;
    }

    void drawPage(App &a, const Page &p, float scale, float h)
    {
        const float colW = (ImGui::GetContentRegionAvail().x - ImGui::GetStyle().ItemSpacing.x) * 0.5f;
        for (int c = 0; c < 2; ++c)
        {
            if (c == 1)
                ImGui::SameLine();
            fitBegin(c == 0 ? "##col0" : "##col1", ImVec2(colW, h)); // port 3800: never scrolls
            float labelW = 150.0f * scale; // the widest label in the column, so none is cut
            for (const Line &l : p.cols[c])
                if (!l.heading && !hiddenKey(a, l.key)) // port 3801
                    if (const Opt *o = findOpt(a, l.key))
                        labelW = std::max(labelW, ImGui::CalcTextSize(tr(o->label.c_str())).x); // port 3065
            labelW += ImGui::GetStyle().ItemSpacing.x * 3.0f + ImGui::GetStyle().WindowPadding.x;
            const float valueW = ImGui::GetContentRegionAvail().x - labelW + ImGui::GetStyle().WindowPadding.x;
            const std::vector<Line> &lines = p.cols[c];
            for (size_t i = 0; i < lines.size(); ++i)
            {
                const Line &l = lines[i];
                // port 3801: an option not shown here (WHEN THE APP STARTS outside the Linux app), with its heading
                if (hiddenKey(a, l.key) || (l.heading && i + 1 < lines.size() && hiddenKey(a, lines[i + 1].key)))
                    continue;
                if (l.heading)
                {
                    ImGui::Spacing();
                    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.86f, 0.62f, 0.45f, 1.0f));
                    ImGui::SeparatorText(tr(l.heading)); // port 3065
                    ImGui::PopStyleColor();
                    continue;
                }
                if (const Opt *o = findOpt(a, l.key))
                {
                    drawOption(a, *o, labelW, std::max(valueW, 120.0f * scale));
                    if (ImGui::IsItemHovered() || ImGui::IsItemFocused()) // port 12505: the choice shown, for the 12500s lines
                        if (const char *h12505 = help12505(a, *o))
                            g_help = tr(h12505);
                }
            }
            fitEnd();
        }
    }

    // ------------------------------------------------------------------ port 3800: the Controls tab (controls.ini)
    // The game reads controls.ini next to sho_pc.ini (port 3107, ps2x_controls.cpp), again whenever it changes. The
    // names and defaults below are the same as the game's: keep the two lists alike.
    struct CtlAction
    {
        const char *key;   // the line in controls.ini after key_ / pad_
        const char *label; // shown
        const char *keyDefault;
        const char *padDefault; // nullptr: keyboard only
        const char *help;
    };
    // port 4000: each line says what it does in the game (from the game's own controls screens, controls_norm.xml
    // and controls_combat.xml over sho_con_*.jpg), and the keyboard defaults are standard PC ones (11-25)
    const CtlAction kCtlActions[] = {
        {"up", "Switch Weapon Type", "Up,1", "DpadUp", "D-pad Up: switches the weapon type. Also moves up in menus."},
        {"down", "Reload", "Down,R", "DpadDown", "D-pad Down: reloads, with a weapon ready. Also moves down in menus."},
        {"left", "Previous Weapon / Target", "Left,Q,MouseBack", "DpadLeft",
         "D-pad Left: the previous weapon, or with a weapon ready the target to the left. Also moves left in menus."},
        {"right", "Next Weapon / Target", "Right,C,MouseForward", "DpadRight",
         "D-pad Right: the next weapon, or with a weapon ready the target to the right. Also moves right in menus."},
        {"cross", "Interact / Attack", "E,Enter,MouseLeft", "A",
         "Cross (A on Xbox): examines, opens, picks up, and attacks with a weapon ready. Confirms in menus."},
        {"circle", "Flashlight", "F", "B", "Circle (B on Xbox): turns the flashlight on or off."},
        {"square", "Run", "LeftShift", "X", "Square (X on Xbox): run while it's held."},
        {"triangle", "Map", "M", "Y", "Triangle (Y on Xbox): the map."},
        {"l1", "Centre Camera", "V,MouseMiddle", "LB", "L1 (LB on Xbox): puts the camera behind Travis."},
        {"r1", "Ready Weapon (hold)", "MouseRight,LeftCtrl", "RB",
         "R1 (RB on Xbox): hold it to ready the weapon; then Interact / Attack attacks."},
        {"l2", "L2 (not used)", "", "LT", "L2: the game doesn't use it."},
        {"r2", "R2 (not used)", "", "RT", "R2: the game doesn't use it."},
        {"l3", "L3 (not used)", "", "LS", "L3 (pressing the left stick in): the game doesn't use it."},
        {"r3", "R3 (not used)", "", "RS", "R3 (pressing the right stick in): the game doesn't use it."},
        {"start", "Pause", "Escape", "Start", "Start: the pause menu. Also skips the opening movie."},
        {"select", "Inventory", "I,Tab", "Back", "Select (Back / View on Xbox): the inventory."},
        {"stick_up", "Move Forward", "W", nullptr, "The left stick: moves Travis."},
        {"stick_down", "Move Back", "S", nullptr, "The left stick: moves Travis."},
        {"stick_left", "Move Left", "A", nullptr, "The left stick: moves Travis."},
        {"stick_right", "Move Right", "D", nullptr, "The left stick: moves Travis."},
        {"rstick_up", "Right Stick Up (not used)", "", nullptr, "The right stick: the game doesn't use it."},
        {"rstick_down", "Right Stick Down (not used)", "", nullptr, "The right stick: the game doesn't use it."},
        {"rstick_left", "Right Stick Left (not used)", "", nullptr, "The right stick: the game doesn't use it."},
        {"rstick_right", "Right Stick Right (not used)", "", nullptr, "The right stick: the game doesn't use it."},
    };
    constexpr int kCtlCount = static_cast<int>(sizeof kCtlActions / sizeof kCtlActions[0]);
    constexpr int kCtlPadCount = 16; // the first 16 can be controller buttons too
    constexpr int kCtlMouse = 0x10000;

    struct CtlName
    {
        std::string name;
        int code;
    };
    const std::vector<CtlName> &ctlKeyNames()
    {
        static const std::vector<CtlName> s = []
        {
            std::vector<CtlName> v = {
                {"Space", KEY_SPACE}, {"Enter", KEY_ENTER}, {"Escape", KEY_ESCAPE}, {"Tab", KEY_TAB},
                {"Backspace", KEY_BACKSPACE}, {"Insert", KEY_INSERT}, {"Delete", KEY_DELETE}, {"Home", KEY_HOME},
                {"End", KEY_END}, {"PageUp", KEY_PAGE_UP}, {"PageDown", KEY_PAGE_DOWN}, {"Up", KEY_UP},
                {"Down", KEY_DOWN}, {"Left", KEY_LEFT}, {"Right", KEY_RIGHT}, {"LeftShift", KEY_LEFT_SHIFT},
                {"RightShift", KEY_RIGHT_SHIFT}, {"LeftCtrl", KEY_LEFT_CONTROL}, {"RightCtrl", KEY_RIGHT_CONTROL},
                {"LeftAlt", KEY_LEFT_ALT}, {"RightAlt", KEY_RIGHT_ALT}, {"CapsLock", KEY_CAPS_LOCK},
                {"Comma", KEY_COMMA}, {"Period", KEY_PERIOD}, {"Slash", KEY_SLASH}, {"Semicolon", KEY_SEMICOLON},
                {"Apostrophe", KEY_APOSTROPHE}, {"LeftBracket", KEY_LEFT_BRACKET}, {"RightBracket", KEY_RIGHT_BRACKET},
                {"Backslash", KEY_BACKSLASH}, {"Minus", KEY_MINUS}, {"Equal", KEY_EQUAL}, {"Grave", KEY_GRAVE},
                {"KpEnter", KEY_KP_ENTER}, {"KpAdd", KEY_KP_ADD}, {"KpSubtract", KEY_KP_SUBTRACT},
                {"KpMultiply", KEY_KP_MULTIPLY}, {"KpDivide", KEY_KP_DIVIDE}, {"KpDecimal", KEY_KP_DECIMAL},
                {"MouseLeft", kCtlMouse + MOUSE_BUTTON_LEFT}, {"MouseRight", kCtlMouse + MOUSE_BUTTON_RIGHT},
                {"MouseMiddle", kCtlMouse + MOUSE_BUTTON_MIDDLE}, {"MouseBack", kCtlMouse + MOUSE_BUTTON_BACK},
                {"MouseForward", kCtlMouse + MOUSE_BUTTON_FORWARD},
                // port 7914: Japanese (JIS) keyboard keys and the ISO keyboards' key left of Z (as ps2x_controls.cpp)
                {"Henkan", KEY_JP_HENKAN}, {"Muhenkan", KEY_JP_MUHENKAN}, {"Kana", KEY_JP_KANA},
                {"Yen", KEY_JP_YEN}, {"Ro", KEY_JP_RO}, {"IsoBackslash", KEY_ISO_BACKSLASH},
            };
            for (int i = 0; i < 26; ++i)
                v.push_back({std::string(1, static_cast<char>('A' + i)), KEY_A + i});
            for (int i = 0; i < 10; ++i)
            {
                v.push_back({std::string(1, static_cast<char>('0' + i)), KEY_ZERO + i});
                v.push_back({"Kp" + std::to_string(i), KEY_KP_0 + i});
            }
            for (int i = 0; i < 12; ++i)
                v.push_back({"F" + std::to_string(i + 1), KEY_F1 + i});
            return v;
        }();
        return s;
    }
    const std::vector<CtlName> &ctlPadNames()
    {
        static const std::vector<CtlName> s = {
            {"A", GAMEPAD_BUTTON_RIGHT_FACE_DOWN}, {"B", GAMEPAD_BUTTON_RIGHT_FACE_RIGHT},
            {"X", GAMEPAD_BUTTON_RIGHT_FACE_LEFT}, {"Y", GAMEPAD_BUTTON_RIGHT_FACE_UP},
            {"DpadUp", GAMEPAD_BUTTON_LEFT_FACE_UP}, {"DpadDown", GAMEPAD_BUTTON_LEFT_FACE_DOWN},
            {"DpadLeft", GAMEPAD_BUTTON_LEFT_FACE_LEFT}, {"DpadRight", GAMEPAD_BUTTON_LEFT_FACE_RIGHT},
            {"LB", GAMEPAD_BUTTON_LEFT_TRIGGER_1}, {"RB", GAMEPAD_BUTTON_RIGHT_TRIGGER_1},
            {"LT", GAMEPAD_BUTTON_LEFT_TRIGGER_2}, {"RT", GAMEPAD_BUTTON_RIGHT_TRIGGER_2},
            {"LS", GAMEPAD_BUTTON_LEFT_THUMB}, {"RS", GAMEPAD_BUTTON_RIGHT_THUMB},
            {"Back", GAMEPAD_BUTTON_MIDDLE_LEFT}, {"Start", GAMEPAD_BUTTON_MIDDLE_RIGHT},
        };
        return s;
    }

    // "x, space" -> "X,Space" (the names as listed; unknown ones kept as typed, so nothing a person wrote is lost)
    std::string ctlTidy(const std::string &value, const std::vector<CtlName> &names)
    {
        std::string out;
        size_t start = 0;
        while (start <= value.size())
        {
            size_t comma = value.find(',', start);
            if (comma == std::string::npos)
                comma = value.size();
            std::string item = trim(value.substr(start, comma - start));
            start = comma + 1;
            if (item.empty() || lower(item) == "none")
                continue;
            for (const CtlName &n : names)
                if (lower(n.name) == lower(item))
                    item = n.name;
            out += (out.empty() ? "" : ",") + item;
        }
        return out;
    }

    void ctlDefaults(App &a)
    {
        for (int i = 0; i < kCtlCount; ++i)
        {
            a.ctlKey[i] = kCtlActions[i].keyDefault;
            a.ctlPad[i] = kCtlActions[i].padDefault ? kCtlActions[i].padDefault : "";
        }
    }

    void ctlLoad(App &a)
    {
        ctlDefaults(a);
        a.ctlChanged = false;
        std::ifstream in(a.dir / "controls.ini");
        std::string line;
        // port 4000: a file without "version=2" has the old keyboard defaults: the new ones are used (and saved)
        std::vector<std::string> lines;
        bool v2 = false;
        while (std::getline(in, line))
        {
            if (lower(trim(line)).rfind("version=2", 0) == 0)
                v2 = true;
            lines.push_back(line);
        }
        if (!lines.empty() && !v2)
            a.ctlChanged = true;
        for (std::string &line : lines)
        {
            const size_t hash = line.find('#');
            if (hash != std::string::npos)
                line.erase(hash);
            const size_t eq = line.find('=');
            if (eq == std::string::npos)
                continue;
            const std::string k = lower(trim(line.substr(0, eq)));
            const std::string v = line.substr(eq + 1);
            for (int i = 0; i < kCtlCount; ++i)
            {
                if (k == std::string("key_") + kCtlActions[i].key)
                {
                    if (v2)
                        a.ctlKey[i] = ctlTidy(v, ctlKeyNames());
                }
                else if (i < kCtlPadCount && k == std::string("pad_") + kCtlActions[i].key)
                    a.ctlPad[i] = ctlTidy(v, ctlPadNames());
            }
        }
    }

    bool ctlSave(App &a, std::string &why)
    {
        const fs::path path = a.dir / "controls.ini";
        fs::path tmp = path;
        tmp += ".tmp";
        {
            std::ofstream out(tmp, std::ios::binary | std::ios::trunc);
            out << "# Silent Hill: Origins (recompiled) -- controls (port 3107). The launcher's Controls tab changes these.\n"
                   "# key_ = keyboard keys or mouse buttons (MouseLeft, MouseRight, MouseMiddle, MouseBack, MouseForward),\n"
                   "# pad_ = controller buttons (A B X Y, DpadUp/Down/Left/Right, LB RB LT RT, LS RS, Back, Start).\n"
                   "# Several names: comma-separated. Empty = nothing. Delete this file to get the defaults back.\n"
                   "version=2\n"; // port 4000: without it, the file has the old keyboard defaults
            for (int i = 0; i < kCtlCount; ++i)
                out << "key_" << kCtlActions[i].key << "=" << a.ctlKey[i] << "  # " << kCtlActions[i].label << "\n";
            for (int i = 0; i < kCtlPadCount; ++i)
                out << "pad_" << kCtlActions[i].key << "=" << a.ctlPad[i] << "  # " << kCtlActions[i].label << "\n";
            if (!out)
            {
                why = "couldn't write " + u8(tmp);
                return false;
            }
        }
        std::error_code ec;
        fs::rename(tmp, path, ec);
        if (ec)
        {
            why = "couldn't replace " + u8(path) + " (" + ec.message() + ")";
            return false;
        }
        a.ctlChanged = false;
        return true;
    }

    std::string ctlShown(const std::string &v)
    {
        if (v.empty())
            return "-";
        std::string s = v;
        for (const char *d : {"Up", "Down", "Left", "Right"}) // DpadUp shown as D-Up (the file keeps DpadUp)
            for (size_t p; (p = s.find(std::string("Dpad") + d)) != std::string::npos;)
                s.replace(p, 4 + std::strlen(d), std::string("D-") + d);
        // port 4000: shorter names on the buttons (the file keeps the full ones), so more of them fit
        std::string out;
        size_t start = 0;
        while (start <= s.size())
        {
            size_t end = s.find(',', start);
            if (end == std::string::npos)
                end = s.size();
            std::string n = s.substr(start, end - start);
            static const std::pair<const char *, const char *> kShort[] = {
                {"MouseLeft", "LMB"}, {"MouseRight", "RMB"}, {"MouseMiddle", "MMB"},
                {"MouseBack", "Mouse 4"}, {"MouseForward", "Mouse 5"}, {"LeftShift", "Shift"},
                {"RightShift", "R-Shift"}, {"LeftCtrl", "Ctrl"}, {"RightCtrl", "R-Ctrl"}, {"LeftAlt", "Alt"},
                {"RightAlt", "R-Alt"}, {"Escape", "Esc"}, {"Backspace", "Bksp"},
                {"IsoBackslash", "ISO <"}}; // (port 7914)
            for (const auto &k : kShort)
                if (n == k.first)
                    n = k.second;
            if (!out.empty())
                out += ", ";
            out += n;
            start = end + 1;
        }
        return out;
    }

    // While a binding waits for its key / button: nothing else reacts to the keyboard, mouse or controller.
    // The key / button that started it has to be let go first. Esc stops, Delete takes every key / button off the
    // line, and after 6 s it stops by itself.
    bool ctlCapturing(const App &a) { return a.ctlWait >= 0; }
    bool ctlBusy(const App &a) { return a.ctlWait >= 0 || a.ctlSettle; } // the window ignores input meanwhile

    bool ctlAnyHeld()
    {
        bool held = false;
        for (const CtlName &n : ctlKeyNames())
            held = held || (n.code >= kCtlMouse ? IsMouseButtonDown(n.code - kCtlMouse) : IsKeyDown(n.code));
        for (int p = 0; p < 4; ++p)
            if (IsGamepadAvailable(p))
                for (const CtlName &n : ctlPadNames())
                    held = held || IsGamepadButtonDown(p, n.code);
        return held;
    }

    void ctlStart(App &a, int action, bool pad, bool add)
    {
        a.ctlWait = action;
        a.ctlWaitPad = pad;
        a.ctlAdd = add;
        a.ctlWaitAt = GetTime();
        a.ctlReleased = false;
        while (GetKeyPressed() != 0)
        {
        }
    }

    void ctlPut(App &a, const std::string &name)
    {
        std::string &v = a.ctlWaitPad ? a.ctlPad[a.ctlWait] : a.ctlKey[a.ctlWait];
        if (!a.ctlAdd || v.empty())
            v = name;
        else if (("," + lower(v) + ",").find("," + lower(name) + ",") == std::string::npos)
            v += "," + name;
        a.ctlChanged = true;
        a.ctlWait = -1;
        a.ctlSettle = true;
    }

    // called every frame before the window is drawn
    void ctlPoll(App &a)
    {
        if (a.ctlSettle && !ctlAnyHeld())
            a.ctlSettle = false;
        if (!ctlCapturing(a))
            return;
        if (GetTime() - a.ctlWaitAt > 6.0)
        {
            a.ctlWait = -1;
            a.ctlSettle = true;
            return;
        }
        if (!a.ctlReleased)
        {
            const bool held = ctlAnyHeld();
            while (GetKeyPressed() != 0)
            {
            }
            if (!held)
                a.ctlReleased = true;
            return;
        }
        if (IsKeyPressed(KEY_DELETE))
        {
            (a.ctlWaitPad ? a.ctlPad[a.ctlWait] : a.ctlKey[a.ctlWait]).clear();
            a.ctlChanged = true;
            a.ctlWait = -1;
            a.ctlSettle = true;
            return;
        }
        if (!a.ctlWaitPad)
        {
            for (int k = GetKeyPressed(); k != 0; k = GetKeyPressed())
            {
                if (k == KEY_ESCAPE || k == KEY_DELETE)
                {
                    a.ctlWait = -1;
                    a.ctlSettle = true;
                    return;
                }
                for (const CtlName &n : ctlKeyNames())
                    if (n.code == k)
                    {
                        ctlPut(a, n.name);
                        return;
                    }
            }
            for (const CtlName &n : ctlKeyNames())
                if (n.code >= kCtlMouse && IsMouseButtonPressed(n.code - kCtlMouse))
                {
                    ctlPut(a, n.name);
                    return;
                }
            return;
        }
        if (IsKeyPressed(KEY_ESCAPE))
        {
            a.ctlWait = -1;
            a.ctlSettle = true;
            return;
        }
        for (int p = 0; p < 4; ++p)
            if (IsGamepadAvailable(p))
                for (const CtlName &n : ctlPadNames())
                    if (IsGamepadButtonPressed(p, n.code))
                    {
                        ctlPut(a, n.name);
                        return;
                    }
    }

    // one binding cell: the keys / buttons (click to change) and + (add another)
    void ctlCell(App &a, int i, bool pad)
    {
        ImGui::PushID(i * 2 + (pad ? 1 : 0));
        const bool waiting = a.ctlWait == i && a.ctlWaitPad == pad;
        const std::string &v = pad ? a.ctlPad[i] : a.ctlKey[i];
        std::string shown = waiting ? std::string("...") : ctlShown(v);
        const float plusW = ImGui::GetFrameHeight();
        if (ImGui::Button((shown + "###b").c_str(), ImVec2(std::max(ImGui::GetContentRegionAvail().x - plusW - ImGui::GetStyle().ItemSpacing.x, 30.0f), 0)))
            ctlStart(a, i, pad, false);
        if (ImGui::IsItemHovered() || ImGui::IsItemFocused())
        {
            static std::string helpBuf; // g_help is a plain pointer: the joined line lives here
            helpBuf = std::string(tr(kCtlActions[i].help)) + "  " +
                      tr(pad ? "Pick it, then press the controller button for it. + adds a second button. Delete on the keyboard clears it."
                            : "Pick it, then press the key or mouse button for it. + adds a second key. Delete clears it, Esc stops.");
            g_help = helpBuf.c_str();
        }
        ImGui::SameLine();
        if (ImGui::Button("+###add", ImVec2(plusW, 0)))
            ctlStart(a, i, pad, true);
        if (ImGui::IsItemHovered() || ImGui::IsItemFocused())
            g_help = tr(kCtlActions[i].help);
        ImGui::PopID();
    }

    // port 4000: one box: a row per action, with what it does, its keys and its controller button side by side
    // port 7931: JAPANESE CONFIRM/CANCEL BUTTON ON: cross and circle trade their jobs in the game (its pad read swaps
    // them, and the keys bound to them with it), so their lines say what they do then. PS2X_7931_OFF=1: as before.
    bool jpSwap7931(App &a)
    {
        static const bool on = [] { const char *e = std::getenv("PS2X_7931_OFF"); return !(e && *e && std::atoi(e) != 0); }();
        return on && a.value["jp_confirm_button"] == "1";
    }
    const char *ctlLabel7931(App &a, int i)
    {
        return jpSwap7931(a) && (i == 4 || i == 5) ? kCtlActions[i == 4 ? 5 : 4].label : kCtlActions[i].label;
    }
    const char *ctlHelp7931(App &a, int i)
    {
        if (jpSwap7931(a) && i == 4)
            return "Cross (A on Xbox): turns the flashlight on or off, and goes back in menus (JAPANESE CONFIRM/CANCEL BUTTON is ON).";
        if (jpSwap7931(a) && i == 5)
            return "Circle (B on Xbox): examines, opens, picks up, and attacks with a weapon ready. Confirms in menus (JAPANESE CONFIRM/CANCEL BUTTON is ON).";
        return kCtlActions[i].help;
    }

    void ctlTable(App &a, const char *id, const std::vector<int> &rows)
    {
        float labelW = 0.0f;
        for (int i : rows)
            labelW = std::max(labelW, ImGui::CalcTextSize(tr(ctlLabel7931(a, i))).x); // (port 7931)
        if (!ImGui::BeginTable(id, 3, ImGuiTableFlags_None))
            return;
        ImGui::TableSetupColumn(tr("Action"), ImGuiTableColumnFlags_WidthFixed, labelW);
        ImGui::TableSetupColumn(tr("Keyboard and Mouse"), ImGuiTableColumnFlags_WidthStretch, 1.7f);
        ImGui::TableSetupColumn(tr("Controller"), ImGuiTableColumnFlags_WidthStretch, 1.0f);
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.86f, 0.62f, 0.45f, 1.0f));
        ImGui::TableHeadersRow();
        ImGui::PopStyleColor();
        for (int i : rows)
        {
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::AlignTextToFramePadding();
            ImGui::TextUnformatted(tr(ctlLabel7931(a, i))); // (port 7931)
            if (ImGui::IsItemHovered())
                g_help = tr(ctlHelp7931(a, i));
            ImGui::TableNextColumn();
            ctlCell(a, i, false);
            ImGui::TableNextColumn();
            if (i < kCtlPadCount)
                ctlCell(a, i, true);
            else
            {
                ImGui::AlignTextToFramePadding();
                ImGui::TextDisabled("%s", tr(kCtlActions[i].key[0] == 'r' ? "Right stick" : "Left stick"));
            }
        }
        ImGui::EndTable();
    }

    void fitBegin(const char *id, ImVec2 size);
    void fitEnd();

    void drawControls(App &a, float scale, float h)
    {
        const float colW = (ImGui::GetContentRegionAvail().x - ImGui::GetStyle().ItemSpacing.x);
        auto heading = [](const char *t)
        {
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.86f, 0.62f, 0.45f, 1.0f));
            ImGui::SeparatorText(tr(t));
            ImGui::PopStyleColor();
        };
        ImGui::BeginDisabled(ctlBusy(a)); // the clicks / D-pad / A of a binding don't press other things
        // port 4000: the game's actions on the left; moving, the buttons it doesn't use and the defaults on the right
        fitBegin("##ctlkeys", ImVec2(colW * 0.54f, h));
        heading("In the Game");
        ctlTable(a, "##game", {4, 6, 5, 9, 8, 7, 15, 14, 0, 1, 2, 3});
        fitEnd();
        ImGui::SameLine();
        fitBegin("##ctlpad", ImVec2(0, h));
        heading("Moving and Unused Buttons");
        ctlTable(a, "##other", {16, 17, 18, 19, 10, 11, 12, 13, 20, 21, 22, 23});
        ImGui::Spacing();
        if (const Opt *o = std::getenv("PS2X_7931_OFF") && std::atoi(std::getenv("PS2X_7931_OFF")) != 0 ? nullptr : findOpt(a, "jp_confirm_button"))
        { // port 7931: JAPANESE CONFIRM/CANCEL BUTTON (sho_pc.ini, saved with the other settings)
            heading("Buttons");
            const float labelW = ImGui::CalcTextSize(tr(o->label.c_str())).x + ImGui::GetStyle().ItemSpacing.x * 3.0f + ImGui::GetStyle().WindowPadding.x;
            drawOption(a, *o, labelW, std::max(ImGui::GetContentRegionAvail().x - labelW + ImGui::GetStyle().WindowPadding.x, 90.0f * scale));
            ImGui::Spacing();
        }
        ImGui::TextWrapped("%s", tr("Changes take effect in the game straight away once saved, even while it runs. The controller's left stick always moves Travis."));
        ImGui::Spacing();
        if (ImGui::Button((std::string(tr("Default Controls")) + "###ctldef").c_str()))
        {
            ctlDefaults(a);
            a.ctlChanged = true;
        }
        if (ImGui::IsItemHovered() || ImGui::IsItemFocused())
            g_help = tr("Puts every key and button back to the standard ones: WASD moves, E / left click interacts and attacks, Shift runs, F is the flashlight, right click readies the weapon, I / Tab the inventory, M the map, Esc pauses.");
        fitEnd();
        ImGui::EndDisabled();
        if (ctlCapturing(a)) // what to do now, on the help line
            g_help = tr(a.ctlWaitPad ? "Press the controller button for it now.  Esc stops, Delete clears the line."
                                     : "Press the key or mouse button for it now.  Esc stops, Delete clears the line.");
        (void)scale;
    }

    // port 3800: a box that never scrolls: when what's in it is taller than the box, it's drawn smaller (from the
    // next frame) until it fits, and back up to full size when there's room again
    std::map<ImGuiID, float> g_fitScale;
    std::vector<ImGuiID> g_fitStack;
    void fitBegin(const char *id, ImVec2 size)
    {
        const ImGuiID key = ImGui::GetID(id);
        ImGui::BeginChild(id, size, ImGuiChildFlags_Borders | ImGuiChildFlags_NavFlattened,
                          ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
        auto it = g_fitScale.find(key);
        const float f = it == g_fitScale.end() ? 1.0f : it->second;
        ImGui::PushFont(nullptr, ImGui::GetStyle().FontSizeBase * f);
        const ImGuiStyle &st = ImGui::GetStyle(); // the gaps shrink with the letters
        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(st.FramePadding.x * f, st.FramePadding.y * f));
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(st.ItemSpacing.x * f, st.ItemSpacing.y * f));
        ImGui::PushStyleVar(ImGuiStyleVar_CellPadding, ImVec2(st.CellPadding.x * f, st.CellPadding.y * f));
        g_fitStack.push_back(key);
    }
    void fitEnd()
    {
        const ImGuiID key = g_fitStack.back();
        g_fitStack.pop_back();
        float &f = g_fitScale.emplace(key, 1.0f).first->second;
        const float used = ImGui::GetCursorPosY() + ImGui::GetScrollY() + ImGui::GetStyle().WindowPadding.y - ImGui::GetStyle().ItemSpacing.y;
        const float room = ImGui::GetWindowHeight();
        if (used > room + 0.5f)
            f = std::max(0.5f, f * room / used * 0.99f);
        else if (f < 1.0f && used * 1.08f < room)
            f = std::min(1.0f, f * 1.03f);
        ImGui::PopStyleVar(3);
        ImGui::PopFont();
        ImGui::SetScrollY(0.0f);
        ImGui::EndChild();
    }

    void startImport(App &a, bool pick, bool force = false); // port 3010 (port 4100: force)
    void startIcons(App &a); // port 7401

    // port 3800: a coloured line that wraps at the box's edge, so nothing is cut off on a narrow box
    void wrapColored(const ImVec4 &col, const char *fmt, ...) IM_FMTARGS(2);
    void wrapColored(const ImVec4 &col, const char *fmt, ...)
    {
        char buf[2048];
        va_list ap;
        va_start(ap, fmt);
        std::vsnprintf(buf, sizeof buf, fmt, ap);
        va_end(ap);
        ImGui::PushStyleColor(ImGuiCol_Text, col);
        ImGui::TextWrapped("%s", buf);
        ImGui::PopStyleColor();
    }

    // port 13304: the MODS tab. The mods found in mods\ (beside the game; PS2X_HOME on Linux, as the game looks), each
    // with an on / off box, its name, version, author and what it does from its mod.ini, Up / Down to change the order
    // (the top one wins when two have the same file), LOAD MODS for all of them, Open Mods Folder and Look Again. Play
    // and Save write mods\mod_order.txt (ps2x_mods_13300.c, the game's own reader); the game reads it when it starts.
    bool strcasecmp13304(const char *x, const char *y) // (true: the same, case not mattering)
    {
        for (; *x && *y; ++x, ++y)
            if (std::tolower(static_cast<unsigned char>(*x)) != std::tolower(static_cast<unsigned char>(*y)))
                return false;
        return *x == *y;
    }

    std::string modsGameDir13304(const App &a)
    {
        std::string d;
        if (const char *e = std::getenv("PS2X_HOME"); e && *e)
            d = e;
        else
            d = u8(a.dir);
        if (!d.empty() && d.back() != '/' && d.back() != '\\')
            d += static_cast<char>(fs::path::preferred_separator);
        return d;
    }

    void loadMods13304(App &a)
    {
        a.mods.assign(PS2X_MODS_MAX_13300, Ps2xModInfo13300{});
        int allOff = 0, orderFile = 0;
        const int n = ps2xMods13300Scan(modsGameDir13304(a).c_str(), a.mods.data(), PS2X_MODS_MAX_13300, &allOff, &orderFile);
        a.mods.resize(static_cast<size_t>(std::max(n, 0)));
        a.modsAllOff = allOff != 0;
        a.modsOrderFile = orderFile != 0;
        a.modsLoaded = true;
        a.modsChanged = false;
    }

    bool saveMods13304(App &a, std::string &why)
    {
        std::error_code ec;
        if (!fs::is_directory(fromU8(modsGameDir13304(a)) / "mods", ec))
        {
            a.modsChanged = false;
            return true; // (no mods folder: nothing to keep)
        }
        std::vector<const char *> on;
        for (const Ps2xModInfo13300 &m : a.mods)
            if (m.on)
                on.push_back(m.folder);
        if (!ps2xMods13300WriteOrder(modsGameDir13304(a).c_str(), on.data(), static_cast<int>(on.size()), a.modsAllOff ? 1 : 0))
        {
            why = "Couldn't write mods\\mod_order.txt.";
            return false;
        }
        a.modsChanged = false;
        a.modsOrderFile = true;
        return true;
    }

    // the mods folder, made with a short how-to the first time
    fs::path modsFolder13304(const App &a)
    {
        const fs::path dir = fromU8(modsGameDir13304(a)) / "mods";
        std::error_code ec;
        fs::create_directories(dir, ec);
        const fs::path readme = dir / "README.txt";
        if (!fs::exists(readme, ec))
        {
            std::ofstream o(readme, std::ios::binary);
            o << "Mods for Silent Hill Origins (port 13300)\r\n"
                 "\r\n"
                 "Each mod is one folder here with a mod.ini in it:\r\n"
                 "\r\n"
                 "  my_mod\\mod.ini\r\n"
                 "      [mod]\r\n"
                 "      name = My Mod\r\n"
                 "      version = 1.0\r\n"
                 "      author = you\r\n"
                 "      description = What it changes.\r\n"
                 "      needs_api = 1\r\n"
                 "\r\n"
                 "  my_mod\\disc_files\\...       a file with the same path as one on the disc (movies, music too),\r\n"
                 "                                 e.g. disc_files\\MOVIES\\L\\LOGOW.PSS\r\n"
                 "  my_mod\\disc_files\\SH.ARC\\... one file inside the disc's SH.ARC (models, rooms, textures, sounds,\r\n"
                 "                                 text), by its name in the archive. Start the game once with\r\n"
                 "                                 PS2X_13302_LIST=1 set to get the names in mods\\SH.ARC_names.txt\r\n"
                 "  my_mod\\hd_fonts\\...         HD letters, word pictures and buttons, laid out as gamedata\\hd_fonts\r\n"
                 "\r\n"
                 "The launcher's Mods tab turns mods on and off and sets their order (mod_order.txt: the top one wins).\r\n"
                 "Removing a mod's folder gives the game back as it was. The game's log lists every mod and every file\r\n"
                 "a mod replaced ([mods] lines in logs\\sho_run.log).\r\n";
        }
        return dir;
    }

    void drawMods(App &a, float scale, float h)
    {
        if (!a.modsLoaded)
            loadMods13304(a);
        const float colW = (ImGui::GetContentRegionAvail().x - ImGui::GetStyle().ItemSpacing.x) * 0.62f;
        // the list (it scrolls: there can be many)
        ImGui::BeginChild("##modlist", ImVec2(colW, h), ImGuiChildFlags_Borders | ImGuiChildFlags_NavFlattened);
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.86f, 0.62f, 0.45f, 1.0f));
        ImGui::SeparatorText(tr("Mods"));
        ImGui::PopStyleColor();
        bool load = !a.modsAllOff;
        if (ImGui::Checkbox((std::string(tr("LOAD MODS")) + "###modsall").c_str(), &load))
        {
            a.modsAllOff = !load;
            a.modsChanged = true;
        }
        if (ImGui::IsItemHovered() || ImGui::IsItemFocused())
            g_help = tr("Off: the game starts without any mod, whatever is ticked below.");
        ImGui::Spacing();
        if (a.mods.empty())
            ImGui::TextWrapped("%s", tr("No mods found. Put each mod's folder (with its mod.ini) in the mods folder, then Look Again."));
        ImGui::BeginDisabled(a.modsAllOff);
        int moveFrom = -1, moveTo = -1;
        for (size_t i = 0; i < a.mods.size(); ++i)
        {
            Ps2xModInfo13300 &m = a.mods[i];
            ImGui::PushID(static_cast<int>(i));
            ImGui::BeginDisabled(m.skipped != 0);
            bool on = m.on != 0;
            const std::string title = std::string(m.name) + (m.version[0] ? std::string("  ") + m.version : std::string()) +
                                      (m.author[0] ? std::string(tr("  by ")) + m.author : std::string());
            if (ImGui::Checkbox((title + "###on").c_str(), &on))
            {
                m.on = on ? 1 : 0;
                a.modsChanged = true;
            }
            ImGui::EndDisabled();
            if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled) || ImGui::IsItemFocused())
                g_help = m.description[0] ? m.description : tr("This mod's mod.ini has no description.");
            ImGui::SameLine();
            ImGui::SetCursorPosX(std::max(ImGui::GetCursorPosX(), ImGui::GetWindowWidth() - 150.0f * scale));
            ImGui::BeginDisabled(i == 0);
            if (ImGui::SmallButton((std::string(tr("Up")) + "###up").c_str()))
                moveFrom = static_cast<int>(i), moveTo = static_cast<int>(i) - 1;
            ImGui::EndDisabled();
            ImGui::SameLine();
            ImGui::BeginDisabled(i + 1 >= a.mods.size());
            if (ImGui::SmallButton((std::string(tr("Down")) + "###down").c_str()))
                moveFrom = static_cast<int>(i), moveTo = static_cast<int>(i) + 1;
            ImGui::EndDisabled();
            if (m.description[0])
                wrapColored(ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled), "%s", m.description);
            // warnings: skipped (another game, a newer version), or a [needs] mod off / below it
            std::string warn = m.skipped ? m.problem : std::string();
            for (int k = 0; !m.skipped && m.on && warn.empty() && k < m.needsCount; ++k)
            {
                int found = -1;
                for (size_t j = 0; j < a.mods.size(); ++j)
                    if (a.mods[j].on && (strcasecmp13304(a.mods[j].id, m.needs[k]) || strcasecmp13304(a.mods[j].folder, m.needs[k])))
                        found = static_cast<int>(j);
                if (found < 0)
                    warn = std::string("needs the mod \"") + m.needs[k] + "\", which isn't on";
                else if (found > static_cast<int>(i))
                    warn = std::string("needs \"") + m.needs[k] + "\" above it in the list";
            }
            if (!warn.empty())
                wrapColored(m.skipped ? ImVec4(1.0f, 0.55f, 0.45f, 1.0f) : ImVec4(0.92f, 0.76f, 0.55f, 1.0f), "%s", warn.c_str());
            ImGui::Spacing();
            ImGui::PopID();
        }
        ImGui::EndDisabled();
        if (moveFrom >= 0 && moveTo >= 0 && moveTo < static_cast<int>(a.mods.size()))
        {
            std::swap(a.mods[static_cast<size_t>(moveFrom)], a.mods[static_cast<size_t>(moveTo)]);
            a.modsChanged = true;
        }
        ImGui::EndChild();
        ImGui::SameLine();
        fitBegin("##modhelp", ImVec2(0, h));
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.86f, 0.62f, 0.45f, 1.0f));
        ImGui::SeparatorText(tr("About Mods"));
        ImGui::PopStyleColor();
        ImGui::TextWrapped("%s", tr("A mod changes the game's files (pictures, models, sounds, music, movies, text, letters) without "
                                    "touching your disc or the game folder: removing the mod gives the game back as it was."));
        ImGui::Spacing();
        ImGui::TextWrapped("%s", tr("Ticked mods load when the game starts. When two mods change the same file, the one higher "
                                    "in the list wins."));
        ImGui::Spacing();
        if (ImGui::Button((std::string(tr("Open Mods Folder")) + "###modsopen").c_str()))
        {
            std::string why;
            if (!shoLauncherOpenFolder(modsFolder13304(a), why))
            {
                a.status = "Couldn't open the mods folder: " + why;
                a.statusAt = GetTime();
            }
        }
        if (ImGui::IsItemHovered() || ImGui::IsItemFocused())
            g_help = tr("Opens the mods folder (made if it isn't there, with a README.txt on how a mod is laid out).");
        if (ImGui::Button((std::string(tr("Look Again")) + "###modsscan").c_str()))
            loadMods13304(a);
        if (ImGui::IsItemHovered() || ImGui::IsItemFocused())
            g_help = tr("Looks in the mods folder again (after you add or remove a mod). Unsaved ticks are dropped.");
        fitEnd();
    }

    void drawDisc(App &a, float scale, float h)
    {
        // port 3800: the disc and the PSP files side by side, in boxes that never scroll (11-25: "see
        // everything including the psp import, so no scrolling down")
        const float colW = (ImGui::GetContentRegionAvail().x - ImGui::GetStyle().ItemSpacing.x) * 0.5f;
        fitBegin("##disc", ImVec2(colW, h));
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.86f, 0.62f, 0.45f, 1.0f));
        ImGui::SeparatorText(tr("The Game Disc"));
        ImGui::PopStyleColor();
        ImGui::TextWrapped("%s", tr("The game plays straight from your Silent Hill Origins (US, SLUS-21731) disc image (.iso). "
                                    "It's looked for in this order: iso= in sho_pc.ini, then gamedata\\Silent Hill Origins.iso, then any .iso in gamedata. "
                                    "Nothing is copied or changed."));
        ImGui::Spacing();
        if (a.discOk)
        {
            wrapColored(ImVec4(0.70f, 0.90f, 0.62f, 1.0f), tr("Found: %s"), u8(a.disc).c_str());
            wrapColored(ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled), tr("(from %s)"), a.discFrom.c_str());
        }
        else
        {
            const std::string what = a.disc.empty() ? a.discWhy : (discIsDrive13200(a.disc) ? "the DVD drive (" + u8(a.disc) + ")" : u8(a.disc.filename())) + " " + a.discWhy; // (13200)
            wrapColored(ImVec4(1.0f, 0.55f, 0.45f, 1.0f), tr("No usable disc: %s."), what.c_str());
            ImGui::TextWrapped("%s", tr("Choose your disc image below, or press Play and you'll be asked for it."));
        }
        ImGui::Spacing();
        if (ImGui::Button((std::string(tr("Choose Disc Image...")) + "###disc").c_str()))
            chooseDisc(a, a.discOk ? "pick another" : "no disc found");
        if (ImGui::IsItemHovered() || ImGui::IsItemFocused())
            g_help = tr("Opens a window to pick the .iso. It's checked to be the US disc and kept as iso= in sho_pc.ini.");
        // port 13200: or the real disc in the PC's DVD drive
        ImGui::SameLine();
        if (ImGui::Button((std::string(tr("Use Disc Drive")) + "###drive13200").c_str()))
            useDisc(a, fs::path("drive"));
        if (ImGui::IsItemHovered() || ImGui::IsItemFocused())
            g_help = tr("Plays from your Silent Hill Origins (US) disc in the PC's DVD drive instead of an .iso. The first drive with the disc in it is used each time. You can also type a drive below, like D:");
        ImGui::Spacing();
        ImGui::TextUnformatted(tr("Or type its path:"));
        ImGui::SetNextItemWidth(std::max(ImGui::GetContentRegionAvail().x - ImGui::CalcTextSize(tr("Use This Path")).x -
                                             ImGui::GetStyle().FramePadding.x * 2.0f - ImGui::GetStyle().ItemSpacing.x, 80.0f * scale));
        ImGui::InputText("##path", a.typed, sizeof a.typed);
        ImGui::SameLine();
        if (ImGui::Button((std::string(tr("Use This Path")) + "###usepath").c_str()))
        {
            std::string t = trim(a.typed);
            if (t.size() >= 2 && t.front() == '"' && t.back() == '"')
                t = t.substr(1, t.size() - 2);
            if (!t.empty())
                useDisc(a, fromU8(t));
        }
        // port 7401: the exes come without the game's icons; this draws them from the disc and puts them in
        ImGui::Spacing();
        ImGui::BeginDisabled(!a.discOk || a.job != 0);
        if (ImGui::Button((std::string(tr("Import Icons")) + "###icons").c_str()))
            startIcons(a);
        ImGui::EndDisabled();
        if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled) || ImGui::IsItemFocused())
            g_help = tr("Draws the game's own icons from your disc for the game and launcher windows, and makes Desktop and Start menu shortcuts with them. The exes themselves are never changed.");

        fitEnd();
        ImGui::SameLine();
        fitBegin("##psp", ImVec2(0, h));
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.86f, 0.62f, 0.45f, 1.0f));
        ImGui::SeparatorText(tr("PSP Files"));
        ImGui::PopStyleColor();
        ImGui::TextWrapped("%s", tr("The PSP options need files made from the PSP version, next to the disc image. "
                                    "Options whose files are missing are greyed out and left as they are saved."));
        const struct
        {
            Need n;
            const char *what;
        } rows[] = {{kNeedSound, "PSP sounds (psp\\SH_psp_v2.pak)"},
                    {kNeedGeo, "PSP rooms, models, textures, sky domes (psp\\SH_psp_v2.pak)"},
                    {kNeedLight, "PSP lighting and effects (psp\\psp_lighting.txt)"},
                    {kNeedMovies, "PSP cutscenes (psp\\movies\\STAT*.PSS)"}};
        for (const auto &r : rows)
        {
            if (a.have[r.n])
                wrapColored(ImVec4(0.70f, 0.90f, 0.62f, 1.0f), tr("Found      %s"), tr(r.what));
            else
                wrapColored(ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled), tr("Missing    %s"), tr(r.what));
        }
        // port 3010: Import PSP Files
        ImGui::Spacing();
        if (!a.pspTools) // port 7920: build\pc\tools\import_psp.bat or psp_tool.exe missing
            wrapColored(ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled), "%s", tr("Import PSP Files: build\\pc\\tools is missing the import files (run build.bat)."));
        else if (a.job)
            wrapColored(ImVec4(0.92f, 0.76f, 0.55f, 1.0f), "%s", tr("Working on the PSP files: see its window."));
        else
        {
            // port 4100: once every PSP file is there the button rebuilds them all (Play never imports again
            // while they're up to date); before that it makes only what's missing
            const bool all = a.have[kNeedSound] && a.have[kNeedGeo] && a.have[kNeedLight] && a.have[kNeedMovies];
            if (ImGui::Button((std::string(tr(all ? "Rebuild PSP Files" : "Import PSP Files")) + "###import").c_str()))
                startImport(a, false, all);
            if (ImGui::IsItemHovered() || ImGui::IsItemFocused())
                g_help = all ? tr("Every PSP file is already made, so Play starts the game straight away. This builds them all again from your PSP copy (a few minutes); only needed if one looks wrong.")
                             : tr("Builds the missing PSP files from your PSP copy (psp_iso= in sho_pc.ini, or a PSP .iso in gamedata; asks if none). A few minutes, once: PSP settings never need it again.");
            {
                const float need = ImGui::CalcTextSize(tr("Choose PSP Copy...")).x + ImGui::GetStyle().FramePadding.x * 2.0f;
                if (ImGui::GetCursorScreenPos().x + ImGui::GetContentRegionAvail().x - ImGui::GetItemRectMax().x > need + ImGui::GetStyle().ItemSpacing.x)
                    ImGui::SameLine(); // port 3800: else on the next line, so the box never needs scrolling sideways
            }
            if (ImGui::Button((std::string(tr("Choose PSP Copy...")) + "###pspcopy").c_str()))
                startImport(a, true);
            if (ImGui::IsItemHovered() || ImGui::IsItemFocused())
                g_help = tr("Opens a window to pick your Silent Hill Origins PSP .iso, keeps it as psp_iso= and imports from it.");
            if (const auto psp = a.ini.get("psp_iso"); psp && !psp->empty())
                wrapColored(ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled), tr("PSP copy: %s"), psp->c_str());
        }
        fitEnd();
    }

    // the game started, the launcher closes
    void startGame(App &a)
    {
        std::string why;
        if (!shoLauncherStartGame(a.gameExe, why))
        {
            a.status = "Couldn't start " + u8(a.gameExe.filename()) + ": " + why;
            a.statusAt = GetTime();
            return;
        }
        a.quit = true;
    }

    // port 7920: a relative psp_iso= as psp_tool reads it: from this folder (build\pc) first, then from the project
    // folder two up (older sho_pc.ini files, written while psp_tool ran from there)
    fs::path pspIsoPath(const fs::path &dir, const std::string &v)
    {
        const fs::path p = fromU8(v);
        if (!p.is_relative())
            return p;
        std::error_code ec;
        if (fs::exists(dir / p, ec))
            return dir / p;
        return dir.parent_path().parent_path() / p;
    }

    // port 3010: import_psp.bat in its own window; the settings are saved first, since the geometry pak is built for them
    // port 4100: force: everything built again (import_psp.bat --force), for Rebuild PSP Files
    // port 7920: tools\import_psp.bat (build\pc\tools, nothing from the project folder). pick: Windows' own Open dialog
    // (as the Disc tab's) asks for the PSP .iso here and it is passed to the .bat, which keeps it as psp_iso= (no
    // PowerShell window any more)
    void startImport(App &a, bool pick, bool force)
    {
        if (a.job || !a.pspTools || !saveAll(a))
            return;
        std::string why;
        std::vector<std::string> args;
        if (pick)
        {
            std::error_code ec;
            fs::path start = a.gamedata;
            if (const auto pi = a.ini.get("psp_iso"); pi && !pi->empty())
                if (const fs::path was = pspIsoPath(a.dir, *pi).parent_path(); fs::is_directory(was, ec))
                    start = was;
            if (!fs::is_directory(start, ec))
                start = a.dir;
            const fs::path iso = shoLauncherPickPspIso(start);
            if (iso.empty())
            {
                a.status = "No PSP copy chosen.";
                a.statusAt = GetTime();
                return;
            }
            args.push_back(u8(iso));
        }
        if (force)
            args.push_back("--force");
        a.job = shoLauncherRunBat(a.tools / kImport11100, args, why); // port 11100
        a.jobThen = 1;
        a.jobPicked = pick;
        a.status = a.job ? "Importing the PSP files: see its window (the log is logs\\psp_import.log)." : "Couldn't start tools/" + std::string(kImport11100) + ": " + why; // port 11100
        a.statusAt = GetTime();
    }

    // port 7401: psp_tool --import-icons in its own window (shown, port 3012), the result in the status line
    void startIcons(App &a)
    {
        if (a.job)
            return;
        std::string why;
        const fs::path tool = a.tools / kPspTool7920; // port 7920: build\pc\tools\psp_tool.exe
        std::error_code ec;
        if (!fs::is_regular_file(tool, ec))
            a.status = "Import Icons needs tools\\psp_tool.exe (run build.bat).";
        else
        {
            a.job = shoLauncherRunBat(tool, {"--pc", u8(a.dir), "--import-icons"}, why); // port 7920: this folder named
            a.jobThen = 3;
            a.status = a.job ? "Drawing the icons from your disc..." : "Couldn't start psp_tool.exe: " + why;
        }
        a.statusAt = GetTime();
    }

    // Play: save, make sure there's a disc (ask if not), start sho.exe, close
    void play(App &a)
    {
        if (a.job)
            return;
        if (!saveAll(a))
            return;
        if (!a.discOk && !chooseDisc(a, "no disc found"))
        {
            a.status = "No game disc chosen: choose one in the Disc tab.";
            a.statusAt = GetTime();
            return;
        }
        std::string why;
        std::error_code ec;
        if (!fs::is_regular_file(a.gameExe, ec))
        {
            a.status = "The game isn't built yet: " + u8(a.gameExe) + " is missing (run build.bat).";
            a.statusAt = GetTime();
            return;
        }
        // port 3010: as play.bat, the PSP files checked first (run.bat --quick in its own window, port 3012), and the
        // game when it's done. Port 3303: with the one PSP data file (psp\SH_psp_v2.pak, ports 3302 / 3305) a PSP setting
        // never needs a rebuild, so the game starts at once while that file is newer than the PSP tools (its .stamp);
        // run.bat --quick only when it's missing (and a PSP copy was imported) or a tool changed since
        // port 7920: tools\psp_check.bat (psp_tool.exe --quick, build\pc\tools), no longer the project's run.bat
        const fs::path run = a.tools / kCheck11100; // port 11100
        bool needQuick = true;
        {
            const fs::path base = ((a.disc.empty() || discIsDrive13200(a.disc)) ? a.gamedata : a.disc.parent_path()) / "psp"; // port 3305 (13200: drive)
            const fs::path stamp = base / "SH_psp_v2.pak.stamp";
            std::error_code e2;
            const fs::path pt = a.tools / kPspTool7920; // port 7920
            if (fs::is_regular_file(base / "SH_psp_v2.pak", ec) && fs::is_regular_file(pt, e2))
            {
                // port 4100: with psp_tool.exe (port 3500) its stamp is read, so the check window only opens when
                // psp_tool --quick would really build something: the stamp is from another psp_tool version, the
                // PS2 disc or the PSP copy changed (size or time), the disc is another one, or another PSP copy
                // was chosen (psp_iso=). Import PSP Files still rebuilds on request
                fs::path ps2, psp;
                needQuick = !pspStampCurrent(stamp, {PSP_TOOL_V2, PSP_TOOL_V2 " zlib"}, ps2, psp) ||
                            !samePath(ps2, a.disc);
                if (const auto pi = a.ini.get("psp_iso"); !needQuick && pi && !pi->empty())
                {
                    const fs::path want = pspIsoPath(a.dir, *pi); // port 7920: as psp_tool reads it (build\pc first)
                    if (fs::exists(want, e2) && (psp.empty() || !samePath(psp, want)))
                        needQuick = true; // another PSP copy was chosen
                }
            }
            else // port 7920: the Python tools' date check is gone (they are in the project folder, not build\pc)
                needQuick = true; // port 3304: not made yet: psp_check.bat makes it (the bug fixes alone without a PSP copy)
        }
        // port 13200: playing from the DVD drive, the PSP data file is never rebuilt here (the PSP tools read an .iso);
        // one made from the same disc's image keeps working
        if (needQuick && discIsDrive13200(a.disc))
        {
            std::printf("[launcher] port 13200: the disc is in the DVD drive: the PSP files are not checked or rebuilt\n");
            needQuick = false;
        }
        if (needQuick && fs::is_regular_file(run, ec) && fs::is_regular_file(a.tools / kPspTool7920, ec))
        {
            a.job = shoLauncherRunBat(run, {"--quick"}, why);
            if (a.job)
            {
                a.jobThen = 2;
                a.status = "Checking the PSP files first (the PSP data file is made once, a few minutes): see its window.";
                a.statusAt = GetTime();
                return;
            }
        }
        startGame(a);
    }

    int check(App &a)
    {
        std::printf("launcher (port 3000)\n  folder:   %s\n  settings: %s%s\n  game:     %s%s\n", u8(a.dir).c_str(), u8(a.ini_path).c_str(),
                    a.ini.lines.empty() ? " (not there yet: the game's defaults shown)" : "", u8(a.gameExe).c_str(),
                    fs::exists(a.gameExe) ? "" : " (not built)");
        std::printf("  disc:     %s (%s)\n", a.disc.empty() ? "none" : u8(a.disc).c_str(),
                    a.discOk ? ("ok, from " + a.discFrom).c_str() : a.discWhy.c_str());
        for (const ps2x::gpu::Chip &chip : ps2x::gpu::list()) // port 6600
            std::printf("  GPU found: %s  %s%s\n", chip.key.c_str(), chip.name.c_str(), chip.lowPower ? "  (power saving)" : "");
        if (ps2x::gpu::list().size() > 1)
            std::printf("  Windows GPU setting for the game: \"%s\"\n", ps2x::gpu::windowsPreference(a.gameExe).c_str());
        std::printf("  PSP files: sounds %s, geometry %s, lighting %s, cutscenes %s\n", a.have[kNeedSound] ? "yes" : "no",
                    a.have[kNeedGeo] ? "yes" : "no", a.have[kNeedLight] ? "yes" : "no", a.have[kNeedMovies] ? "yes" : "no");
        { // port 7920: what Import PSP Files and the Play check use (build\pc\tools only)
            std::error_code ec;
            std::printf("  tools:    %s\n", u8(a.tools).c_str());
            for (const char *f : {kImport11100, kCheck11100, kPspTool7920}) // port 11100
                std::printf("    %-16s %s\n", f, fs::is_regular_file(a.tools / f, ec) ? "found" : "missing");
            std::printf("  Import PSP Files: %s\n", a.pspTools ? "on" : "off (tools\\import_psp.bat or psp_tool missing: run build.bat)");
        }
        for (const Page &p : kPages)
        {
            std::printf("  [%s]\n", p.name);
            for (const auto &col : p.cols)
                for (const Line &l : col)
                    if (!l.heading && !hiddenKey(a, l.key)) // port 3801
                        if (const Opt *o = findOpt(a, l.key))
                        {
                            std::string v;
                            if (o->kind == kGfxMode && ps2xMerge14403On()) // port 14403
                                v = ps2xMerge14403Name(merged14403Now(a));
                            else if (o->kind == kGfxMode)
                                v = gfxNow(a) < 0 ? "CUSTOM" : kGfxPresets[gfxNow(a)].name;
                            else if (o->key == "device_preset") // port 12503
                                v = ps2xPreset12503MenuName(preset12503Now(a));
                            else if (o->kind == kResolution) // (port 6602: the sizes of this aspect ratio; BORDERLESS uses the screen's)
                                v = a.value.at(o->key) + " (" + std::to_string(sizesFor(a, a.value.at("aspect_ratio")).size()) + " " +
                                    a.value.at("aspect_ratio") + " sizes offered" + (a.value.at("fullscreen") == "1" ? "; BORDERLESS: the screen's own size is used)" : ")");
                            else
                            {
                                v = a.value.at(o->key);
                                for (const Choice &c : o->choices)
                                    if (c.value == v)
                                        v = c.shown;
                            }
                            std::printf("    %-20s %s%s%s\n", o->label.c_str(), v.c_str(), usable(a, *o) ? "" : "  (greyed: needs PSP files)",
                                        o->kind == kApi && !apiChoiceReady(a.value.at(o->key)) ? "  (not ready yet: the game uses OPENGL)" : ""); // port 6600
                        }
        }
        std::printf("  [Controls] (%s)\n", u8(a.dir / "controls.ini").c_str()); // port 3800
        for (int i = 0; i < kCtlCount; ++i)
            std::printf("    %-20s keys %-20s%s%s\n", kCtlActions[i].label, ctlShown(a.ctlKey[i]).c_str(),
                        i < kCtlPadCount ? " controller " : "", i < kCtlPadCount ? ctlShown(a.ctlPad[i]).c_str() : "");
        return 0;
    }
}

// port 8801 (12-11: "a github updater in the launcher"): when the launcher opens it asks GitHub for the newest
// release of update.ini's repo= (api.github.com .../releases/latest, in the background; offline or no repo = nothing
// said) and writes what it found to update_note.txt, which the game's main menu reads (port 8802; the game itself never
// goes online). A newer release shows a line under the title: Update now (Windows) downloads its
// SHO_Native_Port_Windows.zip to updates\, checks it, swaps the files in (sho_launcher_update.cpp: the old ones kept in
// updates\old-...\, settings / saves / PSP files never written) and starts the new launcher. What's new opens the
// release's page, Later hides the line. Off: CHECK FOR UPDATES OFF (Game tab, update.ini check=0), or PS2X_8801_OFF=1.
namespace
{
    struct Updater
    {
        enum Phase { kIdle, kChecking, kNewer, kNone, kDownloading, kInstalling, kInstalled, kFailed };
        std::atomic<int> phase{kIdle};
        std::thread worker;
        std::mutex m;
        ShoUpdateRelease rel; // (m) the newest release GitHub gave
        std::string why;      // (m) what went wrong
        std::atomic<long long> got{0}, total{0};
        std::atomic<bool> cancel{false};
        bool hidden = false;  // Later pressed
        int files = 0;
        bool manual = false;  // port 8804: Update now pressed with no newer version known: checked again, then updated
        std::atomic<bool> checkOk{false}; // port 8804: the last check reached GitHub (why says why not)
        ~Updater()
        {
            cancel = true;
            if (worker.joinable())
                worker.join();
        }
    };
    Updater g_upd;

    bool updaterOff()
    {
        const char *e = std::getenv("PS2X_8801_OFF");
        return e && *e && *e != '0';
    }
    bool updateBusy()
    {
        const int p = g_upd.phase.load();
        return p == Updater::kDownloading || p == Updater::kInstalling || p == Updater::kInstalled;
    }

    // update_note.txt beside the game, for its main menu (port 8802). r == nullptr: no checks (latest= empty)
    void writeUpdateNote(const fs::path &dir, const ShoUpdateRelease *r)
    {
        std::ofstream out(dir / sho8800::kNoteFile, std::ios::binary | std::ios::trunc);
        auto clean = [](std::string v)
        {
            for (char &c : v)
                if (c == '\r' || c == '\n')
                    c = ' ';
            return v;
        };
        out << "# port 8801: written by the launcher; the game's main menu reads it (port 8802)\r\n"
            << "latest=" << (r ? clean(r->tag) : std::string()) << "\r\n"
            << "title=" << (r ? clean(r->title) : std::string()) << "\r\n"
            << "checked=" << static_cast<long long>(std::time(nullptr)) << "\r\n";
    }

    // port 8805: after an update, test_version= comes out of update.ini (with its comment line), so the new
    // launcher shows its own version and doesn't offer the same update again
    void dropTestVersion8805(const fs::path &ini)
    {
        std::ifstream in(ini, std::ios::binary);
        if (!in)
            return;
        std::string line, kept;
        bool dropped = false;
        while (std::getline(in, line))
        {
            if (!line.empty() && line.back() == '\r')
                line.pop_back();
            const std::string t = lower(trim(line));
            if (t.rfind("test_version", 0) == 0 || t.rfind("# port 8805:", 0) == 0)
            {
                dropped = true;
                continue;
            }
            kept += line + "\r\n";
        }
        in.close();
        if (!dropped)
            return;
        std::ofstream out(ini, std::ios::binary | std::ios::trunc);
        out << kept;
    }

    void updateCheckStart(App &a, bool manual = false) // port 8804: manual = Update now pressed (asks even with CHECK FOR UPDATES OFF)
    {
        const std::map<std::string, std::string> ini = readUpdateIni(a);
        const std::string repo = ini.at("repo");
        const std::string testSource = ini.at("test_source"); // port 8803
        if (!testSource.empty())
        {
            const fs::path t = fromU8(testSource);
            shoUpdateSetTestSource(t.is_absolute() ? t : a.dir / t);
            std::fprintf(stderr, "launcher: port 8803: TEST release source %s (not GitHub)\n", testSource.c_str());
        }
        if (g_upd.worker.joinable()) // port 8804: a check run again
            g_upd.worker.join();
        if (updaterOff() || (a.value["update_check"] == "0" && !manual) || (repo.find('/') == std::string::npos && testSource.empty()))
        {
            writeUpdateNote(a.dir, nullptr); // (the main menu says nothing about updates)
            return;
        }
        g_upd.phase = Updater::kChecking;
        const fs::path dir = a.dir;
        g_upd.worker = std::thread([dir, repo]
        {
            ShoUpdateRelease r;
            std::string why;
            if (!shoUpdateFetchLatest(repo, shoUpdateAssetName(), r, why)) // port 8809: this platform's own release file
            {
                std::fprintf(stderr, "launcher: port 8801: no update check (%s)\n", why.c_str());
                {
                    std::lock_guard<std::mutex> lock(g_upd.m); // port 8804: said when Update now asked
                    g_upd.why = why;
                }
                g_upd.checkOk = false;
                g_upd.phase = Updater::kNone; // offline, or no release yet: nothing said
                return;
            }
            writeUpdateNote(dir, &r);
            g_upd.checkOk = true; // port 8804
            const bool newer = sho8800::versionCompare(r.tag, sho8800::version()) == 1;
            std::fprintf(stderr, "launcher: port 8801: newest release %s, this is %s%s\n", r.tag.c_str(), sho8800::version(), newer ? ": update available" : "");
            {
                std::lock_guard<std::mutex> lock(g_upd.m);
                g_upd.rel = r;
            }
            g_upd.phase = newer ? Updater::kNewer : Updater::kNone;
        });
    }

    void updateInstallStart(App &a)
    {
        if (g_upd.worker.joinable())
            g_upd.worker.join(); // (the check, finished)
        if (!a.changed.empty() || a.ctlChanged)
            saveAll(a); // the settings changed so far are kept, as Play keeps them
        ShoUpdateRelease r;
        {
            std::lock_guard<std::mutex> lock(g_upd.m);
            r = g_upd.rel;
        }
        g_upd.cancel = false;
        g_upd.got = 0;
        g_upd.total = r.assetSize;
        g_upd.phase = Updater::kDownloading;
        const fs::path dir = a.dir;
        g_upd.worker = std::thread([dir, r]
        {
            std::string why;
            const fs::path zip = shoUpdateDownloadPath(dir, shoUpdateAssetName()); // port 8809 (beside the AppImage for one)
            int files = 0;
            bool ok = shoUpdateDownload(r.assetUrl, zip, g_upd.got, g_upd.total, g_upd.cancel, why) && shoUpdateCheckFile(zip, r.assetSize, r.assetDigest, why);
            if (ok)
            {
                g_upd.phase = Updater::kInstalling;
                ok = shoUpdateInstall(zip, dir, sho8800::version(), files, why);
            }
            std::fprintf(stderr, "launcher: port 8801: update to %s %s (%d files) %s\n", r.tag.c_str(), ok ? "installed" : "NOT installed", files, why.c_str());
            {
                std::lock_guard<std::mutex> lock(g_upd.m);
                g_upd.why = why;
                g_upd.files = files;
            }
            if (ok)
                dropTestVersion8805(dir / "update.ini"); // port 8805
            g_upd.phase = ok ? Updater::kInstalled : Updater::kFailed;
        });
    }

    // port 8803: launcher --update-test (no window): the whole update in one go, each step written to
    // logs\update_test.log beside the launcher (and the console): the check (GitHub, or update.ini's test_source=),
    // then, when the release is newer, download, check and install, as Update now. The new launcher isn't started.
    // Exit code: 0 installed, 2 nothing newer (or no release / offline), 1 the update failed, 3 updates off
    int updateTestRun(App &a)
    {
        std::error_code ec;
        fs::create_directories(a.dir / "logs", ec);
        std::ofstream log(a.dir / "logs" / "update_test.log", std::ios::binary | std::ios::trunc);
        auto say = [&](const std::string &line)
        {
            log << line << "\r\n";
            log.flush();
            std::fprintf(stdout, "%s\n", line.c_str());
            std::fflush(stdout);
        };
        say(std::string("update test: this launcher is ") + sho8800::version());
        updateCheckStart(a);
        if (g_upd.phase.load() == Updater::kIdle)
        {
            say("update test: updates are OFF (CHECK FOR UPDATES, update.ini or PS2X_8801_OFF): nothing checked");
            return 3;
        }
        if (g_upd.worker.joinable())
            g_upd.worker.join();
        ShoUpdateRelease r;
        {
            std::lock_guard<std::mutex> lock(g_upd.m);
            r = g_upd.rel;
        }
        sho8800::Note note;
        sho8800::readNote(a.dir / sho8800::kNoteFile, note);
        if (r.tag.empty())
        {
            say("update test: CHECK gave no release (offline, no release yet, or the test folder has no latest.json)");
            return 2;
        }
        say("update test: CHECK OK: newest release " + r.tag + " \"" + r.title + "\", page " + r.page);
        say("update test: update_note.txt says latest=" + note.latest + " (the main menu shows: " +
            (sho8800::newerThanThis(note).empty() ? std::string("version only") : "UPDATE " + sho8800::newerThanThis(note) + " AVAILABLE") + ")");
        say("update test: its " + shoUpdateAssetName() + ": " + (r.assetUrl.empty() ? std::string("NOT in the release") : r.assetUrl + " (" + std::to_string(r.assetSize) + " bytes, digest " + (r.assetDigest.empty() ? std::string("none") : r.assetDigest) + ")"));
        if (g_upd.phase.load() != Updater::kNewer)
        {
            say("update test: not newer than this version: nothing to install");
            return 2;
        }
        if (r.assetUrl.empty())
            return 1;
        updateInstallStart(a);
        if (g_upd.worker.joinable())
            g_upd.worker.join();
        std::string why;
        int files = 0;
        {
            std::lock_guard<std::mutex> lock(g_upd.m);
            why = g_upd.why;
            files = g_upd.files;
        }
        if (g_upd.phase.load() != Updater::kInstalled)
        {
            say("update test: INSTALL FAILED: " + why);
            return 1;
        }
        say("update test: DOWNLOAD OK (" + std::to_string(g_upd.got.load()) + " bytes), CHECK OK, INSTALL OK: " + std::to_string(files) +
            " files put in, the old ones in updates\\old-...");
        return 0;
    }

    // port 8804 (12-12: "make the Update Now button on the top right of the launcher"): always there at the
    // top right, on PC SETTINGS' line. With a newer version known it updates at once; otherwise it asks GitHub again
    // and updates if it finds one (the line under the buttons says when there's nothing newer or GitHub can't be
    // reached). Greyed while it checks, downloads or installs, and while the PSP files are built. Not there with
    // PS2X_8801_OFF=1. Port 8809: Linux updates too, from its own release file (the AppImage, or the game folder's
    // .tar.xz); a release without this platform's file opens its page instead.
    void drawUpdateButton(App &a, float scale, float y)
    {
        if (updaterOff())
            return;
        const int phase = g_upd.phase.load();
        const bool newer = phase == Updater::kNewer;
        std::string label = tr("Update now");
        if (phase == Updater::kChecking || g_upd.manual)
            label = tr("Checking...");
        else if (phase == Updater::kDownloading || phase == Updater::kInstalling || phase == Updater::kInstalled)
            label = tr("Updating...");
        const float bw = std::max(170.0f * scale, ImGui::CalcTextSize(label.c_str()).x + ImGui::GetStyle().FramePadding.x * 2.0f);
        ImGui::SameLine();
        ImGui::SetCursorPosX(ImGui::GetWindowWidth() - bw - ImGui::GetStyle().WindowPadding.x);
        ImGui::SetCursorPosY(y - ImGui::GetStyle().FramePadding.y);
        ImGui::BeginDisabled(a.job != 0 || g_upd.manual || phase == Updater::kChecking || updateBusy());
        if (newer)
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.95f, 0.78f, 0.45f, 1.0f));
        const bool pressed = ImGui::Button((label + "###upd_now").c_str(), ImVec2(bw, 0));
        if (newer)
            ImGui::PopStyleColor();
        ImGui::EndDisabled();
        if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled) || ImGui::IsItemFocused())
            g_help = newer ? tr("Downloads the new version and puts it in. Your settings, saves and PSP files stay as they are. The launcher restarts.")
                           : tr("Looks on GitHub for a newer version, and puts it in if there is one. Your settings, saves and PSP files stay as they are.");
        if (pressed)
        {
            g_upd.hidden = false;
            g_upd.manual = true; // (followed up in the main loop when the check is back)
            if (!newer)
                updateCheckStart(a, true);
        }
    }

    // the line under the title: a newer version, the download, or what went wrong (keyboard, mouse and controller:
    // they are ordinary buttons in the window)
    void drawUpdateLine(App &a, float scale)
    {
        const int phase = g_upd.phase.load();
        const ImVec4 amber(0.95f, 0.78f, 0.45f, 1.0f);
        ShoUpdateRelease r;
        std::string why;
        {
            std::lock_guard<std::mutex> lock(g_upd.m);
            r = g_upd.rel;
            why = g_upd.why;
        }
        const std::string shown = sho8800::shownName(r.tag, r.title);
        const float bw = 150.0f * scale;
        if (phase == Updater::kNewer && !g_upd.hidden)
        {
            ImGui::TextColored(amber, "%s %s  (%s %s)", tr("A new version is out:"), shown.c_str(), tr("you have"), sho8800::version());
            ImGui::BeginDisabled(a.job != 0); // (port 8804: Update now is at the top right, always there)
            if (ImGui::Button((std::string(tr("What's new")) + "###upd_page").c_str(), ImVec2(bw, 0)))
                shoUpdateOpenPage(r.page);
            if (ImGui::IsItemHovered() || ImGui::IsItemFocused())
                g_help = tr("Opens the new version's page on GitHub in your web browser.");
            ImGui::SameLine();
            if (ImGui::Button((std::string(tr("Later")) + "###upd_later").c_str(), ImVec2(bw, 0)))
                g_upd.hidden = true;
            if (ImGui::IsItemHovered() || ImGui::IsItemFocused())
                g_help = tr("Hides this until the launcher opens again.");
            ImGui::EndDisabled();
            ImGui::Separator();
        }
        else if (phase == Updater::kDownloading || phase == Updater::kInstalling || phase == Updater::kInstalled)
        {
            const double mb = 1024.0 * 1024.0;
            if (phase == Updater::kDownloading)
            {
                const long long got = g_upd.got.load(), total = g_upd.total.load();
                if (total > 0)
                    ImGui::TextColored(amber, "%s %s  %.1f / %.1f MB", tr("Downloading"), shown.c_str(), got / mb, total / mb);
                else
                    ImGui::TextColored(amber, "%s %s  %.1f MB", tr("Downloading"), shown.c_str(), got / mb);
                ImGui::SameLine();
                if (ImGui::Button((std::string(tr("Cancel")) + "###upd_cancel").c_str(), ImVec2(bw, 0)))
                    g_upd.cancel = true;
            }
            else
                ImGui::TextColored(amber, "%s %s ...", tr("Installing"), shown.c_str());
            ImGui::Separator();
        }
        else if (phase == Updater::kFailed && !g_upd.hidden)
        {
            ImGui::TextColored(amber, "%s %s", tr("The update wasn't installed:"), why.c_str());
            if (ImGui::Button((std::string(tr("What's new")) + "###upd_page2").c_str(), ImVec2(bw, 0)))
                shoUpdateOpenPage(r.page);
            if (ImGui::IsItemHovered() || ImGui::IsItemFocused())
                g_help = tr("Opens the new version's page on GitHub, to download it yourself.");
            ImGui::SameLine();
            if (ImGui::Button((std::string(tr("Close")) + "###upd_close").c_str(), ImVec2(bw, 0)))
                g_upd.hidden = true;
            ImGui::Separator();
        }
    }
}

namespace
{
    // port 3801 (11-25: "a prompt ... that asks if you would like to use the launcher or just launch the
    // game"): the Linux app's first window, small, in the launcher's look. Launcher or Play (mouse, keyboard or
    // controller: D-pad / stick move, A / Cross picks, Start plays, B / Circle or Esc quits) and Don't ask again,
    // which keeps the choice as WHEN THE APP STARTS. 0 = closed, 1 = the launcher, 2 = play
    int askStart(App &a)
    {
        bool dontAsk = false, first = true;
        int pick = -1;
        while (pick < 0)
        {
            if (WindowShouldClose() || IsKeyPressed(KEY_ESCAPE))
                return 0;
            if (IsGamepadAvailable(0))
            {
                if (IsGamepadButtonPressed(0, GAMEPAD_BUTTON_MIDDLE_RIGHT)) // Start / Menu
                    pick = 2;
                if (IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_RIGHT)) // B / Circle
                    return 0;
            }
            g_lang = langIndex(a.value["language"]);
            BeginDrawing();
            ClearBackground(Color{22, 9, 8, 255});
            ps2x::imgui::begin();
            g_help = nullptr;
            const ImGuiViewport *vp = ImGui::GetMainViewport();
            ImGui::SetNextWindowPos(vp->WorkPos);
            ImGui::SetNextWindowSize(vp->WorkSize);
            ImGui::Begin("##ask", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings);
            ImGui::PushFont(nullptr, ImGui::GetStyle().FontSizeBase * 1.6f);
            ImGui::TextColored(ImVec4(0.92f, 0.86f, 0.76f, 1.0f), "SILENT HILL ORIGINS");
            ImGui::PopFont();
            ImGui::Separator();
            ImGui::TextWrapped("%s", tr("Open the launcher (settings and the game disc) or play right away?"));
            ImGui::Spacing();
            const float bw = (ImGui::GetContentRegionAvail().x - ImGui::GetStyle().ItemSpacing.x) * 0.5f;
            const float bh = ImGui::GetFrameHeight() * 1.8f;
            if (ImGui::Button((std::string(tr("Launcher")) + "###launcher").c_str(), ImVec2(bw, bh)))
                pick = 1;
            if (ImGui::IsItemHovered() || ImGui::IsItemFocused())
                g_help = tr("Settings, the game disc, PSP files.");
            ImGui::SameLine();
            if (ImGui::Button((std::string(tr("Play")) + "###play").c_str(), ImVec2(bw, bh)))
                pick = 2;
            if (first) // Play picked to start with, its frame shown, so Enter / Space / A pick it at once (ImGui
            {          // acts on a key only when the cursor is shown, and SetItemDefaultFocus alone keeps it hidden)
                ImGui::SetItemDefaultFocus();
                ImGui::SetNavCursorVisible(true);
                first = false;
            }
            if (ImGui::IsItemHovered() || ImGui::IsItemFocused())
                g_help = tr("Starts the game with the saved settings.");
            ImGui::Spacing();
            ImGui::Checkbox((std::string(tr("Don't ask again")) + "###dontask").c_str(), &dontAsk);
            if (ImGui::IsItemHovered() || ImGui::IsItemFocused())
                g_help = tr("Remembers this choice. Change it in the launcher: Game tab, WHEN THE APP STARTS.");
            ImGui::Separator();
            ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
            ImGui::TextWrapped("%s", g_help ? g_help : tr("A / Cross  Select      Start  Play      B / Circle  Quit"));
            ImGui::PopStyleColor();
            ImGui::End();
            ps2x::imgui::end();
            EndDrawing();
        }
        if (dontAsk)
        {
            std::string why;
            a.value["app_start"] = pick == 2 ? "play" : "launcher";
            if (!writeStartChoice(a, a.value["app_start"], why))
                std::fprintf(stderr, "launcher: %s\n", why.c_str());
        }
        return pick;
    }
}

extern "C" const char *volatile ps2xWindowPhase10603; // port 10603 (ps2x_app_sdl3.cpp)
static std::atomic<unsigned> g_frames10603{0};
static const char *volatile g_part10603 = "starting";

int main(int argc, char **argv)
{
    App a;
    a.dir = shoLauncherExeDir(argc > 0 ? argv[0] : nullptr);
    // port 10603 (log only; 12-18: "stalls and goes into not responding"): the launcher's messages (and the
    // window layer's slow-frame lines, 7600) go to logs\launcher_run.log beside it, and a watcher thread writes a line
    // when the window thread hasn't finished a frame for 1 s, naming the part it is in (launcher page / ImGui / swap /
    // events and controllers), and again when it gets going. Not in 10400's update-check copy (--sho-...).
    // PS2X_10603_OFF=1: none of it.
    {
        bool child = false;
        for (int i = 1; i < argc; ++i)
            child = child || std::strncmp(argv[i], "--sho-", 6) == 0;
        const char *off = std::getenv("PS2X_10603_OFF");
        if (!child && !(off && *off == '1'))
        {
            std::error_code ec;
            fs::create_directories(a.dir / "logs", ec);
            if (std::freopen((a.dir / "logs" / "launcher_run.log").string().c_str(), "w", stderr))
                std::setvbuf(stderr, nullptr, _IONBF, 0);
            std::fprintf(stderr, "[launcher] port 10603: this log; a line when the window is stuck over 1 s\n");
            std::thread([] {
                unsigned last = g_frames10603.load();
                auto since = std::chrono::steady_clock::now();
                bool told = false;
                for (;;)
                {
                    std::this_thread::sleep_for(std::chrono::milliseconds(100));
                    const unsigned now = g_frames10603.load();
                    const auto t = std::chrono::steady_clock::now();
                    const double s = std::chrono::duration<double>(t - since).count();
                    if (now != last)
                    {
                        if (told)
                            std::fprintf(stderr, "[launcher] port 10603: window going again after %.1f s\n", s);
                        last = now;
                        since = t;
                        told = false;
                    }
                    else if (!told && s >= 1.0)
                    {
                        const char *part = g_part10603;
                        std::fprintf(stderr, "[launcher] port 10603: window stuck %.1f s in %s%s%s (frame %u)\n", s, part,
                                     std::strcmp(part, "end of frame") == 0 ? ": " : "",
                                     std::strcmp(part, "end of frame") == 0 ? ps2xWindowPhase10603 : "", now);
                        told = true;
                    }
                }
            }).detach();
        }
    }
    a.ini_path = a.dir / "sho_pc.ini";
    a.gamedata = a.dir / "gamedata";
    {
        std::error_code ec;
        // port 11102 (12-27, the tester on Linux: "I used sho not exe"): the game folder can be shared by Windows and Linux
        // builds (the laptop's build\pc), and the launcher took sho.exe whenever it was there, so Linux's Play started
        // the old Windows sho.exe instead of the Linux build. Each system now starts its own game first: sho.exe on
        // Windows, sho on Linux (the other one only when its own is missing, as before)
#if defined(_WIN32)
        a.gameExe = a.dir / "sho.exe";
        if (!fs::exists(a.gameExe, ec) && fs::exists(a.dir / "sho", ec))
            a.gameExe = a.dir / "sho";
#else
        a.gameExe = a.dir / "sho";
        if (!fs::exists(a.gameExe, ec) && fs::exists(a.dir / "sho.exe", ec))
            a.gameExe = a.dir / "sho.exe";
#endif
    }
    a.ini.path = a.ini_path;
    // port 3801: the Linux app's Launcher / Play choice (start_choice.txt beside the launcher)
    bool argAsk = false, argLauncher = false, argPlay = false;
    for (int i = 1; i < argc; ++i)
    {
        argAsk = argAsk || std::strcmp(argv[i], "--ask") == 0;
        argLauncher = argLauncher || std::strcmp(argv[i], "--launcher") == 0;
        argPlay = argPlay || std::strcmp(argv[i], "--play") == 0;
    }
    a.startChoicePath = a.dir / "start_choice.txt";
    a.updateIniPath = a.dir / "update.ini"; // port 8801
    {
        // port 8805: TESTING ONLY - update.ini test_version=Beta 0.86 makes this launcher act as that version
        // (title, update check, Update now), so the real newer release on GitHub can be installed as a test
        const std::string pretend = readUpdateIni(a).at("test_version");
        if (!pretend.empty())
        {
            sho8800::versionOverride() = pretend;
            std::fprintf(stderr, "launcher: port 8805: TEST - acting as version %s (built as %s)\n", pretend.c_str(), SHO_GAME_VERSION);
        }
    }
    {
        std::error_code ec;
        const char *appImage = std::getenv("APPIMAGE");
        a.appStart = argAsk || (appImage && *appImage) || fs::exists(a.startChoicePath, ec);
    }
    {
        // port 7920: Import PSP Files from this folder's tools\ (build\pc\tools) alone; before, the project folder two
        // up (its import_psp.bat and tools\psp\run.bat) was used, so a build\pc on its own had no PSP import
        std::error_code ec;
        a.tools = a.dir / "tools";
        a.pspTools = fs::is_regular_file(a.tools / kImport11100, ec) && fs::is_regular_file(a.tools / kPspTool7920, ec); // port 11100
    }
    a.opts = makeOptions();
    if (fogEdge15001On()) // port 15001: FOG EDGE (sho_pc.ini fog_edge=ps2|soft)
        a.opts.push_back(Opt{"fog_edge", "FOG EDGE", {{"ps2", "PS2"}, {"soft", "SOFT"}}, "ps2", kNeedNone,
                             "PS2 is the game's fog, with its line where the view fades into flat fog. SOFT levels the far fog off so that line is gone."});
    psp14599Opts(a.opts); // port 14599
    if (!(std::getenv("PS2X_15002_OFF") && *std::getenv("PS2X_15002_OFF") == '1')) // port 15002: ADD PSP GEOMETRY, ON / OFF
        for (Opt &o : a.opts)
            if (o.key == "psp_geometry")
            {
                o.label = "ADD PSP GEOMETRY";
                o.choices = kOnOff;
                o.help = "ON adds the PSP version's extra props to the PS2's rooms. You walk through them. At the next start.";
            }
    { // port 8906: FOG RESOLUTION gone from the launcher (its page line is taken out in kPages8002); PS2X_8906_OFF=1: back
        const char *off8906 = std::getenv("PS2X_8906_OFF"); // port 8906
        if (!(off8906 && off8906[0] && off8906[0] != '0')) // port 8906
            for (size_t i = 0; i < a.opts.size(); ++i) // port 8906
                if (a.opts[i].key == "fog_resolution") // port 8906
                { // port 8906
                    a.opts.erase(a.opts.begin() + static_cast<std::ptrdiff_t>(i)); // port 8906
                    break; // port 8906
                } // port 8906
    } // port 8906
    {
        std::error_code iniEc; // port 3071: a first start (no sho_pc.ini yet) begins in GRAPHICS MODE RECOMMENDED
        const bool firstStart = !fs::exists(a.ini_path, iniEc);
        loadAll(a);
        if (firstStart && ps2xMerge14403On()) // port 14403: PRESET BALANCED
            merged14403Apply(a, kMerge14403Handheld + kPreset12503Balanced);
        else if (firstStart)
            gfxApply(a, kGfxRecommended);
        ctlLoad(a); // port 3800
    }

    for (int i = 1; i < argc; ++i)
        if (std::strcmp(argv[i], "--check") == 0)
            return check(a);
    for (int i = 1; i < argc; ++i) // port 8803
        if (std::strcmp(argv[i], "--update-test") == 0)
            return updateTestRun(a);
    updateCheckStart(a); // port 8801: GitHub's newest release, in the background (also when Play starts the game at once)

    // port 3801: what to open first. 0 the Launcher / Play window, 1 the launcher, 2 the game
    int start = 1;
    if (argPlay)
        start = 2;
    else if (argLauncher)
        start = 1;
    else if (argAsk)
        start = a.value["app_start"] == "play" ? 2 : a.value["app_start"] == "launcher" ? 1 : 0;
    if (start == 2)
    {
        std::error_code ec;
        if (a.discOk && fs::is_regular_file(a.gameExe, ec))
        {
            play(a); // saves, starts the game; no window
            if (a.quit)
                return 0;
        }
        start = 1; // no disc found, or the game didn't start: the launcher, which says why
        if (a.status.empty())
            a.status = "No game disc chosen: choose one in the Disc tab.";
    }

    SetTraceLogLevel(LOG_WARNING);
    SetConfigFlags((start == 0 ? 0 : FLAG_WINDOW_RESIZABLE) | FLAG_VSYNC_HINT | FLAG_MSAA_4X_HINT);
    InitWindow(start == 0 ? 640 : 1180, start == 0 ? 330 : 740, "Silent Hill Origins - Launcher");
    SetExitKey(KEY_NULL); // Esc doesn't close it (it backs out of a list)
    // port 10600 (12-18: "Gamepad navigation not working on launcher"): the window layer's InitWindow turns off
    // SDL's own controller updates (port 7607), because in the game the game thread updates them (6503). The launcher
    // has no game thread, so nothing updated the controllers at all: no plug-in found, no button or stick ever seen,
    // by ImGui's navigation or by the launcher's own L1 / R1 / Start / B and the Controls tab. Turned back on here, so
    // the window's event pump updates them each frame (as before 7607). PS2X_10600_OFF=1: left off, as 7607 set it.
    {
        const char *off10600 = std::getenv("PS2X_10600_OFF");
        if (!(off10600 && *off10600 == '1'))
            SDL_SetHint(SDL_HINT_AUTO_UPDATE_JOYSTICKS, "1");
    }
    // port 10602 (12-18: "Tap navigation isn't working on the ally"): InitWindow also turns off SDL's mouse
    // events made from touches (6612, as raylib's SDL backend did), so a tap on the Ally's screen reached nothing.
    // The launcher turns them back on: a tap is a left click where the finger is (ImGui is told it came from a touch
    // screen), so every tab, line, drop-down and button can be tapped. The game is unchanged. PS2X_10602_OFF=1: off.
    {
        const char *off10602 = std::getenv("PS2X_10602_OFF");
        if (!(off10602 && *off10602 == '1'))
            SDL_SetHint(SDL_HINT_TOUCH_MOUSE_EVENTS, "1");
    }
    const Vector2 dpi = GetWindowScaleDPI();
    const float scale = std::clamp(std::max(dpi.x, dpi.y), 1.0f, 3.0f);
    // port 3801: sized for the screen's scale and centred, for the Launcher / Play window and for the launcher after it
    auto fitWindow = [scale](int bw, int bh)
    {
        const int mon = GetCurrentMonitor();
        const int mw = GetMonitorWidth(mon), mh = GetMonitorHeight(mon);
        int w = static_cast<int>(bw * scale), h = static_cast<int>(bh * scale);
        if (mw > 0 && mh > 0)
        {
            w = std::min(w, mw - 40);
            h = std::min(h, mh - 80);
        }
        SetWindowSize(w, h);
        if (mw > 0 && mh > 0)
            SetWindowPosition((mw - w) / 2, (mh - h) / 2);
    };
    if (scale > 1.01f)
        fitWindow(start == 0 ? 640 : 1180, start == 0 ? 330 : 740);
    if (start != 0)
        SetWindowMinSize(900, 600);
    SetTargetFPS(60);

    ps2x::imgui::beginInit();
    ImGuiIO &io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard | ImGuiConfigFlags_NavEnableGamepad;
    io.IniFilename = nullptr; // no imgui.ini next to the game
    loadFont();
    applyStyle(scale);
    ImGui::GetStyle().FontScaleDpi = scale;
    ps2x::imgui::endInit();

    // port 3801: the Linux app's Launcher / Play choice
    if (start == 0)
    {
        const int pick = askStart(a);
        if (pick == 2)
            play(a); // as the launcher's Play: saves, asks for the disc when none is found, starts the game
        if (pick == 0 || a.quit)
        {
            ps2x::imgui::shutdown();
            CloseWindow();
            return 0;
        }
        // the launcher (picked, or Play couldn't start the game: its line under the buttons says why)
        SetWindowState(FLAG_WINDOW_RESIZABLE);
        fitWindow(1180, 740);
        SetWindowMinSize(900, 600);
    }

    // the tab shown first: the Disc tab when there's no usable disc, else the first page
    const int controlsTab = static_cast<int>(kPages.size()); // port 3800: Controls, then Disc
    const int modsTab13304 = controlsTab + 1; // port 13304: Controls, Mods, then Disc
    const int discTab = controlsTab + 2;
    int tab = a.discOk ? 0 : discTab, wantTab = tab;
    bool firstFrame = true;
    bool iconLook14900Done = false; // port 14900: the one look for missing icons (Linux)
    (void)iconLook14900Done;

    while (!WindowShouldClose() && !a.quit)
    {
        // L1 / R1 (LB / RB), Page Up / Page Down: the tab before / after, round (as PC SETTINGS)
        const int tabs = discTab + 1;
        ctlPoll(a); // port 3800: a binding waiting for its key / button takes the input first
        const bool binding = ctlBusy(a);
        if (IsGamepadAvailable(0) && !binding)
        {
            if (IsGamepadButtonPressed(0, GAMEPAD_BUTTON_LEFT_TRIGGER_1))
                wantTab = (tab + tabs - 1) % tabs;
            if (IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_TRIGGER_1))
                wantTab = (tab + 1) % tabs;
            if (IsGamepadButtonPressed(0, GAMEPAD_BUTTON_MIDDLE_RIGHT) && !a.job && !updateBusy()) // Start / Menu (port 8801: not while updating)
                play(a);
        }
        if (!io.WantTextInput && !binding)
        {
            if (IsKeyPressed(KEY_PAGE_UP))
                wantTab = (tab + tabs - 1) % tabs;
            if (IsKeyPressed(KEY_PAGE_DOWN))
                wantTab = (tab + 1) % tabs;
        }
#if !defined(_WIN32)
        // port 14900 (12-27, the tester on Linux: "it's just a square"): Linux exes have no icon of their own and nobody
        // pressed Import Icons there (the AppImage's folder is new), so the game's icons from the disc were never on
        // Linux windows. Once a disc is chosen and icons/sho.ico is missing, the launcher draws them by itself one
        // time (psp_tool --import-icons in its shown window, no shortcuts made); icons_auto_14900.txt in the folder
        // keeps it from trying again. PS2X_14900_OFF=1: only the button, as before.
        if (iconLook14900Done == false && a.discOk && !a.job && !updateBusy())
        {
            iconLook14900Done = true;
            std::error_code ec14900;
            const char *off = std::getenv("PS2X_14900_OFF");
            if (!(off && *off == '1') && !fs::exists(a.dir / "icons" / "sho.ico", ec14900) &&
                !fs::exists(a.dir / "icons_auto_14900.txt", ec14900) && fs::is_regular_file(a.tools / kPspTool7920, ec14900))
            {
                if (std::FILE *f = std::fopen((a.dir / "icons_auto_14900.txt").string().c_str(), "w"))
                {
                    std::fputs("port 14900: the launcher drew the window icons from the disc once by itself.\n"
                               "Delete this file (and icons/) to let it do so again, or use Import Icons on the Disc tab.\n", f);
                    std::fclose(f);
                }
                startIcons(a);
                if (a.job)
                    a.jobThen = 4;
            }
        }
#endif
        // port 3010: the import / rebuild ended: the PSP files looked at again (the ini too: it keeps psp_iso=)
        if (a.job)
        {
            const int rc = shoLauncherJobDone(a.job, false);
            if (rc != -1)
            {
                a.job = 0;
                loadAll(a);
                // port 7920: tools\import_psp.bat ends with 4 when it found no PSP copy: the Open dialog asks for one
                const bool askPsp = a.jobThen == 1 && rc == 4 && !a.jobPicked;
                a.status = rc == 0 ? (a.jobThen == 2 ? "PSP files checked." : "PSP files imported.")
                                   : "The PSP files weren't all built: see logs\\psp_import.log or its window.";
                if (a.jobThen == 4) // port 14900: drawn by itself on Linux, no shortcuts
                    a.status = rc != 0 ? "The game's icons couldn't be drawn from your disc: see the psp_tool window."
                                       : "The game's icons were drawn from your disc for the game windows.";
                if (a.jobThen == 3) // port 7401; port 7404: no exe is changed, the icons go on the windows and shortcuts
                {
                    std::string why;
                    const int links = rc == 0 ? shoLauncherMakeShortcuts(a.dir, why) : 0;
                    a.status = rc != 0  ? "The icons couldn't be imported: see the psp_tool window."
                               : links ? "Icons imported: the game's windows use them, and Desktop and Start menu shortcuts were made."
                                       : "Icons imported: the game's windows use them (no shortcuts could be made).";
                }
                a.statusAt = GetTime();
                if (a.jobThen == 2)
                    startGame(a);
                a.jobThen = 0;
                if (askPsp)
                    startImport(a, true, false); // port 7920
            }
        }
        // port 8804: Update now pressed with no newer version known: once its check is back, the update starts (a
        // newer one found) or the line under the buttons says why not
        if (g_upd.manual && g_upd.phase.load() != Updater::kChecking)
        {
            g_upd.manual = false;
            ShoUpdateRelease r;
            std::string why;
            {
                std::lock_guard<std::mutex> lock(g_upd.m);
                r = g_upd.rel;
                why = g_upd.why;
            }
            if (g_upd.phase.load() == Updater::kNewer)
            {
                if (!r.assetUrl.empty()) // port 8809: Linux as well (its own file)
                    updateInstallStart(a);
                else
                    shoUpdateOpenPage(r.page); // (no file for this platform in the release: its page)
            }
            else
            {
                a.status = !g_upd.checkOk.load() ? "Couldn't check for updates: " + why
                                                 : std::string("You have the newest version (") + sho8800::version() + ").";
                a.statusAt = GetTime();
            }
        }
        // port 8801: the update is in: the new launcher started, this one closes
        if (g_upd.phase.load() == Updater::kInstalled)
        {
            std::string why;
            fs::path next = a.dir / (fs::exists(a.dir / "launcher.exe") ? "launcher.exe" : "launcher");
            if (!shoUpdateAppImage().empty())
                next = shoUpdateAppImage(); // port 8809: the new AppImage (its AppRun copies the new game files in first)
            if (shoUpdateStartLauncher(next, why))
                a.quit = true;
            else
            {
                std::lock_guard<std::mutex> lock(g_upd.m);
                g_upd.why = "the files are in, but " + why + ". Open the launcher again.";
                g_upd.phase = Updater::kFailed;
            }
        }
        if (a.quit)
            break;

        g_lang = langIndex(a.value["language"]); // port 3065: the launcher in the language picked on its LANGUAGE line
        BeginDrawing();
        ClearBackground(Color{22, 9, 8, 255});
        g_part10603 = "ImGui frame start"; // port 10603
        ps2x::imgui::begin();
        g_part10603 = "launcher page"; // port 10603
        g_help = nullptr;

        const ImGuiViewport *vp = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(vp->WorkPos);
        ImGui::SetNextWindowSize(vp->WorkSize);
        ImGui::Begin("##launcher", nullptr,
                     ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings |
                         ImGuiWindowFlags_NoBringToFrontOnFocus);

        // the title, as the PC SETTINGS page's
        ImGui::PushFont(nullptr, ImGui::GetStyle().FontSizeBase * 1.8f);
        ImGui::TextColored(ImVec4(0.92f, 0.86f, 0.76f, 1.0f), "SILENT HILL ORIGINS");
        ImGui::PopFont();
        ImGui::SameLine();
        ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 10.0f * scale);
        const float titleY8804 = ImGui::GetCursorPosY(); // port 8804: PC SETTINGS' line, the version and Update now on it too
        ImGui::TextColored(ImVec4(0.78f, 0.45f, 0.35f, 1.0f), "%s", tr("  PC SETTINGS"));
        ImGui::SameLine(); // port 8800: the version, after the title (port 8804: on PC SETTINGS' own line)
        ImGui::SetCursorPosY(titleY8804);
        ImGui::TextDisabled("   %s", sho8800::version());
        drawUpdateButton(a, scale, titleY8804); // port 8804: Update now, top right
        drawUpdateLine(a, scale); // port 8801

        const float bottomH = ImGui::GetTextLineHeightWithSpacing() * 3.0f + ImGui::GetFrameHeightWithSpacing() + ImGui::GetStyle().ItemSpacing.y * 2.0f +
                              ImGui::GetStyle().WindowPadding.y;
        ImGui::BeginDisabled(a.job != 0 || updateBusy()); // port 3010: locked while the PSP files are built (port 8801: and while updating)
        if (ImGui::BeginTabBar("##pages", ImGuiTabBarFlags_NoTooltip))
        {
            // port 3053: the tab shown last frame, kept for the whole loop. 3000 compared against `tab`, which the
            // loop itself changes when a tab before the Disc tab is drawn, so the Disc tab (last) asked to be
            // selected again every frame after it had been opened: no other tab could be picked
            const int tabBefore = tab;
            for (int t = 0; t < tabs; ++t)
            {
                const char *name = t < controlsTab ? kPages[static_cast<size_t>(t)].name : t == controlsTab ? "Controls" : t == modsTab13304 ? "Mods" : "Disc";
                const ImGuiTabItemFlags f = (t == wantTab && (wantTab != tabBefore || firstFrame)) ? ImGuiTabItemFlags_SetSelected : 0;
                std::string label = tr(name); // port 3065 (the ##tab id keeps it the same tab)
                if (t == discTab && !a.discOk)
                    label += "  (!)";
                if (std::strcmp(ps2xTabName12312(name), name) != 0) // port 12312: VIDEO shown as DISPLAY
                    label = tr(ps2xTabName12312(name));
                label += "##tab";
                label += std::to_string(t);
                if (ImGui::BeginTabItem(label.c_str(), nullptr, f))
                {
                    if (tab != t)
                        a.ctlWait = -1; // port 3800: a binding waiting stops when the tab changes
                    tab = t;
                    // port 3054: the page's boxes sit straight in the window. 3000 put them in a "##page" child
                    // window, and a flattened child inside a flattened child is skipped by the D-pad: Up/Down went
                    // from the tabs straight to Play/Save and back, past every setting
                    const float pageH = std::max(ImGui::GetContentRegionAvail().y - bottomH, 50.0f * scale);
                    if (t < controlsTab)
                        drawPage(a, kPages[static_cast<size_t>(t)], scale, pageH);
                    else if (t == controlsTab)
                        drawControls(a, scale, pageH);
                    else if (t == modsTab13304)
                        drawMods(a, scale, pageH); // port 13304
                    else
                        drawDisc(a, scale, pageH);
                    ImGui::EndTabItem();
                }
            }
            ImGui::EndTabBar();
        }
        wantTab = tab;
        firstFrame = false;

        // the help line, then the buttons line (written, as 2706's: "it looks better written")
        // port 10601 (12-18: the launcher no longer shows the controller buttons): the buttons line shared one
        // line with the help, so it only showed while nothing was under the mouse or the controller's cursor; with a
        // controller something always is. Now the help line, then the buttons line on a line of its own, always
        // (bottomH counts the extra line). PS2X_10601_OFF=1: one shared line, as before.
        ImGui::Separator();
        static const bool off10601 = [] { const char *e = std::getenv("PS2X_10601_OFF"); return e && *e == '1'; }();
        g_help = help12311(a, g_help); // port 12311: the picked choice's short line
        if (off10601)
            ImGui::TextDisabled("%s", g_help ? g_help : tr("L1 / R1 (LB / RB)  Tab      A / Cross  Select      B / Circle  Back      Start  Play"));
        else
        {
            ImGui::TextDisabled("%s", g_help ? g_help : " ");
            ImGui::TextColored(ImVec4(0.78f, 0.45f, 0.35f, 1.0f), "%s", tr("L1 / R1 (LB / RB)  Tab      A / Cross  Select      B / Circle  Back      Start  Play"));
        }
        if (!a.status.empty() && GetTime() - a.statusAt < 8.0)
            ImGui::TextColored(ImVec4(0.92f, 0.76f, 0.55f, 1.0f), "%s", tr(a.status.c_str())); // port 3065 (fixed messages only)
        else
            ImGui::TextUnformatted(a.changed.empty() && !a.ctlChanged && !a.modsChanged ? " " : tr("Changes not saved yet: Play or Save keeps them.")); // (port 13304: + mods)

        const float bw = 170.0f * scale;
        ImGui::SetCursorPosX(ImGui::GetWindowWidth() - 3.0f * bw - 2.0f * ImGui::GetStyle().ItemSpacing.x - ImGui::GetStyle().WindowPadding.x);
        if (ImGui::Button((std::string(tr("Play")) + "###play").c_str(), ImVec2(bw, 0)))
            play(a);
        if (ImGui::IsItemHovered() || ImGui::IsItemFocused())
            g_help = tr("Saves, then starts the game.");
        ImGui::SameLine();
        if (ImGui::Button((std::string(tr("Save")) + "###save").c_str(), ImVec2(bw, 0)) && saveAll(a))
        {
            a.status = "Saved to sho_pc.ini."; // (controls.ini too, port 3800)
            a.statusAt = GetTime();
        }
        ImGui::SameLine();
        if (ImGui::Button((std::string(tr("Quit")) + "###quit").c_str(), ImVec2(bw, 0)))
            a.quit = true;
        if (ImGui::IsItemHovered() || ImGui::IsItemFocused())
            g_help = tr("Closes the launcher without saving.");
        ImGui::EndDisabled();

        ImGui::End();
        g_part10603 = "ImGui drawing"; // port 10603
        ps2x::imgui::end();
        g_part10603 = "end of frame"; // port 10603: swap, frame wait, events and controllers (window layer)
        EndDrawing();
        g_part10603 = "loop top (input, tabs)"; // port 10603
        ++g_frames10603;
    }

    ps2x::imgui::shutdown();
    CloseWindow();
    return 0;
}
