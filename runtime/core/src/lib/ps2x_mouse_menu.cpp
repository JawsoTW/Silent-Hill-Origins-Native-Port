// port 4201 (11-25: "Can we add mouse support? to click menu items?"): the mouse in the menus.
//
// The game's own menus (title, options, pause, save and load screens...): each screen is a tree of elements made
// from its XML (ConstructMenuBase_1AE5A0): +0..+0xC the box (x, y, w, h) in the menus' 910 x 512 space, +0x10 the
// highlighted one ("default_active"), +0x20 shown, +0x2C NOSCALE (box in the PS2's 512 x 448), +0x34 the children
// (nodes {item, next}), +0x48 the name, +0x54 + 12i the 16 event texts (0 oncross, 1 ontriangle, 2 onsquare,
// 3 oncircle, 4 onup, 5 ondown, 6 onleft, 7 onright, ...; *0x339230 / *0x339234 are the slots ACCEPT / CANCEL
// stand for). The frontend object *0x339168 keeps the screen up at +0x158 and its highlighted element at +0x154
// (Forward_1B2798). The menus are scaled to the screen by ScaleScreenPoints4_1B3EE0: x * 512 / 910 in the
// widescreen mode, (x - 114) * 512 / 682 in 4:3, y * 448 / 512.
//
// Nothing here writes to the game: the mouse presses the pad's buttons for it. Moving over an element highlights it
// (D-pad presses along the screen's own onup / ondown / onleft / onright links, the shortest way); a left click on
// the highlighted element presses ACCEPT's button; a right click presses CANCEL's; the wheel presses up / down.
// While a menu is up, the mouse buttons' bindings in controls.ini (left click = interact / attack, right click =
// ready weapon) are left out, so a click is only ever a menu click. The PC SETTINGS screen does its own (in
// ps2_runtime.cpp, port 4201), with the same presses.
#include "gfx/ps2x_gfx.h" // port 6610: all drawing goes through the drawing layer
#include "runtime/ps2_memory_constants.h" // port 9713: ps2xRamOff9711 / g_ps2xRamBytes9711
#include "platform/ps2x_app.h" // port 6610: window, input, clock and sound device (raylib is behind these two now)
namespace gfx = ps2x::gfx;
namespace app = ps2x::app;
#include "runtime/ps2x_librw_preview.h" // port 4202: ps2xLibrwPreviewTexture

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <memory>
#include <deque>
#include <mutex>
#include <string>
#include <vector>

namespace
{
    // PS2 pad bits (as ps2x_controls.cpp)
    constexpr uint16_t kUp = 0x0010u, kDown = 0x0040u, kLeft = 0x0080u, kRight = 0x0020u;
    constexpr uint16_t kFace[4] = {0x4000u, 0x1000u, 0x8000u, 0x2000u}; // cross, triangle, square, circle

    // the presses waiting: each is held kHoldMs, then let go kGapMs (the game reads the pad once a frame)
    // port 4206 (11-25 after 4205: "a little better but not accurate"; his log: the main menu took about one
    // press in two when they came 0.1 s apart): held 0.12 s and 0.25 s apart, as the menu doesn't take a press
    // while its highlight is still moving from the last (4201: 0.05 s and 0.05 s)
    constexpr int64_t kHoldMs = 60, kGapMs = 250;
    // port 4208: held 0.06 s (4206's 0.12 s was sometimes taken as two presses: the 4207 log, an up from OPTIONS
    // ended on EXIT)
    std::mutex g_mutex;
    std::deque<uint16_t> g_queue;
    uint16_t g_holding = 0;
    int64_t g_phaseEndMs = 0;
    bool g_inGap = false;
    std::atomic<bool> g_menuUp{false};
    // port 7930: the game swaps cross and circle as it reads the pad (ReadPad 0x194458, while *0x33EAEC != 0: the
    // Japanese game), so a press the mouse makes is swapped first, to land as the button it means
    std::atomic<bool> g_padSwap7930{false};

    int64_t nowMs()
    {
        return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
    }

    bool busy()
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        return !g_queue.empty() || g_holding != 0 || (g_inGap && nowMs() < g_phaseEndMs);
    }

    // guest memory, read only, with every address checked (32 MB of EE RAM)
    struct Guest
    {
        const uint8_t *ram;
        bool ok(uint32_t a, uint32_t n) const { return ram && (a & 0x1FFFFFFFu) + n <= g_ps2xRamBytes9711 && a >= 0x1000u; }
        uint32_t u32(uint32_t a) const
        {
            if (!ok(a, 4) || (a & 3u))
                return 0;
            uint32_t v;
            std::memcpy(&v, ram + (ps2xRamOff9711(a)), 4);
            return v;
        }
        float f32(uint32_t a) const
        {
            const uint32_t v = u32(a);
            float f;
            std::memcpy(&f, &v, 4);
            return f;
        }
        std::string str(uint32_t a) const
        {
            std::string s;
            for (uint32_t i = 0; i < 96 && ok(a + i, 1); ++i)
            {
                const char c = static_cast<char>(ram[ps2xRamOff9711(a + i)]);
                if (!c)
                    break;
                s += static_cast<char>(c >= 'A' && c <= 'Z' ? c - 'A' + 'a' : c);
            }
            return s;
        }
    };

    struct Item
    {
        uint32_t addr;
        std::string name;
        std::string link[8]; // the event texts 0..7 (lower case)
        float x0, y0, x1, y1; // the box in window pixels
    };

    bool hasLinks(const Item &it)
    {
        for (const std::string &l : it.link)
            if (!l.empty())
                return true;
        return false;
    }

    // the elements of the screen (and of the groups in it) that are shown, with their boxes in window pixels
    void collect(const Guest &g, uint32_t node, int depth, bool wide, float fx, float fy, float fw, float fh,
                 std::vector<Item> &out)
    {
        if (depth > 4 || out.size() > 200)
            return;
        int guard = 0;
        for (uint32_t n = g.u32(node + 0x34u); n != 0 && guard < 128; n = g.u32(n + 4u), ++guard)
        {
            const uint32_t e = g.u32(n);
            if (e == 0 || g.u32(e + 0x20u) == 0)
                continue;
            Item it{};
            it.addr = e;
            it.name = g.str(g.u32(e + 0x48u));
            for (int i = 0; i < 8; ++i)
                if (const uint32_t p = g.u32(e + 0x54u + 12u * static_cast<uint32_t>(i)))
                    it.link[i] = g.str(p);
            float x = g.f32(e + 0x0u), y = g.f32(e + 0x4u), w = g.f32(e + 0x8u), h = g.f32(e + 0xCu);
            if (!(w > 0.0f && h > 0.0f && w < 4000.0f && h < 4000.0f && x > -2000.0f && x < 4000.0f && y > -2000.0f && y < 4000.0f))
                w = h = 0.0f;
            float px0, px1, py0, py1; // in the PS2's 512 x 448
            if (g.u32(e + 0x2Cu) != 0) // NOSCALE
            {
                px0 = x;
                px1 = x + w;
                py0 = y;
                py1 = y + h;
            }
            else
            {
                px0 = wide ? x * 512.0f / 910.0f : (x - 114.0f) * 512.0f / 682.0f;
                px1 = wide ? (x + w) * 512.0f / 910.0f : (x + w - 114.0f) * 512.0f / 682.0f;
                py0 = y * 448.0f / 512.0f;
                py1 = (y + h) * 448.0f / 512.0f;
            }
            it.x0 = fx + px0 / 512.0f * fw;
            it.x1 = fx + px1 / 512.0f * fw;
            it.y0 = fy + py0 / 448.0f * fh;
            it.y1 = fy + py1 / 448.0f * fh;
            if (w > 0.0f)
                out.push_back(it);
            collect(g, e, depth + 1, wide, fx, fy, fw, fh, out);
        }
    }

    // the D-pad presses of the shortest way from one element to another along the screen's links (none: no way)
    std::vector<uint16_t> wayTo(const std::vector<Item> &items, size_t from, size_t to)
    {
        const uint16_t dirs[4] = {kUp, kDown, kLeft, kRight};
        std::vector<int> prevDir(items.size(), -1), prev(items.size(), -1);
        std::vector<char> seen(items.size(), 0);
        std::deque<size_t> q{from};
        seen[from] = 1;
        while (!q.empty())
        {
            const size_t a = q.front();
            q.pop_front();
            if (a == to)
                break;
            for (int d = 0; d < 4; ++d)
            {
                const std::string &t = items[a].link[4 + d];
                if (t.empty())
                    continue;
                for (size_t b = 0; b < items.size(); ++b)
                    if (!seen[b] && items[b].name == t)
                    {
                        seen[b] = 1;
                        prev[b] = static_cast<int>(a);
                        prevDir[b] = d;
                        q.push_back(b);
                    }
            }
        }
        std::vector<uint16_t> way;
        if (from >= items.size() || !seen[to] || to == from)
            return way;
        for (size_t at = to; at != from && prev[at] >= 0 && way.size() < items.size(); at = static_cast<size_t>(prev[at]))
            way.insert(way.begin(), dirs[prevDir[at]]);
        return way;
    }
}

// a press of these PS2 buttons (held, then let go), after the ones already waiting
void ps2xMouseQueue(uint16_t mask)
{
    std::lock_guard<std::mutex> lock(g_mutex);
    if (g_queue.size() < 16)
        g_queue.push_back(mask);
}

bool ps2xMouseBusy() { return busy(); }

// for ps2x_controls.cpp, each time the pad is read: the buttons the mouse holds now; menuUp: a menu is up, so the
// mouse buttons' own bindings are left out
uint16_t ps2xMouseHeld(bool &menuUp)
{
    menuUp = g_menuUp.load(std::memory_order_relaxed);
    std::lock_guard<std::mutex> lock(g_mutex);
    const int64_t t = nowMs();
    if (g_holding != 0)
    {
        if (t < g_phaseEndMs)
            return g_holding;
        g_holding = 0;
        g_inGap = true;
        g_phaseEndMs = t + kGapMs;
        return 0;
    }
    if (g_inGap && t < g_phaseEndMs)
        return 0;
    g_inGap = false;
    if (g_queue.empty())
        return 0;
    g_holding = g_queue.front();
    g_queue.pop_front();
    if (g_padSwap7930.load(std::memory_order_relaxed)) // port 7930: cross <-> circle, as ReadPad swaps them back
    {
        const uint16_t h = g_holding;
        g_holding = static_cast<uint16_t>((h & ~0x6000u) | ((h & 0x4000u) ? 0x2000u : 0u) | ((h & 0x2000u) ? 0x4000u : 0u));
    }
    g_phaseEndMs = t + kHoldMs;
    return g_holding;
}

void ps2xMouseSetMenuUp(bool up) { g_menuUp.store(up, std::memory_order_relaxed); }

extern std::atomic<int> g_ps2xLastInput3402; // ps2_pad.cpp (port 3402): 1 = the keyboard / mouse was used last

// port 4306: the ACCEPT button (*0x339230: which of cross / triangle / square / circle; cross when it can't be read)
uint16_t ps2xMouseAcceptButton(const uint8_t *rdram)
{
    const Guest g{rdram};
    const uint32_t a = g.u32(0x339230u);
    return a < 4u ? kFace[a] : kFace[0];
}

// the CANCEL button (*0x339234: which of cross / triangle / square / circle; triangle when it can't be read)
uint16_t ps2xMouseCancelButton(const uint8_t *rdram)
{
    const Guest g{rdram};
    const uint32_t c = g.u32(0x339234u);
    return c < 4u ? kFace[c] : kFace[1];
}

// port 4300 (11-25: "make the rest of the menus act more like PC Settings"): the mouse talks to the game's
// menu itself instead of pressing the pad for it. 4201-4208 pressed the D-pad and waited for the highlight, but the
// game queues a screen's presses (OnMenuButton_1B14E8 posts {key, value, 0} to the frontend's ring +0x18,
// HandleMessage_1B0B70 runs one a tick through HandleMenuInput_1B0540), so presses landed late and the highlight
// went past the item. PC SETTINGS has no such delay because the PC port owns that screen. Now:
//   - the main thread (ps2xMouseMenuFrame) only says what the mouse wants: the item under it, a click, a right
//     click or Esc (back), wheel steps;
//   - the game thread (ps2xMenuDirectOnFeed, called where the game hands the pad to its menus, FeedPadToHud_194018)
//     puts ONE command of the game's own kind into that ring, and only when the ring is empty, so the game runs it
//     on this same tick, in order with the pad: for a hover, a down (or up) whose link is pointed at the item under
//     the mouse for that one command (as 4207 did; put back as soon as the game has taken it), so the game's own
//     UseSlot_1AE9B0 moves the highlight there with its own effects and sound; for a click on the highlighted item,
//     ACCEPT's key (*0x339230); for back, CANCEL's (*0x339234); for the wheel, up / down along the item's own links.
//     Nothing is sent again until the game has taken the last one, so it can't run ahead of the game.
// The controller and keys work as before. PS2X_MENU_DIRECT=0: 4208's way (pad presses).
namespace
{
    struct DirectIntent
    {
        uint32_t screen = 0, target = 0;
        bool click = false, back = false;
        int wheel = 0;
        int64_t targetMs = 0, clickMs = 0;
        // port 4301: a click on a row's value (to its right): 1 = a toggle's value, change it once (right);
        // 2 = a slider: move its knob (thumb) to x (the menus' 910-wide units) while dragging
        int value = 0;
        uint32_t thumb = 0;
        float x = 0.0f;
        bool dragging = false;
    };
    std::mutex g_directMutex;
    DirectIntent g_intent;
    std::atomic<bool> g_escIsBack{false};

    bool directOn()
    {
        static const bool on = []
        {
            const char *e = std::getenv("PS2X_MENU_DIRECT");
            return !(e && *e == '0');
        }();
        return on;
    }

    // the libpad bit of each menu key 0..7 (cross, triangle, square, circle, up, down, left, right), as FeedPadToHud
    // passes it: the key's value is the masked button word as a float
    constexpr uint32_t kKeyMask[8] = {0x40u, 0x10u, 0x80u, 0x20u, 0x1000u, 0x4000u, 0x8000u, 0x2000u};

    // whether e is shown on screen (in the tree under node, as collect() walks it)
    bool inTree(const Guest &g, uint32_t node, uint32_t e, int depth)
    {
        if (depth > 4)
            return false;
        int guard = 0;
        for (uint32_t n = g.u32(node + 0x34u); n != 0 && guard < 128; n = g.u32(n + 4u), ++guard)
        {
            const uint32_t c = g.u32(n);
            if (c == 0 || g.u32(c + 0x20u) == 0)
                continue;
            if (c == e || inTree(g, c, e, depth + 1))
                return true;
        }
        return false;
    }

