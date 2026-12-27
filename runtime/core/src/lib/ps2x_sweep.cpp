// sho patch 0130: automatic runs for regression sweeps (tools/recomp/sweep.py runs every tools/recomp/sweeps/*.txt).
//   PS2X_PAD_SCRIPT=<file>  the pad is driven by a script instead of the keyboard/gamepad (timed in vsyncs, so
//                           the same however fast the PC is); see tools/recomp/sweeps/README.txt for the commands
//   PS2X_RUN_SECONDS=<n>    the game stops after n seconds the way closing the window does
//   PS2X_SWEEP_OUT=<file>   where the run's result goes (default logs/sweep_run.txt): key=value lines
// port 11001 (automatic test runs, 12-19 "catch bugs quicker"): the script can also
//   shot [suffix]            save the window's picture (any renderer, after the frame is shown) as
//                            PS2X_SHOT_DIR + PS2X_SHOT_NAME [+ _suffix] + .png (defaults: logs folder, "shot"); with the
//                            GS drawing too (PS2X_LIBRW_ALONE=0, OpenGL) also the PS2 GS picture of the same moment,
//                            through F11's burst for one frame (logs\sho_burst_RR_00_librw.png / _gs.png)
//   select <name> <time>     press DOWN until the menu's highlighted item is <name> (the names in the [mouse] / [menu]
//                            lines, e.g. main_menu_new_game), giving up after <time>
//   waitfocus <name> <time>  wait until a menu highlights an item whose name starts with <name>
//   savespot [name]          port 12603: Travis's spot (room, position, facing, health) into <shot name>[_name]_spot.txt
//   loadspot <file>          port 12603: Travis put back at a saved spot once the test is in its room
//   record [word]            port 12600: the frame recorder writes its file now (needs PS2X_12600_ON=1)
//   drawcheck [suffix]       port 12602: the next frame's draws checked one by one (<shot name>[_suffix]_draws.txt)
//   waitroom <time> [room]   wait until the camera is in a room (or in that room: zone name, any case), then go on
// port 11005: waitfocus * <time> waits for any menu item; skipifmenu <n>: when a menu shows (an item highlighted), the
//   next n script commands are skipped
// port 11011: waitplay <time> waits until no cutscene or movie has played for 2 s (the game is in the player's hands) (e.g. a second try at opening a panel that the first try already opened)
// port 11020 (run 013: the hospital lift's panel is worked by the game's pointer, not a highlight; the stick moved the
//   arrow): point <x> <y> puts the game's panel pointer at x, y of the PS2's 512 x 448 picture (as a mouse move does,
//   port 7207), so the script can aim at a button before pressing CROSS. PS2X_11020_OFF=1: an unknown command
// A wait that gives up is logged ("[sweep] port 11001: ... gave up") and the script goes on. PS2X_11001_OFF=1: these
// lines are unknown commands, as before.
// With either of the first two set, the result is written when the game stops: seconds and vsyncs run, vsyncs per
// second (average, and the lowest over 2 s windows after the first), the longest gap between two vsyncs, VU1 ms per
// vsync (average, highest window), [hang] reports, the room the player is in and the rooms seen (read from game RAM
// every 5 s; a heuristic, see roomNow()), the last script line reached and why it stopped. Without them nothing
// here runs.
#include "native/ps2x_rec_12600.h" // port 12600
#include "native/ps2x_spot_12603.h" // port 12603
#include <algorithm>
#include "runtime/ps2_memory_constants.h" // port 9713: ps2xRamOff9711 / g_ps2xRamBytes9711
#include "ps2x_debug_tools.h" // port 6404: debug / test switches need debug\sho_debug.dll
#include "ps2x_autotest_11001.h" // port 11001: shots and menu / room waits for automatic test runs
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

    bool off11020() // port 11020
    {
        static const bool v = [] { const char *e = std::getenv("PS2X_11020_OFF"); return e && *e == '1'; }();
        return v;
    }
    bool on11001() // port 11001
    {
        static const bool on = [] { const char *e = std::getenv("PS2X_11001_OFF"); return !(e && e[0] == '1'); }();
        return on;
    }

    struct Step
    {
        uint64_t vsyncs = 0;   // how long
        uint16_t buttons = 0;  // held (1 = pressed)
        uint8_t lx = 0x80, ly = 0x80, rx = 0x80, ry = 0x80;
        std::string log;       // printed when the step starts
        bool exit = false;
        // port 11001
        int kind11001 = 0;     // 0 a plain step, 1 shot, 2 select, 3 waitfocus, 4 waitroom (11020: 7 point)
        std::string arg11001;  // shot suffix / menu item name / room name (lower case)
        int line = 0;
        int cmd11005 = 0;      // port 11005: the script command it came from (counted across included files)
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
        // port 11001: the step waiting on a menu / room (EE thread), and the shots asked for (taken by the window thread)
        int wait11001 = 0;           // 0 none, else the waiting step's kind (2 select, 3 waitfocus, 4 waitroom)
        std::string waitArg11001;
        uint64_t nextPoll11001 = 0;  // vsync of the next look (select: one DOWN press each look)
        bool pressDown11001 = false;
        int left11009 = -1;        // port 11009: presses still to send (-1: not counted yet)
        uint16_t dir11009 = 0x40u; // port 11009: DOWN (0x40) or UP (0x10)
        bool last11009 = false;    // port 11009: the last press is out: the step ends at the next look
        uint64_t quiet11011 = 0;   // port 11011: the tick since which no cutscene / movie played (0: one plays)
        bool reached11001 = false;
        std::string logsDir11001;    // the logs folder (shots go there unless PS2X_SHOT_DIR says)
        std::string shotFile11001;   // the window's picture still to save ("" = none)
        std::string gsShot11001;     // the name a GS reference burst is for ("" = none)
        int shots11001 = 0;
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
    // port 11009 (12-20: the test still went to Tips with 11007): THE SCRIPT'S "select" COUNTS ITS PRESSES. The run
    // log (runs\004\start.log) showed the game's highlight one press behind the presses: after DOWN 2 (0.85 s later)
    // still load_game, after DOWN 3 new_game, and the CROSS then opened Tips (the third DOWN had gone in) -- so looking
    // at the highlight after each press can't tell when to stop, however long it waits (11007's half-second wait was a
    // guess and is undone here). Now select reads the menu's items in screen order (ps2x_mouse_menu.cpp), counts how many
    // DOWN (or UP) presses take the highlight from where it starts to the item, sends exactly those (0.5 s apart) and
    // ends. "[sweep] port 11009: from <item> to <item>: N presses of DOWN". PS2X_11009_OFF=1: 11001's way (a press, look)
    bool on11009()
    {
        static const bool on = [] { const char *e = std::getenv("PS2X_11009_OFF"); return !(e && e[0] == '1'); }();
        return on;
    }
    bool select11009(Sweep &s, uint64_t tick, const std::string &focus)
    {
        if (s.left11009 < 0)
        {
            if (focus.empty())
                return false; // (no menu yet)
            const std::vector<std::string> items = ps2xMenuItems11009();
            int from = -1, to = -1;
            for (size_t i = 0; i < items.size(); ++i)
            {
                if (items[i] == focus)
                    from = static_cast<int>(i);
                if (items[i] == s.waitArg11001)
                    to = static_cast<int>(i);
            }
            if (from < 0 || to < 0)
                return false; // (not on this menu (yet): looked at again, until the step's time runs out)
            s.left11009 = to > from ? to - from : from - to;
            s.dir11009 = to > from ? 0x40u : 0x10u;
            s.last11009 = s.left11009 == 0;
            std::fprintf(stderr, "[sweep] port 11009: from %s to %s: %d presses of %s\n", focus.c_str(), s.waitArg11001.c_str(), s.left11009,
                         s.dir11009 == 0x40u ? "DOWN" : "UP");
        }
        if (s.last11009)
            return true;
        s.pressDown11001 = !s.pressDown11001;
        ps2_stubs::setPadOverrideState(static_cast<uint16_t>(~(s.pressDown11001 ? s.dir11009 : 0u)), 0x80, 0x80, 0x80, 0x80);
        if (s.pressDown11001)
            s.nextPoll11001 = tick + 6u; // (held 6 vsyncs)
        else
        {
            s.nextPoll11001 = tick + 30u; // (then let go for half a second)
            if (--s.left11009 <= 0)
                s.last11009 = true;
        }
        return false;
    }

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
            static int s_cmds11005 = 0; // port 11005
            st.cmd11005 = ++s_cmds11005;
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
            else if (on11001() && cmd == "shot") // port 11001
            {
                st.kind11001 = 1;
                st.arg11001 = w.size() > 1 ? w[1] : std::string();
                steps.push_back(st);
            }
            else if (on11001() && (cmd == "select" || cmd == "waitfocus")) // port 11001
            {
                if (w.size() != 3 || (st.vsyncs = parseDuration(w[2], ok), !ok))
                    return bad("select / waitfocus <menu item name> <time>");
                st.kind11001 = cmd == "select" ? 2 : 3;
                st.arg11001 = w[1];
                steps.push_back(st);
            }
            else if (on11001() && !off11020() && cmd == "point") // port 11020
            {
                if (w.size() != 3)
                    return bad("point <x> <y> (the PS2's 512 x 448 picture)");
                st.kind11001 = 7;
                st.arg11001 = w[1] + " " + w[2];
                steps.push_back(st);
            }
            else if (on11001() && cmd == "waitplay") // port 11011
            {
                if (w.size() != 2 || (st.vsyncs = parseDuration(w[1], ok), !ok))
                    return bad("waitplay <time>");
                st.kind11001 = 6;
                st.arg11001 = "the end of cutscenes and movies";
                steps.push_back(st);
            }
            else if (on11001() && cmd == "skipifmenu") // port 11005
            {
                if (w.size() < 2 || w.size() > 3 || std::atoi(w[1].c_str()) <= 0 || (w.size() == 3 && w[2].compare(0, 7, "screen:") != 0))
                    return bad("skipifmenu <lines> [screen:<name start>]");
                st.kind11001 = 5;
                st.arg11001 = w.size() == 3 ? w[1] + " " + w[2] : w[1]; // (port 11017: or when that screen shows)
                steps.push_back(st);
            }
            else if (on11001() && (cmd == "savespot" || cmd == "loadspot")) // port 12603
            {
                // savespot [name]: Travis's spot now into <shot name>[_name]_spot.txt beside the pictures
                // loadspot <file>: Travis put back at that spot (a file beside the script, or a full path)
                if ((cmd == "loadspot" && w.size() != 2) || w.size() > 2)
                    return bad(cmd == "loadspot" ? "loadspot <file>" : "savespot [name]");
                st.kind11001 = cmd == "savespot" ? 10 : 11;
                st.arg11001 = w.size() == 2 ? w[1] : std::string();
                steps.push_back(st);
            }
            else if (on11001() && (cmd == "record" || cmd == "drawcheck")) // port 12600 / 12602
            {
                // record [word]: the frame recorder writes its file now (logs\rec12600_NN_<word>.txt)
                // drawcheck [suffix]: the next frame's draws checked one by one into <shot name>[_suffix]_draws.txt
                if (w.size() > 2)
                    return bad(cmd == "record" ? "record [word]" : "drawcheck [suffix]");
                st.kind11001 = cmd == "record" ? 8 : 9;
                st.arg11001 = w.size() == 2 ? w[1] : std::string();
                steps.push_back(st);
            }
            else if (on11001() && cmd == "waitroom") // port 11001
            {
                if (w.size() < 2 || w.size() > 3 || (st.vsyncs = parseDuration(w[1], ok), !ok))
                    return bad("waitroom <time> [room]");
                st.kind11001 = 4;
                if (w.size() == 3)
                    for (char c : w[2])
                        st.arg11001.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(c))));
                steps.push_back(st);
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
        if (s.wait11001 != 0 && tick < s.stepEnd && tick >= s.nextPoll11001) // port 11001: a menu / room wait
        {
            s.nextPoll11001 = tick + 15u; // 4 looks a second
            bool done = false;
            if (s.wait11001 == 6) // port 11011: waitplay
            {
                if (ps2xCutsceneNow11011())
                    s.quiet11011 = 0;
                else if (s.quiet11011 == 0)
                    s.quiet11011 = tick;
                done = s.quiet11011 != 0 && tick - s.quiet11011 >= 120u;
            }
            else if (s.wait11001 == 4)
            {
                const std::string room = autotestRoom11001();
                done = !room.empty() && (s.waitArg11001.empty() || room == s.waitArg11001);
            }
            else
            {
                std::string focus = autotestMenuFocus11001(); // "" when no menu shows
                if (s.wait11001 == 3 && s.waitArg11001.compare(0, 7, "screen:") == 0) // port 11017: a screen by its name, menu or not
                {
                    const std::string sc = ps2xMenuScreen11017();
                    focus = sc.empty() ? std::string() : "screen:" + sc;
                }
                done = !focus.empty() && (s.wait11001 == 2 ? focus == s.waitArg11001
                                                           : (s.waitArg11001 == "*" || focus.compare(0, s.waitArg11001.size(), s.waitArg11001) == 0)); // (port 11005: * = any)
                if (done)
                    std::fprintf(stderr, "[sweep] port 11005: menu item %s highlighted\n", focus.c_str());
                if (s.wait11001 == 2 && on11009())
                    done = select11009(s, tick, focus); // port 11009: counted presses (11007's guess undone)
                else if (!done && s.wait11001 == 2 && !focus.empty())
                {
                    // one DOWN press (down 6 vsyncs, then up), then look again
                    s.pressDown11001 = !s.pressDown11001;
                    ps2_stubs::setPadOverrideState(static_cast<uint16_t>(~(s.pressDown11001 ? 0x0040u : 0u)), 0x80, 0x80, 0x80, 0x80);
                    s.nextPoll11001 = tick + 6u;
                }
            }
            if (done)
            {
                std::fprintf(stderr, "[sweep] port 11001: %.1f s: %s reached\n", static_cast<double>(s.vsyncs) / 59.94,
                             s.waitArg11001.empty() ? "a room" : s.waitArg11001.c_str());
                ps2_stubs::setPadOverrideState(0xFFFFu, 0x80, 0x80, 0x80, 0x80);
                s.stepEnd = tick; // go on now
                s.reached11001 = true;
            }
        }
        while (tick >= s.stepEnd)
        {
            if (s.wait11001 != 0) // port 11001: the wait ended (reached, or its time ran out)
            {
                if (!s.reached11001)
                    std::fprintf(stderr, "[sweep] port 11001: %.1f s: waiting for %s gave up (room %s, menu item %s, screen %s)\n", // (port 11019: + the screen)
                                 static_cast<double>(s.vsyncs) / 59.94, s.waitArg11001.empty() ? "a room" : s.waitArg11001.c_str(),
                                 autotestRoom11001().c_str(), autotestMenuFocus11001().c_str(), ps2xMenuScreen11017().c_str());
                s.reached11001 = false;
                s.wait11001 = 0;
                s.pressDown11001 = false;
                s.left11009 = -1; // (port 11009)
                s.last11009 = false;
                ps2_stubs::setPadOverrideState(0xFFFFu, 0x80, 0x80, 0x80, 0x80);
            }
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
            if (st.kind11001 == 1) // port 11001: shot (taken by the window thread after its next frame is shown)
            {
                const char *dir = ps2xDebugEnv("PS2X_SHOT_DIR");
                const char *name = ps2xDebugEnv("PS2X_SHOT_NAME");
                std::string file = (dir && *dir) ? std::string(dir) : s.logsDir11001;
                if (!file.empty() && file.back() != '\\' && file.back() != '/')
                    file += '/';
                const std::string base = (name && *name) ? std::string(name) : std::string("shot");
                const std::string full = base + (st.arg11001.empty() ? std::string() : "_" + st.arg11001);
                file += full + ".png";
                std::lock_guard<std::mutex> lock(s.mutex);
                s.shotFile11001 = file;
                s.gsShot11001 = full;
                ++s.shots11001;
                std::fprintf(stderr, "[sweep] port 11001: %.1f s: shot %s (room %s)\n", static_cast<double>(s.vsyncs) / 59.94, file.c_str(),
                             autotestRoom11001().c_str());
            }
            else if (st.kind11001 == 10 || st.kind11001 == 11) // port 12603: savespot / loadspot
            {
                std::string file;
                if (st.kind11001 == 10)
                {
                    const char *dir = ps2xDebugEnv("PS2X_SHOT_DIR");
                    const char *name = ps2xDebugEnv("PS2X_SHOT_NAME");
                    file = (dir && *dir) ? std::string(dir) : s.logsDir11001;
                    if (!file.empty() && file.back() != '\\' && file.back() != '/')
                        file += '/';
                    file += ((name && *name) ? std::string(name) : std::string("shot")) + (st.arg11001.empty() ? std::string() : "_" + st.arg11001) + "_spot.txt";
                    ps2xSpotAskSave12603(file.c_str());
                }
                else
                {
                    file = st.arg11001;
                    const bool full = file.size() > 1 && (file[0] == '/' || file[0] == '\\' || file[1] == ':');
                    if (!full) // beside the script
                    {
                        const char *script = ps2xDebugEnv("PS2X_PAD_SCRIPT");
                        std::string dir = script ? std::string(script) : std::string();
                        const size_t cut = dir.find_last_of("/\\");
                        dir = cut == std::string::npos ? std::string() : dir.substr(0, cut + 1);
                        file = dir + file;
                    }
                    ps2xSpotAskLoad12603(file.c_str());
                }
                std::fprintf(stderr, "[sweep] port 12603: %.1f s: %s %s\n", static_cast<double>(s.vsyncs) / 59.94,
                             st.kind11001 == 10 ? "spot to be saved to" : "back to the spot in", file.c_str());
            }
            else if (st.kind11001 == 8 || st.kind11001 == 9) // port 12600: record / port 12602: drawcheck
            {
                if (!ps2xRecOn12600())
                    std::fprintf(stderr, "[sweep] port 12600: %.1f s: %s skipped: the frame recorder is off (PS2X_12600_ON=1 and the debug tools)\n",
                                 static_cast<double>(s.vsyncs) / 59.94, st.kind11001 == 8 ? "record" : "drawcheck");
                else if (st.kind11001 == 8)
                    ps2xRecRequest12600(st.arg11001.empty() ? "record" : st.arg11001.c_str());
                else
                {
                    const char *dir = ps2xDebugEnv("PS2X_SHOT_DIR");
                    const char *name = ps2xDebugEnv("PS2X_SHOT_NAME");
                    std::string file = (dir && *dir) ? std::string(dir) : s.logsDir11001;
                    if (!file.empty() && file.back() != '\\' && file.back() != '/')
                        file += '/';
                    file += ((name && *name) ? std::string(name) : std::string("shot")) + (st.arg11001.empty() ? std::string() : "_" + st.arg11001) + "_draws.txt";
                    ps2xRecDrawCheck12600(file.c_str());
                    std::fprintf(stderr, "[sweep] port 12602: %.1f s: the next frame's draws checked into %s (room %s)\n", static_cast<double>(s.vsyncs) / 59.94,
                                 file.c_str(), autotestRoom11001().c_str());
                }
            }
            else if (st.kind11001 == 7) // port 11020: point
            {
                const float x = static_cast<float>(std::atof(st.arg11001.c_str()));
                const float y = static_cast<float>(std::atof(st.arg11001.c_str() + st.arg11001.find(' ') + 1));
                ps2xMousePanelSet11020(x, y);
                std::fprintf(stderr, "[sweep] port 11020: %.1f s: the panel pointer put at %.0f, %.0f (screen %s)\n", static_cast<double>(s.vsyncs) / 59.94,
                             x, y, ps2xMenuScreen11017().c_str());
            }
            else if (st.kind11001 == 5) // port 11005: skipifmenu
            {
                std::string focus = autotestMenuFocus11001();
                const int n = std::atoi(st.arg11001.c_str());
                if (const size_t sp = st.arg11001.find(' '); sp != std::string::npos) // port 11017: skipifmenu <n> screen:<name start>
                {
                    const std::string want = st.arg11001.substr(sp + 8); // (after " screen:")
                    const std::string sc = ps2xMenuScreen11017();
                    focus = !sc.empty() && sc.compare(0, want.size(), want) == 0 ? "screen:" + sc : std::string();
                }
                if (!focus.empty())
                {
                    const int until = st.cmd11005 + n;
                    while (s.step < s.steps.size() && s.steps[s.step].cmd11005 <= until)
                        ++s.step;
                    std::fprintf(stderr, "[sweep] port 11005: %.1f s: a menu shows (%s): the next %d commands skipped\n", static_cast<double>(s.vsyncs) / 59.94,
                                 focus.c_str(), n);
                }
            }
            else if (st.kind11001 >= 2) // port 11001: a wait on a menu item / a room
            {
                s.wait11001 = st.kind11001;
                s.waitArg11001 = st.arg11001;
                s.nextPoll11001 = tick;
                s.quiet11011 = 0; // (port 11011)
                s.pressDown11001 = false;
                s.left11009 = -1; // (port 11009)
                s.last11009 = false;
                std::fprintf(stderr, "[sweep] port 11001: %.1f s: waiting up to %.0f s for %s\n", static_cast<double>(s.vsyncs) / 59.94,
                             static_cast<double>(st.vsyncs) / 59.94, st.arg11001.empty() ? "a room" : st.arg11001.c_str());
            }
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
                      "worst_vsync_gap_at_s=%.1f\nvu1_ms_avg=%.2f\nvu1_ms_max=%.2f\nhangs=%d\nroom=%s\nrooms=%s\nscript_line=%d\n"
                      "camera_room=%s\nshots=%d\n", // (port 11001: the room the camera last drew, from 6004; shots asked for)
                      s.script.c_str(), reason, secs, static_cast<unsigned long long>(s.vsyncs), avgRate, s.windows > 1 ? s.minRate : avgRate,
                      s.worstGapMs, static_cast<double>(s.worstGapAt) / 59.94, s.windows ? s.vu1Sum / s.windows : 0.0, s.vu1Max,
                      g_ps2xSweepHangs.load(), s.room.c_str(), rooms.c_str(), s.lastLine, autotestRoom11001().c_str(), s.shots11001);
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
    s.logsDir11001 = logsDir; // port 11001
    if (script && *script)
    {
        s.script = script;
        if (parseScript(s, script))
            std::fprintf(stderr, "[sweep] pad script %s: %zu steps; the keyboard and gamepad are ignored\n", script, s.steps.size());
    }
    std::fprintf(stderr, "[sweep] run limit %.0f s, result to %s\n", s.runSeconds, s.out.c_str());
    g_ps2xSweepVSync = onVSync;
    g_ps2xSweepPerf = onPerf;
    if (on11001())
        g_ps2xShotHook11001 = ps2xSweepShot11001; // port 11001: the window thread takes the shots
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

// port 11001: the window thread, after a frame is shown: a shot the script asked for (true: path set, take it now)
bool ps2xSweepShot11001(std::string &path)
{
    Sweep &s = sweep();
    if (!s.on)
        return false;
    std::lock_guard<std::mutex> lock(s.mutex);
    if (s.shotFile11001.empty())
        return false;
    path.swap(s.shotFile11001);
    s.shotFile11001.clear();
    return true;
}

// port 11001: the render loop: a GS reference picture the script asked for (true: name set; F11's burst for one frame)
bool ps2xSweepGsShot11001(std::string &name)
{
    Sweep &s = sweep();
    if (!s.on)
        return false;
    std::lock_guard<std::mutex> lock(s.mutex);
    if (s.gsShot11001.empty())
        return false;
    name.swap(s.gsShot11001);
    s.gsShot11001.clear();
    return true;
}
