// sho patch 0130: automatic runs for regression sweeps (tools/recomp/sweep.py runs every tools/recomp/sweeps/*.txt).
//   PS2X_PAD_SCRIPT=<file>  the pad is driven by a script instead of the keyboard/gamepad (timed in vsyncs, so
//                           the same however fast the PC is); see tools/recomp/sweeps/README.txt for the commands
//   PS2X_RUN_SECONDS=<n>    the game stops after n seconds the way closing the window does
//   PS2X_SWEEP_OUT=<file>   where the run's result goes (default logs/sweep_run.txt): key=value lines
// With either of the first two set, the result is written when the game stops: seconds and vsyncs run, vsyncs per
// second (average, and the lowest over 2 s windows after the first), the longest gap between two vsyncs, VU1 ms per
// vsync (average, highest window), [hang] reports, the room the player is in and the rooms seen (read from game RAM
// every 5 s; a heuristic, see roomNow()), the last script line reached and why it stopped. Without them nothing
// here runs.
#include <algorithm>
#include "runtime/ps2_memory_constants.h" // port 9713: ps2xRamOff9711 / g_ps2xRamBytes9711
#include "ps2x_debug_tools.h" // port 6404: debug / test switches need debug\sho_debug.dll
#include <atomic>
#include <cctype>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <map>
#include <mutex>
#include <sstream>
#include <string>
#include <vector>

namespace ps2_stubs
{
    void setPadOverrideState(uint16_t buttons, uint8_t lx, uint8_t ly, uint8_t rx, uint8_t ry); // Kernel/Stubs/Pad.cpp
}
extern void (*g_ps2xSweepVSync)(uint64_t tick);                    // (ps2_vif1_interpreter.cpp)
extern void (*g_ps2xSweepPerf)(double vsyncsPerSecond, double vu1Ms); // (ps2_vif1_interpreter.cpp)
std::atomic<int> g_ps2xSweepHangs{0};                              // [hang] reports (ps2_runtime.cpp)

namespace
{
    // the pad's button bits (active low, as scePadRead returns them)
    const std::map<std::string, uint16_t> kButtons = {
        {"SELECT", 0x0001}, {"L3", 0x0002}, {"R3", 0x0004}, {"START", 0x0008}, {"UP", 0x0010}, {"RIGHT", 0x0020},
        {"DOWN", 0x0040}, {"LEFT", 0x0080}, {"L2", 0x0100}, {"R2", 0x0200}, {"L1", 0x0400}, {"R1", 0x0800},
        {"TRIANGLE", 0x1000}, {"CIRCLE", 0x2000}, {"CROSS", 0x4000}, {"SQUARE", 0x8000},
        {"X", 0x4000}, {"O", 0x2000}};

    struct Step
    {
        uint64_t vsyncs = 0;   // how long
        uint16_t buttons = 0;  // held (1 = pressed)
        uint8_t lx = 0x80, ly = 0x80, rx = 0x80, ry = 0x80;
        std::string log;       // printed when the step starts
        bool exit = false;
        int line = 0;
    };

    struct Sweep
    {
        bool on = false;
        std::string script, out;
        std::vector<Step> steps;
        double runSeconds = 0.0;
        // EE thread (vsyncs)
        size_t step = 0;
        uint64_t firstTick = 0, stepEnd = 0, lastTick = 0, vsyncs = 0;
        bool started = false, scriptDone = false;
        std::chrono::steady_clock::time_point lastVsync;
        double worstGapMs = 0.0;
        uint64_t worstGapAt = 0;
        int lastLine = 0;
        std::atomic<bool> exitRequested{false};
        // [perf] windows
        double minRate = 1e9, vu1Sum = 0.0, vu1Max = 0.0;
        int windows = 0;
        // render thread
        std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now(), lastRoomScan{};
        const uint8_t *rdram = nullptr;
        std::string room;
        std::vector<std::string> rooms;
        bool finished = false;
        std::mutex mutex;
    };
    Sweep &sweep()
    {
        static Sweep *s = new Sweep();
        return *s;
    }

