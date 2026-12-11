// sho patch 0128: names next to game (EE) addresses in the log. sho_names_us.csv (tools/recomp/map_pal_names.py:
// our own names from symbol_addrs*.txt plus PAL names mapped onto US addresses) is read once at start; the
// [EE trace], [profile], [hang] and [crash] lines then print "name+0x10" after a game address. Looked for in
// PS2X_NAMES (a file), next to the exe, and in ..\..\tools\recomp\ from it (build\pc\sho.exe in the project
// folder). Without the file the lines stay as they were.
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <mutex>
#include <sstream>
#include <string>
#include <vector>

#if defined(_WIN32)
extern "C" __declspec(dllimport) unsigned long __stdcall GetModuleFileNameA(void *module, char *name, unsigned long size);
#elif defined(__linux__)
#include <unistd.h>
#endif

namespace
{
    struct GuestName
    {
        uint32_t start = 0, size = 0;
        std::string name;
    };

    std::vector<GuestName> g_guestNames; // sorted by start; not changed after loading
    std::once_flag g_guestNamesOnce;

    std::string exeDir()
    {
        char buf[4096] = {};
#if defined(_WIN32)
        const unsigned long n = GetModuleFileNameA(nullptr, buf, sizeof buf);
        std::string p(buf, n < sizeof buf ? n : 0);
#elif defined(__linux__)
        const ssize_t n = readlink("/proc/self/exe", buf, sizeof buf - 1);
        std::string p(buf, n > 0 ? static_cast<size_t>(n) : 0);
#else
        std::string p;
#endif
        const size_t slash = p.find_last_of("/\\");
        return slash == std::string::npos ? std::string() : p.substr(0, slash + 1);
    }

    void loadGuestNames()
    {
        std::vector<std::string> paths;
        if (const char *e = std::getenv("PS2X_NAMES"); e && *e)
            paths.emplace_back(e);
        const std::string dir = exeDir();
        paths.push_back(dir + "sho_names_us.csv");
        paths.push_back(dir + "../../tools/recomp/sho_names_us.csv");
        for (const std::string &path : paths)
        {
            std::ifstream in(path);
            if (!in)
                continue;
            // name,us_addr,pal_addr,size,confidence,pal_name
            std::string line;
            std::vector<GuestName> names;
            while (std::getline(in, line))
            {
                if (line.empty() || line[0] == '#' || line.compare(0, 5, "name,") == 0)
                    continue;
                if (!line.empty() && line.back() == '\r')
                    line.pop_back();
                std::vector<std::string> f;
                std::stringstream ss(line);
                for (std::string item; std::getline(ss, item, ',');)
                    f.push_back(item);
                if (f.size() < 5 || f[0].empty())
                    continue;
                const std::string &conf = f[4];
                const bool medium = conf == "medium";
                if (!(medium || conf == "high" || conf == "ours" || conf == "ours-same" || conf == "ours-differs"))
                    continue; // low / conflict: not trusted
                GuestName g;
                g.start = static_cast<uint32_t>(std::strtoul(f[1].c_str(), nullptr, 16));
                g.size = static_cast<uint32_t>(std::strtoul(f[3].c_str(), nullptr, 10));
                g.name = medium ? f[0] + "?" : f[0];
                if (g.size)
                    names.push_back(std::move(g));
            }
            std::sort(names.begin(), names.end(), [](const GuestName &a, const GuestName &b) { return a.start < b.start; });
            std::fprintf(stderr, "[names] %zu game function names from %s\n", names.size(), path.c_str());
            g_guestNames = std::move(names);
            return;
        }
        std::fprintf(stderr, "[names] no sho_names_us.csv found: game addresses are printed without names\n");
    }
}

// Reads the file (once; later calls do nothing). Called at start; the lookups below also load it on first use.
void ps2xLoadGuestNames()
{
    std::call_once(g_guestNamesOnce, loadGuestNames);
}

// The function addr is in and the offset into it; nullptr if none is known. Doesn't load or allocate (for the
// crash reporter): before ps2xLoadGuestNames it finds nothing.
const char *ps2xGuestNameFor(uint32_t addr, uint32_t *offset)
{
    auto it = std::upper_bound(g_guestNames.begin(), g_guestNames.end(), addr,
                               [](uint32_t a, const GuestName &g) { return a < g.start; });
    if (it == g_guestNames.begin())
        return nullptr;
    --it;
    if (addr - it->start >= it->size)
        return nullptr;
    if (offset)
        *offset = addr - it->start;
    return it->name.c_str();
}

// " (name+0x10)" / " (name)" for the log, or "" when addr isn't in a named function.
std::string ps2xGuestNameText(uint32_t addr)
{
    ps2xLoadGuestNames();
    uint32_t off = 0;
    const char *name = ps2xGuestNameFor(addr, &off);
    if (!name)
        return std::string();
    char buf[32];
    std::snprintf(buf, sizeof buf, off ? "+0x%x)" : ")", off);
    return std::string(" (") + name + buf;
}
