// psp_tool: tools\psp's Python (psp_import.py, psp_source.py and every port's "auto") as one program, so Import PSP
// Files, play.bat and the launcher's Play need no Python (sho-origins-native port 3500).
//
//   psp_tool [<psp .iso|folder>] [--force]   import: the PSP data file, lighting, cutscenes and room light
//   psp_tool --find [<psp .iso|folder>]      import_psp.bat's first step (saves psp_iso= in sho_pc.ini)
//   psp_tool --check | --quick               play.bat / the launcher's Play (see psp_import.py)
//   psp_tool v2 | light | movies | roomlight [<psp>] [--force] [--check]   one port's "auto"
//   options: --steps LOG (one line per step on screen, like build.bat; everything else into LOG), --zlib (the PSP
//            data file packed with zlib, as the Python tools do without zstandard), --jobs N, --pc <build\pc folder>
// port 7920: psp_tool.exe is in build\pc\tools now (with tools\import_psp.bat and tools\psp_check.bat), so build\pc
//   works on its own: run from a folder named tools beside sho.exe / sho_pc.ini / gamedata, the game folder is
//   that folder's parent. A relative psp_iso= (or iso=) is read from build\pc first, then from the project folder
//   (older sho_pc.ini files); "PSP Data" is looked for in build\pc too.
#include "geo.h"
#include "light.h"
#include "movies.h"
#include "sound.h"
#include "v2.h"
#include "versions.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <fstream>
#include <mutex>
#include <set>
#include <sys/stat.h>
#include <thread>

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <io.h>
#include <shellapi.h>
#else
#include <unistd.h>
#endif

using namespace pt;