    // the highlighted item as the game finds it (FindReadyItemUp_1AF240 on the screen: the first shown child with
    // +0x10 set); the frontend's +0x154 (set at the last command) when none
    uint32_t focusOf(const Guest &g, uint32_t front, uint32_t screen)
    {
        int guard = 0;
        for (uint32_t n = g.u32(screen + 0x34u); n != 0 && guard < 128; n = g.u32(n + 4u), ++guard)
        {
            const uint32_t c = g.u32(n);
            if (c != 0 && g.u32(c + 0x20u) != 0 && g.u32(c + 0x10u) != 0)
                return c;
        }
        return g.u32(front + 0x154u);
    }

    bool anyLink(const Guest &g, uint32_t e)
    {
        for (uint32_t i = 4; i < 8; ++i)
            if (g.u32(e + 0x54u + 12u * i) != 0)
                return true;
        return false;
    }

    bool ringHas(const Guest &g, uint32_t ring, uint32_t ev)
    {
        const uint32_t slots = g.u32(ring), size = g.u32(ring + 4u), count = g.u32(ring + 8u), head = g.u32(ring + 0xCu);
        if (size == 0 || size > 256 || count > size)
            return false;
        for (uint32_t i = 0; i < count; ++i)
            if (g.u32(slots + 4u * ((head + i) % size)) == ev)
                return true;
        return false;
    }
}

// port 8602 (12-10: keyboard and mouse in every game menu): keys of the game's own kind that the keyboard or
// mouse asks for on one screen, put into the frontend's ring (+0x18 of *0x339168) one a tick by ps2xMenuDirectOnFeed
// before anything else, exactly as a pad press is (OnMenuButton_1B14E8 posts {key, value, 0}; HandleMessage_1B0B70
// runs one a tick through HandleMenuInput_1B0540, Forward_1B2798 hands it to the highlighted element). The keys are
// FeedPadToHud_194018's: 0 cross, 1 triangle, 2 square, 3 circle, 4..7 up / down / left / right, 8 start, 9 select,
// 10 L1, 11 R1, 12 / 13 the left stick's y / x (with their value). Here: Space = the menus' ACCEPT (*0x339230) and
// Backspace = back (CANCEL, *0x339234) in every game menu, the save / load list and its question too, while neither
// key is bound to anything in controls.ini (Enter and Esc were already ACCEPT / back). The later 86xx ports use the
// same ring keys for the screens the game draws with widgets of their own. PS2X_8602_OFF=1: none of it.
bool ps2xCtlKeyBound8602(int code); // ps2x_controls.cpp (port 8602)
namespace
{
    struct Key8602
    {
        uint32_t key;
        float value;
    };
    std::mutex g_keyMutex8602;
    uint32_t g_keyScreen8602 = 0;
    std::deque<Key8602> g_keys8602;
    // the button word FeedPadToHud masks for keys 0..11 (a press's value is that as a float)
    constexpr uint32_t kKeyMask8602[12] = {0x40u, 0x10u, 0x80u, 0x20u, 0x1000u, 0x4000u, 0x8000u, 0x2000u, 0x800u, 0x100u, 4u, 8u};

    bool on8602()
    {
        static const bool v = [] { const char *e = std::getenv("PS2X_8602_OFF"); return !(e && e[0] == '1'); }();
        return v;
    }

    // main thread: one more key for this screen (a key for another screen forgets what was waiting); at most 8 wait
    void menuKey8602(uint32_t screen, uint32_t key, float value = 0.0f)
    {
        std::lock_guard<std::mutex> lock(g_keyMutex8602);
        if (g_keyScreen8602 != screen)
        {
            g_keys8602.clear();
            g_keyScreen8602 = screen;
        }
        if (g_keys8602.size() < 8 && key < 14u)
            g_keys8602.push_back(Key8602{key, key < 12u ? static_cast<float>(kKeyMask8602[key]) : value});
    }

    size_t menuKeysWaiting8602()
    {
        std::lock_guard<std::mutex> lock(g_keyMutex8602);
        return g_keys8602.size();
    }

    // the menus' ACCEPT / CANCEL as ring keys (cross / triangle when they can't be read)
    uint32_t acceptKey8602(const Guest &g)
    {
        const uint32_t a = g.u32(0x339230u);
        return a < 4u ? a : 0u;
    }
    uint32_t cancelKey8602(const Guest &g)
    {
        const uint32_t c = g.u32(0x339234u);
        return c < 4u ? c : 1u;
    }

    // a key pressed this frame that controls.ini binds to nothing (Space, Backspace)
    bool freeKeyPressed8602(int code)
    {
        return on8602() && app::IsKeyPressed(code) && !ps2xCtlKeyBound8602(code);
    }

    // game thread: the 12-byte command {key, value, 0} into the ring, made with the game's allocator as 4300 does
    // (only when the ring has room, so nothing is left unfreed)
    bool postKey8602(const Guest &g, uint8_t *rdram, uint32_t ring, uint32_t (*alloc12)(void *), void *user, const Key8602 &k)
    {
        const uint32_t size = g.u32(ring + 4u), count = g.u32(ring + 8u);
        if (size == 0 || size > 256 || count >= size || !g.ok(g.u32(ring), 4u * size))
            return false;
        const uint32_t ev = alloc12(user);
        if (!ev || !g.ok(ev, 12) || (ev & 3u))
            return false;
        auto put32 = [&](uint32_t a, uint32_t v) { std::memcpy(rdram + (ps2xRamOff9711(a)), &v, 4); };
        uint32_t vbits;
        std::memcpy(&vbits, &k.value, 4);
        put32(ev, k.key);
        put32(ev + 4u, vbits);
        put32(ev + 8u, 0);
        uint32_t index = g.u32(ring + 0xCu) + count;
        if (index >= size)
            index -= size;
        put32(g.u32(ring) + 4u * index, ev);
        put32(ring + 8u, count + 1u);
        return true;
    }
}

// port 4300: Esc is "back" while a game menu is up (ps2x_controls.cpp leaves its own binding out then)
bool ps2xMenuEscIsBack() { return g_escIsBack.load(std::memory_order_relaxed); }

namespace // port 8604 (below, with the inventory's mouse)
{
    bool on8604();
    bool rowKey8604(const Guest &g, uint32_t screen, Key8602 &out);
    bool on8605(); // port 8605 (below, with the notes' mouse)
    bool lineKey8605(const Guest &g, uint32_t screen, Key8602 &out);
}

// port 4300: on the game thread, as the pad is handed to the menus (FeedPadToHud_194018's call, before the pad's own
// presses of this tick). alloc12 makes a 12-byte block the way the game does (0x2023C0(0xC, 2)), 0 if it can't.
void ps2xMenuDirectOnFeed(uint8_t *rdram, uint32_t (*alloc12)(void *), void *user)
{
    if (!directOn())
        return;
    const Guest g{rdram};
    auto put32 = [&](uint32_t a, uint32_t v)
    {
        if (g.ok(a, 4) && !(a & 3u))
            std::memcpy(rdram + (ps2xRamOff9711(a)), &v, 4);
    };
    struct Patch
    {
        uint32_t at = 0, was = 0, now = 0, ev = 0;
    };
    static Patch s_patch;
    static uint32_t s_tryTarget = 0;
    static int s_tries = 0;
    static int64_t s_firstTryMs = 0;
    static int64_t s_lastPostMs = 0;
    static int s_logged = 0;
    const uint32_t front = g.u32(0x339168u);
    const uint32_t ring = front ? g.u32(front + 0x18u) : 0u;
    if (!front || !ring || !g.ok(ring, 16))
        return;
    // the link of the last hover is put back once the game has taken that command
    if (s_patch.at != 0 && !ringHas(g, ring, s_patch.ev))
    {
        if (g.u32(s_patch.at) == s_patch.now)
            put32(s_patch.at, s_patch.was);
        s_patch = Patch{};
    }
    if (g.u32(ring + 8u) != 0 || s_patch.at != 0)
        return; // the game hasn't run what's waiting yet
    if (g.u32(front + 0x248u) != 0)
        return; // HandleMenuInput_1B0540 drops commands while this is set (the menu busy)
    const uint32_t screen = g.u32(front + 0x158u);
    if (!screen)
        return;
    // port 8602: a key the keyboard / mouse asked for on this screen goes first, one a tick, on any screen (also the
    // ones whose highlighted element has no links: the inventory, lists, map, pause)
    if (on8602())
    {
        Key8602 k{0u, 0.0f};
        bool have = false;
        const int64_t t8602 = nowMs();
        {
            std::lock_guard<std::mutex> lock(g_keyMutex8602);
            if (g_keyScreen8602 != screen)
                g_keys8602.clear();
            else if (!g_keys8602.empty() && t8602 - s_lastPostMs >= 30)
            {
                k = g_keys8602.front();
                g_keys8602.pop_front();
                have = true;
            }
        }
        if (have)
        {
            const bool ok = postKey8602(g, rdram, ring, alloc12, user, k);
            s_lastPostMs = t8602;
            static int s_logged8602 = 0;
            if (s_logged8602 < 300)
            {
                ++s_logged8602;
                std::fprintf(stderr, "[menu] port 8602: key %u (%.2f) on %s%s\n", k.key, k.value, g.str(g.u32(screen + 0x48u)).c_str(),
                             ok ? "" : ": the ring had no room, dropped");
            }
            return;
        }
    }
    // port 8604: the inventory's item menu: its highlight stepped to the row under the mouse, one key a tick
    if (on8604() && nowMs() - s_lastPostMs >= 30)
    {
        Key8602 k8604{0u, 0.0f};
        if (rowKey8604(g, screen, k8604))
        {
            const bool ok = postKey8602(g, rdram, ring, alloc12, user, k8604);
            s_lastPostMs = nowMs();
            static int s_logged8604 = 0;
            if (s_logged8604++ < 200)
                std::fprintf(stderr, "[menu] port 8604: item menu key %u%s\n", k8604.key, ok ? "" : " (the ring had no room)");
            return;
        }
    }
    // port 8605: the notes list's highlight stepped to the line under the mouse, one key a tick
    if (on8605() && nowMs() - s_lastPostMs >= 30)
    {
        Key8602 k8605{0u, 0.0f};
        if (lineKey8605(g, screen, k8605))
        {
            const bool ok = postKey8602(g, rdram, ring, alloc12, user, k8605);
            s_lastPostMs = nowMs();
            static int s_logged8605 = 0;
            if (s_logged8605++ < 200)
                std::fprintf(stderr, "[menu] port 8605: notes key %u%s\n", k8605.key, ok ? "" : " (the ring had no room)");
            return;
        }
    }
    const uint32_t focus = focusOf(g, front, screen);
    if (!focus || !inTree(g, screen, focus, 0) || !anyLink(g, focus))
        return; // not a menu (the HUD's elements have no links)
    DirectIntent want;
    {
        std::lock_guard<std::mutex> lock(g_directMutex);
        if (g_intent.screen != screen)
            g_intent = DirectIntent{};
        want = g_intent;
    }
    const int64_t t = nowMs();
    // port 4305: a slider being moved isn't held back by the gap (its steps are queued below, the game runs one a tick)
    const bool sliding = want.target != 0 && want.target == focus && want.value == 2 && want.thumb != 0;
    if (!sliding && t - s_lastPostMs < 30)
        return; // (one a tick at most)
    const auto post = [&](uint32_t key, const char *why, const std::string &to) -> uint32_t
    {
        const uint32_t ev = alloc12(user);
        if (!ev || !g.ok(ev, 12))
            return 0;
        const float value = static_cast<float>(kKeyMask[key & 7u]);
        uint32_t vbits;
        std::memcpy(&vbits, &value, 4);
        put32(ev, key);
        put32(ev + 4u, vbits);
        put32(ev + 8u, 0);
        const uint32_t size = g.u32(ring + 4u), count = g.u32(ring + 8u);
        uint32_t index = g.u32(ring + 0xCu) + count;
        if (size == 0 || count >= size)
            return 0; // (the 12 bytes are left: the game frees only what it took)
        if (index >= size)
            index -= size;
        put32(g.u32(ring) + 4u * index, ev);
        put32(ring + 8u, count + 1u);
        s_lastPostMs = t;
        if (s_logged < 300)
        {
            ++s_logged;
            std::fprintf(stderr, "[menu] key %u (%s%s%s) from %s at %lld ms (port 4300)\n", key, why, to.empty() ? "" : " to ", to.c_str(),
                         g.str(g.u32(focus + 0x48u)).c_str(), static_cast<long long>(t % 1000000));
        }
        return ev;
    };
    auto clear = [&](bool DirectIntent::*flag)
    {
        std::lock_guard<std::mutex> lock(g_directMutex);
        if (g_intent.screen == screen)
            g_intent.*flag = false;
    };
    if (want.back)
    {
        clear(&DirectIntent::back);
        const uint32_t c = g.u32(0x339234u);
        post(c < 4u ? c : 1u, "back", std::string());
        return;
    }
    if (want.wheel != 0)
    {
        {
            std::lock_guard<std::mutex> lock(g_directMutex);
            if (g_intent.screen == screen)
            {
                g_intent.wheel -= want.wheel > 0 ? 1 : -1;
                g_intent.target = 0; // the wheel moves on from where the highlight is
                g_intent.click = false;
            }
        }
        post(want.wheel > 0 ? 4u : 5u, "wheel", std::string());
        return;
    }
    if (want.target == 0)
        return;
    const std::string name = g.str(g.u32(want.target + 0x48u));
    // port 4301: a row's value clicked (the row is highlighted now): a toggle changes once, a slider's knob is
    // stepped (left / right, one command a tick) towards the mouse until it's within half a step or would pass it
    static int s_lastDir = 0, s_still = 0, s_lastN = 1;
    static float s_lastC = -1e9f, s_stepW = 0.0f;
    if (want.target == focus && want.value == 1)
    {
        {
            std::lock_guard<std::mutex> lock(g_directMutex);
            if (g_intent.screen == screen && g_intent.target == want.target)
                g_intent.value = 0;
        }
        post(7u, "value", name);
        return;
    }
    if (want.target == focus && want.value == 2 && want.thumb != 0)
    {
        const float c = g.f32(want.thumb) + g.f32(want.thumb + 8u) * 0.5f;
        static uint32_t s_thumb = 0;
        if (s_thumb != want.thumb)
        {
            s_thumb = want.thumb; // port 4305: each slider learns its own step size
            s_stepW = 0.0f;
            s_lastDir = 0;
            s_lastN = 1;
        }
        if (s_lastDir != 0)
        {
            if (std::fabs(c - s_lastC) > 0.01f)
            {
                s_stepW = std::fabs(c - s_lastC) / static_cast<float>(s_lastN > 0 ? s_lastN : 1);
                s_still = 0;
            }
            else
                ++s_still;
        }
        s_lastC = c;
        const float d = want.x - c;
        const int dir = d > 0.0f ? 1 : -1;
        const float tol = s_stepW > 0.0f ? s_stepW * 0.5f : 1.5f;
        const bool there = std::fabs(d) <= tol || (s_lastDir != 0 && dir != s_lastDir && !want.dragging) || s_still >= 3;
        if (there)
        {
            s_lastDir = 0;
            s_still = 0;
            if (!want.dragging)
            {
                std::lock_guard<std::mutex> lock(g_directMutex);
                if (g_intent.screen == screen && g_intent.target == want.target)
                {
                    g_intent.value = 0;
                    g_intent.target = 0;
                }
            }
            return;
        }
        s_lastDir = dir;
        // port 4305: as many steps as the knob is away from the mouse (at most 6) go in at once, so the knob
        // moves every tick instead of waiting for each step to be taken first; one until the step size is known
        int n = 1;
        if (s_stepW > 0.0f && s_still == 0)
        {
            n = static_cast<int>(std::fabs(d) / s_stepW + 0.5f);
            n = n < 1 ? 1 : (n > 6 ? 6 : n);
        }
        int sent = 0;
        for (int i = 0; i < n; ++i)
            if (post(dir > 0 ? 7u : 6u, i == 0 ? "slider" : "slider more", name) != 0)
                ++sent;
        s_lastN = sent > 0 ? sent : 1;
        return;
    }
    s_lastDir = 0;
    s_still = 0;
    if (want.target == focus)
    {
        s_tries = 0;
        bool click = false;
        {
            std::lock_guard<std::mutex> lock(g_directMutex);
            if (g_intent.screen == screen && g_intent.target == want.target)
            {
                click = g_intent.click;
                g_intent.click = false;
                g_intent.target = 0;
            }
        }
        if (click)
        {
            const uint32_t a = g.u32(0x339230u);
            post(a < 4u ? a : 0u, "click", name);
        }
        return;
    }
    if (want.target != s_tryTarget)
    {
        s_tryTarget = want.target;
        s_tries = 0;
        s_firstTryMs = t;
    }
    // an item the game can move to: shown on this screen, named, not busy or greyed (+0x14, as UseSlot skips those)
    const bool ok = inTree(g, screen, want.target, 0) && g.u32(want.target + 0x48u) != 0 && g.u32(want.target + 0x14u) == 0;
    if (!ok || (s_tries >= 3 && t - s_firstTryMs > 2000)) // (a command the game dropped is sent again for 2 s)
    {
        if (s_logged < 300 && ok)
        {
            ++s_logged;
            std::fprintf(stderr, "[menu] %s: the highlight didn't move there after %d tries (port 4300)\n", name.c_str(), s_tries);
        }
        std::lock_guard<std::mutex> lock(g_directMutex);
        if (g_intent.screen == screen && g_intent.target == want.target)
        {
            g_intent.target = 0;
            g_intent.click = false;
        }
        return;
    }
    if (s_tries > 0 && t - s_lastPostMs < 250)
        return; // (the last one wasn't taken: again in a moment)
    ++s_tries;
    const bool below = g.f32(want.target + 4u) > g.f32(focus + 4u) ||
                       (g.f32(want.target + 4u) == g.f32(focus + 4u) && g.f32(want.target) > g.f32(focus));
    const uint32_t key = below ? 5u : 4u;
    const uint32_t at = focus + 0x54u + 12u * key;
    if (!g.ok(at, 4))
        return;
    Patch p;
    p.at = at;
    p.was = g.u32(at);
    p.now = g.u32(want.target + 0x48u);
    put32(at, p.now);
    p.ev = post(key, "hover", name);
    if (p.ev == 0)
        put32(at, p.was);
    else
        s_patch = p;
}

