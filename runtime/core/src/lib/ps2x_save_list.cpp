// sho-decomp-clean ports 2401 - 2407: the save / load menu as a scrolling list with no limit on saves.
//
// The game's menu has ten fixed slots: a 10 x 0x12C-byte entry table at [0x339B18] (+0 the title line, +0x40 the
// save's folder name, +0x60 its place, +0x64 / +0xA4 its play time, +0xE4 the save count, +0x124 "holds a game",
// +0x128 its picture), the cursor [0x339B34] (0-9, up / down wrap at 10), filled by ListSaveSlots 0x1D12C8 (the
// folders BASLUS-217311 .. BASLUS-2173110), drawn by DrawSaveList 0x1D1AC8 (ten lines), moved by UpdateTextPanel
// 0x1D1890, cleared by ResetEntries 0x1D1110 and picked by Title_1D11C8 (save: an empty slot i gets the folder
// BASLUS-21731<i+1>).
//
// Here the menu works on a list of any length, shown 13 lines at a time (the page has room for 13): the entry
// table is made 13 entries long and is a window on the list. Every line of the list is filled once, when the menu
// lists the saves (as the game fills a slot: its texts and picture), and kept here; scrolling only copies kept lines
// into the window (2402: loading the pictures while scrolling hung the game in the GS's frame turn, 0x22E258).
// Native versions of:
//   0x1D12C8 ListSaveSlots: the list = every save folder the card listing found (the table [0x6F8834], all of
//            BASLUS-21731*, 2400's N.sav files), newest first; in the save menu "Create New Save" comes first
//   0x1D1890 UpdateTextPanel: up / down move along the whole list (wrapping at its ends), the window scrolling
//   0x1D1598 InitWorkBuffers: the game's, the list forgetting its table when the game makes a new one (2403)
//   0x1D1110 ResetEntries: clears the window and releases every kept line's picture
//   0x1D1AC8 DrawSaveList: the game's (its decomp), with 13 lines and scroll arrows in the left margin (2404)
//   0x1D11C8 Title_1D11C8: picking "Create New Save" makes the next free number (the highest + 1)
// Each save's line shows the game's own text for it with its number (N of N.sav). An empty list in the load menu
// shows one "no data" line.
//
// The game functions called from here finish in one go (g_ps2xNoYield), except the picture releases and the drawing,
// which can wait for the GS: they wait in place, the scheduler taking the DMA-end interrupt meanwhile (2405).
//
// save_list=slots in sho_pc.ini (or PS2X_SAVE_LIST=slots) keeps the game's ten slots (the reference).

#include "ps2_runtime.h"
#include "runtime/ee_scheduler.h"
#include "runtime/ps2_memory.h"
#include "ps2_runtime_macros.h"
#include "gfx/ps2x_gfx.h"         // port 9000: (the app layer's types)
#include "platform/ps2x_app.h"    // port 9000: the keys typed for a save's name
#include "ps2x_save_manage_9000.h" // port 9000: name / copy / delete (plain C)
#include "ps2x_save_hint_13000.h"  // port 13000: the hint's button sets at exact places (plain C)

#include <algorithm>
#include <atomic>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <initializer_list>
#include <string>
#include <type_traits>
#include <array>
#include <vector>
#include <chrono>
#include <mutex>

std::string ps2xUserDir();                                                         // ps2_runtime.cpp (0112)
std::string ps2xIniGet(const std::filesystem::path &ini, const std::string &key); // ps2x_isopick.cpp (0134)
extern thread_local int g_ps2xNoYield;                                             // EeScheduler.cpp (0002)
// port 9000: the save files (ps2x_save_files.cpp) and the controller kind / last input (ps2_pad.cpp)
bool ps2xSaveFilesOn9000();
std::string ps2xSaveFilesDir9000();
bool ps2xSaveFilesHas9000(uint32_t number);
bool ps2xSaveFilesCopy9000(uint32_t from, uint32_t to);
bool ps2xSaveFilesDelete9000(uint32_t number, const std::string &stamp);
int ps2xPadIconKind7910();
extern std::atomic<int> g_ps2xLastInput3402;

// port 4302: the mouse on this list (ps2x_mouse_menu.cpp). The draw keeps where the lines are; the mouse asks for a
// line, a pick, back or wheel steps, and updateTextPanel (the game thread, once a tick) does them as its own keys do.
namespace
{
    struct SaveListMouse
    {
        std::mutex m;
        int64_t drawnMs = 0;
        float x0 = 0, y0 = 0, step = 0, picX = 0;
        uint32_t lines = 0, cursor = 0;
        int line = -1; // the line under the mouse to move to (-1 none)
        bool pick = false, back = false;
        int wheel = 0;
        int edge = 0;          // port 4306: the mouse is on a scroll arrow / just past the first or last line (-1 up, +1 down)
        int64_t edgeMs = 0;    // when edge was last said
        int hover8609 = 0;     // port 8609: the arrow under the mouse (-1 up, +1 down, 0 none), for its red colour
        int64_t hoverMs8609 = 0;
    };
    SaveListMouse &saveMouse()
    {
        static SaveListMouse s;
        return s;
    }
    int64_t steadyMs()
    {
        return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
    }
}

// where the list's lines are (the menu's 512 x 512 units), while it was drawn in the last 0.25 s
bool ps2xSaveListGeometry(float &x0, float &y0, float &step, float &picX, uint32_t &lines, uint32_t &cursor)
{
    SaveListMouse &sm = saveMouse();
    std::lock_guard<std::mutex> lock(sm.m);
    if (steadyMs() - sm.drawnMs > 250 || sm.lines == 0 || !(sm.step > 0.0f))
        return false;
    x0 = sm.x0;
    y0 = sm.y0;
    step = sm.step;
    picX = sm.picX;
    lines = sm.lines;
    cursor = sm.cursor;
    return true;
}

// port 8609: the arrows scroll only while held down (the mouse side says edge only then). PS2X_8609_OFF=1: as 4308.
static bool saveScrollHeld8609(void)
{
    static int s_on = -1;
    if (s_on < 0)
    {
        const char *e = getenv("PS2X_8609_OFF");
        s_on = (e && e[0] == '1') ? 0 : 1;
    }
    return s_on == 1;
}

// port 9004: the save / load list was drawn in the last 0.25 s (the screen shape treats it as the inventory: ps2_runtime.cpp)
bool ps2xSaveListUp9004()
{
    SaveListMouse &sm = saveMouse();
    std::lock_guard<std::mutex> lock(sm.m);
    return steadyMs() - sm.drawnMs <= 250;
}

// the mouse's wishes for the next tick: line >= 0 moves the cursor there; pick, back; wheel steps (+ up)
void ps2xSaveListMouse(int line, bool pick, bool back, int wheel)
{
    SaveListMouse &sm = saveMouse();
    std::lock_guard<std::mutex> lock(sm.m);
    if (line >= 0)
        sm.line = line;
    sm.pick = sm.pick || pick;
    sm.back = sm.back || back;
    sm.wheel = std::clamp(sm.wheel + wheel, -3, 3);
}

// port 4306: where the mouse rests, said once a frame: -1 / +1 = on the up / down scroll arrow or just above the
// first / below the last line (the list then scrolls by itself while it stays there), 0 elsewhere
void ps2xSaveListMouseEdge(int edge)
{
    SaveListMouse &sm = saveMouse();
    std::lock_guard<std::mutex> lock(sm.m);
    sm.edge = edge;
    sm.edgeMs = steadyMs();
}

// port 8609: which scroll arrow the mouse is over (-1 up, +1 down, 0 none), said once a frame by the mouse side
void ps2xSaveListArrowHover8609(int arrow)
{
    SaveListMouse &sm = saveMouse();
    std::lock_guard<std::mutex> lock(sm.m);
    sm.hover8609 = arrow;
    sm.hoverMs8609 = steadyMs();
}

void ps2xMouseQueue(uint16_t mask);                 // ps2x_mouse_menu.cpp
uint16_t ps2xMouseAcceptButton(const uint8_t *rdram); // (port 4306)
uint16_t ps2xMouseCancelButton(const uint8_t *rdram);

namespace
{
    constexpr uint32_t kEntries = 0x339B18u, kCursor = 0x339B34u, kMode = 0x339B30u, kHighlight = 0x339B20u;
    constexpr uint32_t kEntry = 0x12Cu, kWindow = 13u;
    constexpr const char *kPrefix = "BASLUS-21731";

    void log(const std::string &text)
    {
        std::fprintf(stderr, "[save list] %s\n", text.c_str());
        std::fflush(stderr);
    }

    // --- registers and guest memory ---
    uint32_t reg(const R5900Context *ctx, int n)
    {
        uint32_t v;
        std::memcpy(&v, &ctx->r[n], 4);
        return v;
    }
    void setReg(R5900Context *ctx, int n, uint32_t v)
    {
        const int64_t v64 = static_cast<int32_t>(v);
        std::memcpy(&ctx->r[n], &v64, 8);
    }
    uint8_t ld8(uint8_t *rdram, uint32_t a)
    {
        const uint8_t *p = getMemPtr(rdram, a);
        return p ? *p : 0u;
    }
    void st8(uint8_t *rdram, uint32_t a, uint8_t v)
    {
        if (uint8_t *p = getMemPtr(rdram, a))
            *p = v;
    }
    uint16_t ld16(uint8_t *rdram, uint32_t a) { return static_cast<uint16_t>(ld8(rdram, a) | ld8(rdram, a + 1) << 8); }
    void st16(uint8_t *rdram, uint32_t a, uint16_t v)
    {
        st8(rdram, a, static_cast<uint8_t>(v));
        st8(rdram, a + 1, static_cast<uint8_t>(v >> 8));
    }
    uint32_t ld32(uint8_t *rdram, uint32_t a) { return ld16(rdram, a) | static_cast<uint32_t>(ld16(rdram, a + 2)) << 16; }
    void st32(uint8_t *rdram, uint32_t a, uint32_t v)
    {
        st16(rdram, a, static_cast<uint16_t>(v));
        st16(rdram, a + 2, static_cast<uint16_t>(v >> 16));
    }
    float ldf(uint8_t *rdram, uint32_t a)
    {
        const uint32_t b = ld32(rdram, a);
        float f;
        std::memcpy(&f, &b, 4);
        return f;
    }
    std::string ldStr(uint8_t *rdram, uint32_t a, size_t max = 64)
    {
        std::string s;
        for (size_t i = 0; i < max; ++i)
        {
            const char c = static_cast<char>(ld8(rdram, a + static_cast<uint32_t>(i)));
            if (!c)
                break;
            s += c;
        }
        return s;
    }
    void stStr(uint8_t *rdram, uint32_t a, const std::string &s)
    {
        for (size_t i = 0; i <= s.size(); ++i)
            st8(rdram, a + static_cast<uint32_t>(i), i < s.size() ? static_cast<uint8_t>(s[i]) : 0u);
    }
    void stWide(uint8_t *rdram, uint32_t a, const std::string &s)
    {
        for (size_t i = 0; i <= s.size(); ++i)
            st16(rdram, a + static_cast<uint32_t>(i * 2), i < s.size() ? static_cast<uint8_t>(s[i]) : 0u);
    }