namespace
{
// ---------------------------------------------------------------------------------------------- where things are
std::string PC, ROOT; // build\pc, the project folder (two up)

std::string J(const std::string &a, const std::string &b) { return S(P(a) / P(b)); }

std::string abspath(const std::string &p)
{
    std::error_code ec;
    fs::path a = fs::absolute(P(p), ec);
    return S(a.lexically_normal());
}

std::string ini_path() { return J(PC, "sho_pc.ini"); }
std::string gamedata() { return J(PC, "gamedata"); }

std::vector<std::string> read_lines(const std::string &p, bool &ok)
{
    ok = false;
    std::vector<std::string> out;
    std::ifstream f(P(p), std::ios::binary);
    if (!f)
        return out;
    ok = true;
    std::string all((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
    if (all.size() >= 3 && all.compare(0, 3, "\xEF\xBB\xBF") == 0)
        all.erase(0, 3);
    size_t s = 0;
    while (s < all.size())
    {
        size_t e = all.find('\n', s);
        std::string l = all.substr(s, e == std::string::npos ? std::string::npos : e - s);
        if (!l.empty() && l.back() == '\r')
            l.pop_back();
        out.push_back(l);
        if (e == std::string::npos)
            break;
        s = e + 1;
    }
    return out;
}

std::string strip(const std::string &s)
{
    size_t a = s.find_first_not_of(" \t\r\n"), b = s.find_last_not_of(" \t\r\n");
    return a == std::string::npos ? "" : s.substr(a, b - a + 1);
}

// psp_source._ini_get
std::string ini_get(const std::string &path, const std::string &key)
{
    bool ok;
    for (auto &line : read_lines(path, ok))
    {
        size_t eq = line.find('=');
        if (eq == std::string::npos)
            continue;
        std::string lst = line.substr(line.find_first_not_of(" \t") == std::string::npos ? line.size() : line.find_first_not_of(" \t"));
        if (strip(line.substr(0, eq)) == key && !(lst.size() && lst[0] == '#'))
        {
            std::string v = line.substr(eq + 1);
            size_t c = v.find("  #");
            return strip(c == std::string::npos ? v : v.substr(0, c));
        }
    }
    return "";
}

// psp_import.set_ini: key=value, every other line kept
void set_ini(const std::string &key, const std::string &value)
{
    bool ok;
    auto lines = read_lines(ini_path(), ok);
    std::vector<std::string> out;
    bool done = false;
    for (auto &line : lines)
    {
        size_t eq = line.find('=');
        size_t nb = line.find_first_not_of(" \t");
        bool comment = nb != std::string::npos && line[nb] == '#';
        if (eq != std::string::npos && !comment && strip(line.substr(0, eq)) == key)
        {
            if (!done)
                out.push_back(key + "=" + value);
            done = true;
        }
        else
            out.push_back(line);
    }
    if (!done)
        out.push_back(key + "=" + value);
    std::error_code ec;
    fs::create_directories(P(PC), ec);
    std::string s;
    for (auto &l : out)
        s += l + "\n";
    write_file(ini_path(), s);
}

// psp_source._ini_set (migrate's): every line of that key, its comment kept
void ini_set_keep_comment(const std::string &path, const std::string &key, const std::string &value)
{
    bool ok;
    auto lines = read_lines(path, ok);
    if (!ok)
        return;
    std::string s;
    for (size_t i = 0; i < lines.size(); i++)
    {
        std::string l = lines[i];
        if (strip(l.substr(0, l.find('='))) == key)
        {
            size_t h = l.find('#');
            l = key + "=" + value + (h != std::string::npos ? "  #" + l.substr(h + 1) : "");
        }
        s += (i ? "\n" : "") + l;
    }
    write_file(path, s + "\n");
}

std::string upper_s(std::string s)
{
    for (auto &c : s)
        if (c >= 'a' && c <= 'z')
            c -= 32;
    return s;
}
std::string lower_s(std::string s)
{
    for (auto &c : s)
        if (c >= 'A' && c <= 'Z')
            c += 32;
    return s;
}
bool ends_with_ci(const std::string &s, const std::string &e)
{
    return s.size() >= e.size() && lower_s(s.substr(s.size() - e.size())) == e;
}

std::vector<std::string> listdir(const std::string &d)
{
    std::vector<std::string> out;
    std::error_code ec;
    for (auto it = fs::directory_iterator(P(d), ec); !ec && it != fs::directory_iterator(); it.increment(ec))
        out.push_back(S(it->path().filename()));
    return out;
}

// psp_source._disc_kind: "ps2", "psp" or ""
std::string disc_kind(const std::string &path)
{
    try
    {
        if (is_dir(path))
        {
            std::set<std::string> names;
            for (auto &x : listdir(path))
                names.insert(upper_s(x));
            if (names.count("PSP_GAME") || names.count("UMD_DATA.BIN"))
                return "psp";
            if (names.count("SYSTEM.CNF"))
                return "ps2";
            std::error_code ec;
            for (auto it = fs::recursive_directory_iterator(P(path), ec); !ec && it != fs::recursive_directory_iterator(); it.increment(ec))
                if (upper_s(S(it->path().filename())) == "SH.ARC")
                    return "psp";
            return "";
        }
        Iso iso(path);
        std::set<std::string> tops;
        for (auto &kv : iso.files)
            tops.insert(kv.first.substr(0, kv.first.find('/')));
        if (tops.count("PSP_GAME") || tops.count("UMD_DATA.BIN"))
            return "psp";
        if (tops.count("SYSTEM.CNF"))
            return "ps2";
    }
    catch (std::exception &)
    {
    }
    return "";
}

std::string from_root(const std::string &p) // a relative path in sho_pc.ini: from the project folder, as the Python ran
{
    if (p.empty() || P(p).is_absolute())
        return p;
    std::error_code ec; // port 7920: from build\pc first (the game folder works on its own), then the project folder
    std::string here = J(PC, p);
    if (fs::exists(P(here), ec))
        return here;
    return J(ROOT, p);
}

std::string find_ps2()
{
    std::string gd = gamedata();
    std::string iso = ini_get(ini_path(), "iso");
    std::vector<std::string> c;
    if (!iso.empty())
        c.push_back(from_root(iso));
    c.push_back(J(gd, "Silent Hill Origins.iso"));
    if (is_dir(gd))
    {
        std::vector<std::string> l;
        for (auto &x : listdir(gd))
            if (ends_with_ci(x, ".iso"))
                l.push_back(J(gd, x));
        std::sort(l.begin(), l.end());
        c.insert(c.end(), l.begin(), l.end());
    }
    for (auto &x : c)
        if (!x.empty() && is_file(x) && disc_kind(x) == "ps2")
            return x;
    return "";
}

std::string find_psp()
{
    std::string gd = gamedata();
    std::string imported = ini_get(ini_path(), "psp_iso");
    std::vector<std::string> c;
    if (!imported.empty())
        c.push_back(from_root(imported));
    for (auto &d : {J(gd, "psp"), gd})
    {
        if (!is_dir(d))
            continue;
        std::vector<std::string> l;
        bool pspdir = d.size() >= 3 && d.substr(d.size() - 3) == "psp";
        for (auto &x : listdir(d))
            if (ends_with_ci(x, ".iso") || (pspdir && is_dir(J(d, x))))
                l.push_back(J(d, x));
        std::sort(l.begin(), l.end());
        c.insert(c.end(), l.begin(), l.end());
    }
    c.push_back(J(PC, "PSP Data")); // port 7920: in build\pc too
    c.push_back(J(ROOT, "PSP Data"));
    for (auto &x : c)
    {
        std::error_code ec;
        if (fs::exists(P(x), ec) && disc_kind(x) == "psp")
            return x;
    }
    return "";
}

std::string psp_dir(const std::string &ps2) { return S(P(abspath(ps2)).parent_path() / "psp"); }

// ---------------------------------------------------------------------------------------------- stamps
std::string json_str(const std::string &u) // json.dumps of a str (ensure_ascii)
{
    std::string o = "\"";
    for (size_t i = 0; i < u.size();)
    {
        unsigned char c = (unsigned char)u[i];
        uint32_t cp = c;
        int n = 1;
        if (c >= 0xF0 && i + 3 < u.size() + 0)
            cp = (c & 7) << 18 | (u[i + 1] & 63) << 12 | (u[i + 2] & 63) << 6 | (u[i + 3] & 63), n = 4;
        else if (c >= 0xE0)
            cp = (c & 15) << 12 | (u[i + 1] & 63) << 6 | (u[i + 2] & 63), n = 3;
        else if (c >= 0xC0)
            cp = (c & 31) << 6 | (u[i + 1] & 63), n = 2;
        i += n;
        if (cp == '"')
            o += "\\\"";
        else if (cp == '\\')
            o += "\\\\";
        else if (cp == '\n')
            o += "\\n";
        else if (cp == '\r')
            o += "\\r";
        else if (cp == '\t')
            o += "\\t";
        else if (cp < 0x20 || cp >= 0x7F)
        {
            auto u16 = [&](uint32_t v) { o += fmt("\\u%04x", v); };
            if (cp >= 0x10000)
            {
                cp -= 0x10000;
                u16(0xD800 + (cp >> 10));
                u16(0xDC00 + (cp & 0x3FF));
            }
            else
                u16(cp);
        }
        else
            o += (char)cp;
    }
    return o + "\"";
}

bool file_stat(const std::string &p, uint64_t &size, int64_t &mtime)
{
#if defined(_WIN32)
    struct _stat64 st;
    std::wstring w = P(p).wstring();
    if (_wstat64(w.c_str(), &st))
        return false;
#else
    struct stat st;
    if (stat(p.c_str(), &st))
        return false;
#endif
    size = (uint64_t)st.st_size;
    mtime = (int64_t)st.st_mtime;
    return true;
}

// psp_source.source_stamp, as JSON text; the tool is this program's version of that output (a new psp_tool that
// makes the same bytes doesn't rebuild anything)
std::string source_stamp(const std::string &tool, const std::vector<std::pair<std::string, std::string>> &paths)
{
    std::string o = "{\"tool\": " + json_str(tool);
    for (auto &kv : paths)
    {
        uint64_t size;
        int64_t mt;
        if (!file_stat(kv.second, size, mt))
            raise(Exc::OS, "[Errno 2] No such file or directory: '" + kv.second + "'");
        o += ", " + json_str(kv.first) + ": [" + json_str(abspath(kv.second)) + ", " + std::to_string(size) + ", " +
             std::to_string(mt) + "]";
    }
    return o + "}";
}

std::string read_text(const std::string &p, bool &ok)
{
    ok = false;
    std::ifstream f(P(p), std::ios::binary);
    if (!f)
        return "";
    ok = true;
    return std::string((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
}

bool stamp_is(const std::string &st_path, const std::string &want)
{
    bool ok;
    std::string have = read_text(st_path, ok);
    return ok && strip(have) == want;
}

// what each output is made by (versions.h, port 4100: the launcher reads them too)
const char *TOOL_V2 = PSP_TOOL_V2;
const char *TOOL_LIGHT = PSP_TOOL_LIGHT;
const char *TOOL_ROOM = PSP_TOOL_ROOM;
const char *TOOL_MOVIES = PSP_TOOL_MOVIES;

// ---------------------------------------------------------------------------------------------- the log
struct Out
{
    FILE *log = nullptr; // --steps: everything goes here, the screen shows the step line
    std::mutex m;
    void line(const std::string &s)
    {
        std::lock_guard<std::mutex> lk(m);
        FILE *f = log ? log : stdout;
        std::fputs(s.c_str(), f);
        std::fputc('\n', f);
        std::fflush(f);
    }
} G_OUT;
Log say_ = [](const std::string &s) { G_OUT.line(s); };

bool rm_file(const std::string &p)
{
    std::error_code ec;
    return fs::remove(P(p), ec);
}

// ---------------------------------------------------------------------------------------------- migrate (port 3305)
const std::vector<std::pair<std::string, std::string>> &migrate_list()
{
    static std::vector<std::pair<std::string, std::string>> m;
    if (m.empty())
    {
        m = {{"sound/SH_psp_v2.pak", "SH_psp_v2.pak"},
             {"sound/SH_psp_v2.pak.stamp", "SH_psp_v2.pak.stamp"},
             {"psp_lighting.txt", "psp_lighting.txt"},
             {"psp_lighting.txt.stamp", "psp_lighting.txt.stamp"},
             {"psp_room_light.bin", "psp_room_light.bin"},
             {"psp_room_light.bin.stamp", "psp_room_light.bin.stamp"}};
        for (const char *n : {"STATGN.PSS", "STATGW.PSS", "STATBN.PSS", "STATBW.PSS", "STATUN.PSS", "STATUW.PSS", "movies.stamp"})
            m.push_back({std::string("movies/") + n, std::string("movies/") + n});
    }
    return m;
}

int migrate()
{
    std::string ps2 = find_ps2();
    if (ps2.empty())
        return 0;
    std::string disc_dir = S(P(abspath(ps2)).parent_path()), nw = psp_dir(ps2);
    std::vector<std::pair<std::string, std::string>> moved;
    std::error_code ec;
    auto names = listdir(disc_dir);
    std::sort(names.begin(), names.end());
    for (auto &x : names)
    {
        std::string p = J(disc_dir, x);
        if (ends_with_ci(x, ".iso") && is_file(p) && disc_kind(p) == "psp")
        {
            std::string to = J(nw, x);
            if (!fs::exists(P(to), ec))
            {
                fs::create_directories(P(nw), ec);
                fs::rename(P(p), P(to), ec);
                if (ec)
                    raise(Exc::OS, "can't move " + p + ": " + ec.message());
                moved.push_back({p, to});
                std::string cur = ini_get(ini_path(), "psp_iso");
                if (lower_s(abspath(cur.empty() ? "" : from_root(cur))) == lower_s(p))
                    ini_set_keep_comment(ini_path(), "psp_iso", to);
            }
        }
    }
    for (auto &ab : migrate_list())
    {
        std::string src = S(P(disc_dir) / P(ab.first).make_preferred()), dst = S(P(nw) / P(ab.second).make_preferred());
        if (is_file(src) && !fs::exists(P(dst), ec))
        {
            fs::create_directories(P(dst).parent_path(), ec);
            fs::rename(P(src), P(dst), ec);
            if (ec)
                raise(Exc::OS, "can't move " + src + ": " + ec.message());
            moved.push_back({src, dst});
        }
    }
    if (!moved.empty())
    {
        // stamps that name a moved file (the PSP .iso) name its new place
        for (auto &ab : migrate_list())
        {
            if (!ends_with_ci(ab.second, ".stamp"))
                continue;
            std::string st = S(P(nw) / P(ab.second).make_preferred());
            bool ok;
            std::string d = read_text(st, ok);
            if (!ok)
                continue;
            std::string d2 = d;
            for (auto &mv : moved)
            {
                std::string a = json_str(mv.first), b = json_str(mv.second);
                for (size_t i = d2.find(a); i != std::string::npos; i = d2.find(a, i + b.size()))
                    d2.replace(i, a.size(), b);
            }
            if (d2 != d)
                write_file(st, d2);
        }
        for (auto &mv : moved)
            say_(fmt("[psp] moved %s to %s (port 3305: every PSP file in %s)", mv.first.c_str(), mv.second.c_str(), nw.c_str()));
        std::string md = J(disc_dir, "movies");
        if (is_dir(md) && listdir(md).empty())
            fs::remove(P(md), ec);
    }
    return (int)moved.size();
}

// ---------------------------------------------------------------------------------------------- v2 (pak_v2.auto)
int JOBS = 0;
bool ZLIB = false;

int threads()
{
    unsigned n = std::thread::hardware_concurrency();
    return JOBS > 0 ? JOBS : (int)std::max(1u, std::min(16u, n ? n : 2));
}

double since(std::chrono::steady_clock::time_point t)
{
    return std::chrono::duration<double>(std::chrono::steady_clock::now() - t).count();
}

bool looks_like_sho(const Game &g)
{
    for (auto &n : g.names())
        if (n.compare(0, 16, "cenemybehaviour.") == 0)
            return true;
    return false;
}

int v2_auto(bool force, const std::string &psp_override, bool check)
{
    migrate();
    std::string ps2 = find_ps2();
    if (ps2.empty())
    {
        say_("[v2] no PS2 disc found (build\\pc\\gamedata, or iso= in sho_pc.ini): the PSP data file isn't built");
        return 0;
    }
    std::string psp = psp_override.empty() ? find_psp() : psp_override;
    if (psp.empty())
        say_("[v2] no PSP copy found: the file holds the PS2 bug fixes only, the PSP options stay greyed out "
             "(import_psp.bat imports a PSP copy)");
    std::string out_dir = psp_dir(ps2);
    std::error_code ec;
    fs::create_directories(P(out_dir), ec);
    std::string out = J(out_dir, "SH_psp_v2.pak"), st_path = out + ".stamp";
    std::string want;
    try
    {
        std::vector<std::pair<std::string, std::string>> srcs = {{"ps2", ps2}};
        if (!psp.empty())
            srcs.push_back({"psp", psp});
        want = source_stamp(std::string(TOOL_V2) + (ZLIB ? " zlib" : ""), srcs);
    }
    catch (std::exception &e)
    {
        say_(fmt("[v2] %s", e.what()));
        return 1;
    }
    bool same = stamp_is(st_path, want);
    if (!force && same && is_file(out))
        return 0;
    if (check)
    {
        bool ok;
        read_text(st_path, ok);
        say_(fmt("[v2] out of date: %s", !is_file(out) || !ok ? "SH_psp_v2.pak isn't built" : "a disc or the tools changed"));
        return 3;
    }
    std::string work = J(out_dir, "v2_work");
    if (force || !same)
        fs::remove_all(P(work), ec); // option builds from other tools / discs
    say_(fmt("[v2] building the PSP data file SH_psp_v2.pak: %s",
             psp.empty() ? "the PS2 bug fixes (a few seconds)" : "every PSP option, once (a few minutes)"));
    auto t = std::chrono::steady_clock::now();
    try
    {
        fs::create_directories(P(work), ec);
        Game g2(ps2, (size_t)768 << 20);
        if (!g2.arc)
            raise(Exc::Value, "no SH.ARC found in " + ps2);
        std::unique_ptr<Game> gp;
        if (!psp.empty())
            gp.reset(new Game(psp, (size_t)768 << 20));
        // the option builds (pak_v2.build_options): one at a time (geo_port keeps templates between calls)
        std::vector<std::vector<Opt>> todo;
        if (psp.empty())
            todo.push_back({{"sound", 1}});
        else
        {
            for (auto &o : ORDER)
                todo.push_back({o});
            for (auto &pr : PAIRS)
                todo.push_back({pr.first, pr.second});
        }
        std::map<std::vector<Opt>, std::shared_ptr<View>> views;
        size_t k = 0;
        for (auto &opts : todo)
        {
            k++;
            std::string name;
            for (auto &o : opts)
                name += (name.empty() ? "" : "+") + opt_name(o);
            std::string wf = J(work, name + ".ptw"), empty = wf + ".empty";
            auto t1 = std::chrono::steady_clock::now();
            const char *what = "kept";
            if (!is_file(wf) && !is_file(empty))
            {
                std::map<Bytes, Bytes> changed;
                // port 8304: PSP_TOOL_GEO_LOG=<file>: what each build says (models kept PS2 and why), appended to that
                // file with the option's name in front (a check aid; off when not set)
                Log quiet = [name](const std::string &s) {
                    const char *lf = std::getenv("PSP_TOOL_GEO_LOG");
                    if (!lf || !*lf)
                        return;
                    if (FILE *f = std::fopen(lf, "ab"))
                    {
                        std::fprintf(f, "[%s] %s\n", name.c_str(), s.c_str());
                        std::fclose(f);
                    }
                };

                if (opts[0].first == "sound")
                    changed = sound_build(g2, opts[0].second == 2 ? gp.get() : nullptr, quiet);
                else
                {
                    if (!looks_like_sho(*gp))
                        raise(Exc::Value, psp + " doesn't look like Silent Hill: Origins (no SH.ARC with its files)");
                    gm::TEMPLATES.clear();
                    uint32_t c = 0;
                    for (auto &o : opts)
                        c |= opt_content(o);
                    GameMembers a(g2), b(*gp);
                    changed = port_game(a, b, quiet, c);
                }
                if (changed.empty())
                {
                    write_file(empty, "");
                    what = "nothing";
                }
                else
                {
                    write_work(wf, changed);
                    what = "built";
                }
            }
            if (is_file(wf))
                views[opts] = work_view(wf);
            say_(fmt("[v2] %s: %s (%.0f s) [%d/%d]", name.c_str(), what, since(t1), (int)k, (int)todo.size()));
        }
        V2Builder b(g2, views, say_);
        b.build(out, ZLIB ? 2 : 1, 19, threads());
    }
    catch (std::exception &e)
    {
        say_(fmt("[v2] SH_psp_v2.pak not built: %s", e.what()));
        return 1;
    }
    write_file(st_path, want);
    fs::remove_all(P(work), ec); // the option builds aren't needed any more
    say_(fmt("[v2] done in %.0f min", since(t) / 60));
    return 0;
}

// ---------------------------------------------------------------------------------------------- light / room light
int light_auto(bool force, const std::string &psp_override)
{
    migrate();
    std::string ps2 = find_ps2();
    if (ps2.empty())
    {
        say_("[light] no PS2 disc found: psp_lighting.txt not built");
        return 1;
    }
    std::string psp = psp_override.empty() ? find_psp() : psp_override;
    std::string out = J(psp_dir(ps2), "psp_lighting.txt");
    std::error_code ec;
    fs::create_directories(P(psp_dir(ps2)), ec);
    if (psp.empty())
    {
        say_("[light] no PSP copy found: LIGHTING / EFFECTS stay PS2 only");
        return 0;
    }
    std::string st_path = out + ".stamp";
    std::string want = source_stamp(TOOL_LIGHT, {{"ps2", ps2}, {"psp", psp}});
    if (!force && stamp_is(st_path, want) && is_file(out))
        return 0;
    say_(fmt("[light] building %s from %s + %s", out.c_str(), ps2.c_str(), psp.c_str()));
    Game a(ps2), b(psp);
    write_file(out, light_build(a, b, say_));
    write_file(st_path, want);
    return 0;
}

int roomlight_auto(bool force, const std::string &psp_override)
{
    migrate();
    std::string ps2 = find_ps2();
    if (ps2.empty())
    {
        say_("[room light] no PS2 disc found: psp_room_light.bin not built");
        return 1;
    }
    std::string psp = psp_override.empty() ? find_psp() : psp_override;
    std::string out = J(psp_dir(ps2), "psp_room_light.bin");
    std::error_code ec;
    fs::create_directories(P(psp_dir(ps2)), ec);
    if (psp.empty())
    {
        say_("[room light] no PSP copy found: FLASHLIGHT = PSP keeps the PS2's room light");
        return 0;
    }
    std::string st_path = out + ".stamp";
    std::string want = source_stamp(TOOL_ROOM, {{"psp", psp}});
    if (!force && stamp_is(st_path, want) && is_file(out))
        return 0;
    say_(fmt("[room light] building %s from %s", out.c_str(), psp.c_str()));
    Game b(psp);
    write_file(out, room_light_build(b, nullptr, say_));
    write_file(st_path, want);
    return 0;
}

// ---------------------------------------------------------------------------------------------- movies
int movies_auto(bool force, const std::string &psp_override)
{
    migrate();
    std::string ps2 = find_ps2();
    if (ps2.empty())
    {
        say_("[movies] no PS2 disc found (build\\pc\\gamedata, or iso= in sho_pc.ini): PSP CUTSCENES not made");
        return 0;
    }
    std::string psp = psp_override.empty() ? find_psp() : psp_override;
    if (psp.empty())
    {
        say_("[movies] no PSP copy found: PSP CUTSCENES stays greyed out");
        return 0;
    }
    std::string out_dir = J(psp_dir(ps2), "movies"), st_path = J(out_dir, "movies.stamp");
    std::string want;
    try
    {
        want = source_stamp(TOOL_MOVIES, {{"psp", psp}});
    }
    catch (std::exception &e)
    {
        say_(fmt("[movies] %s", e.what()));
        return 0;
    }
    bool all = true;
    for (auto &n : movie_names())
        all = all && is_file(J(out_dir, n));
    if (!force && stamp_is(st_path, want) && all)
        return 0;
    if (!movies_available())
    {
        say_("[movies] this psp_tool was built without FFmpeg: PSP CUTSCENES not made");
        return 0;
    }
    say_("[movies] making the PSP's ending pictures as PS2 movies (under a minute, again only when the PSP copy changes)");
    try
    {
        std::error_code ec;
        fs::create_directories(P(out_dir), ec);
        movies_make(psp, out_dir, say_);
        write_file(st_path, want);
    }
    catch (std::exception &e)
    {
        say_(fmt("[movies] not made: %s", e.what()));
        for (auto &n : movie_names()) // never half a set
            rm_file(J(out_dir, n));
        return 1;
    }
    return 0;
}

// ---------------------------------------------------------------------------------------------- psp_import
int check_or_quick(bool quick)
{
    migrate();
    int r = v2_auto(false, "", true);
    if (r == 3 && quick)
    {
        say_(fmt("[import] building the PSP data file (once, or after a tools update; %s)",
                 !find_psp().empty() ? "a few minutes" : "the PS2 bug fixes only: no PSP copy imported"));
        v2_auto(false, "", false);
    }
    return quick ? 0 : r;
}

int find_cmd(const std::string &arg)
{
    migrate();
    std::string ps2 = find_ps2();
    say_(fmt("[import] PS2 disc: %s", ps2.empty() ? "none found (build\\pc\\gamedata, or iso= in sho_pc.ini)" : ps2.c_str()));
    std::string psp;
    if (!arg.empty())
    {
        psp = abspath(arg);
        std::string kind = disc_kind(psp);
        if (kind != "psp")
        {
            say_(fmt("%s is %s, not the PSP version (an .iso with PSP_GAME, or its folder)", psp.c_str(),
                     kind == "ps2" ? "the PS2 disc" : "not a game disc"));
            return 2;
        }
    }
    else
    {
        psp = find_psp();
        if (psp.empty())
        {
            say_("[import] no PSP copy found (psp_iso= in sho_pc.ini, or a PSP .iso in build\\pc\\gamedata)");
            return 4;
        }
    }
    set_ini("psp_iso", psp);
    say_(fmt("[import] PSP copy: %s (saved as psp_iso= in sho_pc.ini)", psp.c_str()));
    return ps2.empty() ? 1 : 0;
}

// ---------------------------------------------------------------------------------------------- step lines
std::string fmt_time(double s)
{
    int n = (int)s;
    return n >= 60 ? fmt("%dm %02ds", n / 60, n % 60) : fmt("%ds", n);
}

bool is_tty()
{
#if defined(_WIN32)
    return _isatty(_fileno(stdout)) != 0;
#else
    return isatty(1) != 0;
#endif
}

// one step as tools\run_step.py shows it: "[2/5] name   1m 05s", then "... done   1m 30s"
int run_step(const std::string &log_path, const std::string &step, const std::string &name, const std::function<int()> &f)
{
    FILE *lf = nullptr;
#if defined(_WIN32)
    lf = _wfopen(P(log_path).wstring().c_str(), L"ab");
#else
    lf = std::fopen(log_path.c_str(), "ab");
#endif
    long start = lf ? std::ftell(lf) : 0;
    if (lf)
        std::fprintf(lf, "\n=== [%s] %s\n", step.c_str(), name.c_str());
    G_OUT.log = lf;
    bool tty = is_tty();
    auto t0 = std::chrono::steady_clock::now();
    std::atomic<bool> done{false};
    std::mutex sm;
    size_t shown = 0;
    auto text = [&] { return "[" + step + "] " + name + "   " + fmt_time(since(t0)); };
    auto show = [&](const std::string &s, bool nl) {
        std::lock_guard<std::mutex> lk(sm);
        std::string t = tty ? s.substr(0, 79) : s;
        if (tty)
        {
            std::string pad = t.size() < shown ? std::string(shown - t.size(), ' ') : "";
            std::printf("\r%s%s", t.c_str(), pad.c_str());
            shown = t.size();
        }
        else
            std::printf("%s", t.c_str());
        if (nl)
            std::printf("\n");
        std::fflush(stdout);
    };
    show(text(), !tty);
    std::thread tick([&] {
        while (!done)
        {
            for (int i = 0; i < 10 && !done; i++)
                std::this_thread::sleep_for(std::chrono::milliseconds(100));
            if (!done && tty)
                show(text(), false);
        }
    });
    int rc;
    try
    {
        rc = f();
    }
    catch (std::exception &e)
    {
        G_OUT.line(fmt("error: %s", e.what()));
        rc = 1;
    }
    done = true;
    tick.join();
    if (lf)
        std::fprintf(lf, "=== [%s] exit code %d\n", step.c_str(), rc);
    G_OUT.log = nullptr;
    show("[" + step + "] " + name + "   " + (rc == 0 ? "done" : "FAILED") + "   " + fmt_time(since(t0)), true);
    if (lf)
        std::fclose(lf);
    if (rc)
    {
        bool ok;
        std::string all = read_text(log_path, ok).substr((size_t)std::max(0L, start));
        std::vector<std::string> ls;
        size_t s = 0;
        while (s < all.size())
        {
            size_t e = all.find('\n', s);
            ls.push_back(all.substr(s, e == std::string::npos ? std::string::npos : e - s + 1));
            if (e == std::string::npos)
                break;
            s = e + 1;
        }
        std::printf("---- last lines of %s ----\n", log_path.c_str());
        for (size_t i = ls.size() > 40 ? ls.size() - 40 : 0; i < ls.size(); i++)
            std::printf("%s", ls[i].c_str());
        std::fflush(stdout);
    }
    return rc;
}

std::string exe_dir(const char *argv0)
{
#if defined(_WIN32)
    wchar_t buf[32768];
    DWORD n = GetModuleFileNameW(nullptr, buf, 32768);
    if (n && n < 32768)
        return S(fs::path(std::wstring(buf, n)).parent_path());
#else
    std::error_code ec;
    fs::path p = fs::read_symlink("/proc/self/exe", ec);
    if (!ec)
        return S(p.parent_path());
#endif
    return S(fs::absolute(P(argv0 ? argv0 : ".")).parent_path());
}

// port 7920: psp_tool in build\pc\tools: the game folder is the parent when this folder is named tools and the
// parent has the game (sho.exe / sho), its sho_pc.ini or gamedata; else this folder, as before
std::string pc_of(const std::string &exe)
{
    const fs::path d = P(exe);
    std::string name = S(d.filename());
    for (char &ch : name)
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    if (name != "tools")
        return exe;
    const fs::path up = d.parent_path();
    std::error_code ec;
    if (fs::is_regular_file(up / "sho.exe", ec) || fs::is_regular_file(up / "sho", ec) ||
        fs::is_regular_file(up / "sho_pc.ini", ec) || fs::is_directory(up / "gamedata", ec))
        return S(up);
    return exe;
}
} // namespace

int icons_import(const std::string &pc, const std::string &iso); // port 7401 (icons.cpp)
int icons_apply(const std::string &pc);

int main(int argc, char **argv)
{
    std::vector<std::string> args;
#if defined(_WIN32)
    SetConsoleOutputCP(CP_UTF8);
    {
        int n = 0;
        LPWSTR *w = CommandLineToArgvW(GetCommandLineW(), &n);
        for (int i = 1; i < n; i++)
            args.push_back(S(fs::path(w[i])));
        LocalFree(w);
    }
#else
    for (int i = 1; i < argc; i++)
        args.push_back(argv[i]);
#endif
    (void)argc;
    PC = pc_of(exe_dir(argv[0])); // port 7920: build\pc\tools -> build\pc
    bool force = false, check = false, quick = false, find = false, importIcons = false, applyIcons = false;
    bool audit = false; // port 11600
    std::string steps_log, cmd;
    std::vector<std::string> rest;
    for (size_t i = 0; i < args.size(); i++)
    {
        const std::string &a = args[i];
        if (a == "--force")
            force = true;
        else if (a == "--check")
            check = true;
        else if (a == "--quick")
            quick = true;
        else if (a == "--find")
            find = true;
        else if (a == "--import-icons") // port 7401: sho.exe / launcher.exe icons from the PS2 disc (the launcher's Import Icons)
            importIcons = true;
        else if (a == "--apply-icons")  // port 7401; port 7404: does nothing now (no exe is edited)
            applyIcons = true;
        else if (a == "--audit") // port 11600: what PSP mode still gets from the PS2 disc (logs\\psp_audit.txt)
            audit = true;
        else if (a == "--zlib")
            ZLIB = true;
        else if (a == "--jobs" && i + 1 < args.size())
            JOBS = std::atoi(args[++i].c_str());
        else if (a == "--pc" && i + 1 < args.size())
            PC = abspath(args[++i]);
        else if (a == "--steps" && i + 1 < args.size())
            steps_log = args[++i];
        else if (a == "--help" || a == "-h")
        {
            std::printf("psp_tool (sho-origins-native port 3500): the PSP files from a PSP copy, no Python needed.\n"
                        "  psp_tool [<psp .iso|folder>] [--force]     import everything\n"
                        "  psp_tool --find [<psp .iso|folder>]        find (and save) the PSP copy\n"
                        "  psp_tool --check | --quick                 what play.bat and the launcher's Play run\n"
                        "  psp_tool --import-icons                    window/shortcut icons from the PS2 disc into icons\\ (ports 7401, 7404)\n"
                        "  psp_tool --audit                           every asset PSP mode still gets from the PS2 disc -> logs\\psp_audit.txt (port 11600)\n"
                        "  psp_tool v2|light|movies|roomlight [<psp>] [--force] [--check]   one part\n"
                        "  --steps LOG  step lines on screen, the rest in LOG;  --zlib;  --jobs N;  --pc <build\\pc>\n");
            return 0;
        }
        else if (cmd.empty() && (a == "v2" || a == "light" || a == "movies" || a == "roomlight"))
            cmd = a;
        else
            rest.push_back(a);
    }
    ROOT = S(P(PC).parent_path().parent_path());
    std::string psp = rest.empty() ? "" : rest[0];
    try
    {
        if (importIcons)
            return icons_import(PC, find_ps2());
        if (applyIcons)
            return icons_apply(PC);
        if (audit) // port 11600
        {
            const std::string ps2 = find_ps2(), pspc = psp.empty() ? find_psp() : abspath(psp);
            if (ps2.empty() || pspc.empty())
            {
                say_("[audit] needs the PS2 disc and the imported PSP copy (port 11600)");
                return 1;
            }
            return audit11600(ps2, pspc, J(psp_dir(ps2), "SH_psp_v2.pak"), ini_path(), J(J(PC, "logs"), "psp_audit.txt"), say_);
        }
        if (cmd == "v2")
            return v2_auto(force, psp, check);
        if (cmd == "light")
            return light_auto(force, psp);
        if (cmd == "roomlight")
            return roomlight_auto(force, psp);
        if (cmd == "movies")
            return movies_auto(force, psp);
        if (check || quick)
            return check_or_quick(quick);
        if (find)
            return find_cmd(psp);
        if (rest.size() > 1)
        {
            std::printf("usage: psp_tool [<psp .iso|folder>] [--force] (psp_tool --help)\n");
            return 2;
        }
        if (!psp.empty())
        {
            psp = abspath(psp);
            std::string kind = disc_kind(psp);
            if (kind != "psp")
            {
                say_(fmt("%s is %s, not the PSP version (an .iso with PSP_GAME, or its folder)", psp.c_str(),
                         kind == "ps2" ? "the PS2 disc" : "not a game disc"));
                return 2;
            }
            set_ini("psp_iso", psp);
            say_(fmt("[import] PSP copy: %s (saved as psp_iso= in sho_pc.ini)", psp.c_str()));
        }
        struct Part
        {
            const char *step, *name;
            std::function<int()> f;
        };
        std::vector<Part> parts = {
            {"2/5", "PSP sound, rooms, models and textures, every option (psp\\SH_psp_v2.pak)", [&] { return v2_auto(force, psp, false); }},
            {"3/5", "PSP lighting and effects (psp\\psp_lighting.txt)", [&] { return light_auto(force, psp); }},
            {"4/5", "PSP cutscenes (psp\\movies\\STAT*.PSS)", [&] { return movies_auto(force, psp); }},
            {"5/5", "PSP room light for FLASHLIGHT = PSP (psp\\psp_room_light.bin)", [&] { return roomlight_auto(force, psp); }}};
        int rc = 0;
        for (auto &p : parts)
        {
            int r;
            if (!steps_log.empty())
            {
                r = run_step(steps_log, p.step, p.name, p.f);
                if (r)
                    return 1; // import_psp.bat stops at a failed step
            }
            else
            {
                say_(fmt("[import] %s", p.name));
                try
                {
                    r = p.f();
                }
                catch (std::exception &e)
                {
                    say_(fmt("error: %s", e.what()));
                    r = 1;
                }
                if (r)
                {
                    say_(fmt("[import] %s ended with %d", p.name, r));
                    rc = 1;
                }
            }
        }
        if (steps_log.empty())
            say_(rc == 0 ? "[import] done" : "[import] done, with errors (above)");
        return rc;
    }
    catch (std::exception &e)
    {
        say_(fmt("error: %s", e.what()));
        return 1;
    }
}