bool ps2xSaveListGeometry(float &x0, float &y0, float &step, float &picX, uint32_t &lines, uint32_t &cursor); // port 4302
void ps2xSaveListMouse(int line, bool pick, bool back, int wheel);
bool ps2xSaveListKeys9000(); // port 9000 (ps2x_save_list.cpp): the keys for the save list's name / copy / delete menu
void ps2xSaveListMouseEdge(int edge); // (port 4306)
void ps2xSaveListArrowHover8609(int arrow); // port 8609 (ps2x_save_list.cpp): the arrow under the mouse turns red
// port 8609: the save list scrolls only when the player asks (wheel, or held on an arrow). PS2X_8609_OFF=1: as before.
static bool saveScrollOn8609(void)
{
    static int s_on = -1;
    if (s_on < 0)
    {
        const char *e = getenv("PS2X_8609_OFF");
        s_on = (e && e[0] == '1') ? 0 : 1;
        fprintf(stderr, s_on ? "[menu] port 8609: save list scrolls only by the wheel or the arrows held down\n"
                             : "[menu] port 8609: off (PS2X_8609_OFF=1), the save list scrolls as 4306 / 4308\n");
    }
    return s_on == 1;
}                                            // (ps2x_save_list.cpp)

// port 7207: the mouse for the game's pointer panels (see ps2xMousePanelPoint7207 below)
namespace
{
    std::atomic<float> g_picX7207{0.0f}, g_picY7207{0.0f}, g_picW7207{0.0f}, g_picH7207{0.0f}; // (main thread writes)
    std::atomic<float> g_markX7207{0.0f}, g_markY7207{0.0f}; // the marker's top-left for the mouse, PS2 512 x 448
    std::atomic<uint32_t> g_markMoves7207{0};                 // bumped when the mouse moved over the picture
    std::atomic<int64_t> g_panelMs7207{0};                    // the last DrawMarker (game thread)
    std::atomic<float> g_size7208W{0.0f}, g_size7208H{0.0f}, g_tip7208U{0.0f}, g_tip7208V{0.0f}; // port 7208
    bool off7208()
    {
        static const bool v = [] { const char *e = std::getenv("PS2X_7208_OFF"); return e && *e == '1'; }();
        return v;
    }
    bool off7207()
    {
        static const bool v = [] { const char *e = std::getenv("PS2X_7207_OFF"); return e && *e == '1'; }();
        return v;
    }
}

// port 8603 (12-10: keyboard and mouse in every game menu): the screens the game draws with widgets of their
// own, where no item with links is highlighted, so 4201 / 4300 left them to the pad: the inventory, the map, the
// notes, the examine views, the accolades and hints lists, the ratings and credits, the puzzles (and the option
// screens for the moments their highlight is on no linked item). Each is known by its screen's name (+0x48: the
// XML's SCREEN id). On them, as on the other menus: Esc, a right click and Backspace are back (the menus' CANCEL key
// put into the ring, port 8602, as the pad's CANCEL button is: the game's own oncancel / widget code runs), Space is
// ACCEPT, the wheel moves up / down, a click on one of the screen's own arrow pictures (..._uparrow, _downarrow,
// _leftarrow, _rightarrow; the inventory's ltrigger / rtrigger) presses that direction (L1 / R1), a click on a list
// is ACCEPT, and the mouse buttons are menu clicks only (not also controls.ini's cross / R1). Ratings and credits: a
// click is ACCEPT, Esc stays Start. The puzzles and the hospital lift keep the mouse as 7207 made it (the game's
// pointer, left click = cross); only Esc is back there. Each screen's name is logged as it comes up (the first 200).
// Ports 8604 / 8605 / 8607 add the inventory's, the lists', the map's, the examine views' and the pause screen's
// own mouse. PS2X_8603_OFF=1: as before.
namespace
{
    enum Kind8603
    {
        kNone8603,
        kGeneric8603,     // option screens, between linked items
        kInventory8603,   // inventory_screen (port 8604)
        kMap8603,         // map_viewer_screen (port 8605)
        kList8603,        // notes, accolades, hints (port 8605: the notes' lines)
        kExamine8603,     // the item turned in the hands (port 8605: dragged)
        kNoteExamine8603, // a note read
        kAccept8603,      // ratings, credits: a click goes on
        kPuzzle8603,      // the puzzles and the hospital lift (7207's pointer)
    };

    bool on8603()
    {
        static const bool v = [] { const char *e = std::getenv("PS2X_8603_OFF"); return !(e && e[0] == '1'); }();
        return v;
    }

    bool endsWith8603(const std::string &s, const char *tail)
    {
        const size_t n = std::strlen(tail);
        return s.size() >= n && s.compare(s.size() - n, n, tail) == 0;
    }

    Kind8603 kindOf8603(const std::string &n)
    {
        if (n == "inventory_screen")
            return kInventory8603;
        if (n == "map_viewer_screen")
            return kMap8603;
        if (n == "notes_screen" || n == "accolades_screen" || n == "hits_screen")
            return kList8603;
        if (n == "examine_screen" || n == "ingame_examine_screen")
            return kExamine8603;
        if (n == "note_examine_screen")
            return kNoteExamine8603;
        if (n == "ratings_screen" || n == "credits_screen")
            return kAccept8603;
        if (n == "hospital_lift_screen" || endsWith8603(n, "_puzzle_screen"))
            return kPuzzle8603;
        if (n == "game_options_screen" || n == "extra_options_screen" || n == "new_game_menu_screen" || n == "special_save_screen" ||
            n == "controls_norm_screen" || n == "controls_combat_screen")
            return kGeneric8603;
        return kNone8603; // (main_menu_screen: its "press start" is left to Start; pause_screen: port 8607)
    }

    // the mouse in the menus' 910 x 512 units (collect()'s mapping, the other way)
    void toMenu8603(const gfx::Vector2 &m, float fx, float fy, float fw, float fh, bool wide, float &x, float &y)
    {
        const float px = (m.x - fx) / fw * 512.0f, py = (m.y - fy) / fh * 448.0f;
        x = wide ? px * 910.0f / 512.0f : px * 682.0f / 512.0f + 114.0f;
        y = py * 512.0f / 448.0f;
    }

    // a rectangle in the menus' 910 x 512 units, in window pixels (as collect())
    void toWindow8603(float x0, float y0, float x1, float y1, bool wide, float fx, float fy, float fw, float fh, Item &out)
    {
        const float px0 = wide ? x0 * 512.0f / 910.0f : (x0 - 114.0f) * 512.0f / 682.0f;
        const float px1 = wide ? x1 * 512.0f / 910.0f : (x1 - 114.0f) * 512.0f / 682.0f;
        out.x0 = fx + px0 / 512.0f * fw;
        out.x1 = fx + px1 / 512.0f * fw;
        out.y0 = fy + y0 * 448.0f / 512.0f / 448.0f * fh;
        out.y1 = fy + y1 * 448.0f / 512.0f / 448.0f * fh;
    }

    bool inside8603(const Item &it, const gfx::Vector2 &m, float pad = 0.0f)
    {
        return m.x >= it.x0 - pad && m.x <= it.x1 + pad && m.y >= it.y0 - pad && m.y <= it.y1 + pad;
    }

    const Item *named8603(const std::vector<Item> &items, const char *name)
    {
        for (const Item &it : items)
            if (it.name == name)
                return &it;
        return nullptr;
    }

    // a shown element of the screen by name, with a box or not (collect() keeps only the ones with a box)
    uint32_t findNamed8603(const Guest &g, uint32_t node, const char *name, int depth = 0)
    {
        if (depth > 4)
            return 0;
        int guard = 0;
        for (uint32_t n = g.u32(node + 0x34u); n != 0 && guard < 128; n = g.u32(n + 4u), ++guard)
        {
            const uint32_t e = g.u32(n);
            if (e == 0 || g.u32(e + 0x20u) == 0)
                continue;
            if (g.str(g.u32(e + 0x48u)) == name)
                return e;
            if (const uint32_t f = findNamed8603(g, e, name, depth + 1))
                return f;
        }
        return 0;
    }

    // the key of one of the screens' own arrow pictures (-1: not one)
    int arrowKey8603(const std::string &n)
    {
        if (endsWith8603(n, "uparrow") || endsWith8603(n, "up_arrow"))
            return 4;
        if (endsWith8603(n, "downarrow") || endsWith8603(n, "down_arrow"))
            return 5;
        if (endsWith8603(n, "leftarrow") || endsWith8603(n, "left_arrow"))
            return 6;
        if (endsWith8603(n, "rightarrow") || endsWith8603(n, "right_arrow"))
            return 7;
        if (n == "ltrigger")
            return 10;
        if (n == "rtrigger")
            return 11;
        return -1;
    }

    // the wheel as whole steps, at most one each 0.12 s (a touchpad swipe's many small moves add up; what's left of
    // one is dropped after 0.3 s still), + = up
    int wheelSteps8603()
    {
        static float s_acc = 0.0f;
        static int64_t s_ms = 0;
        const int64_t t = nowMs();
        const float w = app::GetMouseWheelMove();
        if (w != 0.0f && (s_acc == 0.0f || (w > 0.0f) == (s_acc > 0.0f)))
            s_acc += w;
        else if (w != 0.0f)
            s_acc = w;
        int steps = 0;
        if (std::fabs(s_acc) >= 1.0f && t - s_ms >= 120)
        {
            steps = s_acc > 0.0f ? 1 : -1;
            s_acc -= static_cast<float>(steps);
            s_ms = t;
        }
        if (w == 0.0f && t - s_ms > 300)
            s_acc = 0.0f;
        return steps;
    }

    // port 8605 (12-10: keyboard and mouse in every game menu): THE MAP, THE NOTES, THE EXAMINE VIEW.
    //   - the map (map_viewer_screen, the game's sprite / tab menu with +0x274 set, StepTabMenu_1C0160): ACCEPT is its
    //     zoom (Toggle_1C02C0), the directions 4..7 its own map links (PickDirection_1BF368: another floor / area when
    //     the game allows that way, else its refused sound), CANCEL closes it. The wheel zooms (ACCEPT, one each
    //     0.45 s); a click near the picture's top / bottom / left / right edge (15% / 12% of it) is that direction, a
    //     click in the middle zooms; Esc / right click / Backspace close it (CANCEL), Space zooms.
    //   - the notes list (notes_screen): the game moves its brackets "curr_note_lsqbracket" / "_rsqbracket" to the
    //     highlighted note's line (noscale: the PS2's 512 x 448), lines noteyspace 24 apart (21 in 448). The mouse over
    //     the lines (between the brackets' left / right and the list's up / down arrows) steps the highlight to the line
    //     under it, one up / down key a tick, each only after the brackets moved from the last (a list that scrolls
    //     instead stops it); a click there opens that note (ACCEPT once it is highlighted). Wheel / arrows: 8603.
    //   - the examine view (examine_screen, ingame_examine_screen): the item is turned with the left stick; dragging
    //     with the left button down posts the stick's x / y (keys 13 / 12, as FeedPadToHud passes a stick past 0.1)
    //     by how far the mouse moved (2% of the picture's width = all the way), so the item turns with the mouse.
    // PS2X_8605_OFF=1: these screens as 8603 left them.
    bool on8605()
    {
        static const bool v = [] { const char *e = std::getenv("PS2X_8605_OFF"); return !(e && e[0] == '1'); }();
        return v;
    }

    struct Lines8605
    {
        std::mutex m;
        uint32_t screen = 0, bracket = 0;
        float wantY = 0.0f; // the mouse's y in the PS2's 448
        bool active = false, click = false;
        uint32_t seq = 0;
    };
    Lines8605 &lines8605()
    {
        static Lines8605 l;
        return l;
    }