    // Calls a game function as a jal would (as the decomp's ps2x_decomp::call does, which isn't built in when
    // decomp.ini has use = none): a0.. = args, returns v0; s0-s7 gp sp fp ra come back as they were. The callee may
    // wait or be stopped at a checkpoint: the scheduler then runs on top of this frame until the thread is back
    // (EeScheduler::waitInPlace).
    thread_local bool t_mayWait = false;
    thread_local int t_drawing = 0; // inside drawSaveList: every call may wait (a full packet buffer is sent at once)
    uint32_t call(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt, uint32_t fn, std::initializer_list<uint32_t> args = {})
    {
        const bool mayWait = t_mayWait || t_drawing > 0;
        t_mayWait = false; // not for the callee's own calls back into this file
        static const uint32_t kBack = 0x00000008u;
        static const int kKept[12] = {16, 17, 18, 19, 20, 21, 22, 23, 28, 29, 30, 31};
        std::remove_reference_t<decltype(ctx->r[0])> saved[12];
        for (int i = 0; i < 12; ++i)
            std::memcpy(&saved[i], &ctx->r[kKept[i]], sizeof saved[i]);
        int n = 4;
        for (uint32_t a : args)
            if (n <= 11)
                setReg(ctx, n++, a);
        setReg(ctx, 31, kBack);
        const uint32_t from = ctx->pc;
        {
            // 2405: a callee that may wait for the GS (releaseCall: RwRasterDestroy 0x228388 releasing a save's
            // picture can reach the frame turn 0x22E120, which polls until the DMA-end handler has run) runs with
            // g_ps2xNoYield 0, so it is stopped at checkpoints and waits in place (below) while the handler runs.
            // Under g_ps2xNoYield it was never stopped and polled forever: the freeze after a new save (EE at
            // 0x22E258). Other callees keep g_ps2xNoYield (they finish in one go, as the decomp's do).
            const int noYield = g_ps2xNoYield;
            g_ps2xNoYield = mayWait ? 0 : noYield + 1;
            struct Done
            {
                int n;
                ~Done() { g_ps2xNoYield = n; }
            } done{noYield};
            EeScheduler *ee = &rt->eeScheduler();
            const int threadId = ee->currentThreadId();
            const GuestThread *self = ee->currentThread();
            const size_t depth = self ? self->invocations.size() : 0u;
            bool first = true;
            for (;;)
            {
                try
                {
                    if (first)
                    {
                        first = false;
                        if (rt->dispatchGuestBranch(rdram, ctx, fn, from, kBack, PS2Runtime::GuestBranchKind::DirectCall, "save list"))
                            break;
                    }
                    while (ctx->pc != kBack && ctx->pc != 0u && rt->hasFunction(ctx->pc))
                    {
                        // a releaseCall stopped at a checkpoint: the scheduler takes its events and interrupts first
                        // (the DMA-end handler the frame turn waits for), then the callee goes on
                        if (self && mayWait)
                            ee->waitInPlace(threadId, depth);
                        if (ctx->pc == kBack)
                            break;
                        rt->lookupFunction(ctx->pc)(rdram, ctx, rt);
                    }
                    if (ctx->pc != kBack)
                        log("a call to " + std::to_string(fn) + " didn't come back");
                    break;
                }
                catch (const EeDispatcherTransfer &)
                {
                    if (!self)
                        throw;
                    ee->waitInPlace(threadId, depth);
                }
            }
        }
        const uint32_t v0 = reg(ctx, 2);
        for (int i = 0; i < 12; ++i)
            std::memcpy(&ctx->r[kKept[i]], &saved[i], sizeof saved[i]);
        ctx->pc = from;
        return v0;
    }

    // call(), for a callee that may wait for the GS (see call)
    uint32_t releaseCall(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt, uint32_t fn, std::initializer_list<uint32_t> args)
    {
        t_mayWait = true;
        struct Clear
        {
            ~Clear() { t_mayWait = false; }
        } clear;
        return call(rdram, ctx, rt, fn, args);
    }

    // guest stack room while it lives
    struct Frame
    {
        R5900Context *ctx;
        uint32_t oldSp, base;
        Frame(R5900Context *c, uint32_t bytes) : ctx(c), oldSp(reg(c, 29))
        {
            base = (oldSp - ((bytes + 15u) & ~15u)) & ~15u;
            setReg(ctx, 29, base);
        }
        ~Frame() { setReg(ctx, 29, oldSp); }
        uint32_t at(uint32_t o) const { return base + o; }
    };

    // --- the list ---
    struct Row
    {
        std::string name; // "" = "Create New Save" (save menu) / "no data" (an empty load menu)
        uint32_t number = 0;
        std::string label; // port 9000: the name the player gave it ("" none: the game's line)
    };
    struct List
    {
        std::vector<Row> rows;
        uint32_t top = 0;      // the first row shown
        uint32_t selected = 0; // the row the cursor is on
        uint32_t strings[3] = {}; // the game's "no data" / "data" / "game" line texts
        uint32_t nextNumber = 1;
        std::vector<std::array<uint8_t, kEntry>> lines; // each row's entry, filled once
        uint32_t table = 0;                              // the 13-entry table made for the window
    };
    List &list()
    {
        static List l;
        return l;
    }

    // the lines the window has: 13 in the table made for it, 10 in the game's own
    uint32_t windowLines(uint8_t *rdram)
    {
        // port 9007 (12-12: "move the selections to end where it says 34 and scroll from there"): 12 lines,
        // the 13th line's place holds the button hint. PS2X_9007_OFF=1: 13 lines
        static const bool s_on9007 = [] { const char *e = std::getenv("PS2X_9007_OFF"); return !(e && e[0] == '1'); }();
        return ld32(rdram, kEntries) != 0 && ld32(rdram, kEntries) == list().table ? (s_on9007 && sm9000On() && ps2xSaveFilesOn9000() ? kWindow - 1u : kWindow) : 10u;
    }

    // N of BASLUS-21731N, 0 when the name isn't one
    uint32_t slotNumber(const std::string &name)
    {
        const size_t p = std::strlen(kPrefix);
        if (name.size() <= p || name.size() > p + 9 || name.compare(0, p, kPrefix) != 0)
            return 0;
        uint32_t n = 0;
        for (size_t i = p; i < name.size(); ++i)
        {
            if (name[i] < '0' || name[i] > '9')
                return 0;
            n = n * 10 + static_cast<uint32_t>(name[i] - '0');
        }
        return n;
    }

    // entry k of the ten: row r of the list, as ListSaveSlots fills a slot
    void fillEntry(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt, uint32_t k, const Row *row, uint32_t name, uint32_t path)
    {
        const List &l = list();
        const uint32_t entry = ld32(rdram, kEntries) + k * kEntry;
        if (!row)
        {
            st16(rdram, entry, 0); // an empty line
            return;
        }
        if (row->name.empty() && ld32(rdram, kMode) == 2u)
        {
            stWide(rdram, entry, "Create New Save");
            return;
        }
        uint32_t title = l.strings[0];
        if (!row->name.empty())
        {
            stStr(rdram, name, row->name);
            const uint32_t header = call(rdram, ctx, rt, 0x1D6610u, {name, entry + 0x124u}); // FindEntry6F8838
            if (header != 0)
            {
                call(rdram, ctx, rt, 0x3129C8u, {entry + 0x40u, name}); // strcpy
                title = l.strings[1];
                if (ld32(rdram, entry + 0x124u) != 0)
                {
                    const uint32_t place = call(rdram, ctx, rt, 0x1F3648u, {header, 0});
                    title = l.strings[2];
                    st32(rdram, entry + 0x60u, place);
                    // the play time (float seconds at header +0x20) as hours, minutes, seconds (0x26C4A8 rounds f12)
                    const auto rounded = [&](float x) {
                        ctx->f[12] = x;
                        call(rdram, ctx, rt, 0x26C4A8u);
                        return static_cast<int32_t>(ctx->f[0]);
                    };
                    float time = ldf(rdram, header + 0x20u);
                    const int32_t hours = rounded(time / 3600.0f);
                    time = time - static_cast<float>(hours) * 60.0f * 60.0f;
                    const int32_t minutes = rounded(time / 60.0f);
                    const int32_t seconds = rounded(time - static_cast<float>(minutes) * 60.0f);
                    const uint32_t h = static_cast<uint32_t>(hours), m = static_cast<uint32_t>(minutes), s = static_cast<uint32_t>(seconds);
                    call(rdram, ctx, rt, 0x314E00u, {entry + 0x64u, 0x6A0CC8u, h, m, s});
                    call(rdram, ctx, rt, 0x314E00u, {entry + 0xA4u, 0x6A0CE8u, h, m, s});
                    const int32_t saves = static_cast<int16_t>(ld16(rdram, header + 0x24u));
                    call(rdram, ctx, rt, 0x314E00u, {entry + 0xE4u, 0x6A0D08u, static_cast<uint32_t>(saves)});
                    call(rdram, ctx, rt, 0x313F10u, {path, 0x6A0D18u, header});
                    st32(rdram, entry + 0x128u, call(rdram, ctx, rt, 0x1B4390u, {path, 1})); // its picture
                }
            }
        }
        call(rdram, ctx, rt, 0x314E00u, {entry, title, row->number}); // sprintfWide: the line
    }

    void highlight(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        const List &l = list();
        st32(rdram, kCursor, l.selected - l.top);
        st16(rdram, ld32(rdram, kHighlight), 0);
        call(rdram, ctx, rt, 0x314E00u, {ld32(rdram, kHighlight), 0x6A0CB0u, ld32(rdram, kEntries) + (l.selected - l.top) * kEntry});
    }

    // the window: the kept lines from the list's top row (nothing loaded: safe while the menu runs), and the cursor
    void showWindow(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        const List &l = list();
        const uint32_t table = ld32(rdram, kEntries);
        for (uint32_t k = 0; k < windowLines(rdram); ++k)
        {
            const uint32_t r = l.top + k;
            for (uint32_t b = 0; b < kEntry; ++b)
                st8(rdram, table + k * kEntry + b, r < l.lines.size() ? l.lines[r][b] : 0u);
        }
        highlight(rdram, ctx, rt);
    }