    uint64_t parseDuration(const std::string &t, bool &ok)
    {
        // 5s, 2.5s, 30f (vsyncs), 500ms; a bare number is seconds
        char *end = nullptr;
        const double v = std::strtod(t.c_str(), &end);
        ok = end != t.c_str() && v >= 0.0;
        const std::string unit = end ? std::string(end) : std::string();
        if (unit == "f")
            return static_cast<uint64_t>(v);
        if (unit == "ms")
            return static_cast<uint64_t>(v * 59.94 / 1000.0 + 0.5);
        ok = ok && (unit.empty() || unit == "s");
        return static_cast<uint64_t>(v * 59.94 + 0.5);
    }

    uint8_t stickByte(const std::string &t)
    {
        const double v = std::clamp(std::strtod(t.c_str(), nullptr), -1.0, 1.0);
        return static_cast<uint8_t>(std::lround(127.5 + v * 127.5));
    }

    // appends path's steps; "include <file>" (relative to the script's folder) reads another one in its place
    bool parseFile(const std::string &path, std::vector<Step> &steps, int depth)
    {
        std::ifstream in(path);
        if (!in || depth > 8)
        {
            std::fprintf(stderr, "[sweep] pad script %s can't be read\n", path.c_str());
            return false;
        }
        const size_t slash = path.find_last_of("/\\");
        const std::string dir = slash == std::string::npos ? std::string() : path.substr(0, slash + 1);
        std::vector<std::pair<size_t, int>> repeats; // (first step of the block, count)
        std::string line;
        int lineNo = 0;
        while (std::getline(in, line))
        {
            ++lineNo;
            const size_t hash = line.find('#');
            if (hash != std::string::npos)
                line.erase(hash);
            std::istringstream ss(line);
            std::vector<std::string> w;
            for (std::string t; ss >> t;)
                w.push_back(t);
            if (w.empty())
                continue;
            std::string cmd = w[0];
            for (char &c : cmd)
                c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
            auto bad = [&](const char *why)
            {
                std::fprintf(stderr, "[sweep] %s line %d: %s\n", path.c_str(), lineNo, why);
                return false;
            };
            auto buttonsOf = [&](size_t from, size_t to, uint16_t &mask) -> bool
            {
                mask = 0;
                for (size_t i = from; i < to; ++i)
                {
                    std::string b = w[i];
                    for (char &c : b)
                        c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
                    auto it = kButtons.find(b);
                    if (it == kButtons.end())
                        return false;
                    mask |= it->second;
                }
                return mask != 0;
            };
            Step st;
            st.line = lineNo;
            bool ok = true;
            if (cmd == "wait")
            {
                if (w.size() != 2 || (st.vsyncs = parseDuration(w[1], ok), !ok))
                    return bad("wait <time>");
                steps.push_back(st);
            }
            else if (cmd == "press")
            {
                // press BUTTON... [xN]: down 6 vsyncs, up 6 vsyncs, N times
                size_t end = w.size();
                int times = 1;
                if (end > 2 && (w[end - 1][0] == 'x' || w[end - 1][0] == 'X') && std::isdigit(static_cast<unsigned char>(w[end - 1][1])))
                    times = std::max(1, std::atoi(w[--end].c_str() + 1));
                uint16_t mask = 0;
                if (end < 2 || !buttonsOf(1, end, mask))
                    return bad("press <button>... [xN]");
                for (int i = 0; i < times; ++i)
                {
                    Step down = st, up = st;
                    down.buttons = mask;
                    down.vsyncs = 6;
                    up.vsyncs = 6;
                    steps.push_back(down);
                    steps.push_back(up);
                }
            }
            else if (cmd == "hold")
            {
                uint16_t mask = 0;
                if (w.size() < 3 || !buttonsOf(1, w.size() - 1, mask) || (st.vsyncs = parseDuration(w.back(), ok), !ok))
                    return bad("hold <button>... <time>");
                st.buttons = mask;
                steps.push_back(st);
            }
            else if (cmd == "stick" || cmd == "rstick")
            {
                // stick X Y <time> [button...]: X/Y from -1 to 1 (up is -1), buttons held as well
                if (w.size() < 4 || (st.vsyncs = parseDuration(w[3], ok), !ok))
                    return bad("stick <x> <y> <time> [button...]");
                if (cmd == "stick")
                    st.lx = stickByte(w[1]), st.ly = stickByte(w[2]);
                else
                    st.rx = stickByte(w[1]), st.ry = stickByte(w[2]);
                uint16_t mask = 0;
                if (w.size() > 4 && !buttonsOf(4, w.size(), mask))
                    return bad("stick: unknown button");
                st.buttons = mask;
                steps.push_back(st);
            }
            else if (cmd == "log")
            {
                const size_t from = line.find_first_not_of(" \t", line.find(w[0]) + w[0].size());
                st.log = from == std::string::npos ? std::string("(log)") : line.substr(from);
                steps.push_back(st);
            }
            else if (cmd == "include")
            {
                if (w.size() != 2)
                    return bad("include <file>");
                if (!parseFile(dir + w[1], steps, depth + 1))
                    return false;
            }
            else if (cmd == "exit")
            {
                st.exit = true;
                steps.push_back(st);
            }
            else if (cmd == "repeat")
            {
                if (w.size() != 2 || std::atoi(w[1].c_str()) < 1)
                    return bad("repeat <count>");
                repeats.emplace_back(steps.size(), std::atoi(w[1].c_str()));
            }
            else if (cmd == "end")
            {
                if (repeats.empty())
                    return bad("end without repeat");
                const auto [first, count] = repeats.back();
                repeats.pop_back();
                const std::vector<Step> block(steps.begin() + static_cast<long>(first), steps.end());
                for (int i = 1; i < count; ++i)
                    steps.insert(steps.end(), block.begin(), block.end());
            }
            else
                return bad("unknown command (wait, press, hold, stick, rstick, log, repeat/end, include, exit)");
        }
        if (!repeats.empty())
            std::fprintf(stderr, "[sweep] %s: repeat without end (taken as ending at the end)\n", path.c_str());
        return true;
    }