    // game thread: the next key that moves the notes' highlight to the line under the mouse (or opens it, for a click)
    bool lineKey8605(const Guest &g, uint32_t screen, Key8602 &out)
    {
        Lines8605 &l = lines8605();
        std::lock_guard<std::mutex> lock(l.m);
        if (l.screen != screen || !l.active || l.bracket == 0 || g.u32(l.bracket + 0x20u) == 0)
            return false;
        static uint32_t s_seq = ~0u;
        static int s_steps = 0;
        static bool s_waiting = false;
        static float s_lastBy = 0.0f;
        static int64_t s_postMs = 0;
        const int64_t t = nowMs();
        const float by = g.f32(l.bracket + 4u);
        if (l.seq != s_seq)
        {
            s_seq = l.seq;
            s_steps = 0;
            s_waiting = false;
        }
        if (s_waiting)
        {
            if (std::fabs(by - s_lastBy) >= 0.5f)
                s_waiting = false;
            else if (t - s_postMs < 250)
                return false;
            else
            {
                l.active = false; // the brackets didn't move (the list scrolled, or its end): stop there
                l.click = false;
                return false;
            }
        }
        const float line = 24.0f * 448.0f / 512.0f;
        const int delta = static_cast<int>(std::lround((l.wantY - (by + 6.0f)) / line));
        if (delta != 0 && s_steps < 30)
        {
            ++s_steps;
            s_waiting = true;
            s_lastBy = by;
            s_postMs = t;
            const uint32_t key = delta < 0 ? 4u : 5u;
            out = Key8602{key, static_cast<float>(kKeyMask8602[key])};
            return true;
        }
        const bool open = delta == 0 && l.click;
        l.active = false;
        l.click = false;
        if (!open)
            return false;
        const uint32_t key = acceptKey8602(g);
        out = Key8602{key, static_cast<float>(kKeyMask8602[key])};
        return true;
    }

    // main thread: the map, the notes' lines and the examine view's drag; true when it took the whole frame
    bool more8605(const Guest &g, Kind8603 kind, uint32_t screen, const std::vector<Item> &items, const gfx::Vector2 &m, bool moved,
                  float fx, float fy, float fw, float fh)
    {
        if (!on8605())
            return false;
        const bool click = app::IsMouseButtonPressed(app::MOUSE_BUTTON_LEFT);
        const int64_t t = nowMs();
        if (kind == kMap8603)
        {
            if (app::IsMouseButtonPressed(app::MOUSE_BUTTON_RIGHT) || app::IsKeyPressed(app::KEY_ESCAPE) || freeKeyPressed8602(app::KEY_BACKSPACE))
                menuKey8602(screen, cancelKey8602(g));
            if (freeKeyPressed8602(app::KEY_SPACE))
                menuKey8602(screen, acceptKey8602(g));
            static int64_t s_zoomMs = 0;
            if (wheelSteps8603() != 0 && t - s_zoomMs > 450)
            {
                s_zoomMs = t;
                menuKey8602(screen, acceptKey8602(g));
            }
            const float u = (m.x - fx) / fw, v = (m.y - fy) / fh;
            if (click && u >= 0.0f && u <= 1.0f && v >= 0.0f && v <= 1.0f)
            {
                const uint32_t key = v < 0.15f ? 4u : (v > 0.85f ? 5u : (u < 0.12f ? 6u : (u > 0.88f ? 7u : acceptKey8602(g))));
                menuKey8602(screen, key);
                static int s_logged = 0;
                if (s_logged++ < 60)
                    std::fprintf(stderr, "[menu] port 8605: map click at %.2f %.2f of the picture: key %u\n", u, v, key);
            }
            return true;
        }
        if (kind == kList8603 && g.str(g.u32(screen + 0x48u)) == "notes_screen")
        {
            const Item *lb = named8603(items, "curr_note_lsqbracket"), *rb = named8603(items, "curr_note_rsqbracket");
            const Item *up = named8603(items, "notes_uparrow"), *down = named8603(items, "notes_downarrow");
            const uint32_t bracket = findNamed8603(g, screen, "curr_note_lsqbracket");
            if (lb != nullptr && rb != nullptr && bracket != 0)
            {
                const float lineH = 24.0f / 512.0f * fh;
                const float x0 = std::min(lb->x0, rb->x0) - lineH, x1 = std::max(lb->x1, rb->x1) + lineH;
                const float y0 = up != nullptr ? up->y1 : lb->y0 - lineH * 8.0f, y1 = down != nullptr ? down->y0 : lb->y0 + lineH * 8.0f;
                if (m.x >= x0 && m.x <= x1 && m.y >= y0 && m.y <= y1 && (moved || click))
                {
                    Lines8605 &l = lines8605();
                    std::lock_guard<std::mutex> lock(l.m);
                    l.screen = screen;
                    l.bracket = bracket;
                    l.wantY = (m.y - fy) / fh * 448.0f;
                    l.active = true;
                    l.click = l.click || click;
                    ++l.seq;
                    static int s_logged = 0;
                    if (click && s_logged++ < 60)
                        std::fprintf(stderr, "[menu] port 8605: notes click at y %.1f (448), highlighted line's bracket at y %.1f\n", l.wantY, g.f32(bracket + 4u));
                }
            }
            return false; // (8603: back, Space, wheel, arrows)
        }
        if (kind == kExamine8603)
        {
            static bool s_dragging = false;
            static gfx::Vector2 s_from{0.0f, 0.0f};
            if (click)
            {
                s_dragging = true;
                s_from = m;
            }
            if (s_dragging && !app::IsMouseButtonDown(app::MOUSE_BUTTON_LEFT))
                s_dragging = false;
            if (s_dragging && menuKeysWaiting8602() < 2)
            {
                const float scale = std::max(4.0f, fw * 0.02f);
                const float vx = std::clamp((m.x - s_from.x) / scale, -1.0f, 1.0f), vy = std::clamp((m.y - s_from.y) / scale, -1.0f, 1.0f);
                // (the game's stick values are + for left / up: (128 - byte) / 128)
                if (std::fabs(vx) > 0.1f)
                    menuKey8602(screen, 13u, -vx * std::fabs(vx));
                if (std::fabs(vy) > 0.1f)
                    menuKey8602(screen, 12u, -vy * std::fabs(vy));
                if (std::fabs(vx) > 0.1f || std::fabs(vy) > 0.1f)
                    s_from = m;
            }
            return false; // (8603: back, Space, wheel)
        }
        return false;
    }

    // whether a screen with no highlighted element is still one of these (ps2xMouseMenuFrame goes on for it)
    bool widgetNoFocus8603(const Guest &g, uint32_t screen)
    {
        return on8603() && directOn() && kindOf8603(g.str(g.u32(screen + 0x48u))) != kNone8603;
    }

    // once a frame for a screen that is no menu of links: true when it is one of these (it then has the mouse)
    bool widgetScreen8603(const Guest &g, uint32_t front, uint32_t screen, uint32_t focus, const std::vector<Item> &items,
                          const gfx::Vector2 &m, bool moved, float fx, float fy, float fw, float fh, bool wide)
    {
        (void)front;
        (void)moved;
        (void)wide;
        if (!on8603() || !directOn())
            return false;
        const Kind8603 kind = kindOf8603(g.str(g.u32(screen + 0x48u)));
        if (kind == kNone8603)
            return false;
        const bool esc = app::IsKeyPressed(app::KEY_ESCAPE);
        if (kind == kPuzzle8603) // 7207's pointer panels: only Esc is back
        {
            g_escIsBack.store(true, std::memory_order_relaxed);
            if (esc || freeKeyPressed8602(app::KEY_BACKSPACE))
                menuKey8602(screen, cancelKey8602(g));
            return true;
        }
        ps2xMouseSetMenuUp(true);
        g_escIsBack.store(kind != kAccept8603, std::memory_order_relaxed);
        // (ports 8604 / 8605 add their screens' own mouse here; true: the frame is theirs)
        if (more8605(g, kind, screen, items, m, moved, fx, fy, fw, fh)) // port 8605: the map
            return true;
        const bool click = app::IsMouseButtonPressed(app::MOUSE_BUTTON_LEFT);
        if (app::IsMouseButtonPressed(app::MOUSE_BUTTON_RIGHT) || (esc && kind != kAccept8603) || freeKeyPressed8602(app::KEY_BACKSPACE))
            menuKey8602(screen, cancelKey8602(g));
        if (freeKeyPressed8602(app::KEY_SPACE))
            menuKey8602(screen, acceptKey8602(g));
        const int wheel = wheelSteps8603();
        if (wheel != 0 && kind != kMap8603)
            menuKey8602(screen, kind == kInventory8603 ? (wheel > 0 ? 6u : 7u) : (wheel > 0 ? 4u : 5u));
        if (!click)
            return true;
        for (const Item &it : items)
        {
            const int k = arrowKey8603(it.name);
            if (k >= 0 && inside8603(it, m, (it.y1 - it.y0) * 0.5f))
            {
                menuKey8602(screen, static_cast<uint32_t>(k));
                return true;
            }
        }
        if (kind == kAccept8603)
            menuKey8602(screen, acceptKey8602(g));
        else if (kind == kList8603 || kind == kGeneric8603)
            for (const Item &it : items)
                if (it.addr == focus && inside8603(it, m))
                    menuKey8602(screen, acceptKey8602(g));
        return true;
    }
}

// port 8604 (12-10: keyboard and mouse in every game menu): THE INVENTORY. Its middle is the game's label menu
// "inventory_carousel" (HandleLabelInput_1BB378: key 0 picks the item and opens its item menu, 6 / 7 the previous /
// next item, 10 / 11 the item groups, 4 up to the tabs; while the item menu is open (*(+0x360) set) ACCEPT confirms,
// CANCEL closes it, 4 / 5 move up / down: CountDown2C / NextStep_1BCAB8). It has no box, so the mouse never reached it.
// Now, everything through the game's own keys (port 8602's ring) and links (4300):
//   - the tabs MAP / NOTES / OPTIONS: the highlight follows the mouse (4300's way: the highlighted element's up /
//     down link pointed at the tab for one key), a click opens the tab (ACCEPT on it);
//   - the items: the carousel's area (the middle of the screen, 230..680 x 135..375 in the menus' 910 x 512 units,
//     between the brackets and the item text) brings the highlight back from a tab; a click on its left part is the
//     previous item, on its right part the next, in the middle picks the item (its item menu opens); the wheel
//     turns the carousel; the L1 / R1 pictures (ltrigger / rtrigger) change the item group (8603);
//   - the item menu (Use / Examine / Combine / Reload...): DrawChoiceLabels_1BC758 draws choice i at the pair at
//     0x69D798 (202, 170 in the menus' units), 15 lower each, 20 to the left in 4:3, text size 12, skipping the
//     hidden ones (state +0x1C + 4i = 6); +0x2C is the highlighted one, +0x34 the widest text. The highlight follows
//     the mouse (up / down keys on the game thread, one a tick, until +0x2C is the row), a click on a row confirms
//     it (ACCEPT once it is highlighted), the wheel moves up / down;
//   - Esc, a right click, Backspace: CANCEL (closes the item menu, or the inventory as the pad's CANCEL does);
//     Space: ACCEPT (on the carousel: picks the item).
// The rows' places are logged once each time the item menu opens. PS2X_8604_OFF=1: the inventory as 8603 left it.
namespace
{
    bool on8604()
    {
        static const bool v = [] { const char *e = std::getenv("PS2X_8604_OFF"); return !(e && e[0] == '1'); }();
        return v;
    }

    // the item menu's row the mouse wants (main thread writes, game thread steps the game's highlight there)
    struct Rows8604
    {
        std::mutex m;
        uint32_t screen = 0, carousel = 0;
        int target = -1;
        bool click = false;
        uint32_t seq = 0;
    };
    Rows8604 &rows8604()
    {
        static Rows8604 r;
        return r;
    }

    // game thread: the next key that moves the item menu's highlight to the row wanted (or confirms it, for a click)
    bool rowKey8604(const Guest &g, uint32_t screen, Key8602 &out)
    {
        Rows8604 &r = rows8604();
        std::lock_guard<std::mutex> lock(r.m);
        if (r.screen != screen || r.carousel == 0 || r.target < 0)
            return false;
        const uint32_t cap = g.u32(r.carousel + 0x360u);
        if (cap == 0 || g.u32(cap) == 0)
        {
            r.target = -1;
            r.click = false;
            return false;
        }
        static uint32_t s_seq = ~0u;
        static int s_steps = 0;
        if (r.seq != s_seq)
        {
            s_seq = r.seq;
            s_steps = 0;
        }
        const int cur = static_cast<int>(g.u32(cap + 0x2Cu));
        if (cur != r.target && s_steps < 6)
        {
            ++s_steps;
            const uint32_t key = cur > r.target ? 4u : 5u;
            out = Key8602{key, static_cast<float>(kKeyMask8602[key])};
            return true;
        }
        if (cur == r.target && r.click)
        {
            r.click = false;
            r.target = -1;
            const uint32_t key = acceptKey8602(g);
            out = Key8602{key, static_cast<float>(kKeyMask8602[key])};
            return true;
        }
        r.target = -1; // there (or not getting there): the keys are the player's again
        r.click = false;
        return false;
    }