    // the entry table, 13 entries long (InitWorkBuffers makes it 10), cleared
    void makeTable(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        List &l = list();
        const uint32_t old = ld32(rdram, kEntries);
        if (old != 0 && old == l.table)
            return;
        const uint32_t table = call(rdram, ctx, rt, 0x202220u, {kWindow * kEntry}); // the game's allocator
        if (table == 0)
        {
            log("no room for a 13-line table: 10 lines");
            return; // stays 10 long: the window then uses 10 (windowLines)
        }
        call(rdram, ctx, rt, 0x3124F4u, {table, 0u, kWindow * kEntry}); // memset
        if (old != 0)
            call(rdram, ctx, rt, 0x2022E0u, {old}); // free (the game frees the table the same way when the menu closes)
        st32(rdram, kEntries, table);
        l.table = table;
    }

    // 0x1D1598 InitWorkBuffers: the game's, which makes a new 10-entry table when there is none (the menu was closed
    // and its table freed). The allocator can hand back the place of the last 13-entry table, so the table is
    // forgotten here first: otherwise the list would take the new 10-entry one for its own and write 13 entries
    // into it, past its end (2403: the freeze after making a new save)
    PS2Runtime::GameFunction g_initWorkBuffers = nullptr;
    void initWorkBuffers(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        if (ld32(rdram, kEntries) == 0)
            list().table = 0;
        g_initWorkBuffers(rdram, ctx, rt);
    }

    void names9000(); // port 9000 (below)

    // 0x1D12C8: the list from the card listing, newest first ("Create New Save" first in the save menu)
    void listSaveSlots(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        List &l = list();
        const uint32_t ra = reg(ctx, 31);
        l.strings[0] = call(rdram, ctx, rt, 0x1F3648u, {ld32(rdram, 0x339A54u), 0});
        l.strings[1] = call(rdram, ctx, rt, 0x1F3648u, {ld32(rdram, 0x339A58u), 0});
        l.strings[2] = call(rdram, ctx, rt, 0x1F3648u, {ld32(rdram, 0x339A50u), 0});
        const uint32_t count = call(rdram, ctx, rt, 0x1D65F8u); // the listing's folder count
        st32(rdram, 0x339B1Cu, count);
        // the folders found (0x38-byte rows at [0x6F8834]: modified time at +8, name at +0x18)
        struct Found
        {
            Row row;
            uint64_t when;
        };
        std::vector<Found> found;
        const uint32_t table = ld32(rdram, 0x6F8834u);
        uint32_t highest = 0;
        for (uint32_t i = 0; table != 0 && i < count && i < 100000u; ++i)
        {
            const uint32_t at = table + i * 0x38u;
            const std::string name = ldStr(rdram, at + 0x18u, 32);
            const uint32_t number = slotNumber(name);
            if (number == 0)
                continue;
            if (sm9000On() && ps2xSaveFilesOn9000() && !ps2xSaveFilesHas9000(number))
                continue; // port 9000: deleted from the list since the game listed the card
            highest = std::max(highest, number);
            // sceMcStDateTime: +1 sec, +2 min, +3 hour, +4 day, +5 month, +6 year
            const uint64_t when = static_cast<uint64_t>(ld16(rdram, at + 8u + 6u)) << 40 | static_cast<uint64_t>(ld8(rdram, at + 8u + 5u)) << 32 |
                                  static_cast<uint64_t>(ld8(rdram, at + 8u + 4u)) << 24 | static_cast<uint64_t>(ld8(rdram, at + 8u + 3u)) << 16 |
                                  static_cast<uint64_t>(ld8(rdram, at + 8u + 2u)) << 8 | ld8(rdram, at + 8u + 1u);
            found.push_back({{name, number}, when});
        }
        std::stable_sort(found.begin(), found.end(), [](const Found &a, const Found &b) {
            return a.when != b.when ? a.when > b.when : a.row.number > b.row.number;
        });
        l.rows.clear();
        const bool saving = ld32(rdram, kMode) == 2u;
        if (saving || found.empty())
            l.rows.push_back({std::string(), saving ? 0u : 1u});
        for (const Found &f : found)
            l.rows.push_back(f.row);
        l.nextNumber = highest + 1;
        l.top = 0;
        l.selected = 0;
        // each line filled once in entry 0 (as the game fills a slot) and kept
        call(rdram, ctx, rt, 0x1D1110u); // ResetEntries (below): the last list's pictures released
        makeTable(rdram, ctx, rt);
        {
            Frame f(ctx, 0x100);
            const uint32_t entry0 = ld32(rdram, kEntries);
            l.lines.clear();
            for (const Row &row : l.rows)
            {
                for (uint32_t b = 0; b < kEntry; ++b)
                    st8(rdram, entry0 + b, 0);
                fillEntry(rdram, ctx, rt, 0, &row, f.at(0), f.at(0x40));
                std::array<uint8_t, kEntry> line{};
                for (uint32_t b = 0; b < kEntry; ++b)
                    line[b] = ld8(rdram, entry0 + b);
                l.lines.push_back(line);
            }
        }
        names9000(); // port 9000: the saves' names on their lines
        sm9000Reset();
        showWindow(rdram, ctx, rt);
        log(std::string(saving ? "save" : "load") + " menu: " + std::to_string(found.size()) + " saves" +
            (saving ? ", a new one would be " + std::to_string(l.nextNumber) + ".sav" : std::string()));
        ctx->pc = ra;
    }

    // up / down along the whole list, the window following
    // port 7206 (12-05 list: "No menu sounds on save screen"): the save / load list and its question windows
    // play the menus' own UI sounds. The game's list (UpdateTextPanel_1D1890, UpdateWindows_1ADDB0) sends none of
    // them; every other menu sends the UI messages the UI sound player (ConstructUiSounds_10FD58) listens to, as
    // PlaySlotSound_1AEB78 does: up / down MsgUi id *0x6B4390 / *0x6B4398, pick *0x6B43B8, back *0x6B43C8, each as
    // a {ref, 0} pair given to 0x1FF460 (skipped for the empty ref *0x701A70 or a ref that is gone).
    // PS2X_7206_OFF=1: silent, as the game
    constexpr uint32_t kUiUp7206 = 0x6B4390u, kUiDown7206 = 0x6B4398u, kUiPick7206 = 0x6B43B8u, kUiBack7206 = 0x6B43C8u;
    bool off7206()
    {
        static const bool v = [] { const char *e = std::getenv("PS2X_7206_OFF"); return e && *e == '1'; }();
        return v;
    }
    void uiSound7206(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt, uint32_t at)
    {
        if (off7206())
            return;
        const uint32_t ref = ld32(rdram, at);
        if (ref == 0 || ref == ld32(rdram, 0x701A70u) || ld32(rdram, ref) == 0)
            return;
        static int s_logs = 0;
        if (s_logs++ < 3)
            log("port 7206: menu sound 0x" + [](uint32_t v) { char b[16]; std::snprintf(b, sizeof b, "%X", v); return std::string(b); }(at) +
                " (PS2X_7206_OFF=1: none, as the game)");
        Frame f(ctx, 16);
        st32(rdram, f.at(0), ref);
        st32(rdram, f.at(4), 0);
        call(rdram, ctx, rt, 0x1FF460u, {f.at(0)});
    }

    void move(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt, int by)
    {
        List &l = list();
        const uint32_t n = static_cast<uint32_t>(l.rows.size());
        if (n == 0)
            return;
        if (n > 1 && by != 0)
            uiSound7206(rdram, ctx, rt, by < 0 ? kUiUp7206 : kUiDown7206); // port 7206
        l.selected = (l.selected + n + static_cast<uint32_t>(by + static_cast<int>(n))) % n;
        const uint32_t top = l.top;
        if (l.selected < l.top)
            l.top = l.selected;
        else if (l.selected >= l.top + windowLines(rdram))
            l.top = l.selected - windowLines(rdram) + 1;
        if (l.top != top)
            showWindow(rdram, ctx, rt);
        else
            highlight(rdram, ctx, rt);
    }

    // port 4306: the window scrolled by one line (no wrapping at the ends). keepRow: the cursor stays on the same
    // line of the window (the wheel: the highlight stays under the mouse); else it goes to the window's edge line
    // it scrolled towards (the scroll arrows / list edges)
    void scrollBy(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt, int by, bool keepRow)
    {
        List &l = list();
        const uint32_t n = static_cast<uint32_t>(l.rows.size());
        const uint32_t win = windowLines(rdram);
        if (n == 0 || by == 0)
            return;
        const uint32_t maxTop = n > win ? n - win : 0u;
        const uint32_t top = l.top;
        const uint32_t selWas7206 = l.selected; // port 7206
        if (by < 0 && l.top > 0)
            --l.top;
        else if (by > 0 && l.top < maxTop)
            ++l.top;
        const uint32_t last = std::min(n, l.top + win) - 1u;
        if (!keepRow)
            l.selected = by < 0 ? l.top : last;
        else if (l.top != top)
            l.selected = by < 0 ? l.selected - 1u : l.selected + 1u; // the same window line
        else if (by < 0 && l.selected > l.top)
            --l.selected; // the list's end: the highlight goes on to its edge line
        else if (by > 0 && l.selected < last)
            ++l.selected;
        l.selected = std::clamp(l.selected, l.top, last);
        if (l.top != top || l.selected != selWas7206)
            uiSound7206(rdram, ctx, rt, by < 0 ? kUiUp7206 : kUiDown7206); // port 7206
        if (l.top != top)
            showWindow(rdram, ctx, rt);
        else
            highlight(rdram, ctx, rt);
    }

    // ---- port 9000 (12-12: "Save delete button and a save name feature and a save copy feature") ----
    // The menu itself (its lines, the name being typed, the names on disk) is plain C in ps2x_save_manage_9000.c;
    // here it is joined to the list: the buttons read, its lines shown in the window, and the copy / delete / name
    // done on the list's rows and the save files (2400). Only while the save files replace the card.

    // the button names for the help lines: the controller kind (7910), which faces are ACCEPT / CANCEL
    // (*0x339230 / *0x339234), the options face (Square unless that is ACCEPT / CANCEL), the keyboard used last (3402)
    int optionsFace9000(uint8_t *rdram)
    {
        const uint32_t a = ld32(rdram, 0x339230u) < 4u ? ld32(rdram, 0x339230u) : 0u;
        const uint32_t c = ld32(rdram, 0x339234u) < 4u ? ld32(rdram, 0x339234u) : 1u;
        for (uint32_t f : {2u, 3u, 0u, 1u})
            if (f != a && f != c)
                return static_cast<int>(f);
        return 2;
    }
    // a face the game means as the one the player presses (port 7930: the Japanese game swaps cross and circle)
    int physicalFace9000(uint8_t *rdram, int face)
    {
        if (ld32(rdram, 0x33EAECu) == 0u)
            return face;
        return face == 0 ? 3 : (face == 3 ? 0 : face);
    }
    Sm9000Names buttonNames9000(uint8_t *rdram)
    {
        Sm9000Names n{};
        n.kind = ps2xPadIconKind7910();
        n.acceptFace = physicalFace9000(rdram, ld32(rdram, 0x339230u) < 4u ? static_cast<int>(ld32(rdram, 0x339230u)) : 0);
        n.cancelFace = physicalFace9000(rdram, ld32(rdram, 0x339234u) < 4u ? static_cast<int>(ld32(rdram, 0x339234u)) : 1);
        n.optionsFace = physicalFace9000(rdram, optionsFace9000(rdram));
        n.keyboardLast = g_ps2xLastInput3402.load(std::memory_order_relaxed) == 1 ? 1 : 0;
        return n;
    }