    bool parseScript(Sweep &s, const std::string &path)
    {
        std::vector<Step> steps;
        if (!parseFile(path, steps, 0))
            return false;
        s.steps = std::move(steps);
        return true;
    }

    void applyStep(const Step &st)
    {
        ps2_stubs::setPadOverrideState(static_cast<uint16_t>(~st.buttons), st.lx, st.ly, st.rx, st.ry);
    }

    // EE thread, every vsync (ps2xCaptureOnVSync)
    void onVSync(uint64_t tick)
    {
        Sweep &s = sweep();
        const auto now = std::chrono::steady_clock::now();
        if (!s.started)
        {
            s.started = true;
            s.firstTick = tick;
            s.stepEnd = tick;
            s.lastVsync = now;
            s.step = 0;
            if (!s.steps.empty())
                ps2_stubs::setPadOverrideState(0xFFFFu, 0x80, 0x80, 0x80, 0x80);
        }
        else
        {
            const double gap = std::chrono::duration<double, std::milli>(now - s.lastVsync).count();
            if (gap > s.worstGapMs && tick - s.firstTick > 120u) // not the first 2 s (start-up)
            {
                s.worstGapMs = gap;
                s.worstGapAt = tick - s.firstTick;
            }
            s.lastVsync = now;
        }
        s.vsyncs = tick - s.firstTick;
        s.lastTick = tick;
        if (s.steps.empty() || s.scriptDone)
            return;
        while (tick >= s.stepEnd)
        {
            if (s.step >= s.steps.size())
            {
                s.scriptDone = true;
                ps2_stubs::setPadOverrideState(0xFFFFu, 0x80, 0x80, 0x80, 0x80); // all released from here on
                std::fprintf(stderr, "[sweep] pad script finished at %.1f s\n", static_cast<double>(s.vsyncs) / 59.94);
                return;
            }
            const Step &st = s.steps[s.step++];
            s.lastLine = st.line;
            if (!st.log.empty())
                std::fprintf(stderr, "[sweep] %.1f s: %s\n", static_cast<double>(s.vsyncs) / 59.94, st.log.c_str());
            if (st.exit)
            {
                s.exitRequested = true;
                s.scriptDone = true;
                return;
            }
            applyStep(st);
            s.stepEnd = tick + st.vsyncs;
        }
    }