    // main thread, once a frame on the inventory screen: true when it took the frame
    bool inventory8604(const Guest &g, uint32_t front, uint32_t screen, const std::vector<Item> &items, const gfx::Vector2 &m,
                       bool moved, float fx, float fy, float fw, float fh, bool wide)
    {
        if (!on8604() || !on8603() || !directOn() || g.str(g.u32(screen + 0x48u)) != "inventory_screen")
            return false;
        const uint32_t car = findNamed8603(g, screen, "inventory_carousel");
        if (car == 0)
            return false;
        ps2xMouseSetMenuUp(true);
        g_escIsBack.store(true, std::memory_order_relaxed);
        const uint32_t focusG = focusOf(g, front, screen);
        const uint32_t cap = g.u32(car + 0x360u);
        const bool choice = cap != 0 && g.u32(cap) != 0;
        const bool click = app::IsMouseButtonPressed(app::MOUSE_BUTTON_LEFT);
        if (app::IsMouseButtonPressed(app::MOUSE_BUTTON_RIGHT) || app::IsKeyPressed(app::KEY_ESCAPE) || freeKeyPressed8602(app::KEY_BACKSPACE))
            menuKey8602(screen, cancelKey8602(g));
        if (freeKeyPressed8602(app::KEY_SPACE))
            menuKey8602(screen, !choice && focusG == car ? 0u : acceptKey8602(g));
        const int wheel = wheelSteps8603();
        if (wheel != 0)
            menuKey8602(screen, choice ? (wheel > 0 ? 4u : 5u) : (wheel > 0 ? 6u : 7u));
        static bool s_wasChoice = false;
        if (choice)
        {
            // the item menu's rows, where DrawChoiceLabels_1BC758 writes them
            const float bx = g.f32(0x69D798u) - (wide ? 0.0f : 20.0f), by = g.f32(0x69D79Cu);
            float tw = g.f32(cap + 0x34u);
            if (!(tw > 20.0f && tw < 600.0f))
                tw = 120.0f;
            int under = -1;
            float best = 1e30f;
            std::string said;
            for (int i = 0; i < 4; ++i)
            {
                if (g.u32(cap + 0x1Cu + 4u * static_cast<uint32_t>(i)) == 6u)
                    continue;
                const float y0 = by + 15.0f * static_cast<float>(i);
                Item row{};
                toWindow8603(bx - 6.0f, y0 - 3.0f, bx + tw + 6.0f, y0 + 14.0f, wide, fx, fy, fw, fh, row);
                if (m.x >= row.x0 && m.x <= row.x1 && m.y >= row.y0 && m.y <= row.y1)
                {
                    const float d = std::fabs(m.y - (row.y0 + row.y1) * 0.5f);
                    if (d < best)
                    {
                        best = d;
                        under = i;
                    }
                }
                char b[96];
                std::snprintf(b, sizeof b, " %d:[%.0f %.0f %.0f %.0f]", i, row.x0, row.y0, row.x1, row.y1);
                said += b;
            }
            if (!s_wasChoice)
            {
                static int s_logged = 0;
                if (s_logged++ < 40)
                    std::fprintf(stderr, "[menu] port 8604: item menu open, rows (window px) at%s, highlighted %u\n", said.c_str(), g.u32(cap + 0x2Cu));
            }
            s_wasChoice = true;
            Rows8604 &r = rows8604();
            std::lock_guard<std::mutex> lock(r.m);
            if (r.screen != screen || r.carousel != car)
            {
                r.screen = screen;
                r.carousel = car;
                r.target = -1;
                r.click = false;
            }
            if ((moved || click) && under >= 0 && (under != r.target || click))
            {
                r.target = under;
                r.click = click;
                ++r.seq;
            }
            return true;
        }
        s_wasChoice = false;
        if (click)
            for (const Item &it : items) // the L1 / R1 pictures (8603's arrows)
            {
                const int k = arrowKey8603(it.name);
                if (k >= 0 && inside8603(it, m, (it.y1 - it.y0) * 0.5f))
                {
                    menuKey8602(screen, static_cast<uint32_t>(k));
                    return true;
                }
            }
        const Item *tab = nullptr;
        for (const Item &it : items)
            if (hasLinks(it) && inside8603(it, m))
                tab = &it;
        float mx = 0.0f, my = 0.0f;
        toMenu8603(m, fx, fy, fw, fh, wide, mx, my);
        const bool inCar = mx >= 230.0f && mx <= 680.0f && my >= 135.0f && my <= 375.0f;
        if (click && inCar && focusG == car)
        {
            const uint32_t key = mx < 380.0f ? 6u : (mx > 530.0f ? 7u : 0u);
            menuKey8602(screen, key);
            static int s_logged = 0;
            if (s_logged++ < 60)
                std::fprintf(stderr, "[menu] port 8604: carousel click at %.0f %.0f (menu units): %s\n", mx, my,
                             key == 6u ? "previous item" : (key == 7u ? "next item" : "pick"));
            return true;
        }
        std::lock_guard<std::mutex> lock(g_directMutex);
        if (g_intent.screen != screen)
            g_intent = DirectIntent{};
        g_intent.screen = screen;
        const int64_t t = nowMs();
        if ((moved || click) && tab != nullptr)
        {
            g_intent.target = tab->addr;
            g_intent.targetMs = t;
            g_intent.value = 0;
        }
        else if ((moved || click) && inCar && focusG != car)
        {
            g_intent.target = car;
            g_intent.targetMs = t;
            g_intent.value = 0;
        }
        if (click)
        {
            g_intent.click = tab != nullptr;
            g_intent.clickMs = t;
        }
        if (g_intent.click && t - g_intent.clickMs > 1500)
            g_intent.click = false;
        return true;
    }
}

// port 8606 (12-10: keyboard and mouse in every game menu): THE QUESTION BOXES. The game's small boxes with
// choices (the save / load list's question while *0x339B48 is set, a save point's, the memory card's...) are its
// windows: a list at 0x6F8610 (count, first +4); UpdateWindows_1ADDB0 runs the first one each tick: pad up / down
// move its choice +0xC0 (wrapping in its count +0xBC, +0xC = 0 restarts the blink), cross (bit 0x20 of the mapped
// pad word, MapPadButtons) confirms (CheckDone_1AD480), triangle (0x10) cancels when +0xC8 allows it
// (CheckDoneC8_1AD510). LayoutMenu_1AD5A0 places choice i at +0x58 + 0x1C i ({x, y, w, h} in the PS2's 512 x 448, one
// line apart), DrawMenu_1ACE58 pulses the chosen one. The mouse had nothing there (the save list's own mouse waited
// while *0x339B48 was set; a click in the game was controls.ini's cross on whatever was chosen). Now, while a box with
// choices is up (state +0x10 1 or 2): the choice under the mouse becomes the box's (+0xC0 written on the game thread
// as UpdateWindows is called, as its own up / down does, only when the mouse moved to another one); a click on a
// choice chooses it and then presses cross (the pad press 4201 makes, swapped for 7930 as it does), so the game's own
// CheckDone runs; Esc, a right click and Backspace press triangle when the box can be cancelled; Space presses cross;
// the mouse buttons are box clicks only. Each box's choices are logged once. PS2X_8606_OFF=1: as before.
namespace
{
    std::atomic<uint32_t> g_winAddr8606{0}, g_winSeq8606{0};
    std::atomic<int> g_winRow8606{-1};
    std::atomic<bool> g_winClick8606{false};

    bool on8606()
    {
        static const bool v = [] { const char *e = std::getenv("PS2X_8606_OFF"); return !(e && e[0] == '1'); }();
        return v;
    }

    // main thread, once a frame: true while a question box with choices is up (it then has the mouse)
    bool windowFrame8606(const Guest &g, const gfx::Vector2 &m, bool moved, float fx, float fy, float fw, float fh)
    {
        if (!on8606() || fw < 8.0f || fh < 8.0f)
            return false;
        const uint32_t w = g.u32(0x6F8614u);
        if (w == 0 || !g.ok(w, 0xCC))
            return false;
        const uint32_t count = g.u32(w + 0xBCu), state = g.u32(w + 0x10u);
        if (count == 0 || count > 8 || (state != 1u && state != 2u))
            return false;
        const bool canCancel = g.u32(w + 0xC8u) != 0;
        ps2xMouseSetMenuUp(true);
        g_escIsBack.store(canCancel, std::memory_order_relaxed);
        const float y0r = g.f32(w + 0x58u + 4u);
        const float line = count >= 2 ? g.f32(w + 0x58u + 0x1Cu + 4u) - y0r : 14.0f;
        const float bx0 = g.f32(w + 0x20u), bx1 = bx0 + g.f32(w + 0x28u);
        int under = -1;
        std::string said;
        for (uint32_t i = 0; i < count; ++i)
        {
            const float ry = g.f32(w + 0x58u + 0x1Cu * i + 4u);
            const float wx0 = fx + bx0 / 512.0f * fw, wx1 = fx + bx1 / 512.0f * fw;
            const float wy0 = fy + (ry - line * 0.15f) / 448.0f * fh, wy1 = fy + (ry + line * 0.85f) / 448.0f * fh;
            if (m.x >= wx0 && m.x <= wx1 && m.y >= wy0 && m.y <= wy1)
                under = static_cast<int>(i);
            char b[80];
            std::snprintf(b, sizeof b, " %u:[%.0f %.0f %.0f %.0f]", i, wx0, wy0, wx1, wy1);
            said += b;
        }
        static uint32_t s_seenBox = 0;
        static int s_logged = 0;
        if (w != s_seenBox && s_logged < 60)
        {
            ++s_logged;
            std::fprintf(stderr, "[menu] port 8606: question box 0x%x, %u choices (window px)%s, chosen %u%s\n", w, count, said.c_str(),
                         g.u32(w + 0xC0u), canCancel ? ", can be cancelled" : "");
        }
        s_seenBox = w;
        const bool click = app::IsMouseButtonPressed(app::MOUSE_BUTTON_LEFT);
        if (g_winAddr8606.load(std::memory_order_relaxed) != w)
        {
            g_winAddr8606.store(w, std::memory_order_relaxed);
            g_winRow8606.store(-1, std::memory_order_relaxed);
            g_winClick8606.store(false, std::memory_order_relaxed);
        }
        if (under >= 0 && ((moved && under != g_winRow8606.load(std::memory_order_relaxed)) || click))
        {
            g_winRow8606.store(under, std::memory_order_relaxed);
            if (click)
                g_winClick8606.store(true, std::memory_order_relaxed);
            g_winSeq8606.fetch_add(1u, std::memory_order_relaxed);
        }
        if (canCancel && (app::IsMouseButtonPressed(app::MOUSE_BUTTON_RIGHT) || app::IsKeyPressed(app::KEY_ESCAPE) ||
                          freeKeyPressed8602(app::KEY_BACKSPACE)))
            ps2xMouseQueue(kFace[1]); // triangle: the box's cancel
        if (freeKeyPressed8602(app::KEY_SPACE))
            ps2xMouseQueue(kFace[0]); // cross: the box's confirm
        return true;
    }
}

// port 8606: on the game thread, as UpdateWindows_1ADDB0 is called (before it reads the pad): the choice the mouse moved
// to, and a click's cross press once that choice is the box's
void ps2xWindowsOnUpdate8606(uint8_t *rdram)
{
    if (!on8606() || rdram == nullptr)
        return;
    const Guest g{rdram};
    const uint32_t w = g.u32(0x6F8614u);
    if (w == 0 || w != g_winAddr8606.load(std::memory_order_relaxed) || !g.ok(w, 0xCC))
        return;
    const uint32_t count = g.u32(w + 0xBCu), state = g.u32(w + 0x10u);
    if (count == 0 || count > 8 || (state != 1u && state != 2u))
        return;
    static uint32_t s_seq = 0;
    const uint32_t seq = g_winSeq8606.load(std::memory_order_relaxed);
    if (seq == s_seq)
        return;
    s_seq = seq;
    const int row = g_winRow8606.load(std::memory_order_relaxed);
    if (row < 0 || static_cast<uint32_t>(row) >= count)
        return;
    if (g.u32(w + 0xC0u) != static_cast<uint32_t>(row))
    {
        const uint32_t r = static_cast<uint32_t>(row), zero = 0;
        std::memcpy(rdram + (ps2xRamOff9711(w + 0xC0u)), &r, 4);
        std::memcpy(rdram + (ps2xRamOff9711(w + 0xCu)), &zero, 4);
    }
    if (g_winClick8606.exchange(false, std::memory_order_relaxed))
    {
        ps2xMouseQueue(kFace[0]); // cross: CheckDone_1AD480 on the choice just set
        static int s_logged = 0;
        if (s_logged++ < 60)
            std::fprintf(stderr, "[menu] port 8606: question box 0x%x: choice %d clicked\n", w, row);
    }
}

// port 8607 (12-10: keyboard and mouse in every game menu): THE PAUSE SCREEN and its quit question. pausemenu.xml
// has only text lines (no links), so 4300 left it alone. HookChild6A0908_1D03E0 gives the screen "pause_screen" its
// handlers by event slot: square (2) asks the quit question and cross (0) answers yes (OnPauseEvent339A08_1CFED8,
// the flag *0x339A08), circle (3) skips the scene ("pause_skip" / "pause_skip_fmv" shown) or answers no
// (StepSceneExit_1D00D0), start (8) goes back to the game (ReleaseSceneHolders_1CFF90); ShowControls_1CFCD8 shows the
// lines that go with each (pause_exit, pause_quit_main_menu, pause_skip, or quit_text / quit_yes / quit_no). Now a
// click on a shown line puts that line's key into the ring (port 8602), as its pad button does: "quit to main menu"
// = square, "yes" = cross, "no" = circle, "skip" = circle, "exit" = start. A right click or Backspace is "no" while
// the question is up, else back to the game (start); Esc is "no" while the question is up (Esc stays Start, the
// pause key, otherwise). While the pause screen is up the mouse buttons are its clicks only (a stray left click no
// longer presses cross = "yes, quit"). PS2X_8607_OFF=1: as before.
namespace
{
    bool on8607()
    {
        static const bool v = [] { const char *e = std::getenv("PS2X_8607_OFF"); return !(e && e[0] == '1'); }();
        return v;
    }

    // main thread, once a frame: true while the pause screen is up (it then has the mouse)
    bool pause8607(const Guest &g, uint32_t screen, const gfx::Vector2 &m, float fx, float fy, float fw, float fh)
    {
        if (!on8607() || !on8602() || !directOn() || g.str(g.u32(screen + 0x48u)) != "pause_screen")
            return false;
        const uint32_t wideObj = g.u32(0x33830Cu);
        const bool wide = wideObj && g.u32(wideObj + 0x198u) != 0;
        std::vector<Item> items;
        collect(g, screen, 0, wide, fx, fy, fw, fh, items);
        const bool question = named8603(items, "quit_yes") != nullptr || named8603(items, "quit_no") != nullptr;
        ps2xMouseSetMenuUp(true);
        g_escIsBack.store(question, std::memory_order_relaxed);
        if ((question && app::IsKeyPressed(app::KEY_ESCAPE)) || app::IsMouseButtonPressed(app::MOUSE_BUTTON_RIGHT) ||
            freeKeyPressed8602(app::KEY_BACKSPACE))
            menuKey8602(screen, question ? 3u : 8u);
        if (!app::IsMouseButtonPressed(app::MOUSE_BUTTON_LEFT))
            return true;
        static const struct
        {
            const char *name;
            uint32_t key;
        } kLines[] = {{"quit_yes", 0u}, {"quit_no", 3u}, {"pause_quit_main_menu", 2u}, {"pause_skip", 3u}, {"pause_skip_fmv", 3u}, {"pause_exit", 8u}};
        for (const auto &l : kLines)
            if (const Item *it = named8603(items, l.name))
                if (inside8603(*it, m, std::max(2.0f, (it->y1 - it->y0) * 0.4f)))
                {
                    menuKey8602(screen, l.key);
                    static int s_logged = 0;
                    if (s_logged++ < 60)
                        std::fprintf(stderr, "[menu] port 8607: pause screen: %s clicked (key %u)\n", l.name, l.key);
                    break;
                }
        return true;
    }
}

// port 8608 (12-10: keyboard and mouse in every game menu): THE KEYCAP PROMPTS IN MENUS. Port 7911 shows the
// first key bound to a button (controls.ini: cross = E, Enter, MouseLeft -> "E"), but in a menu the keys people
// press are Enter (ACCEPT) and Escape (back, where 4300 / 8603 / 8606 / 8607 made Esc go back). Now, while a game
// menu is up and the keyboard was used last: ACCEPT's prompt shows Enter (when Enter is one of its keys), CANCEL's
// shows Escape (when Esc goes back on that screen). Not with the Japanese button swap (*0x33EAEC). PS2X_8608_OFF=1:
// the first key, as before.
std::vector<std::string> ps2xCtlNames7940(int a, bool pad); // ps2x_controls.cpp (port 7940)
namespace
{
    std::atomic<int> g_accept8608{0};
    std::atomic<int> g_cancel8608{1};
    std::atomic<bool> g_acceptEnter8608{false};
}