    // a line's text (its first 0x40 bytes: 31 wide letters and the end)
    void lineText9000(std::array<uint8_t, kEntry> &line, const std::string &text)
    {
        const size_t n = std::min<size_t>(text.size(), SM9000_LINE_MAX);
        for (size_t i = 0; i < 0x40u; i += 2)
            line[i] = line[i + 1] = 0;
        for (size_t i = 0; i < n; ++i)
            line[i * 2] = static_cast<uint8_t>(text[i]);
    }
    // the game's own text for save N's line (as fillEntry makes it: "game" when it holds a game, else "data")
    void gameText9000(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt, std::array<uint8_t, kEntry> &line, uint32_t number)
    {
        const List &l = list();
        uint32_t holds;
        std::memcpy(&holds, line.data() + 0x124u, 4);
        Frame f(ctx, 0x80);
        st16(rdram, f.at(0), 0);
        call(rdram, ctx, rt, 0x314E00u, {f.at(0), holds != 0 ? l.strings[2] : l.strings[1], number}); // sprintfWide
        for (uint32_t b = 0; b < 0x40u; ++b)
            line[b] = ld8(rdram, f.at(0) + b);
        line[0x3E] = line[0x3F] = 0;
    }

    // every save's name read (N.name beside N.sav) and shown on its line
    void names9000()
    {
        if (!sm9000On() || !ps2xSaveFilesOn9000())
            return;
        List &l = list();
        const std::string dir = ps2xSaveFilesDir9000();
        int named = 0;
        for (size_t r = 0; r < l.rows.size() && r < l.lines.size(); ++r)
        {
            Row &row = l.rows[r];
            if (row.name.empty() || row.number == 0)
                continue;
            char name[SM9000_NAME_MAX + 1];
            sm9000NameGet(dir.c_str(), row.number, name, static_cast<int>(sizeof name));
            row.label = name;
            if (!row.label.empty())
            {
                lineText9000(l.lines[r], row.label);
                ++named;
            }
        }
        if (named)
            log("port 9000: " + std::to_string(named) + " named saves");
    }

    // the window while the menu is up: every line a copy of the cursor's save (its picture and details stay on the
    // right) with the menu's text, the menu's line highlighted
    void showMenu9000(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        const List &l = list();
        if (l.selected >= l.lines.size())
            return;
        char lines[SM9000_LINES][SM9000_LINE_MAX + 1];
        int cursor = 0;
        const Sm9000Names n = buttonNames9000(rdram);
        sm9000Lines(&n, lines, &cursor);
        const uint32_t table = ld32(rdram, kEntries), win = windowLines(rdram);
        for (uint32_t k = 0; k < win; ++k)
        {
            std::array<uint8_t, kEntry> line = l.lines[l.selected];
            lineText9000(line, k < SM9000_LINES ? std::string(lines[k]) : std::string());
            for (uint32_t b = 0; b < kEntry; ++b)
                st8(rdram, table + k * kEntry + b, line[b]);
        }
        if (cursor < 0 || static_cast<uint32_t>(cursor) >= win)
            cursor = 0;
        st32(rdram, kCursor, static_cast<uint32_t>(cursor));
        st16(rdram, ld32(rdram, kHighlight), 0);
        call(rdram, ctx, rt, 0x314E00u, {ld32(rdram, kHighlight), 0x6A0CB0u, table + static_cast<uint32_t>(cursor) * kEntry});
    }

    // the window's top so the cursor's row is in it
    void keepInWindow9000(uint8_t *rdram)
    {
        List &l = list();
        const uint32_t n = static_cast<uint32_t>(l.rows.size()), win = windowLines(rdram);
        if (n == 0)
        {
            l.selected = l.top = 0;
            return;
        }
        l.selected = std::min(l.selected, n - 1u);
        const uint32_t maxTop = n > win ? n - win : 0u;
        if (l.selected < l.top)
            l.top = l.selected;
        else if (l.selected >= l.top + win)
            l.top = l.selected - win + 1u;
        l.top = std::min(l.top, maxTop);
    }

    void name9000(const std::string &label)
    {
        List &l = list();
        if (l.selected >= l.rows.size() || l.rows[l.selected].name.empty())
            return;
        Row &row = l.rows[l.selected];
        if (!sm9000NameSet(ps2xSaveFilesDir9000().c_str(), row.number, label.c_str()))
        {
            log("port 9000: could not write " + std::to_string(row.number) + ".name");
            return;
        }
        row.label = label;
        log("port 9000: " + std::to_string(row.number) + ".sav named \"" + label + "\"");
    }

    void copy9000(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        List &l = list();
        if (l.selected >= l.rows.size() || l.selected >= l.lines.size() || l.rows[l.selected].name.empty())
            return;
        const Row from = l.rows[l.selected];
        uint32_t to = l.nextNumber;
        while (ps2xSaveFilesHas9000(to))
            ++to;
        if (!ps2xSaveFilesCopy9000(from.number, to))
            return;
        sm9000NameCopy(ps2xSaveFilesDir9000().c_str(), from.number, to);
        l.nextNumber = to + 1u;
        Row row{std::string(kPrefix) + std::to_string(to), to, from.label};
        std::array<uint8_t, kEntry> line = l.lines[l.selected];
        for (uint32_t b = 0; b < 0x20u; ++b) // its folder's name (+0x40), as the game's load / save use it
            line[0x40u + b] = b < row.name.size() ? static_cast<uint8_t>(row.name[b]) : 0u;
        if (row.label.empty())
            gameText9000(rdram, ctx, rt, line, to);
        else
            lineText9000(line, row.label);
        // the copy goes just above the original (the list is newest first; the copy has its times and the higher
        // number) and the cursor goes onto it
        l.rows.insert(l.rows.begin() + l.selected, row);
        l.lines.insert(l.lines.begin() + l.selected, line);
        keepInWindow9000(rdram);
    }

    void delete9000(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        List &l = list();
        if (l.selected >= l.rows.size() || l.selected >= l.lines.size() || l.rows[l.selected].name.empty())
            return;
        const Row row = l.rows[l.selected];
        char stamp[32];
        sm9000Stamp(stamp, static_cast<int>(sizeof stamp));
        if (!ps2xSaveFilesDelete9000(row.number, stamp))
            return;
        sm9000NameBackup(ps2xSaveFilesDir9000().c_str(), row.number, stamp);
        uint32_t picture;
        std::memcpy(&picture, l.lines[l.selected].data() + 0x128u, 4);
        l.rows.erase(l.rows.begin() + l.selected);
        l.lines.erase(l.lines.begin() + l.selected);
        // its picture released, unless a copy's line still shows the same one
        bool shared = false;
        for (const auto &line : l.lines)
        {
            uint32_t p;
            std::memcpy(&p, line.data() + 0x128u, 4);
            shared = shared || p == picture;
        }
        const uint32_t table = ld32(rdram, kEntries);
        for (uint32_t k = 0; table != 0 && k < windowLines(rdram); ++k)
            if (ld32(rdram, table + k * kEntry + 0x128u) == picture)
                st32(rdram, table + k * kEntry + 0x128u, 0); // (the window is written again below)
        if (picture != 0 && !shared)
            releaseCall(rdram, ctx, rt, 0x228388u, {picture});
        // the load menu with no save left shows the game's "no data" line, as at the start
        if (l.rows.empty())
        {
            l.rows.push_back({std::string(), 1u, std::string()});
            Frame f(ctx, 0x100);
            const uint32_t entry0 = ld32(rdram, kEntries);
            for (uint32_t b = 0; b < kEntry; ++b)
                st8(rdram, entry0 + b, 0);
            fillEntry(rdram, ctx, rt, 0, &l.rows[0], f.at(0), f.at(0x40));
            std::array<uint8_t, kEntry> line{};
            for (uint32_t b = 0; b < kEntry; ++b)
                line[b] = ld8(rdram, entry0 + b);
            l.lines.push_back(line);
        }
        keepInWindow9000(rdram);
    }

    // updateTextPanel, each tick before the list's own buttons: true when the menu took the tick
    bool manage9000(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        if (!sm9000On() || !ps2xSaveFilesOn9000())
            return false;
        List &l = list();
        const int mode = sm9000Mode();
        // the buttons, as the player presses them (PS2 bits): the controllers alone while a name is typed (the
        // keyboard types it), else the controllers and the keyboard
        static uint32_t s_prevController = 0, s_prevAll = 0;
        const uint32_t controller = sm9000PadController(), all = sm9000PadAll();
        const uint32_t newController = controller & ~s_prevController, newAll = all & ~s_prevAll;
        s_prevController = controller;
        s_prevAll = all;
        const uint32_t held = mode == SM9000_NAMING ? controller : all, pressed = mode == SM9000_NAMING ? newController : newAll;
        static const uint32_t kFace9000[4] = {0x4000u, 0x1000u, 0x8000u, 0x2000u}; // cross, triangle, square, circle
        const Sm9000Names names = buttonNames9000(rdram);
        const auto logical = [&](uint32_t b) {
            unsigned v = 0;
            if (b & 0x0010u) v |= SM9000_B_UP;
            if (b & 0x0040u) v |= SM9000_B_DOWN;
            if (b & 0x0080u) v |= SM9000_B_LEFT;
            if (b & 0x0020u) v |= SM9000_B_RIGHT;
            if (b & kFace9000[names.acceptFace & 3]) v |= SM9000_B_ACCEPT;
            if (b & kFace9000[names.cancelFace & 3]) v |= SM9000_B_CANCEL;
            if (b & kFace9000[names.optionsFace & 3]) v |= SM9000_B_OPTIONS;
            return v;
        };
        Sm9000In in{};
        in.pressed = logical(pressed);
        in.held = logical(held);
        in.mouseLine = -1;
        if (mode != SM9000_NONE) // the mouse: the menu's (else the list's own, below)
        {
            SaveListMouse &sm = saveMouse();
            std::lock_guard<std::mutex> lock(sm.m);
            in.mouseLine = sm.line;
            in.mousePick = sm.pick ? 1 : 0;
            in.mouseBack = sm.back ? 1 : 0;
            sm.line = -1;
            sm.pick = sm.back = false;
            sm.wheel = 0;
        }
        const bool onSave = l.selected < l.rows.size() && l.selected < l.lines.size() && !l.rows[l.selected].name.empty();
        in.onSave = onSave ? 1 : 0;
        in.busy = ld32(rdram, 0x339B48u) != 0 ? 1 : 0;
        in.number = onSave ? l.rows[l.selected].number : 0u;
        in.name = onSave ? l.rows[l.selected].label.c_str() : "";
        in.nowMs = steadyMs();
        Sm9000Out out{};
        sm9000Tick(&in, &out);
        switch (out.action)
        {
        case SM9000_ACT_SHOW:
            showMenu9000(rdram, ctx, rt);
            if (mode == SM9000_NONE)
                uiSound7206(rdram, ctx, rt, kUiPick7206);
            else if (in.pressed & (SM9000_B_UP | SM9000_B_DOWN))
                uiSound7206(rdram, ctx, rt, (in.pressed & SM9000_B_UP) ? kUiUp7206 : kUiDown7206);
            break;
        case SM9000_ACT_BACK:
            uiSound7206(rdram, ctx, rt, kUiBack7206);
            showWindow(rdram, ctx, rt);
            break;
        case SM9000_ACT_NAME:
            uiSound7206(rdram, ctx, rt, kUiPick7206);
            name9000(out.name);
            if (l.selected < l.lines.size())
            {
                if (l.rows[l.selected].label.empty())
                    gameText9000(rdram, ctx, rt, l.lines[l.selected], l.rows[l.selected].number);
                else
                    lineText9000(l.lines[l.selected], l.rows[l.selected].label);
            }
            showWindow(rdram, ctx, rt);
            break;
        case SM9000_ACT_COPY:
            uiSound7206(rdram, ctx, rt, kUiPick7206);
            copy9000(rdram, ctx, rt);
            showWindow(rdram, ctx, rt);
            break;
        case SM9000_ACT_DELETE:
            uiSound7206(rdram, ctx, rt, kUiPick7206);
            delete9000(rdram, ctx, rt);
            showWindow(rdram, ctx, rt);
            break;
        default:
            break;
        }
        return mode != SM9000_NONE || sm9000Mode() != SM9000_NONE || out.action != SM9000_ACT_NONE;
    }