    void onPerf(double rate, double vu1)
    {
        Sweep &s = sweep();
        std::lock_guard<std::mutex> lock(s.mutex);
        if (++s.windows > 1) // the first window is start-up
            s.minRate = std::min(s.minRate, rate);
        s.vu1Sum += vu1;
        s.vu1Max = std::max(s.vu1Max, vu1);
    }

    std::string nameAt(const uint8_t *ram, uint32_t p)
    {
        if (p < 0x100000u || p >= g_ps2xRamBytes9711 - 64u)
            return std::string();
        std::string n;
        for (uint32_t i = 0; i < 48u; ++i)
        {
            const char c = static_cast<char>(ram[p + i]);
            if (!c)
                break;
            if (!(std::isalnum(static_cast<unsigned char>(c)) || c == '_'))
                return std::string();
            n.push_back(c);
        }
        // XX_..., two capital letters (HO_, TO_, DH_, SA_ ...)
        if (n.size() < 4 || !std::isupper(static_cast<unsigned char>(n[0])) || !std::isupper(static_cast<unsigned char>(n[1])) || n[2] != '_')
            return std::string();
        return n;
    }

    // The room the player is in, from game RAM. Heuristic (found in the 17 F9 captures, not from the game's code):
    // the game keeps small objects for the rooms next to the current one whose word at +0xC is 0x6BF738 (an address
    // in .bss) and whose +0x10 / +0x14 point to two room names, (neighbour, current) -- e.g. (DH_1_Hallway,
    // DH_2_Shrine) and (DH_1_Room, DH_2_Shrine). The name most of them share second is the current room. Only
    // 0x338000-0x740000 (.data to .bss, where all of them were) is searched, from the render thread every 5 s.
    std::string roomNow(const uint8_t *ram)
    {
        if (!ram)
            return std::string();
        std::map<std::string, int> votes;
        for (uint32_t a = 0x338000u; a + 0x18u < 0x740000u; a += 4u)
        {
            uint32_t w;
            std::memcpy(&w, ram + a + 0xCu, 4);
            if (w != 0x6BF738u)
                continue;
            uint32_t p1, p2;
            std::memcpy(&p1, ram + a + 0x10u, 4);
            std::memcpy(&p2, ram + a + 0x14u, 4);
            if (nameAt(ram, p1).empty())
                continue;
            const std::string cur = nameAt(ram, p2);
            if (!cur.empty())
                ++votes[cur];
        }
        std::string best;
        int n = 0;
        for (auto &kv : votes)
            if (kv.second > n)
                best = kv.first, n = kv.second;
        return best;
    }