// once a frame on the main thread, after the picture is shown: the game's menus. fx..fh: where the PS2's 512 x 448
// picture is in the window (in the mouse's pixels). pcScreen: the PC SETTINGS screen is up (it does its own).
// port 11001 (automatic test runs: the script's select / waitfocus): the highlighted menu item's name, as this frame
// found it, and when (a name older than half a second counts as no menu)
namespace
{
std::mutex g_focusMutex11001;
std::string g_focus11001;
std::chrono::steady_clock::time_point g_focusAt11001{};
std::vector<std::string> g_items11009; // port 11009: the menu's items with links, top to bottom (then left to right)
// port 11017 (Vulkan run 008: the hospital elevator's panel "hospital_lift_screen" opened, but it is no menu (its
// buttons have no links), so the script's waitfocus * never saw it): the shown screen's own name, menu or not
std::string g_screen11017;
std::chrono::steady_clock::time_point g_screenAt11017{};
void noteScreen11017(const std::string &name)
{
    std::lock_guard<std::mutex> lock(g_focusMutex11001);
    g_screen11017 = name;
    g_screenAt11017 = std::chrono::steady_clock::now();
}
void noteFocus11001(const std::string &name)
{
    std::lock_guard<std::mutex> lock(g_focusMutex11001);
    g_focus11001 = name;
    g_focusAt11001 = std::chrono::steady_clock::now();
}
} // namespace
std::vector<std::string> ps2xMenuItems11009() // port 11009
{
    std::lock_guard<std::mutex> lock(g_focusMutex11001);
    if (std::chrono::steady_clock::now() - g_focusAt11001 > std::chrono::milliseconds(500))
        return {};
    return g_items11009;
}
std::string ps2xMenuScreen11017() // port 11017 ("" when none shows; older than half a second counts as none)
{
    std::lock_guard<std::mutex> lock(g_focusMutex11001);
    if (std::chrono::steady_clock::now() - g_screenAt11017 > std::chrono::milliseconds(500))
        return std::string();
    return g_screen11017;
}
std::string ps2xMenuFocus11001()
{
    std::lock_guard<std::mutex> lock(g_focusMutex11001);
    if (std::chrono::steady_clock::now() - g_focusAt11001 > std::chrono::milliseconds(500))
        return std::string();
    return g_focus11001;
}