    // 0x1D1890 UpdateTextPanel (buttons, f12 dt): the game's, with up / down along the list
    void updateTextPanel(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        const uint32_t ra = reg(ctx, 31);
        const auto ret = [&](uint32_t v0) {
            setReg(ctx, 2, v0);
            ctx->pc = ra;
        };
        uint32_t buttons = reg(ctx, 4);
        const float dt = ctx->f[12];
        constexpr uint32_t shown = 0x339A68u, speed = 0x339A64u, fade = 0x339A60u;
        if (ld32(rdram, kEntries) == 0)
            return ret(0x340000u);
        if (ld32(rdram, shown) == 0 && 0.0f <= ldf(rdram, speed) && call(rdram, ctx, rt, 0x180F90u) != 0)
        {
            st32(rdram, shown, 1);
            call(rdram, ctx, rt, 0x180E70u);
        }
        const float s = ldf(rdram, speed);
        const float sum = ldf(rdram, fade) + dt * ldf(rdram, 0x339A5Cu) * s;
        const auto stf = [&](uint32_t a, float v) {
            uint32_t b;
            std::memcpy(&b, &v, 4);
            st32(rdram, a, b);
        };
        stf(fade, sum);
        if (1.0f <= sum)
        {
            stf(fade, 1.0f);
            st32(rdram, speed, 0);
        }
        else if (sum <= 0.0f)
        {
            stf(speed, 0.0f);
            stf(fade, 0.0f);
            call(rdram, ctx, rt, 0x1D1110u); // the panel closes, as the game's does
            call(rdram, ctx, rt, 0x2022E0u, {ld32(rdram, kEntries)});
            list().table = 0; // freed
            st32(rdram, 0x339B1Cu, 0);
            st32(rdram, kEntries, 0);
            call(rdram, ctx, rt, 0x2022E0u, {ld32(rdram, kHighlight)});
            st32(rdram, kHighlight, 0);
            releaseCall(rdram, ctx, rt, 0x228388u, {ld32(rdram, 0x339B10u)});
            st32(rdram, 0x339B10u, 0);
            sm9000Reset(); // port 9000
            return ret(0);
        }
        // port 9000: the name / copy / delete menu has the list while it is up (and opens on the options button)
        if (manage9000(rdram, ctx, rt))
            return ret(0);
        // port 4302: the mouse, as the keys: a line under it (in the window) becomes the cursor's. port 4306: a click
        // on it moves the cursor there and then presses ACCEPT's pad button (as a pad's cross would, so it reaches
        // whatever the game asks next too); back presses CANCEL's; the wheel scrolls the list a line (the highlight
        // stays under the mouse, no wrapping); resting on a scroll arrow / past the first or last line scrolls it
        // a line every 0.15 s. Nothing moves while the game is busy with a picked line (*0x339B48: its question up).
        {
            int line = -1, wheel = 0, edge = 0;
            bool pick = false, back = false;
            {
                SaveListMouse &sm = saveMouse();
                std::lock_guard<std::mutex> lock(sm.m);
                line = sm.line;
                pick = sm.pick;
                back = sm.back;
                wheel = sm.wheel;
                edge = steadyMs() - sm.edgeMs < 200 ? sm.edge : 0;
                sm.line = -1;
                sm.pick = sm.back = false;
                sm.wheel = 0;
            }
            const bool busyNow = ld32(rdram, 0x339B48u) != 0;
            static int64_t s_edgeMs = 0;
            const List &l = list();
            if (!busyNow)
            {
                if (wheel != 0)
                    scrollBy(rdram, ctx, rt, wheel > 0 ? -1 : 1, true);
                // port 4308 (11-25: "it doesn't scroll down well enough"): +-1 = an arrow or past the list's
                // edge: a line every 0.1 s; +-2 = resting on the window's first / last line while there's more that
                // way: after 0.35 s, a line every 0.12 s (the highlight stays on that line, under the mouse)
                static int s_edgeWas = 0;
                static int64_t s_edgeSince = 0;
                const int64_t now = steadyMs();
                if (edge != s_edgeWas)
                {
                    s_edgeWas = edge;
                    s_edgeSince = now;
                }
                const int by = edge > 0 ? 1 : (edge < 0 ? -1 : 0);
                const bool more = by < 0 ? l.top > 0 : (by > 0 && l.top + windowLines(rdram) < l.rows.size());
                const bool fast = edge == 1 || edge == -1;
                if (saveScrollHeld8609())
                {
                    // port 8609: edge is only +-1 while the left button is held on an arrow: one line at the press,
                    // then (still held) a line every 0.1 s after 0.35 s, like a held key
                    static bool s_first8609 = false;
                    if (by == 0)
                        s_first8609 = true;
                    else if (s_first8609 || (now - s_edgeSince >= 350 && now - s_edgeMs >= 100))
                    {
                        s_first8609 = false;
                        s_edgeMs = now;
                        scrollBy(rdram, ctx, rt, by, false);
                    }
                }
                else if (by != 0 && (fast || more) && (fast || now - s_edgeSince >= 350) && now - s_edgeMs >= (fast ? 100 : 120))
                {
                    s_edgeMs = now;
                    scrollBy(rdram, ctx, rt, by, false);
                }
                const uint32_t cur = ld32(rdram, kCursor);
                if (!fast && line >= 0 && static_cast<uint32_t>(line) < windowLines(rdram) &&
                    l.top + static_cast<uint32_t>(line) < l.rows.size() && static_cast<uint32_t>(line) != cur)
                    move(rdram, ctx, rt, line - static_cast<int>(cur));
            }
            if (pick && !busyNow)
                ps2xMouseQueue(ps2xMouseAcceptButton(rdram));
            if (back)
                ps2xMouseQueue(ps2xMouseCancelButton(rdram));
            static int s_logged = 0, s_loggedKeys = 0;
            if ((pick || back) && s_loggedKeys++ < 200)
                log(std::string("mouse:") + (pick ? (busyNow ? " click (left alone: the game is busy)" : " click = ACCEPT pressed") : "") +
                    (back ? " back = CANCEL pressed" : "") + ", cursor " + std::to_string(ld32(rdram, kCursor)) + ", row " +
                    std::to_string(l.selected) + " of " + std::to_string(l.rows.size()) + " (port 4306)");
            else if ((line >= 0 || wheel != 0) && s_logged++ < 60)
                log("mouse: line " + std::to_string(line) + (wheel ? " wheel" : "") + ", cursor now " +
                    std::to_string(ld32(rdram, kCursor)) + ", top " + std::to_string(l.top) + " (port 4302)");
            static int s_lastEdge = 0;
            if (edge != s_lastEdge && s_logged < 120)
            {
                ++s_logged;
                log("mouse: edge scroll " + std::to_string(edge) + ", top " + std::to_string(l.top) + " (port 4306)");
            }
            s_lastEdge = edge;
        }
        if (buttons & 1u)
            move(rdram, ctx, rt, -1);
        if (buttons & 2u)
            move(rdram, ctx, rt, 1);
        if (const uint32_t busy = ld32(rdram, 0x339B48u))
            return ret(busy);
        if (buttons & 0x20u)
        {
            uiSound7206(rdram, ctx, rt, kUiPick7206); // port 7206
            call(rdram, ctx, rt, 0x1D11C8u, {ld32(rdram, kCursor)}); // picks the line (Title_1D11C8, below)
        }
        if (const uint32_t busy = ld32(rdram, 0x339B48u))
            return ret(busy);
        if (!(buttons & 0x80u))
            return ret(0);
        uiSound7206(rdram, ctx, rt, kUiBack7206); // port 7206
        call(rdram, ctx, rt, 0x1D1770u, {0}); // EndScene_1D1770: back
        ret(reg(ctx, 2));
    }

    // 0x1D1110 ResetEntries: the window's entries cleared as the game clears its ten, and every kept line's picture
    // released (0x228388) once
    void resetEntries(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        const uint32_t ra = reg(ctx, 31);
        List &l = list();
        std::vector<uint32_t> pictures;
        for (const auto &line : l.lines)
        {
            uint32_t p;
            std::memcpy(&p, line.data() + 0x128u, 4);
            if (p != 0 && std::find(pictures.begin(), pictures.end(), p) == pictures.end())
                pictures.push_back(p);
        }
        l.lines.clear();
        const uint32_t table = ld32(rdram, kEntries);
        for (uint32_t k = 0; table != 0 && k < windowLines(rdram); ++k)
        {
            const uint32_t e = table + k * kEntry;
            st32(rdram, e + 0x60u, 0);
            st8(rdram, e + 0x40u, 0);
            st16(rdram, e + 0x64u, 0);
            st16(rdram, e + 0xA4u, 0);
            st16(rdram, e + 0xE4u, 0);
            const uint32_t p = ld32(rdram, e + 0x128u);
            if (p != 0 && std::find(pictures.begin(), pictures.end(), p) == pictures.end())
                pictures.push_back(p);
            st32(rdram, e + 0x128u, 0);
        }
        for (uint32_t p : pictures)
            releaseCall(rdram, ctx, rt, 0x228388u, {p});
        ctx->pc = ra;
    }

