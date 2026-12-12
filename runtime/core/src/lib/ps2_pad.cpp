#include "runtime/ps2_pad.h"
#include "ps2_host_backend.h" // (port 6610: ps2x::app, raylib behind it)
namespace gfx = ps2x::gfx;
namespace app = ps2x::app;
#include "ps2x_pad_host.h" // port 6503: Linux reads the controllers through SDL3
#include "ps2x_save_manage_9000.h" // port 9000: the save list's name / copy / delete menu holds the pad
#include <chrono> // port 9000
#include <atomic>
#include <cmath> // port 7910
#include <cstdio>
#include <cstdlib> // port 8601
#include <cstring>
#include <string>

uint16_t ps2xControlsKeyboard(float &lx, float &ly, float &rx, float &ry); // ps2x_controls.cpp (port 3107)
uint16_t ps2xControlsController(int pad);                                 // ps2x_controls.cpp (port 3107)
bool ps2xCtlBlocked7940();                                                // ps2x_controls.cpp (port 7940)

// port 3402: what the player pressed last: 0 nothing yet, 1 the keyboard / mouse, 2 a controller (or a pad script /
// replay). The keyboard quit hint (ps2x_hd_pics.cpp) shows Square's key only while it is 1.
std::atomic<int> g_ps2xLastInput3402{0};

// port 7910: BUTTON ICONS = AUTO follows the controller used last (a button, or a stick pushed past half way); before
// any is used, the first one connected. Kind as ps2xPadKind: 0 none, 1 PlayStation, 2 Xbox or other.
namespace
{
    std::atomic<int> g_padIconKind7910{0};
    std::atomic<int> g_padIconSlot7910{-1};
    std::atomic<int> g_padUsedLast7910{-1};
}
int ps2xPadIconKind7910() { return g_padIconKind7910.load(std::memory_order_relaxed); }
const char *ps2xPadIconName7910()
{
    const int i = g_padIconSlot7910.load(std::memory_order_relaxed);
    const char *n = i >= 0 ? ps2xPadName(i) : nullptr;
    return n && *n ? n : "none";
}

namespace
{
    constexpr uint8_t kPadAnalogMarker = 0x73;
    constexpr uint8_t kPadStickCenter = 0x80;

    constexpr uint16_t PAD_LEFT = 0x0080u;
    constexpr uint16_t PAD_DOWN = 0x0040u;
    constexpr uint16_t PAD_RIGHT = 0x0020u;
    constexpr uint16_t PAD_UP = 0x0010u;
    constexpr uint16_t PAD_START = 0x0008u;
    constexpr uint16_t PAD_R3 = 0x0004u;
    constexpr uint16_t PAD_L3 = 0x0002u;
    constexpr uint16_t PAD_SELECT = 0x0001u;
    constexpr uint16_t PAD_SQUARE = 0x8000u;
    constexpr uint16_t PAD_CROSS = 0x4000u;
    constexpr uint16_t PAD_CIRCLE = 0x2000u;
    constexpr uint16_t PAD_TRIANGLE = 0x1000u;
    constexpr uint16_t PAD_R1 = 0x0800u;
    constexpr uint16_t PAD_L1 = 0x0400u;
    constexpr uint16_t PAD_R2 = 0x0200u;
    constexpr uint16_t PAD_L2 = 0x0100u;
}

// sho-decomp-clean port 1090: the keyboard always counts, and every connected controller does (raylib slots 0-3),
// not only slot 0. Before, a controller in slot 0 (even a phantom one Windows still lists, e.g. three "Xbox 360
// Controller"s after a driver hiccup) switched the keyboard off and hid any real controller in another slot.
// Buttons are merged (pressed on any of them); each stick comes from whichever source pushes it furthest.
// [pad] log lines: the controllers seen (again whenever that changes) and the first button press from each source.
namespace
{
    void padLogControllers()
    {
        static std::string s_last = "?";
        std::string now;
        for (int i = 0; i < 4; ++i)
            if (ps2xPadAvailable(i))
            {
                const char *name = ps2xPadName(i);
                now += (now.empty() ? "" : ", ") + std::to_string(i) + " \"" + (name ? name : "?") + "\"";
            }
        if (now == s_last)
            return;
        s_last = now;
        std::fprintf(stderr, "[pad] controllers: %s; the keyboard always works too (port 1090)\n",
                     now.empty() ? "none" : now.c_str());
    }

    void padLogFirstPress(int source, uint16_t pressed)
    {
        static bool s_logged[5] = {};
        if (!pressed || source < 0 || source > 4 || s_logged[source])
            return;
        s_logged[source] = true;
        if (source == 4)
            std::fprintf(stderr, "[pad] first key press read from the keyboard (PS2 buttons 0x%04x)\n", pressed);
        else
            std::fprintf(stderr, "[pad] first button press read from controller %d (PS2 buttons 0x%04x)\n", source, pressed);
    }

    uint8_t padStickByte(float v)
    {
        if (v < -1.0f)
            v = -1.0f;
        if (v > 1.0f)
            v = 1.0f;
        return static_cast<uint8_t>(128 + v * 127);
    }

    // the value furthest from centre wins
    void padStickMerge(uint8_t &into, uint8_t v)
    {
        const int d = v > kPadStickCenter ? v - kPadStickCenter : kPadStickCenter - v;
        const int cur = into > kPadStickCenter ? into - kPadStickCenter : kPadStickCenter - into;
        if (d > cur)
            into = v;
    }
}