    void writeResult(Sweep &s, const char *reason)
    {
        const double secs = std::chrono::duration<double>(std::chrono::steady_clock::now() - s.start).count();
        std::string rooms;
        for (const std::string &r : s.rooms)
            rooms += (rooms.empty() ? "" : "|") + r;
        char buf[2048];
        std::lock_guard<std::mutex> lock(s.mutex);
        const double avgRate = secs > 0.0 ? static_cast<double>(s.vsyncs) / secs : 0.0;
        std::snprintf(buf, sizeof buf,
                      "script=%s\nexit=%s\nseconds=%.1f\nvsyncs=%llu\nvsyncs_per_s_avg=%.1f\nvsyncs_per_s_min=%.1f\nworst_vsync_gap_ms=%.1f\n"
                      "worst_vsync_gap_at_s=%.1f\nvu1_ms_avg=%.2f\nvu1_ms_max=%.2f\nhangs=%d\nroom=%s\nrooms=%s\nscript_line=%d\n",
                      s.script.c_str(), reason, secs, static_cast<unsigned long long>(s.vsyncs), avgRate, s.windows > 1 ? s.minRate : avgRate,
                      s.worstGapMs, static_cast<double>(s.worstGapAt) / 59.94, s.windows ? s.vu1Sum / s.windows : 0.0, s.vu1Max,
                      g_ps2xSweepHangs.load(), s.room.c_str(), rooms.c_str(), s.lastLine);
        if (std::FILE *f = std::fopen(s.out.c_str(), "w"))
        {
            std::fputs(buf, f);
            std::fclose(f);
        }
        std::string one = buf;
        std::replace(one.begin(), one.end(), '\n', ' ');
        std::fprintf(stderr, "[sweep] result: %s\n", one.c_str());
        std::fflush(stderr);
    }
}

// at start (PS2Runtime::run): reads the settings; false = sweeps off (nothing else here does anything)
bool ps2xSweepInit(const uint8_t *rdram, const std::string &logsDir)
{
    Sweep &s = sweep();
    const char *script = ps2xDebugEnv("PS2X_PAD_SCRIPT");
    const char *secs = ps2xDebugEnv("PS2X_RUN_SECONDS");
    if (!(script && *script) && !(secs && *secs))
        return false;
    s.on = true;
    s.rdram = rdram;
    s.runSeconds = secs ? std::strtod(secs, nullptr) : 0.0;
    const char *out = ps2xDebugEnv("PS2X_SWEEP_OUT");
    s.out = out && *out ? std::string(out) : logsDir + "sweep_run.txt";
    if (script && *script)
    {
        s.script = script;
        if (parseScript(s, script))
            std::fprintf(stderr, "[sweep] pad script %s: %zu steps; the keyboard and gamepad are ignored\n", script, s.steps.size());
    }
    std::fprintf(stderr, "[sweep] run limit %.0f s, result to %s\n", s.runSeconds, s.out.c_str());
    g_ps2xSweepVSync = onVSync;
    g_ps2xSweepPerf = onPerf;
    return true;
}

// render thread, every frame: the room every 5 s; when the run should end, 1 (time limit) or 2 (the script's exit)
int ps2xSweepTick()
{
    Sweep &s = sweep();
    if (!s.on || s.finished)
        return 0;
    const auto now = std::chrono::steady_clock::now();
    if (now - s.lastRoomScan >= std::chrono::seconds(5))
    {
        s.lastRoomScan = now;
        const std::string r = roomNow(s.rdram);
        if (!r.empty() && r != s.room)
        {
            std::fprintf(stderr, "[sweep] room %s at %.1f s\n", r.c_str(), std::chrono::duration<double>(now - s.start).count());
            std::lock_guard<std::mutex> lock(s.mutex);
            s.room = r;
            if (std::find(s.rooms.begin(), s.rooms.end(), r) == s.rooms.end())
                s.rooms.push_back(r);
        }
    }
    if (s.exitRequested)
        return 2;
    return s.runSeconds > 0.0 && std::chrono::duration<double>(now - s.start).count() >= s.runSeconds ? 1 : 0;
}

// the render loop ends (reason: why); writes the result once
void ps2xSweepFinish(const char *reason)
{
    Sweep &s = sweep();
    if (!s.on || s.finished)
        return;
    s.finished = true;
    writeResult(s, reason);
}