    // the scroll arrows' size, in the menu's 512 x 512 units: how far left of the lines' left edge their middle is,
    // their width and height, and the bars they are made of
    // (2406: kArrowGap 12 -> 3, centred between the paper's left edge and the red margin line, from the
    // 11-21 11:23 PM screenshot: the arrow sat ~39 px left of that middle, 43 px = 10 units wide)
    constexpr float kArrowGap = 3.0f, kArrowWidth = 10.0f, kArrowHeight = 7.0f;
    constexpr int kArrowBars = 5;
    bool arrowsOn()
    {
        static const bool on = [] {
            const char *e = std::getenv("PS2X_SAVE_ARROWS");
            return !(e && e[0] == '0');
        }();
        return on;
    }

    // 0x1D1AC8 DrawSaveList (view): the game's (decomp/src/001d1ac8_DrawSaveList_1D1AC8.cpp), with the window's lines
    void drawSaveList(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        const uint32_t ra = reg(ctx, 31);
        const auto finish = [&](uint32_t v0) {
            setReg(ctx, 2, v0);
            ctx->pc = ra;
        };
        const uint32_t view = reg(ctx, 4);
        // 2405: the drawing calls may wait for the GS (the RenderWare driver sends a full packet buffer through the
        // frame turn): they are stopped at checkpoints and wait in place, as releaseCall's
        ++t_drawing;
        struct Drawing
        {
            ~Drawing() { --t_drawing; }
        } drawing;
        constexpr uint32_t kFade = 0x339A60u, kHooks = 0x730FD8u, kTag = 0x2173B0u, kText = 0x2172B0u;
        if (ld32(rdram, kEntries) == 0)
            return finish(0u);
        Frame frame(ctx, 0x4A0); // (port 13000: 0x430 -> 0x4A0, the Edit set's box and text at sp + 0x430 / 0x440)
        const uint32_t sp = frame.at(0);
        const auto stf = [&](uint32_t a, float v) {
            uint32_t b;
            std::memcpy(&b, &v, 4);
            st32(rdram, a, b);
        };
        const auto cvtws = [](float a) {
            uint32_t bits;
            std::memcpy(&bits, &a, 4);
            return ((bits >> 23) & 0xFFu) >= 158u ? ((bits >> 31) ? static_cast<int32_t>(0x80000000u) : 0x7FFFFFFF) : static_cast<int32_t>(a);
        };
        const auto entry = [&]() { return ld32(rdram, kEntries) + ld32(rdram, kCursor) * kEntry; };
        const auto hash = [&](uint32_t name) { return call(rdram, ctx, rt, 0x1F3648u, {name, 0u}); };
        const uint32_t text = call(rdram, ctx, rt, 0x216EA0u, {0u}); // GetCurrent702D34
        // the two colours, their alpha faded
        const float fade = ldf(rdram, kFade);
        const uint32_t colour = sp + 0x110u, current = sp + 0x120u;
        st32(rdram, colour, ld32(rdram, 0x6A0D60u));
        st32(rdram, current, ld32(rdram, 0x6A0D68u));
        const float scale = FPU_DIV_S(1.0f, ldf(rdram, view + 0x80u));
        st8(rdram, colour + 3u, static_cast<uint8_t>(cvtws(FPU_MUL_S(FPU_CVT_S_W(ld8(rdram, colour + 3u)), fade))));
        st8(rdram, current + 3u, static_cast<uint8_t>(cvtws(FPU_MUL_S(FPU_CVT_S_W(ld8(rdram, current + 3u)), fade))));
        // render states 9 14 6 8 2 12 10 11 kept (the game reads them into its frame and doesn't put them back)
        const uint32_t states[8] = {9u, 0xEu, 6u, 8u, 2u, 0xCu, 0xAu, 0xBu};
        for (uint32_t k = 0; k < 8u; ++k)
            call(rdram, ctx, rt, ld32(rdram, kHooks + 0x14u), {states[k], sp + 0x360u + 4u * k});
        const uint32_t sets[7][2] = {{9u, 2u}, {0xEu, 0u}, {6u, 0u}, {8u, 0u}, {0xCu, 1u}, {0xAu, 5u}, {0xBu, 6u}};
        for (const auto &st : sets)
            call(rdram, ctx, rt, ld32(rdram, kHooks + 0x10u), {st[0], st[1]});
        // the backdrop
        st32(rdram, sp + 0x140u, 0x00FFFFFFu | static_cast<uint32_t>(static_cast<uint8_t>(cvtws(FPU_MUL_S(ldf(rdram, kFade), 255.0f)))) << 24);
        st32(rdram, sp + 0x130u, ld32(rdram, sp + 0x140u));
        call(rdram, ctx, rt, ld32(rdram, kHooks + 0x10u), {1u, ld32(rdram, 0x339B10u)});
        const auto quad = [&](float x, float y, float w, float h) {
            ctx->f[12] = x;
            ctx->f[13] = y;
            ctx->f[14] = w;
            ctx->f[15] = h;
            ctx->f[16] = ldf(rdram, kHooks + 8u);
            ctx->f[17] = scale;
            ctx->f[18] = 0.0f;
            ctx->f[19] = 0.0f;
            stf(sp + 8u, 1.0f);
            stf(sp, 1.0f);
            call(rdram, ctx, rt, 0x1B38A8u, {sp + 0x10u, sp + 0x130u, 0u}); // SetSpriteQuad_1B38A8
            return call(rdram, ctx, rt, 0x1B3FE0u, {sp + 0x10u, 4u});        // CallHook730FF8_4
        };
        quad(0.0f, 0.0f, 512.0f, 512.0f);
        // the layout, the headers and the current entry's tag and texts
        const uint32_t layout = ld32(rdram, ld32(rdram, 0x33830Cu) + 0x198u) != 0 ? 0x339AC0u : 0x339A70u;
        const uint32_t head0 = sp + 0x150u, head1 = sp + 0x250u;
        call(rdram, ctx, rt, 0x314E00u, {head0, 0x6A0D58u, hash(ld32(rdram, 0x339B28u))});
        call(rdram, ctx, rt, 0x314E00u, {head1, 0x6A0D58u, hash(ld32(rdram, 0x339B2Cu))});
        if (const uint32_t tag = ld32(rdram, entry() + 0x60u))
        {
            ctx->f[12] = 11.0f;
            call(rdram, ctx, rt, kTag, {text, tag, layout + 0x20u, colour, 0u});
            call(rdram, ctx, rt, 0x317630u, {head0, entry() + 0xA4u}); // StrCat16
            call(rdram, ctx, rt, 0x317630u, {head1, entry() + 0xE4u});
        }
        const uint32_t title = hash(ld32(rdram, 0x339B14u));
        ctx->f[12] = 14.0f;
        call(rdram, ctx, rt, kText, {text, title, layout, colour});
        const uint32_t sub = hash(ld32(rdram, 0x339B24u));
        ctx->f[12] = 11.0f;
        call(rdram, ctx, rt, kText, {text, sub, layout + 0x18u, colour});
        ctx->f[12] = 11.0f;
        call(rdram, ctx, rt, kText, {text, head0, layout + 0x30u, colour});
        ctx->f[12] = 11.0f;
        call(rdram, ctx, rt, kText, {text, head1, layout + 0x38u, colour});
        // port 4302: where the lines are, for the mouse
        {
            SaveListMouse &sm = saveMouse();
            std::lock_guard<std::mutex> lock(sm.m);
            sm.drawnMs = steadyMs();
            sm.x0 = ldf(rdram, layout + 8u);
            sm.y0 = ldf(rdram, layout + 0xCu);
            sm.step = ldf(rdram, layout + 0x14u);
            sm.picX = ldf(rdram, layout + 0x40u);
            sm.lines = windowLines(rdram);
            sm.cursor = ld32(rdram, kCursor);
        }
        // port 9010 (12-12 on 9009: the edit menu's lines "need to not be transparent either"): while the
        // name / copy / delete menu, the delete question or the naming screen is up (its text is in the window's
        // lines), the lines get their colours at full alpha (RenderWare's 255) x the fade, kept in this frame at
        // sp + 0x3EC (the lines' grey, as 9008's hint) and sp + 0x3E4 (the current line's). PS2X_9010_OFF=1: as 9009
        static const bool s_on9010 = [] { const char *e = std::getenv("PS2X_9010_OFF"); return !(e && e[0] == '1'); }();
        static const bool s_on9005c = [] { const char *e = std::getenv("PS2X_9005_OFF"); return !(e && e[0] == '1'); }();
        uint32_t lineColour = colour, lineCurrent = current;
        if (s_on9010 && s_on9005c && sm9000On() && ps2xSaveFilesOn9000() && sm9000Mode() != SM9000_NONE)
        {
            const uint32_t a9010 = static_cast<uint32_t>(std::lround(255.0f * std::clamp(fade, 0.0f, 1.0f))) << 24;
            lineColour = sp + 0x3ECu;
            lineCurrent = sp + 0x3E4u;
            st32(rdram, lineColour, (ld32(rdram, 0x6A0D60u) & 0x00FFFFFFu) | a9010);
            st32(rdram, lineCurrent, (ld32(rdram, 0x6A0D68u) & 0x00FFFFFFu) | a9010);
        }
        // the window's lines, one line apart
        const uint32_t at = sp + 0x350u;
        for (uint32_t k = 0; k < 16u; k += 4u)
            st32(rdram, at + k, ld32(rdram, layout + 8u + k));
        for (uint32_t i = 0; i < windowLines(rdram); ++i)
        {
            uint32_t name = ld32(rdram, kEntries) + kEntry * i, col = lineColour;
            if (ld32(rdram, kCursor) == i)
            {
                name = ld32(rdram, kHighlight);
                col = lineCurrent;
            }
            ctx->f[12] = 14.0f;
            call(rdram, ctx, rt, kTag, {text, name, at, col, 1u});
            stf(at + 4u, FPU_ADD_S(ldf(rdram, at + 4u), ldf(rdram, layout + 0x14u)));
        }
        // 2404: scroll arrows in the left margin, an up arrow on the first line while there are lines above the
        // window and a down arrow on the last line while there are lines below it. Each is a small triangle made of
        // flat bars (no texture), black (2406) with the lines' alpha, so it fades with the panel. PS2X_SAVE_ARROWS=0 hides them.
        {
            const List &l = list();
            const uint32_t lines = windowLines(rdram);
            const bool up = l.top > 0, down = l.top + lines < l.rows.size();
            if ((up || down) && arrowsOn())
            {
                const uint32_t black = ld32(rdram, colour) & 0xFF000000u; // 2406: black, the lines' faded alpha
                // 2407: the backdrop's white is put back after (the save's picture below is drawn with it; left
                // black / grey it came out dark)
                const uint32_t white130 = ld32(rdram, sp + 0x130u), white140 = ld32(rdram, sp + 0x140u);
                st32(rdram, sp + 0x130u, black);
                st32(rdram, sp + 0x140u, black);
                call(rdram, ctx, rt, ld32(rdram, kHooks + 0x10u), {1u, 0u}); // no texture
                const float x0 = ldf(rdram, layout + 8u), y0 = ldf(rdram, layout + 0xCu), step = ldf(rdram, layout + 0x14u);
                const float cx = x0 - kArrowGap, bar = kArrowHeight / static_cast<float>(kArrowBars);
                const auto arrow = [&](float lineY, bool pointsUp) {
                    const float top = lineY + (step - kArrowHeight) * 0.5f;
                    for (int b = 0; b < kArrowBars; ++b)
                    {
                        const int widthStep = pointsUp ? b + 1 : kArrowBars - b;
                        const float w = kArrowWidth * static_cast<float>(widthStep) / static_cast<float>(kArrowBars);
                        quad(cx - w * 0.5f, top + bar * static_cast<float>(b), w, bar);
                    }
                };
                if (saveScrollHeld8609())
                {
                    // port 8609 (12-12: "make them look better and bigger"): our own drawing, no game art.
                    // Each arrow is a smooth triangle of 24 thin bars, about 1.6x the old size (up to 3/4 of a line
                    // high), centred in the left margin a little further out so it clears the words. Black, red
                    // while the mouse is over it, dark red while held down; the lines' faded alpha throughout.
                    int hover = 0;
                    bool down8609 = false; // the left button held on an arrow (the mouse side says edge only then)
                    {
                        SaveListMouse &sm = saveMouse();
                        std::lock_guard<std::mutex> lock(sm.m);
                        if (steadyMs() - sm.hoverMs8609 < 200)
                            hover = sm.hover8609;
                        down8609 = steadyMs() - sm.edgeMs < 200 && sm.edge != 0;
                    }
                    const uint32_t alpha = black;
                    const uint32_t red = alpha | 0x000020C8u;  // RGBA bytes: R 0xC8, G 0x20, B 0
                    const uint32_t held = alpha | 0x00001090u; // R 0x90, G 0x10
                    float h = 11.0f;
                    if (h > step * 0.75f)
                        h = step * 0.75f;
                    const float w = h * 1.45f;
                    const float mid = x0 - 4.0f;
                    const int bars = 24;
                    const float barH = h / (float)bars;
                    for (int which = -1; which <= 1; which += 2)
                    {
                        if ((which < 0 && !up) || (which > 0 && !down))
                            continue;
                        uint32_t c = alpha;
                        if (hover == which)
                            c = down8609 ? held : red;
                        st32(rdram, sp + 0x130u, c);
                        st32(rdram, sp + 0x140u, c);
                        const float lineY = which < 0 ? y0 : y0 + step * (float)(lines - 1u);
                        const float top = lineY + (step - h) * 0.5f;
                        for (int b = 0; b < bars; ++b)
                        {
                            // the bar's width grows from the point: (b + 0.5) / bars of the full width
                            const int fromPoint = which < 0 ? b : bars - 1 - b;
                            const float bw = w * ((float)fromPoint + 0.5f) / (float)bars;
                            quad(mid - bw * 0.5f, top + barH * (float)b, bw, barH + 0.05f);
                        }
                    }
                }
                else
                {
                    if (up)
                        arrow(y0, true);
                    if (down)
                        arrow(y0 + step * static_cast<float>(lines - 1u), false);
                }
                call(rdram, ctx, rt, ld32(rdram, kHooks + 0x10u), {1u, ld32(rdram, 0x339B10u)}); // the backdrop's again
                st32(rdram, sp + 0x130u, white130);
                st32(rdram, sp + 0x140u, white140);
            }
        }
        // port 9000: under the list, on a save's line: "Square: Name, Copy, Delete" (the button / key of the
        // controller or keyboard used last), in the lines' colour and fade
        if (sm9000On() && ps2xSaveFilesOn9000())
        {
            const List &l9000 = list();
            char hint[48];
            const Sm9000Names n9000 = buttonNames9000(rdram);
            sm9000Hint(&n9000, hint, static_cast<int>(sizeof hint));
            // port 9003 (12-12: "don't see button prompts"): shown on every line (the cursor starts on "Create
            // New Save", where 9000 showed nothing). PS2X_9003_OFF=1: on a save's line only
            static const bool s_on9003 = [] { const char *e = std::getenv("PS2X_9003_OFF"); return !(e && e[0] == '1'); }();
            if (hint[0] && (s_on9003 || (l9000.selected < l9000.rows.size() && !l9000.rows[l9000.selected].name.empty())))
            {
                // port 9005 (12-12: "the controls don't show up"): the hint's text and place live in this
                // function's own frame (sp + 0x380 .., unused by the game's), as its headers do (sp + 0x150): the game
                // draws the text later from the pointer, and 9000's short frame below was already reused by then.
                // PS2X_9005_OFF=1: as 9000
                static const bool s_on9005 = [] { const char *e = std::getenv("PS2X_9005_OFF"); return !(e && e[0] == '1'); }();
                Frame hf(ctx, s_on9005 ? 0u : 0x80u);
                const uint32_t pos = s_on9005 ? sp + 0x380u : hf.at(0u), str = s_on9005 ? sp + 0x390u : hf.at(0x10u);
                for (uint32_t k = 0; k < 16u; k += 4u)
                    st32(rdram, pos + k, ld32(rdram, layout + 8u + k));
                // port 9006 (the 9005 screenshot: no hint): under the list it sat at y 456, past the bottom of what
                // the screen shows (~442). Now between the "SAVE GAME" tape and the first line. PS2X_9006_OFF=1: under
                static const bool s_on9006 = [] { const char *e = std::getenv("PS2X_9006_OFF"); return !(e && e[0] == '1'); }();
                // port 9007 (12-12: "move the buttons down to where it says Save Game 33"): on the 13th line's
                // place, under the 12 lines. PS2X_9007_OFF=1: as 9006
                static const bool s_on9007h = [] { const char *e = std::getenv("PS2X_9007_OFF"); return !(e && e[0] == '1'); }();
                if (s_on9007h)
                    stf(pos + 4u, ldf(rdram, layout + 0xCu) + ldf(rdram, layout + 0x14u) * static_cast<float>(windowLines(rdram)));
                else if (s_on9006)
                    stf(pos + 4u, ldf(rdram, layout + 0xCu) - 22.0f);
                else
                    stf(pos + 4u, ldf(rdram, layout + 0xCu) + ldf(rdram, layout + 0x14u) * static_cast<float>(windowLines(rdram)) + 6.0f);
                // port 9008 (12-12 on 9007: "move the buttons down in between the lines more and make them
                // opaque, they are transparent"): 5 units lower (its letters are 11 high, the lines' 14, so it sat
                // high on the ruled line), and its own colour (the lines' grey at full alpha x the panel's fade, kept
                // in this frame at sp + 0x3EC after the text, now at most 44 letters). PS2X_9008_OFF=1: as 9007
                static const bool s_on9008 = [] { const char *e = std::getenv("PS2X_9008_OFF"); return !(e && e[0] == '1'); }();
                uint32_t hintColour = colour;
                if (s_on9008 && s_on9005)
                {
                    if (s_on9007h)
                        stf(pos + 4u, ldf(rdram, pos + 4u) + 5.0f);
                    hint[s_on9010 ? 40 : 44] = '\0'; // (port 9010: 40, its colour at sp + 0x3E4)
                    hintColour = sp + 0x3ECu;
                    const float fa = std::clamp(ldf(rdram, kFade), 0.0f, 1.0f);
                    // port 9009 (12-12 on 9008: "the buttons are still transparent"): these colours are
                    // RenderWare's 0..255 (the font hands them to Im2D as they are; the button pictures get the
                    // fixed colour 0x5C02A0 with this alpha), not the GS's 0..128, so 128 was half see-through, as
                    // the lines' own 0x7F. Now 255 x the fade. PS2X_9009_OFF=1: 128, as 9008
                    static const bool s_on9009 = [] { const char *e = std::getenv("PS2X_9009_OFF"); return !(e && e[0] == '1'); }();
                    const float full9009 = s_on9009 ? 255.0f : 128.0f;
                    st32(rdram, hintColour, (ld32(rdram, 0x6A0D60u) & 0x00FFFFFFu) | (static_cast<uint32_t>(std::lround(full9009 * fa)) << 24));
                }
                // port 13000 (12-12: "I want to be able to make an exact point at it, for both button sets"):
                // sho_pc.ini save_hint_confirm=x,y / save_hint_edit=x,y (+ _keys for the keyboard) put the Confirm and
                // the Edit set each at its own place, in 512 x 512 units: x its left edge, y its top line, drawn left
                // to right with no box to wrap in. A set left empty keeps the game's place (centred under the list,
                // alone). Read again when the file changes. PS2X_13000_OFF=1: as 9010
                bool placed13000 = false;
                if (s_on9005 && s_on9008 && sh13000On())
                {
                    sh13000Load((ps2xUserDir() + "sho_pc.ini").c_str());
                    float px[2] = {0.0f, 0.0f}, py[2] = {0.0f, 0.0f};
                    int at13000[2];
                    for (int k = 0; k < 2; ++k)
                        at13000[k] = sh13000Place(k, n9000.keyboardLast, &px[k], &py[k]);
                    char parts[2][48];
                    if ((at13000[0] || at13000[1]) && sm9000HintParts(&n9000, parts[0], parts[1], 41))
                    {
                        placed13000 = true;
                        const uint32_t box[2] = {pos, sp + 0x430u}, words[2] = {str, sp + 0x440u};
                        for (int k = 0; k < 2; ++k)
                        {
                            if (k == 1)
                                for (uint32_t b = 0; b < 16u; b += 4u)
                                    st32(rdram, box[1] + b, ld32(rdram, pos + b)); // (the game's place, as the Confirm set's)
                            if (at13000[k])
                            {
                                stf(box[k], px[k]);
                                stf(box[k] + 4u, py[k]);
                                stf(box[k] + 8u, std::max(512.0f - px[k], 64.0f)); // wide: never wrapped
                                stf(box[k] + 12u, 0.0f);                           // 0 = no bottom
                            }
                        }
                        for (int k = 0; k < 2; ++k)
                        {
                            stWide(rdram, words[k], parts[k]);
                            ctx->f[12] = 11.0f;
                            call(rdram, ctx, rt, kTag, {text, words[k], box[k], hintColour, at13000[k] ? 0u : 1u});
                        }
                        static float s_logged13000[4] = {-1.0f, -1.0f, -1.0f, -1.0f};
                        const float now13000[4] = {ldf(rdram, box[0]), ldf(rdram, box[0] + 4u), ldf(rdram, box[1]), ldf(rdram, box[1] + 4u)};
                        if (std::memcmp(s_logged13000, now13000, sizeof now13000) != 0)
                        {
                            std::memcpy(s_logged13000, now13000, sizeof now13000);
                            char b[200];
                            std::snprintf(b, sizeof b, "port 13000: Confirm set at %.0f,%.0f (%s), Edit set at %.0f,%.0f (%s), 512 x 512 units",
                                          now13000[0], now13000[1], at13000[0] ? "placed" : "the game's place, centred", now13000[2],
                                          now13000[3], at13000[1] ? "placed" : "the game's place, centred");
                            log(b);
                        }
                    }
                }
                if (!placed13000)
                {
                    stWide(rdram, str, hint);
                    ctx->f[12] = 11.0f;
                    call(rdram, ctx, rt, kTag, {text, str, pos, hintColour, 1u});
                }
                static int s_hintLogs9005 = 0;
                if (s_hintLogs9005 < 4)
                {
                    ++s_hintLogs9005;
                    char b[160];
                    std::snprintf(b, sizeof b, "port 9005-9009: hint drawn at %.0f,%.0f (512 x 512 units), text 0x%X, colour 0x%08X, %d letters",
                                  ldf(rdram, pos), ldf(rdram, pos + 4u), str, ld32(rdram, hintColour), static_cast<int>(std::strlen(hint)));
                    log(b);
                }
            }
        }
        // the current entry's picture
        const uint32_t row = entry();
        const uint32_t picture = ld32(rdram, row + 0x128u);
        if (picture == 0)
            return finish(row);
        call(rdram, ctx, rt, ld32(rdram, kHooks + 0x10u), {1u, picture});
        return finish(quad(ldf(rdram, layout + 0x40u), ldf(rdram, layout + 0x44u), ldf(rdram, layout + 0x48u), ldf(rdram, layout + 0x4Cu)));
    }