bool PSPadBackend::readState(int /*port*/, int /*slot*/, uint8_t *data, size_t size)
{
    if (!data || size < 32)
        return false;

    std::memset(data, 0, 32);
    data[0] = 0x01;
    data[1] = kPadAnalogMarker;
    data[2] = 0xFF;
    data[3] = 0xFF;
    data[4] = data[5] = data[6] = data[7] = kPadStickCenter;

    {
        static int s_frames = 0;
        if (s_frames++ % 60 == 0) // about once a second
            padLogControllers();
    }

    uint16_t pressedAll = 0;
    for (int pad = 0; pad < 4; ++pad)
    {
        if (!ps2xPadAvailable(pad))
            continue;
        // port 3107: which controller button is which PS2 button comes from controls.ini (ps2x_controls.cpp)
        const uint16_t p = ps2xControlsController(pad);
        padLogFirstPress(pad, p);
        pressedAll |= p;
        if (p)
            g_ps2xLastInput3402.store(2, std::memory_order_relaxed); // port 3402
        if (p || std::fabs(ps2xPadAxis(pad, app::GAMEPAD_AXIS_LEFT_X)) > 0.5f || std::fabs(ps2xPadAxis(pad, app::GAMEPAD_AXIS_LEFT_Y)) > 0.5f ||
            std::fabs(ps2xPadAxis(pad, app::GAMEPAD_AXIS_RIGHT_X)) > 0.5f || std::fabs(ps2xPadAxis(pad, app::GAMEPAD_AXIS_RIGHT_Y)) > 0.5f)
            g_padUsedLast7910.store(pad, std::memory_order_relaxed); // port 7910

        padStickMerge(data[6], padStickByte(ps2xPadAxis(pad, app::GAMEPAD_AXIS_LEFT_X)));
        padStickMerge(data[7], padStickByte(ps2xPadAxis(pad, app::GAMEPAD_AXIS_LEFT_Y)));
        padStickMerge(data[4], padStickByte(ps2xPadAxis(pad, app::GAMEPAD_AXIS_RIGHT_X)));
        padStickMerge(data[5], padStickByte(ps2xPadAxis(pad, app::GAMEPAD_AXIS_RIGHT_Y)));
    }

    const uint16_t controllers9000 = pressedAll; // port 9000: the controllers' buttons alone (the keyboard types)

    // port 7910: the kind of the controller used last (or, if it's gone or none was used yet, the first one there)
    {
        const int last = g_padUsedLast7910.load(std::memory_order_relaxed);
        int slot = last >= 0 && ps2xPadAvailable(last) ? last : -1;
        for (int pad = 0; slot < 0 && pad < 4; ++pad)
            if (ps2xPadAvailable(pad))
                slot = pad;
        const int kind = slot >= 0 ? ps2xPadKind(slot) : 0;
        g_padIconSlot7910.store(slot, std::memory_order_relaxed);
        g_padIconKind7910.store(kind, std::memory_order_relaxed);
    }

    // the keyboard and mouse buttons, as controls.ini binds them (port 3107; the defaults are 1090's keys with
    // 3106's WASD = left stick, arrows = D-pad)
    {
        float lx = 0.0f, ly = 0.0f, rx = 0.0f, ry = 0.0f;
        const uint16_t k = ps2xControlsKeyboard(lx, ly, rx, ry);
        padStickMerge(data[6], padStickByte(lx));
        padStickMerge(data[7], padStickByte(ly));
        padStickMerge(data[4], padStickByte(rx));
        padStickMerge(data[5], padStickByte(ry));
        padLogFirstPress(4, k);
        pressedAll |= k;
        // port 8601 (keyboard and mouse in every menu): the keys that move the sticks (WASD) count as the keyboard
        // too, so the prompts show keys after walking with them, not only after a key bound to a button.
        // PS2X_8601_OFF=1: only the button keys, as before
        static const bool s_on8601 = [] { const char *e = std::getenv("PS2X_8601_OFF"); return !(e && e[0] == '1'); }();
        if (k || (s_on8601 && (lx != 0.0f || ly != 0.0f || rx != 0.0f || ry != 0.0f)))
            g_ps2xLastInput3402.store(1, std::memory_order_relaxed); // port 3402
    }

    // port 9000: while the save list's name / copy / delete menu is up (and until its last press is let go), the
    // game is given nothing: the menu reads the buttons itself (ps2x_save_list.cpp). PS2X_9000_OFF=1: never
    {
        const long long ms9000 = static_cast<long long>(std::chrono::duration_cast<std::chrono::milliseconds>(
                                                            std::chrono::steady_clock::now().time_since_epoch()).count());
        if (sm9000PadRead(controllers9000, pressedAll, ms9000))
        {
            pressedAll = 0;
            data[4] = data[5] = data[6] = data[7] = kPadStickCenter;
        }
    }

    // port 7940: while the in-game CONTROLS page waits for a key / button to bind (and until it's let go), the game is
    // given nothing: that press only sets the binding
    if (ps2xCtlBlocked7940())
    {
        pressedAll = 0;
        data[4] = data[5] = data[6] = data[7] = kPadStickCenter;
    }
    const uint16_t btns = static_cast<uint16_t>(0xFFFFu & ~pressedAll);
    data[2] = static_cast<uint8_t>(btns & 0xFF);
    data[3] = static_cast<uint8_t>(btns >> 8);
    return true;
}