void ps2xMouseMenuFrame(const uint8_t *rdram, float fx, float fy, float fw, float fh, bool pcScreen)
{
    const Guest g{rdram};
    {
        static const bool kOn7930 = [] { const char *e = std::getenv("PS2X_7930_OFF"); return !(e && *e && std::atoi(e) != 0); }();
        // port 7931: also with 7930 off: JAPANESE CONFIRM/CANCEL BUTTON sets the same word in any language
        static const bool kOn7931 = [] { const char *e = std::getenv("PS2X_7931_OFF"); return !(e && *e && std::atoi(e) != 0); }();
        if ((kOn7930 || kOn7931) && rdram) // port 7930: the game's Japanese button swap (func_001F37C0 reads *0x33EAEC)
            g_padSwap7930.store(g.u32(0x33EAECu) != 0u, std::memory_order_relaxed);
    }
    // port 8601 (12-10: keyboard and mouse in every menu): a mouse click or wheel step over the window, or Esc,
    // Enter, Space or Backspace, counts as the keyboard / mouse used last (port 3402's word), so every prompt shows
    // keys (port 7911) as soon as the mouse is used, not only after a key bound to a pad button.
    // PS2X_8601_OFF=1: only the button keys count, as before
    {
        static const bool s_on8601 = [] { const char *e = std::getenv("PS2X_8601_OFF"); return !(e && e[0] == '1'); }();
        if (s_on8601 && app::IsCursorOnScreen() &&
            (app::IsMouseButtonPressed(app::MOUSE_BUTTON_LEFT) || app::IsMouseButtonPressed(app::MOUSE_BUTTON_RIGHT) ||
             app::IsMouseButtonPressed(app::MOUSE_BUTTON_MIDDLE) || app::GetMouseWheelMove() != 0.0f))
            g_ps2xLastInput3402.store(1, std::memory_order_relaxed);
        if (s_on8601 && (app::IsKeyPressed(app::KEY_ESCAPE) || app::IsKeyPressed(app::KEY_ENTER) || app::IsKeyPressed(app::KEY_KP_ENTER) ||
                         app::IsKeyPressed(app::KEY_SPACE) || app::IsKeyPressed(app::KEY_BACKSPACE)))
            g_ps2xLastInput3402.store(1, std::memory_order_relaxed);
    }
    // port 8608: which face is ACCEPT / CANCEL now, and is Enter one of ACCEPT's keys (for the prompts, below)
    if (rdram)
    {
        const uint32_t a = g.u32(0x339230u), c = g.u32(0x339234u);
        g_accept8608.store(a < 4u ? static_cast<int>(a) : 0, std::memory_order_relaxed);
        g_cancel8608.store(c < 4u ? static_cast<int>(c) : 1, std::memory_order_relaxed);
        static int s_look8608 = 0;
        static int s_face8608 = -1;
        const int face = a < 4u ? static_cast<int>(a) : 0;
        if (face != s_face8608 || --s_look8608 <= 0) // controls.ini can change while playing: look again now and then
        {
            s_face8608 = face;
            s_look8608 = 60;
            static const int kAction[4] = {4, 7, 6, 5}; // cross, triangle, square, circle -> ps2x_controls.cpp actions
            bool enter = false;
            for (const std::string &n : ps2xCtlNames7940(kAction[face], false))
                enter = enter || n == "Enter";
            g_acceptEnter8608.store(enter, std::memory_order_relaxed);
        }
    }
    static gfx::Vector2 s_last{-1.0f, -1.0f};
    static uint32_t s_lastScreen = 0;
    static int s_logged = 0;
    const gfx::Vector2 m = app::GetMousePosition();
    const bool moved = std::fabs(m.x - s_last.x) + std::fabs(m.y - s_last.y) > 0.5f;
    s_last = m;
    g_picX7207.store(fx, std::memory_order_relaxed); // port 7207: where the PS2's picture is, for the panels' marker
    g_picY7207.store(fy, std::memory_order_relaxed);
    g_picW7207.store(fw, std::memory_order_relaxed);
    g_picH7207.store(fh, std::memory_order_relaxed);
    if (!pcScreen && rdram && windowFrame8606(g, m, moved, fx, fy, fw, fh)) // port 8606: a question box's choices first
        return;
    // port 4302: the save / load list (2401's, drawn in the menu's 512 x 512 units over the whole picture): the line
    // under the mouse becomes the cursor's, a click on it picks it, right click / Esc go back, the wheel scrolls
    {
        float x0, y0, step, picX;
        uint32_t lines, cursor;
        if (!pcScreen && directOn() && fw >= 8.0f && fh >= 8.0f && ps2xSaveListGeometry(x0, y0, step, picX, lines, cursor))
        {
            ps2xMouseSetMenuUp(true);
            g_escIsBack.store(true, std::memory_order_relaxed);
            const float ux = (m.x - fx) / fw * 512.0f, uy = (m.y - fy) / fh * 512.0f;
            const float xEnd = picX > x0 + 40.0f ? picX - 4.0f : 512.0f - 8.0f;
            int line = -1;
            if (ux >= x0 - 16.0f && ux <= xEnd && uy >= y0)
            {
                const int i = static_cast<int>((uy - y0) / step);
                if (i >= 0 && static_cast<uint32_t>(i) < lines)
                    line = i;
            }
            static int64_t s_seenMs = 0;
            if (nowMs() - s_seenMs > 1000)
                std::fprintf(stderr, "[menu] save list: %u lines from %.0f,%.0f (step %.1f, picture at x %.0f, 512 x 512 units) = window %.0f,%.0f step %.1f px (port 4302)\n",
                             lines, x0, y0, step, picX, fx + x0 / 512.0f * fw, fy + y0 / 512.0f * fh, step / 512.0f * fh);
            s_seenMs = nowMs();
            const bool click = app::IsMouseButtonPressed(app::MOUSE_BUTTON_LEFT);
            // port 8602: Backspace is back too, and Space presses ACCEPT on the cursor's line (as Enter does), while
            // controls.ini binds them to nothing
            // port 9000: the keys go to the save list's name / copy / delete menu too; while a name is typed, Esc,
            // Backspace and Space are its (back / erase / a space), not the list's
            const bool typing9000 = ps2xSaveListKeys9000();
            const bool back = app::IsMouseButtonPressed(app::MOUSE_BUTTON_RIGHT) ||
                              (!typing9000 && (app::IsKeyPressed(app::KEY_ESCAPE) || freeKeyPressed8602(app::KEY_BACKSPACE)));
            if (!typing9000 && freeKeyPressed8602(app::KEY_SPACE))
                ps2xMouseQueue(ps2xMouseAcceptButton(rdram));
            static float s_wheelS = 0.0f;
            s_wheelS += app::GetMouseWheelMove();
            int wheel = 0;
            if (std::fabs(s_wheelS) >= 1.0f)
            {
                wheel = s_wheelS > 0.0f ? 1 : -1;
                s_wheelS -= static_cast<float>(wheel);
            }
            // port 4306 (11-25: "a way to scroll down the menu with just the cursor alone"): on a scroll arrow
            // (left of the first / last line) or within a line of the list's top / bottom edge, it scrolls by itself
            int edge = 0;
            const bool xIn = ux >= x0 - 16.0f && ux <= xEnd;
            const float yEnd = y0 + step * static_cast<float>(lines);
            if (xIn && uy >= y0 - step && uy < y0)
                edge = -1;
            else if (xIn && uy >= yEnd && uy < yEnd + step)
                edge = 1;
            else if (line >= 0 && ux >= x0 - 16.0f && ux <= x0 + 3.0f && lines > 1)
                edge = line == 0 ? -1 : (static_cast<uint32_t>(line) == lines - 1u ? 1 : 0);
            else if (line >= 0 && lines > 1) // port 4308: resting on the first / last line (scrolls when there's more)
                edge = line == 0 ? -2 : (static_cast<uint32_t>(line) == lines - 1u ? 2 : 0);
            // (port 4308: the arrow zone below the list reaches down to the picture's bottom too)
            if (edge == 0 && xIn && uy >= yEnd + step)
                edge = 1;
            // port 8609 (12-12: the list scrolled by itself when the mouse rested in the wrong place): nothing
            // scrolls from where the mouse rests. Only the wheel, or the left button held down on a scroll arrow
            // (beside / just above the first line, beside / below the last line), scrolls it. Resting on the first /
            // last line (4308's +-2) does nothing. A click on an arrow scrolls; it never picks the line beside it.
            // PS2X_8609_OFF=1: as 4306 / 4308.
            if (saveScrollOn8609())
            {
                // the bigger arrows (8609 draws them 1.6x, centred at x0 - 4): their beside-the-line zone reaches
                // x0 - 20 .. x0 + 5 on the first / last line
                if (lines > 1 && ux >= x0 - 20.0f && ux <= x0 + 5.0f && uy >= y0)
                {
                    const int row = (int)((uy - y0) / step);
                    if (row == 0)
                        edge = -1;
                    else if (row == (int)lines - 1)
                        edge = 1;
                }
                const int arrow = (edge == 1 || edge == -1) ? edge : 0;
                ps2xSaveListArrowHover8609(arrow);
                edge = app::IsMouseButtonDown(app::MOUSE_BUTTON_LEFT) ? arrow : 0;
                ps2xSaveListMouseEdge(edge);
                ps2xSaveListMouse((moved || click) ? line : -1, click && line >= 0 && arrow == 0, back, wheel);
                return;
            }
            ps2xSaveListMouseEdge(edge);
            ps2xSaveListMouse((moved || click) ? line : -1, click && line >= 0 && (edge == 0 || edge == 2 || edge == -2), back, wheel);
            return;
        }
    }
    const uint32_t front = g.u32(0x339168u);
    const uint32_t screen = front ? g.u32(front + 0x158u) : 0u;
    const uint32_t focus = front ? g.u32(front + 0x154u) : 0u;
    if (!pcScreen && fw >= 8.0f && fh >= 8.0f && screen && pause8607(g, screen, m, fx, fy, fw, fh)) // port 8607
        return;
    if (pcScreen || fw < 8.0f || fh < 8.0f || !screen || (!focus && !widgetNoFocus8603(g, screen))) // (port 8603)
    {
        ps2xMouseSetMenuUp(pcScreen);
        g_escIsBack.store(false, std::memory_order_relaxed); // port 4300
        s_lastScreen = 0;
        return;
    }
    const uint32_t wideObj = g.u32(0x33830Cu);
    const bool wide = wideObj && g.u32(wideObj + 0x198u) != 0;
    std::vector<Item> items;
    collect(g, screen, 0, wide, fx, fy, fw, fh, items);
    size_t focusAt = items.size();
    for (size_t i = 0; i < items.size(); ++i)
        if (items[i].addr == focus)
            focusAt = i;
    // a menu: the highlighted element is on this screen and links somewhere (the game's HUD has no links)
    const bool menu = focusAt < items.size() && hasLinks(items[focusAt]);
    ps2xMouseSetMenuUp(menu);
    g_escIsBack.store(menu && directOn(), std::memory_order_relaxed); // port 4300
    noteFocus11001(menu && focusAt < items.size() ? items[focusAt].name : std::string()); // port 11001
    noteScreen11017(g.str(g.u32(screen + 0x48u))); // port 11017
    {
        // port 11009: the items in screen order (the order DOWN goes through), for the script's counted presses
        std::vector<const Item *> order;
        if (menu)
            for (const Item &it : items)
                if (hasLinks(it))
                    order.push_back(&it);
        std::stable_sort(order.begin(), order.end(), [](const Item *a, const Item *b) { return a->y0 != b->y0 ? a->y0 < b->y0 : a->x0 < b->x0; });
        std::vector<std::string> names;
        for (const Item *it : order)
            names.push_back(it->name);
        std::lock_guard<std::mutex> lock(g_focusMutex11001);
        g_items11009.swap(names);
    }
    if (screen != s_lastScreen && s_logged < 40)
    {
        ++s_logged;
        s_lastScreen = screen;
        std::string list;
        for (const Item &it : items)
            if (hasLinks(it))
            {
                char box[96];
                std::snprintf(box, sizeof box, " [%.0f %.0f %.0f %.0f]", it.x0, it.y0, it.x1, it.y1); // port 4203
                list += " " + it.name + box;
            }
        std::fprintf(stderr, "[mouse] screen 0x%x (%s): %zu shown, picture at %.0f %.0f %.0f x %.0f%s, links on:%s (port 4201)\n", screen,
                     menu ? "a menu" : "not a menu", items.size(), fx, fy, fw, fh, wide ? " (wide)" : "", list.empty() ? " none" : list.c_str());
    }
    { // port 8603: each screen's name as it comes up, and what is highlighted (the first 200)
        static uint32_t s_named8603 = 0;
        static int s_namedLogs8603 = 0;
        if (on8603() && screen != s_named8603 && s_namedLogs8603 < 200)
        {
            ++s_namedLogs8603;
            s_named8603 = screen;
            std::string shown;
            for (const Item &it : items)
                shown += " " + it.name;
            std::fprintf(stderr, "[menu] port 8603: screen \"%s\" (state 0x%x), highlighted \"%s\"%s; shown:%s\n", g.str(g.u32(screen + 0x48u)).c_str(),
                         g.u32(front + 0x150u), focus ? g.str(g.u32(focus + 0x48u)).c_str() : "", menu ? " (a menu)" : "", shown.c_str());
        }
    }
    if (inventory8604(g, front, screen, items, m, moved, fx, fy, fw, fh, wide)) // port 8604: the inventory, linked tabs too
        return;
    if (!menu)
    {
        widgetScreen8603(g, front, screen, focus, items, m, moved, fx, fy, fw, fh, wide); // port 8603
        return;
    }
    // the element under the mouse: the smallest box with links that holds it
    size_t hover = items.size();
    float best = 1e30f;
    for (size_t i = 0; i < items.size(); ++i)
    {
        const Item &it = items[i];
        if (!hasLinks(it) || m.x < it.x0 || m.x > it.x1 || m.y < it.y0 || m.y > it.y1)
            continue;
        const float area = (it.x1 - it.x0) * (it.y1 - it.y0);
        if (area < best)
        {
            best = area;
            hover = i;
        }
    }
    // port 4300: what the mouse wants, for the game thread (ps2xMenuDirectOnFeed), instead of pad presses
    if (directOn())
    {
        const int64_t t = nowMs();
        const bool click = app::IsMouseButtonPressed(app::MOUSE_BUTTON_LEFT);
        // port 8602: Backspace is back too, Space is ACCEPT on the highlighted item (while controls.ini binds them to
        // nothing)
        const bool back = app::IsMouseButtonPressed(app::MOUSE_BUTTON_RIGHT) || app::IsKeyPressed(app::KEY_ESCAPE) ||
                          freeKeyPressed8602(app::KEY_BACKSPACE);
        if (freeKeyPressed8602(app::KEY_SPACE))
            menuKey8602(screen, acceptKey8602(g));
        static float s_wheelD = 0.0f;
        static int64_t s_wheelDMs = 0;
        const float wheel = app::GetMouseWheelMove();
        if (wheel != 0.0f && (s_wheelD == 0.0f || (wheel > 0.0f) == (s_wheelD > 0.0f)))
            s_wheelD += wheel;
        else if (wheel != 0.0f)
            s_wheelD = wheel;
        int steps = 0;
        if (std::fabs(s_wheelD) >= 1.0f && t - s_wheelDMs >= 120)
        {
            steps = s_wheelD > 0.0f ? 1 : -1;
            s_wheelD -= static_cast<float>(steps);
            s_wheelDMs = t;
        }
        if (wheel == 0.0f && t - s_wheelDMs > 300)
            s_wheelD = 0.0f;
        static int s_clicksLoggedD = 0;
        if (click && s_clicksLoggedD < 60)
        {
            ++s_clicksLoggedD;
            std::fprintf(stderr, "[menu] click at %.0f %.0f: on %s, highlighted %s (port 4300)\n", m.x, m.y,
                         hover < items.size() ? items[hover].name.c_str() : "nothing", focusAt < items.size() ? items[focusAt].name.c_str() : "?");
        }
        // port 4301: the values to the right of a row (a toggle's word, a slider's bar and knob): shown items with
        // no links whose middle is at the row's height and that start right of the row's left half
        size_t valueRow = items.size();
        int valueKind = 0;
        uint32_t thumb = 0;
        if (hover >= items.size())
            for (size_t r = 0; r < items.size() && valueRow >= items.size(); ++r)
            {
                if (!hasLinks(items[r]))
                    continue;
                const Item &row = items[r];
                float ux0 = 1e30f, uy0 = 1e30f, ux1 = -1e30f, uy1 = -1e30f;
                size_t bar = items.size(), knob = items.size();
                for (size_t v = 0; v < items.size(); ++v)
                {
                    const Item &it = items[v];
                    const float cy = (it.y0 + it.y1) * 0.5f;
                    if (hasLinks(it) || cy < row.y0 || cy > row.y1 || it.x0 < (row.x0 + row.x1) * 0.5f)
                        continue;
                    if (it.x1 - it.x0 > (row.x1 - row.x0) * 1.5f)
                        continue; // (a whole-screen picture)
                    ux0 = std::min(ux0, it.x0);
                    uy0 = std::min(uy0, it.y0);
                    ux1 = std::max(ux1, it.x1);
                    uy1 = std::max(uy1, it.y1);
                    const float w = it.x1 - it.x0, h = it.y1 - it.y0;
                    if (w > h * 4.0f)
                        bar = v;
                    else if (w < h * 1.6f && h < w * 1.6f)
                        knob = v;
                }
                const float pad = (row.y1 - row.y0) * 0.25f;
                if (ux1 > ux0 && m.x >= ux0 - pad && m.x <= ux1 + pad && m.y >= row.y0 && m.y <= row.y1)
                {
                    valueRow = r;
                    valueKind = bar < items.size() && knob < items.size() ? 2 : 1;
                    thumb = valueKind == 2 ? items[knob].addr : 0u;
                }
            }
        // the mouse's x in the menus' 910-wide units (as collect() maps them, the other way)
        const uint32_t wideObjD = g.u32(0x33830Cu);
        const bool wideD = wideObjD && g.u32(wideObjD + 0x198u) != 0;
        const float px = (m.x - fx) / fw * 512.0f;
        const float x910 = wideD ? px * 910.0f / 512.0f : px * 682.0f / 512.0f + 114.0f;
        std::lock_guard<std::mutex> lock(g_directMutex);
        if (g_intent.screen != screen)
            g_intent = DirectIntent{};
        g_intent.screen = screen;
        if ((moved || click) && hover < items.size())
        {
            g_intent.target = items[hover].addr;
            g_intent.targetMs = t;
            g_intent.value = 0;
        }
        if (moved && !click && valueRow < items.size() && g_intent.value == 0)
        {
            g_intent.target = items[valueRow].addr; // (over a row's value: that row is highlighted, as over its name)
            g_intent.targetMs = t;
        }
        if (click && valueRow < items.size())
        {
            g_intent.target = items[valueRow].addr;
            g_intent.targetMs = t;
            g_intent.value = valueKind;
            g_intent.thumb = thumb;
            g_intent.x = x910;
            g_intent.dragging = valueKind == 2;
        }
        if (g_intent.value == 2 && g_intent.dragging)
        {
            if (app::IsMouseButtonDown(app::MOUSE_BUTTON_LEFT))
                g_intent.x = x910;
            else
                g_intent.dragging = false;
        }
        if (click)
        {
            g_intent.click = hover < items.size(); // a click outside every item does nothing (a value: 4301 above)
            g_intent.clickMs = t;
        }
        if (g_intent.click && t - g_intent.clickMs > 1500)
            g_intent.click = false; // the highlight never got there
        if (back)
            g_intent.back = true;
        if (steps != 0 && std::abs(g_intent.wheel + steps) <= 3)
            g_intent.wheel += steps;
        return;
    }
    // port 4204 (11-25: "doesn't work well in the main menu, it scrolls down a lot"): every press the mouse
    // makes is logged (up to 300), with why, so the next log shows where the scrolling comes from
    static int s_pressLogged = 0;
    const auto press = [&](uint16_t mask, const char *why, const char *to)
    {
        ps2xMouseQueue(mask);
        if (s_pressLogged < 300)
        {
            ++s_pressLogged;
            std::fprintf(stderr, "[mouse] press %04x (%s%s%s), highlighted %s, mouse %.0f %.0f at %lld ms (port 4204)\n", mask, why,
                         to ? " to " : "", to ? to : "", focusAt < items.size() ? items[focusAt].name.c_str() : "?", m.x, m.y,
                         static_cast<long long>(nowMs() % 1000000));
        }
    };
    // port 4204: the wheel: a laptop touchpad sends many small wheel moves for one swipe (4201 pressed up / down
    // for each frame with any); now one press per whole wheel step, at most one each 0.15 s
    static float s_wheel = 0.0f;
    static int64_t s_wheelMs = 0;
    const float wheel = app::GetMouseWheelMove();
    if (wheel != 0.0f && (s_wheel == 0.0f || (wheel > 0.0f) == (s_wheel > 0.0f)))
        s_wheel += wheel;
    else if (wheel != 0.0f)
        s_wheel = wheel;
    if (std::fabs(s_wheel) >= 1.0f && nowMs() - s_wheelMs >= 150 && !busy())
    {
        press(s_wheel > 0.0f ? kUp : kDown, "wheel", nullptr);
        s_wheel -= s_wheel > 0.0f ? 1.0f : -1.0f;
        s_wheelMs = nowMs();
    }
    if (wheel == 0.0f && nowMs() - s_wheelMs > 300)
        s_wheel = 0.0f; // what's left of a swipe
    if (app::IsMouseButtonPressed(app::MOUSE_BUTTON_RIGHT))
        press(ps2xMouseCancelButton(rdram), "right click", nullptr);
    static uint32_t s_targetAddr = 0;
    if (moved && hover < items.size())
    {
        s_targetAddr = items[hover].addr;
    }
    const bool click = app::IsMouseButtonPressed(app::MOUSE_BUTTON_LEFT);
    if (click && hover < items.size())
    {
        s_targetAddr = items[hover].addr;
    }
    static int s_clicksLogged = 0;
    if (click && s_clicksLogged < 60) // port 4203
    {
        ++s_clicksLogged;
        std::fprintf(stderr, "[mouse] click at %.0f %.0f: on %s, highlighted %s (port 4203)\n", m.x, m.y,
                     hover < items.size() ? items[hover].name.c_str() : "nothing", focusAt < items.size() ? items[focusAt].name.c_str() : "?");
    }
    // port 4204 (11-25, main menu with a mouse: "it scrolls down a lot"): the way to the element wanted is
    // worked out once, all its presses are sent, and nothing more is sent until the highlight has stayed put for
    // 0.5 s after the last; then, if it isn't there (a press the game didn't take), the way from where it is, at
    // most 3 times for one element. 4201 / 4203 worked out one press at a time from the highlight the game showed,
    // so a highlight that moves late (the main menu's) got more presses than the way had, and went past and round.
    // Elements are matched by name (the screen's links are names).
    static std::string s_wantName;
    static int s_plans = 0;
    static int64_t s_settleUntil = 0;
    static uint32_t s_lastFocus = 0;
    if (focus != s_lastFocus)
    {
        s_lastFocus = focus;
        if (s_settleUntil != 0)
            s_settleUntil = std::max(s_settleUntil, nowMs() + 500);
    }
    if (busy())
        s_settleUntil = nowMs() + 500;
    // port 4208: the game queues a screen's presses and runs them later (HandleMessage_1B0B70's ring +0x18, one a
    // tick when it isn't busy), so after a press nothing more is sent until the highlight has moved (or 3 s), and
    // 4205's walk is no longer used after a jump that didn't land (its extra presses landed later, past the item)
    static int64_t s_pressedMs = 0;
    static uint32_t s_pressedFrom = 0;
    if (s_pressedMs != 0 && (focus != s_pressedFrom || nowMs() - s_pressedMs > 3000))
        s_pressedMs = 0;
    static int s_focusLogged = 0;
    static uint32_t s_focusSeen = 0;
    if (focus != s_focusSeen)
    {
        if (s_focusSeen != 0 && s_focusLogged < 200)
        {
            ++s_focusLogged;
            std::fprintf(stderr, "[mouse] highlight now %s at %lld ms (port 4208)\n", focusAt < items.size() ? items[focusAt].name.c_str() : "?",
                         static_cast<long long>(nowMs() % 1000000));
        }
        s_focusSeen = focus;
    }
    // port 4207 (11-25: "can you redesign, how the main menu reacts to the mouse? It sorta acts like the d-pad
    // or the joystick"): the highlight jumps straight to the element under the mouse, by the game's own move. A
    // D-pad press on an element runs UseSlot_1AE9B0, which finds the element named by that direction's link text
    // (+0x54 + 12 * slot, a name pointer; SendToNamed_1B2650 matches it to each element's +0x4C id) and moves the
    // highlight there (its method +0x58: Attach_1AF120 -- the old one's SetMode15, the new one's +0x10 and its
    // focus hooks) with the move sound (+0x60: PlaySlotSound_1AEB78). So for one press the highlighted element's
    // down link (up when the element wanted is above) is pointed at the wanted element's name (+0x48), the press is
    // made, and the link is put back as soon as the highlight has moved (or after 1 s; only if it still holds what
    // was written and the element is still on the screen). This is the one place the mouse writes to the game. If
    // the highlight didn't get there, 4205's walk along the links is used for that element.
    struct LinkPatch
    {
        uint32_t at = 0, was = 0, now = 0, elem = 0;
        int64_t ms = 0;
    };
    static LinkPatch s_patch;
    if (s_patch.at != 0 && (focus != s_patch.elem || nowMs() - s_patch.ms > 3000) && !busy()) // port 4208: 3 s (4207: 1 s)
    {
        bool still = false;
        for (const Item &it : items)
            if (it.addr == s_patch.elem)
                still = true;
        if (still && g.u32(s_patch.at) == s_patch.now)
            std::memcpy(const_cast<uint8_t *>(rdram) + (ps2xRamOff9711(s_patch.at)), &s_patch.was, 4);
        s_patch = LinkPatch{};
    }
    const bool settled = !busy() && nowMs() >= s_settleUntil && s_patch.at == 0 && s_pressedMs == 0;
    const bool stepTaken = settled; // (the click below waits for the same)
    {
        size_t to = items.size();
        for (size_t i = 0; i < items.size(); ++i)
            if (items[i].addr == s_targetAddr)
                to = i;
        const std::string want = to < items.size() ? items[to].name : std::string();
        if (want != s_wantName)
        {
            s_wantName = want;
            s_plans = 0;
        }
        if (s_targetAddr != 0 && settled)
        {
            if (to >= items.size() || (focusAt < items.size() && items[focusAt].name == want))
                s_targetAddr = 0; // gone, or there
            else if (s_plans >= 6) // port 4208: 3 jumps, then 3 steps (4206: 5 walks)
                s_targetAddr = 0; // not getting there
            else if (s_plans < 3 && focusAt < items.size() && g.u32(items[to].addr + 0x48u) != 0 && g.u32(items[to].addr + 0x14u) == 0)
            {
                // port 4207: the jump
                ++s_plans;
                const bool below = (items[to].y0 + items[to].y1) > (items[focusAt].y0 + items[focusAt].y1);
                const uint32_t slot = below ? 5u : 4u;
                const uint32_t at = items[focusAt].addr + 0x54u + 12u * slot;
                if (g.ok(at, 4))
                {
                    s_patch.at = at;
                    s_patch.was = g.u32(at);
                    s_patch.now = g.u32(items[to].addr + 0x48u);
                    s_patch.elem = items[focusAt].addr;
                    s_patch.ms = nowMs();
                    std::memcpy(const_cast<uint8_t *>(rdram) + (ps2xRamOff9711(at)), &s_patch.now, 4);
                    press(below ? kDown : kUp, "jump", want.c_str());
                    s_pressedMs = nowMs();
                    s_pressedFrom = focus;
                }
                s_settleUntil = nowMs() + 350;
            }
            else
            {
                ++s_plans;
                const std::vector<uint16_t> way = wayTo(items, focusAt, to);
                if (way.empty())
                    s_targetAddr = 0; // no way there along the links
                if (!way.empty()) // port 4208: one step, then wait for it as for a jump
                {
                    press(way.front(), "walk", want.c_str());
                    s_pressedMs = nowMs();
                    s_pressedFrom = focus;
                }
                s_settleUntil = nowMs() + 500;
            }
        }
    }
    static bool s_clickWaiting = false;
    if (click && hover < items.size())
        s_clickWaiting = true;
    else if (click)
        s_clickWaiting = false; // a click outside every element does nothing
    if (s_clickWaiting && s_targetAddr == 0 && !busy() && stepTaken)
    {
        s_clickWaiting = false;
        if (hover < items.size() && hover == focusAt)
        {
            const uint32_t a = g.u32(0x339230u);
            press(a < 4u ? kFace[a] : kFace[0], "click", nullptr);
        }
    }
}