    // 0x1D11C8 Title_1D11C8 (i): the line picked; "Create New Save" gets the next free number
    void title(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        const uint32_t ra = reg(ctx, 31);
        List &l = list();
        const uint32_t i = reg(ctx, 4);
        const uint32_t entry = ld32(rdram, kEntries) + i * kEntry, text = entry + 0x40u;
        const uint32_t mode = ld32(rdram, kMode);
        const uint32_t r = l.top + i;
        st32(rdram, 0x339B48u, 1);
        if (r >= l.rows.size())
        {
            ctx->pc = ra; // an empty line
            return;
        }
        if (mode == 1)
        {
            if (ld8(rdram, text) != 0)
                call(rdram, ctx, rt, 0x1D2F30u, {text, 0x1D2018u, 0}); // load it ("no data": nothing, as the game does)
        }
        else if (mode == 2)
        {
            if (ld8(rdram, text) == 0)
            {
                const uint32_t prefix = call(rdram, ctx, rt, 0x1F3750u, {ld32(rdram, kEntries)});
                call(rdram, ctx, rt, 0x313F10u, {text, 0x6A0CC0u, prefix, l.nextNumber}); // the folder's name
                log("new save " + ldStr(rdram, text) + " (" + std::to_string(l.nextNumber) + ".sav)");
            }
            else
                log("save over " + ldStr(rdram, text));
            call(rdram, ctx, rt, 0x1D2F80u, {text, ld32(rdram, 0x339B40u), ld32(rdram, 0x339B44u), 0x1D2018u, 0});
        }
        ctx->pc = ra;
    }

    // port 7206: the question windows over the save / load list (overwrite? yes / no ...): UpdateWindows_1ADDB0 moves
    // the first window's choice (+0xC0) and calls 0x1AD480 (pick) / 0x1AD510 (back) with no sound; while the list is
    // open (*0x339B18) the same UI sounds as the list's
    PS2Runtime::GameFunction g_prevWindows7206 = nullptr, g_prevPick7206 = nullptr, g_prevBack7206 = nullptr;
    void windows7206(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        const uint32_t ra = reg(ctx, 31);
        const uint32_t first = ld32(rdram, 0x6F8614u);
        const bool open = ld32(rdram, kEntries) != 0 && first != 0;
        const uint32_t was = open ? ld32(rdram, first + 0xC0u) : 0u;
        const uint32_t held = ld32(rdram, 0x3390DCu);
        g_prevWindows7206(rdram, ctx, rt);
        if (open && ld32(rdram, 0x6F8614u) == first && ld32(rdram, first + 0xC0u) != was)
        {
            const uint32_t pressed = ld32(rdram, 0x3390DCu) & ~held;
            uiSound7206(rdram, ctx, rt, (pressed & 1u) ? kUiUp7206 : kUiDown7206);
        }
        ctx->pc = ra;
    }
    void windowPick7206(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        if (ld32(rdram, kEntries) != 0)
        {
            const uint32_t a0 = reg(ctx, 4);
            uiSound7206(rdram, ctx, rt, kUiPick7206);
            setReg(ctx, 4, a0);
        }
        g_prevPick7206(rdram, ctx, rt);
    }
    void windowBack7206(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt)
    {
        if (ld32(rdram, kEntries) != 0)
        {
            const uint32_t a0 = reg(ctx, 4);
            uiSound7206(rdram, ctx, rt, kUiBack7206);
            setReg(ctx, 4, a0);
        }
        g_prevBack7206(rdram, ctx, rt);
    }
}

// called once at start, with the save files (2400): the list needs them (the card has room for ten saves)
void ps2xSaveListInstall(PS2Runtime &runtime)
{
    std::string v;
    if (const char *e = std::getenv("PS2X_SAVE_LIST"); e && *e)
        v = e;
    else
        v = ps2xIniGet(ps2xUserDir() + "sho_pc.ini", "save_list");
    std::transform(v.begin(), v.end(), v.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    if (v == "slots")
    {
        log("save_list=slots: the game's ten save slots");
        return;
    }
    g_initWorkBuffers = runtime.lookupFunction(0x1D1598u);
    const bool ok = g_initWorkBuffers && runtime.replaceFunction(0x1D1598u, &initWorkBuffers) && runtime.replaceFunction(0x1D12C8u, &listSaveSlots) && runtime.replaceFunction(0x1D1890u, &updateTextPanel) &&
                    runtime.replaceFunction(0x1D11C8u, &title) && runtime.replaceFunction(0x1D1110u, &resetEntries) &&
                    runtime.replaceFunction(0x1D1AC8u, &drawSaveList);
    if (ok && !off7206()) // port 7206
    {
        g_prevWindows7206 = runtime.lookupFunction(0x1ADDB0u);
        g_prevPick7206 = runtime.lookupFunction(0x1AD480u);
        g_prevBack7206 = runtime.lookupFunction(0x1AD510u);
        const bool ok7206 = g_prevWindows7206 && g_prevPick7206 && g_prevBack7206 && runtime.replaceFunction(0x1ADDB0u, &windows7206) &&
                            runtime.replaceFunction(0x1AD480u, &windowPick7206) && runtime.replaceFunction(0x1AD510u, &windowBack7206);
        log(ok7206 ? "port 7206: the save / load list and its questions play the menus' sounds (PS2X_7206_OFF=1: none, as the game)"
                   : "port 7206: could not hook UpdateWindows_1ADDB0 / 0x1AD480 / 0x1AD510 (the list still plays its sounds)");
    }
    log(ok ? "the save menu is a 13-line scrolling list with no limit on saves (save_list=slots in sho_pc.ini: the ten slots)"
           : "could not put in the scrolling list");
}

// port 9000: once a frame on the main thread while the save list is up (ps2x_mouse_menu.cpp): the keys pressed this
// frame go to the name / copy / delete menu (Tab, F2, Insert, Delete open it; letters while a name is typed).
// True while a name is typed (Esc, Backspace and Space are the menu's then, not the list's back / pick)
bool ps2xSaveListKeys9000()
{
    if (!sm9000On() || !ps2xSaveFilesOn9000())
        return false;
    const long long now = static_cast<long long>(steadyMs());
    if (!sm9000ListOpen(now))
        return false;
    namespace app = ps2x::app;
    const bool shift = app::IsKeyDown(app::KEY_LEFT_SHIFT) || app::IsKeyDown(app::KEY_RIGHT_SHIFT);
    for (int k = app::GetKeyPressed(); k != 0; k = app::GetKeyPressed())
    {
        int key = 0;
        if (k >= app::KEY_A && k <= app::KEY_Z)
            key = shift ? k : k - app::KEY_A + 'a';
        else if (k >= app::KEY_ZERO && k <= app::KEY_ZERO + 9)
        {
            key = k;
            if (shift)
                key = k == '1' ? '!' : (k == '7' ? '&' : (k == '9' ? '(' : (k == '0' ? ')' : 0)));
        }
        else if (k >= app::KEY_KP_0 && k <= app::KEY_KP_9)
            key = '0' + (k - app::KEY_KP_0);
        else if (k == app::KEY_SPACE)
            key = ' ';
        else if (k == app::KEY_MINUS)
            key = '-';
        else if (k == app::KEY_PERIOD)
            key = '.';
        else if (k == app::KEY_COMMA)
            key = ',';
        else if (k == app::KEY_APOSTROPHE)
            key = '\'';
        else if (k == app::KEY_SLASH && shift)
            key = '?';
        else if (k == app::KEY_BACKSPACE)
            key = SM9000_K_BACKSPACE;
        else if (k == app::KEY_DELETE)
            key = SM9000_K_DELETE;
        else if (k == app::KEY_LEFT)
            key = SM9000_K_LEFT;
        else if (k == app::KEY_RIGHT)
            key = SM9000_K_RIGHT;
        else if (k == app::KEY_HOME)
            key = SM9000_K_HOME;
        else if (k == app::KEY_END)
            key = SM9000_K_END;
        else if (k == app::KEY_ENTER || k == app::KEY_KP_ENTER)
            key = SM9000_K_ENTER;
        else if (k == app::KEY_ESCAPE)
            key = SM9000_K_ESCAPE;
        else if (k == app::KEY_TAB)
            key = SM9000_K_TAB;
        else if (k == app::KEY_F2)
            key = SM9000_K_F2;
        else if (k == app::KEY_INSERT)
            key = SM9000_K_INSERT;
        if (key != 0)
            sm9000PushKey(key);
    }
    return sm9000Typing() != 0;
}