// port 4202 (11-25: "You can use the mouse cursor that is used in game for selecting things like the elevator
// buttons"): while a menu or PC SETTINGS is up, the mouse pointer is the game's own: texture 11 of the menus' set,
// "sho_pointer" (LoadAll_1B3398; Hold_1B6D90 takes it for the panels' pointer), as librw converted it from the
// game's dictionary. The game draws it as a 40 x 40 quad with its top-left corner at the pointer's place, in the
// PS2's 512 x 448 (DrawMarker_1B6E38, ClampView_1B7050 keeps that corner on screen), so it's drawn the same here:
// top-left corner at the mouse, 40 / 512 of the picture's width by 40 / 448 of its height. The window's own pointer
// is hidden while it shows. Port 4203 (requested: "make the mouse pointer smaller and line up"): drawn square, 1 / 30
// of the picture's height (4202's 40 / 512 x 40 / 448 was 200 x 128 in a 2560 x 1440 picture), with its tip (the
// opaque texel nearest the top-left corner) on the mouse's point. Not shown (the window's pointer instead) while the game is played, when the texture
// isn't there (librw off), when the mouse is outside the window, or 4 s after the mouse last moved (the pad or keys
// in use). PS2X_GAME_POINTER=0: the window's pointer always.
// port 7207 (12-05 list: "mouse over the top of game. It shouldn't be there, it should go away when you don't
// move it also the mouse should show up with the cursor we used on the main menu when we do move it"; 12-05: "Use
// that also for the menus there, elevator, puzzles ect."): while the game is played the window's pointer is hidden
// too; moving the mouse shows 4202's game pointer (sho_pointer) for 4 s, as in the menus. On the game's own pointer
// panels (elevator buttons, puzzles: every panel that draws its marker with DrawMarker_1B6E38) the mouse moves the
// game's marker itself (a hook in ps2_runtime.cpp puts the marker where the mouse is when it has moved, kept in the
// panel as ClampView_1B7050 keeps it), so there is one pointer, the game's, and a left click is the controls.ini
// cross (interact) the panel already takes. PS2X_7207_OFF=1: the window's pointer while playing, as before.
// game thread, each DrawMarker_1B6E38: true (and where the marker's top-left goes) when the mouse moved since the last
// port 7208 (12-05 on 7207: "the cursor should match the new size we have"): the panels' marker is drawn the
// size of the menus' pointer (4203: 1 / 30 of the picture's height, square on screen) instead of the game's 40 x 40,
// its tip on the marker's point (the point the panel tests, ScrollSlotMenu_1C5CB8 & co.). For ps2_runtime.cpp's
// SetSpriteQuad_1B38A8 hook inside DrawMarker_1B6E38: false until the pointer texture is known. PS2X_7208_OFF=1:
// the game's 40 x 40
bool ps2xMousePanelSize7208(float &w, float &h, float &tipU, float &tipV)
{
    if (off7208())
        return false;
    w = g_size7208W.load(std::memory_order_relaxed);
    h = g_size7208H.load(std::memory_order_relaxed);
    tipU = g_tip7208U.load(std::memory_order_relaxed);
    tipV = g_tip7208V.load(std::memory_order_relaxed);
    return w > 1.0f && h > 1.0f;
}

// port 11020: the test script's "point x y": the panel pointer goes there next DrawMarker, as a mouse move (7207)
// puts it (still kept in the panel by ClampView's limits). Works with PS2X_7207_OFF=1 too (the script asked for it)
static std::atomic<bool> g_forced11020{false};
void ps2xMousePanelSet11020(float x, float y)
{
    g_markX7207.store(x, std::memory_order_relaxed);
    g_markY7207.store(y, std::memory_order_relaxed);
    g_forced11020.store(true, std::memory_order_relaxed);
    g_markMoves7207.fetch_add(1u, std::memory_order_relaxed);
}

bool ps2xMousePanelPoint7207(float &x, float &y)
{
    static uint32_t s_seen = 0;
    g_panelMs7207.store(nowMs(), std::memory_order_relaxed);
    if (off7207() && !g_forced11020.load(std::memory_order_relaxed)) // (port 11020: the script's point still goes)
        return false;
    g_forced11020.store(false, std::memory_order_relaxed);
    const uint32_t m = g_markMoves7207.load(std::memory_order_relaxed);
    if (m == s_seen)
        return false;
    s_seen = m;
    x = g_markX7207.load(std::memory_order_relaxed);
    y = g_markY7207.load(std::memory_order_relaxed);
    return true;
}

void ps2xMousePointerDraw(float fw, float fh)
{
    static const bool s_on = []
    {
        const char *e = std::getenv("PS2X_GAME_POINTER");
        return !(e && *e == '0');
    }();
    static bool s_hidden = false;
    static std::shared_ptr<const Ps2xLibrwPreviewTexture> s_img;
    static gfx::Texture2D s_tex{};
    static float s_tipU = 0.0f, s_tipV = 0.0f; // port 4203: the tip, 0..1 of the texture
    static int s_lookAgain = 0;
    static gfx::Vector2 s_last{-1.0f, -1.0f};
    static int64_t s_movedMs = 0;
    static bool s_logged = false;
    const int64_t t = nowMs();
    const gfx::Vector2 m = app::GetMousePosition();
    if (std::fabs(m.x - s_last.x) + std::fabs(m.y - s_last.y) > 0.5f || app::IsMouseButtonDown(app::MOUSE_BUTTON_LEFT) ||
        app::IsMouseButtonDown(app::MOUSE_BUTTON_RIGHT) || app::GetMouseWheelMove() != 0.0f)
        s_movedMs = t;
    const bool movedNow7207 = std::fabs(m.x - s_last.x) + std::fabs(m.y - s_last.y) > 0.5f; // port 7207
    s_last = m;
    const bool menu = g_menuUp.load(std::memory_order_relaxed);
    const bool play7207 = !menu && !off7207(); // port 7207: the game played (or a pointer panel up)
    if (s_on && (menu || play7207) && --s_lookAgain <= 0)
    {
        s_lookAgain = s_tex.id ? 60 : 30; // a dictionary can be converted again (the image replaced)
        std::shared_ptr<const Ps2xLibrwPreviewTexture> img = ps2xLibrwPreviewTexture("sho_pointer");
        if (img && !ps2xPvHasPixels5605(*img)) // (port 5605: RGBA or palette)
            img.reset();
        if (!menu && !img)
            img = s_img; // port 7207: while playing, the one found in the menus is kept
        if (img != s_img)
        {
            if (s_tex.id)
                gfx::UnloadTexture(s_tex);
            s_tex = gfx::Texture2D{};
            s_img = img;
            if (img)
            {
                std::vector<uint8_t> scratch5605; // port 5605: a palette texture's RGBA, for this upload only
                const std::vector<uint8_t> &px5605 = ps2xPvRgba5605(*img, scratch5605);
                gfx::Image im{const_cast<uint8_t *>(px5605.data()), img->width, img->height, 1, gfx::PIXELFORMAT_UNCOMPRESSED_R8G8B8A8};
                s_tex = gfx::LoadTextureFromImage(im);
                gfx::SetTextureFilter(s_tex, gfx::TEXTURE_FILTER_BILINEAR);
                int best = 1 << 30, tx = 0, ty = 0;
                for (int y = 0; y < img->height; ++y)
                    for (int x = 0; x < img->width; ++x)
                        if (px5605[(static_cast<size_t>(y) * img->width + x) * 4u + 3u] >= 128u && x + y < best)
                        {
                            best = x + y;
                            tx = x;
                            ty = y;
                        }
                s_tipU = best < (1 << 30) ? (tx + 0.5f) / img->width : 0.0f;
                s_tipV = best < (1 << 30) ? (ty + 0.5f) / img->height : 0.0f;
                std::fprintf(stderr, "[mouse] pointer tip at texel %d %d (port 4203)\n", tx, ty);
            }
            if (!s_logged || img)
                std::fprintf(stderr, "[mouse] game pointer sho_pointer: %s (port 4202)\n",
                             img ? (std::to_string(img->width) + " x " + std::to_string(img->height)).c_str() : "not found, the window's pointer");
            s_logged = true;
        }
    }
    const bool onScreen7207 = fw >= 8.0f && fh >= 8.0f && app::IsCursorOnScreen();
    // port 7207: a game pointer panel (elevator, puzzles) drew its marker lately: the game's marker is the pointer
    const bool panel7207 = !off7207() && t - g_panelMs7207.load(std::memory_order_relaxed) < 250;
    const bool show = s_on && (menu || play7207) && !panel7207 && s_tex.id && onScreen7207;
    const bool recent = t - s_movedMs < 4000;
    if (!off7207() && movedNow7207 && onScreen7207)
    {
        // the marker's top-left for the mouse: the game draws it 40 x 40 in the PS2's 512 x 448 from there, its tip
        // (4203's texel) on the mouse's point
        const float pw = g_picW7207.load(std::memory_order_relaxed), ph = g_picH7207.load(std::memory_order_relaxed);
        if (pw >= 8.0f && ph >= 8.0f)
        {
            // port 7208: the marker's point (what the panel tests) is the mouse's point; its picture is drawn with
            // the tip there (ps2xMousePanelSize7208), so no tip offset here (7207 took 4203's tip on a 40 x 40 quad)
            const float tipX7208 = off7208() ? s_tipU * 40.0f : 0.0f, tipY7208 = off7208() ? s_tipV * 40.0f : 0.0f;
            g_markX7207.store((m.x - g_picX7207.load(std::memory_order_relaxed)) / pw * 512.0f - tipX7208, std::memory_order_relaxed);
            g_markY7207.store((m.y - g_picY7207.load(std::memory_order_relaxed)) / ph * 448.0f - tipY7208, std::memory_order_relaxed);
            g_markMoves7207.fetch_add(1u, std::memory_order_relaxed);
        }
    }
    if (s_tex.id && fw >= 8.0f && fh >= 8.0f) // port 7208: the menu pointer's size, in the PS2's 512 x 448
    {
        const float hPx = std::max(16.0f, std::round(fh / 30.0f));
        const float wPx = std::round(hPx * static_cast<float>(s_tex.width) / static_cast<float>(std::max(1, s_tex.height)));
        g_size7208W.store(wPx / fw * 512.0f, std::memory_order_relaxed);
        g_size7208H.store(hPx / fh * 448.0f, std::memory_order_relaxed);
        g_tip7208U.store(s_tipU, std::memory_order_relaxed);
        g_tip7208V.store(s_tipV, std::memory_order_relaxed);
    }
    // the window's pointer: hidden while the game's shows, and with it after 4 s still in a menu; port 7207: while
    // playing it's hidden over the window always (shown only for 4 s after a move when the game's isn't there)
    const bool hide = show || (s_on && !off7207() && onScreen7207 && (panel7207 || (play7207 && (!recent || s_tex.id))));
    if (hide != s_hidden)
    {
        if (hide)
            app::HideCursor();
        else
            app::ShowCursor();
        s_hidden = hide;
    }
    if (!show || !recent)
        return;
    const float h = std::max(16.0f, std::round(fh / 30.0f));
    const float w = std::round(h * static_cast<float>(s_tex.width) / static_cast<float>(std::max(1, s_tex.height)));
    gfx::DrawTexturePro(s_tex, gfx::Rectangle{0.0f, 0.0f, static_cast<float>(s_tex.width), static_cast<float>(s_tex.height)},
                   gfx::Rectangle{std::floor(m.x - s_tipU * w), std::floor(m.y - s_tipV * h), w, h}, gfx::Vector2{0.0f, 0.0f}, 0.0f, gfx::kWhite);
}

// port 7942: where the PS2's picture is in the window (as ps2xMouseMenuFrame was last given it), for the CONTROLS page
// written on the game's own backdrop (ps2_runtime.cpp)
void ps2xPicRect7942(float &x, float &y, float &w, float &h)
{
    x = g_picX7207.load(std::memory_order_relaxed);
    y = g_picY7207.load(std::memory_order_relaxed);
    w = g_picW7207.load(std::memory_order_relaxed);
    h = g_picH7207.load(std::memory_order_relaxed);
}

// port 8608: the key name the prompt for this button (port 7911's action name: "cross" ...) shows in a menu, or false
bool ps2xMenuPromptKey8608(const std::string &action, std::string &key)
{
    static const bool on = [] { const char *e = std::getenv("PS2X_8608_OFF"); return !(e && e[0] == '1'); }();
    if (!on || !g_menuUp.load(std::memory_order_relaxed) || g_padSwap7930.load(std::memory_order_relaxed))
        return false;
    static const char *const kName[4] = {"cross", "triangle", "square", "circle"};
    if (g_acceptEnter8608.load(std::memory_order_relaxed) && action == kName[g_accept8608.load(std::memory_order_relaxed) & 3])
    {
        key = "Enter";
        return true;
    }
    if (g_escIsBack.load(std::memory_order_relaxed) && action == kName[g_cancel8608.load(std::memory_order_relaxed) & 3])
    {
        key = "Escape";
        return true;
    }
    return false;
}
