// sho-decomp-clean port 3107: rebindable controls. The keyboard keys, mouse buttons and controller buttons behind
// each PS2 button come from controls.ini, next to sho_pc.ini (its own file, because PC SETTINGS rewrites sho_pc.ini
// with only the keys it knows). The launcher's Controls tab writes it (port 3108); it can be edited by hand too.
// Each line is <action>=<names>, several names comma-separated, an empty value = nothing:
//   key_<action>  keyboard keys or mouse buttons      key_cross=X,Space   key_stick_up=W
//   pad_<action>  controller buttons (any controller) pad_cross=A
// Actions: up down left right (the D-pad), cross circle square triangle, l1 r1 l2 r2 l3 r3, start select, and for
// the keyboard only stick_up/down/left/right (the left stick) and rstick_up/down/left/right (the right stick).
// A missing file or line keeps the default, which is the mapping from 1090 + 3106. The file is written with the
// defaults the first time, and read again when it changes while the game runs. Controller sticks are not remapped.
#include "ps2_host_backend.h" // (port 6610: ps2x::app, raylib behind it)
namespace gfx = ps2x::gfx;
namespace app = ps2x::app;
#include "ps2x_debug_tools.h" // port 6407: the [pad] change lines only with the debug tools
#include "ps2x_pad_host.h" // port 6503
#if !defined(PLATFORM_VITA) && !defined(__ANDROID__)
#include "platform/ps2x_gl_window.h" // port 6601: presses through ps2x::glw (SDL3, or GLFW as before)
#define PS2X_KEYS_6407 1
#endif

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdlib>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <string>
#include <system_error>
#include <vector>

std::string ps2xUserDir(); // ps2_runtime.cpp (0112)

namespace
{
    enum Action
    {
        kUp, kDown, kLeft, kRight, kCross, kCircle, kSquare, kTriangle, kL1, kR1, kL2, kR2, kL3, kR3, kStart, kSelect,
        kStickUp, kStickDown, kStickLeft, kStickRight, kRStickUp, kRStickDown, kRStickLeft, kRStickRight,
        kActionCount
    };
    constexpr int kButtonActions = kSelect + 1; // the ones a controller button can be bound to

    struct ActionInfo
    {
        const char *name;
        uint16_t ps2Mask; // 0 for the stick directions
        const char *keyDefault;
        const char *padDefault;
        const char *help;
    };

    // PS2 pad bits (active low in the data; ps2_pad.cpp)
    // port 4000: what each button does, from the game's own controls screens (controls_norm.xml and
    // controls_combat.xml over sho_con_*.jpg), and standard PC keyboard defaults (11-25)
    constexpr ActionInfo kActions[kActionCount] = {
        {"up", 0x0010u, "Up,1", "DpadUp", "D-pad up: switch weapon type"},
        {"down", 0x0040u, "Down,R", "DpadDown", "D-pad down: reload (weapon ready)"},
        {"left", 0x0080u, "Left,Q,MouseBack", "DpadLeft", "D-pad left: previous weapon / target left"},
        {"right", 0x0020u, "Right,C,MouseForward", "DpadRight", "D-pad right: next weapon / target right"},
        {"cross", 0x4000u, "E,Enter,MouseLeft", "A", "Cross: interact / attack, confirm"},
        {"circle", 0x2000u, "F", "B", "Circle: flashlight"},
        {"square", 0x8000u, "LeftShift", "X", "Square: run"},
        {"triangle", 0x1000u, "M", "Y", "Triangle: map"},
        {"l1", 0x0400u, "V,MouseMiddle", "LB", "L1: centre camera"},
        {"r1", 0x0800u, "MouseRight,LeftCtrl", "RB", "R1: ready weapon (hold)"},
        {"l2", 0x0100u, "", "LT", "L2 (not used by the game)"},
        {"r2", 0x0200u, "", "RT", "R2 (not used by the game)"},
        {"l3", 0x0002u, "", "LS", "L3 (not used by the game)"},
        {"r3", 0x0004u, "", "RS", "R3 (not used by the game)"},
        {"start", 0x0008u, "Escape", "Start", "Start: pause"},
        {"select", 0x0001u, "I,Tab", "Back", "Select: inventory"},
        {"stick_up", 0, "W", nullptr, "move forward (left stick up)"},
        {"stick_down", 0, "S", nullptr, "move back (left stick down)"},
        {"stick_left", 0, "A", nullptr, "move left (left stick left)"},
        {"stick_right", 0, "D", nullptr, "move right (left stick right)"},
        {"rstick_up", 0, "", nullptr, "right stick up (not used by the game)"},
        {"rstick_down", 0, "", nullptr, "right stick down (not used by the game)"},
        {"rstick_left", 0, "", nullptr, "right stick left (not used by the game)"},
        {"rstick_right", 0, "", nullptr, "right stick right (not used by the game)"},
    };

    struct Named
    {
        const char *name;
        int code;
    };

    // mouse buttons are stored as kMouseBase + raylib's MOUSE_BUTTON_*
    constexpr int kMouseBase = 0x10000;

    const std::vector<Named> &keyNames()
    {
        static const std::vector<Named> s = []
        {
            std::vector<Named> v = {
                {"Space", app::KEY_SPACE}, {"Enter", app::KEY_ENTER}, {"Escape", app::KEY_ESCAPE}, {"Tab", app::KEY_TAB},
                {"Backspace", app::KEY_BACKSPACE}, {"Insert", app::KEY_INSERT}, {"Delete", app::KEY_DELETE}, {"Home", app::KEY_HOME},
                {"End", app::KEY_END}, {"PageUp", app::KEY_PAGE_UP}, {"PageDown", app::KEY_PAGE_DOWN}, {"Up", app::KEY_UP},
                {"Down", app::KEY_DOWN}, {"Left", app::KEY_LEFT}, {"Right", app::KEY_RIGHT}, {"LeftShift", app::KEY_LEFT_SHIFT},
                {"RightShift", app::KEY_RIGHT_SHIFT}, {"LeftCtrl", app::KEY_LEFT_CONTROL}, {"RightCtrl", app::KEY_RIGHT_CONTROL},
                {"LeftAlt", app::KEY_LEFT_ALT}, {"RightAlt", app::KEY_RIGHT_ALT}, {"CapsLock", app::KEY_CAPS_LOCK},
                {"Comma", app::KEY_COMMA}, {"Period", app::KEY_PERIOD}, {"Slash", app::KEY_SLASH}, {"Semicolon", app::KEY_SEMICOLON},
                {"Apostrophe", app::KEY_APOSTROPHE}, {"LeftBracket", app::KEY_LEFT_BRACKET}, {"RightBracket", app::KEY_RIGHT_BRACKET},
                {"Backslash", app::KEY_BACKSLASH}, {"Minus", app::KEY_MINUS}, {"Equal", app::KEY_EQUAL}, {"Grave", app::KEY_GRAVE},
                {"KpEnter", app::KEY_KP_ENTER}, {"KpAdd", app::KEY_KP_ADD}, {"KpSubtract", app::KEY_KP_SUBTRACT},
                {"KpMultiply", app::KEY_KP_MULTIPLY}, {"KpDivide", app::KEY_KP_DIVIDE}, {"KpDecimal", app::KEY_KP_DECIMAL},
                {"MouseLeft", kMouseBase + app::MOUSE_BUTTON_LEFT}, {"MouseRight", kMouseBase + app::MOUSE_BUTTON_RIGHT},
                {"MouseMiddle", kMouseBase + app::MOUSE_BUTTON_MIDDLE}, {"MouseBack", kMouseBase + app::MOUSE_BUTTON_BACK},
                {"MouseForward", kMouseBase + app::MOUSE_BUTTON_FORWARD},
                // port 7914: Japanese (JIS) keyboard keys and the ISO keyboards' key left of Z
                {"Henkan", app::KEY_JP_HENKAN}, {"Muhenkan", app::KEY_JP_MUHENKAN}, {"Kana", app::KEY_JP_KANA},
                {"Yen", app::KEY_JP_YEN}, {"Ro", app::KEY_JP_RO}, {"IsoBackslash", app::KEY_ISO_BACKSLASH},
            };
            static char letters[26][2], digits[10][2], kp[10][4], fkeys[12][4];
            for (int i = 0; i < 26; ++i)
            {
                letters[i][0] = static_cast<char>('A' + i);
                v.push_back({letters[i], app::KEY_A + i});
            }
            for (int i = 0; i < 10; ++i)
            {
                digits[i][0] = static_cast<char>('0' + i);
                v.push_back({digits[i], app::KEY_ZERO + i});
                std::snprintf(kp[i], sizeof kp[i], "Kp%d", i);
                v.push_back({kp[i], app::KEY_KP_0 + i});
            }
            for (int i = 0; i < 12; ++i)
            {
                std::snprintf(fkeys[i], sizeof fkeys[i], "F%d", i + 1);
                v.push_back({fkeys[i], app::KEY_F1 + i});
            }
            return v;
        }();
        return s;
    }

    // Xbox names first (what the launcher writes), PlayStation names accepted too
    const std::vector<Named> &padNames()
    {
        static const std::vector<Named> s = {
            {"A", app::GAMEPAD_BUTTON_RIGHT_FACE_DOWN}, {"B", app::GAMEPAD_BUTTON_RIGHT_FACE_RIGHT},
            {"X", app::GAMEPAD_BUTTON_RIGHT_FACE_LEFT}, {"Y", app::GAMEPAD_BUTTON_RIGHT_FACE_UP},
            {"DpadUp", app::GAMEPAD_BUTTON_LEFT_FACE_UP}, {"DpadDown", app::GAMEPAD_BUTTON_LEFT_FACE_DOWN},
            {"DpadLeft", app::GAMEPAD_BUTTON_LEFT_FACE_LEFT}, {"DpadRight", app::GAMEPAD_BUTTON_LEFT_FACE_RIGHT},
            {"LB", app::GAMEPAD_BUTTON_LEFT_TRIGGER_1}, {"RB", app::GAMEPAD_BUTTON_RIGHT_TRIGGER_1},
            {"LT", app::GAMEPAD_BUTTON_LEFT_TRIGGER_2}, {"RT", app::GAMEPAD_BUTTON_RIGHT_TRIGGER_2},
            {"LS", app::GAMEPAD_BUTTON_LEFT_THUMB}, {"RS", app::GAMEPAD_BUTTON_RIGHT_THUMB},
            {"Back", app::GAMEPAD_BUTTON_MIDDLE_LEFT}, {"Start", app::GAMEPAD_BUTTON_MIDDLE_RIGHT},
            {"Cross", app::GAMEPAD_BUTTON_RIGHT_FACE_DOWN}, {"Circle", app::GAMEPAD_BUTTON_RIGHT_FACE_RIGHT},
            {"Square", app::GAMEPAD_BUTTON_RIGHT_FACE_LEFT}, {"Triangle", app::GAMEPAD_BUTTON_RIGHT_FACE_UP},
            {"L1", app::GAMEPAD_BUTTON_LEFT_TRIGGER_1}, {"R1", app::GAMEPAD_BUTTON_RIGHT_TRIGGER_1},
            {"L2", app::GAMEPAD_BUTTON_LEFT_TRIGGER_2}, {"R2", app::GAMEPAD_BUTTON_RIGHT_TRIGGER_2},
            {"L3", app::GAMEPAD_BUTTON_LEFT_THUMB}, {"R3", app::GAMEPAD_BUTTON_RIGHT_THUMB},
            {"Select", app::GAMEPAD_BUTTON_MIDDLE_LEFT}, {"Share", app::GAMEPAD_BUTTON_MIDDLE_LEFT},
            {"Options", app::GAMEPAD_BUTTON_MIDDLE_RIGHT},
        };
        return s;
    }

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

    // "X, Space" -> codes; unknown names are logged once and left out
    std::vector<int> parseList(const std::string &value, const std::vector<Named> &names, const char *line)
    {
        std::vector<int> out;
        size_t start = 0;
        while (start <= value.size())
        {
            size_t comma = value.find(',', start);
            if (comma == std::string::npos)
                comma = value.size();
            const std::string item = lower(trim(value.substr(start, comma - start)));
            start = comma + 1;
            if (item.empty() || item == "none")
                continue;
            bool found = false;
            for (const Named &n : names)
                if (lower(n.name) == item)
                {
                    out.push_back(n.code);
                    found = true;
                    break;
                }
            if (!found)
                std::fprintf(stderr, "[controls] controls.ini: \"%s\" in %s is not a name I know; left out (port 3107)\n",
                             item.c_str(), line);
        }
        return out;
    }

    struct Bindings
    {
        std::vector<int> keys[kActionCount];
        std::vector<int> pads[kButtonActions];
    };

    std::mutex g_mutex;
    Bindings g_bindings;
    bool g_loaded = false;
    std::filesystem::file_time_type g_fileTime{};
    int g_checkCountdown = 0;

    std::filesystem::path controlsPath()
    {
        return std::filesystem::path(ps2xUserDir()) / "controls.ini";
    }

    Bindings defaults()
    {
        Bindings b;
        for (int a = 0; a < kActionCount; ++a)
        {
            b.keys[a] = parseList(kActions[a].keyDefault, keyNames(), "the defaults");
            if (a < kButtonActions)
                b.pads[a] = parseList(kActions[a].padDefault, padNames(), "the defaults");
        }
        return b;
    }

    void writeDefaults(const std::filesystem::path &path)
    {
        std::ofstream out(path);
        if (!out)
            return;
        out << "# Silent Hill: Origins (recompiled) -- controls (port 3107). The launcher's Controls tab changes these.\n"
               "# key_ = keyboard keys or mouse buttons (MouseLeft, MouseRight, MouseMiddle, MouseBack, MouseForward),\n"
               "# pad_ = controller buttons (A B X Y, DpadUp/Down/Left/Right, LB RB LT RT, LS RS, Back, Start).\n"
               "# Several names: comma-separated. Empty = nothing. Delete this file to get the defaults back.\n"
               "version=2\n"; // port 4000: a file without it has the old keyboard defaults and is written again
        for (int a = 0; a < kActionCount; ++a)
            out << "key_" << kActions[a].name << "=" << kActions[a].keyDefault << "  # " << kActions[a].help << "\n";
        for (int a = 0; a < kButtonActions; ++a)
            out << "pad_" << kActions[a].name << "=" << kActions[a].padDefault << "  # " << kActions[a].help << "\n";
    }

    Bindings load(const std::filesystem::path &path)
    {
        Bindings b = defaults();
        std::ifstream in(path);
        std::string line;
        int changed = 0;
        while (std::getline(in, line))
        {
            const size_t hash = line.find('#');
            if (hash != std::string::npos)
                line.erase(hash);
            const size_t eq = line.find('=');
            if (eq == std::string::npos)
                continue;
            const std::string key = lower(trim(line.substr(0, eq)));
            const std::string value = line.substr(eq + 1);
            for (int a = 0; a < kActionCount; ++a)
            {
                if (key == std::string("key_") + kActions[a].name)
                {
                    b.keys[a] = parseList(value, keyNames(), key.c_str());
                    ++changed;
                }
                else if (a < kButtonActions && key == std::string("pad_") + kActions[a].name)
                {
                    b.pads[a] = parseList(value, padNames(), key.c_str());
                    ++changed;
                }
            }
        }
        std::fprintf(stderr, "[controls] read %s: %d bindings (port 3107)\n", path.string().c_str(), changed);
        return b;
    }

    // port 4000: written by this version or the launcher's Controls tab (a line "version=2")
    bool hasVersion2(const std::filesystem::path &path)
    {
        std::ifstream in(path);
        std::string line;
        while (std::getline(in, line))
            if (lower(trim(line)).rfind("version=2", 0) == 0)
                return true;
        return false;
    }

    // at most once a second: the first time, and when the file changed
    void refresh()
    {
        if (g_loaded && g_checkCountdown-- > 0)
            return;
        g_checkCountdown = 60;
        const std::filesystem::path path = controlsPath();
        std::error_code ec;
        if (!std::filesystem::exists(path, ec))
        {
            if (!g_loaded)
            {
                writeDefaults(path);
                std::fprintf(stderr, "[controls] wrote the default controls to %s (port 3107)\n", path.string().c_str());
            }
            if (!std::filesystem::exists(path, ec))
            {
                if (!g_loaded)
                    g_bindings = defaults();
                g_loaded = true;
                return;
            }
        }
        const auto time = std::filesystem::last_write_time(path, ec);
        if (ec || (g_loaded && time == g_fileTime))
            return;
        if (!g_loaded && !hasVersion2(path)) // port 4000: the old defaults: the new ones (once, at start)
        {
            writeDefaults(path);
            std::fprintf(stderr, "[controls] %s had the old keyboard defaults: wrote the new ones (port 4000)\n",
                         path.string().c_str());
            g_fileTime = std::filesystem::last_write_time(path, ec);
            g_bindings = load(path);
            g_loaded = true;
            return;
        }
        g_fileTime = time;
        g_bindings = load(path);
        g_loaded = true;
    }

}
bool ps2xMenuEscIsBack(); // port 4300 (ps2x_mouse_menu.cpp)

// port 6407: a key or mouse press is never lost however short it is. raylib keeps only "down now" per key, set from
// GLFW's events when the window loop polls them (60 times a second): a press and release inside one poll (an instant
// tap: the Ally's on-screen keyboard, a button mapped to a key, a test script) never shows as down at all, and one
// shorter than the game's own pad read (30 or 60 a second) can fall between two reads. GLFW's key and mouse-button
// events are now seen here first (then handed to raylib's as before), and a press counts as held for at least
// kMinHoldMs6407, so the game's next pad read gets it. Real presses (longer than that) read exactly as before.
// Insert (the FPS counter) is counted the same way, and numpad Ins (numpad 0 with NumLock off) counts as Insert.
// PS2X_6407_OFF=1: none of this (raylib's own key state only, as before).
namespace
{
    constexpr long long kMinHoldMs6407 = 80;
    constexpr int kMouseSlots6407 = 8;
    constexpr int kKeySlots6407 = 349; // raylib's key codes (GLFW's numbers): 0..348
    constexpr int kKeyInsert6407 = 260, kKeyKp0_6407 = 320; // KEY_INSERT, KEY_KP_0
    std::atomic<long long> g_pressAt6407[kKeySlots6407 + kMouseSlots6407] = {}; // ms (steady clock, +1) of the last press
    std::atomic<unsigned> g_insertPresses6407{0};
    std::atomic<bool> g_on6407{false};

    long long nowMs6407()
    {
        return std::chrono::duration_cast<std::chrono::milliseconds>(
                   std::chrono::steady_clock::now().time_since_epoch()).count() + 1;
    }

    // slot: a raylib key code (the same numbers as GLFW's), or kKeySlots6407 + a mouse button
    bool pressedLately6407(int slot)
    {
        if (!g_on6407.load(std::memory_order_relaxed) || slot < 0 || slot >= kKeySlots6407 + kMouseSlots6407)
            return false;
        const long long at = g_pressAt6407[slot].load(std::memory_order_relaxed);
        return at != 0 && nowMs6407() - at < kMinHoldMs6407;
    }

#if defined(PS2X_KEYS_6407)
#if defined(_WIN32)
    bool numLockOff6407();
#else
    bool numLockOff6407() { return false; }
#endif
    // port 6601: called by ps2x::glw for each press (raylib key code / mouse button), before raylib sees it
    void keyEvent6407(int key)
    {
        if (key >= 0 && key < kKeySlots6407)
        {
            g_pressAt6407[key].store(nowMs6407(), std::memory_order_relaxed);
            if (key == kKeyInsert6407 || (key == kKeyKp0_6407 && numLockOff6407()))
                g_insertPresses6407.fetch_add(1u, std::memory_order_relaxed);
        }
    }

    void mouseEvent6407(int button)
    {
        if (button >= 0 && button < kMouseSlots6407)
            g_pressAt6407[kKeySlots6407 + button].store(nowMs6407(), std::memory_order_relaxed);
    }
#endif
}

#if defined(PS2X_KEYS_6407) && defined(_WIN32)
extern "C" __declspec(dllimport) short __stdcall GetKeyState(int nVirtKey); // user32 (no windows.h: raylib's names)
namespace
{
    bool numLockOff6407() { return (GetKeyState(0x90 /* VK_NUMLOCK */) & 1) == 0; }
}
#endif

// port 6407: called once on the window's thread right after the window opens (ps2_runtime.cpp): GLFW's key and
// mouse-button events pass through here first (raylib's own handlers still get every one of them)
void ps2xKeysInstall6407(void *glfwWindow)
{
#if defined(PS2X_KEYS_6407)
    const char *off = std::getenv("PS2X_6407_OFF");
    if (!glfwWindow || (off && off[0] == '1'))
    {
        std::fprintf(stderr, "[pad] port 6407: short key presses as before (%s)\n", glfwWindow ? "PS2X_6407_OFF=1" : "no window");
        return;
    }
    if (!ps2x::glw::watchPresses(keyEvent6407, mouseEvent6407)) // port 6601: SDL3's event watch, or GLFW's callbacks (chained)
    {
        std::fprintf(stderr, "[pad] port 6407: short key presses as before (%s couldn't watch presses)\n", ps2x::glw::backendName());
        return;
    }
    g_on6407.store(true, std::memory_order_relaxed);
    std::fprintf(stderr, "[pad] port 6407: every key / mouse press reaches the game (held at least %lld ms); Insert or numpad Ins: FPS counter (PS2X_6407_OFF=1 off)\n",
                 kMinHoldMs6407);
#else
    (void)glfwWindow;
#endif
}

// port 6407: Insert presses so far (numpad Ins too), counted from GLFW's events, so an instant tap counts;
// -1 when 6407 is off (the caller then asks raylib's IsKeyPressed as before)
long long ps2xInsertPresses6407()
{
    return g_on6407.load(std::memory_order_relaxed) ? static_cast<long long>(g_insertPresses6407.load(std::memory_order_relaxed)) : -1;
}

namespace
{
    bool g_mouseInMenu = false; // port 4201: a menu is up: the mouse buttons are menu clicks (ps2x_mouse_menu.cpp)

    bool keyDown(int code)
    {
        if (code >= kMouseBase && g_mouseInMenu)
            return false;
        if (code == app::KEY_ESCAPE && ps2xMenuEscIsBack()) // port 4300: in a game menu Esc is "back" (ps2x_mouse_menu.cpp)
            return false;
        if (code >= kMouseBase ? app::IsMouseButtonDown(code - kMouseBase) : app::IsKeyDown(code))
            return true;
        // port 6407: or pressed in the last kMinHoldMs6407 (a tap too short for raylib or between two pad reads)
        return pressedLately6407(code >= kMouseBase ? kKeySlots6407 + (code - kMouseBase) : code);
    }

    bool anyKeyDown(const std::vector<int> &codes)
    {
        for (int c : codes)
            if (keyDown(c))
                return true;
        return false;
    }
}

// The keyboard and mouse: the PS2 buttons held (bits set = pressed) and the two sticks, -1..1 per axis.
uint16_t ps2xMouseHeld(bool &menuUp); // ps2x_mouse_menu.cpp (port 4201)

uint16_t ps2xControlsKeyboard(float &lx, float &ly, float &rx, float &ry)
{
    std::lock_guard<std::mutex> lock(g_mutex);
    refresh();
    uint16_t pressed = ps2xMouseHeld(g_mouseInMenu); // port 4201: the mouse's menu presses
    for (int a = 0; a < kButtonActions; ++a)
        if (anyKeyDown(g_bindings.keys[a]))
            pressed |= kActions[a].ps2Mask;
    auto axis = [&](int plus, int minus)
    { return (anyKeyDown(g_bindings.keys[plus]) ? 1.0f : 0.0f) - (anyKeyDown(g_bindings.keys[minus]) ? 1.0f : 0.0f); };
    lx = axis(kStickRight, kStickLeft);
    ly = axis(kStickDown, kStickUp);
    rx = axis(kRStickRight, kRStickLeft);
    ry = axis(kRStickDown, kRStickUp);
    // port 6407: with the debug tools, a [pad] line each time the PS2 buttons from the keyboard / mouse change (the
    // first 400), so a test shows exactly what the game was given
    if (ps2xDebugTools())
    {
        static uint16_t s_last = 0;
        static int s_lines = 0;
        if (pressed != s_last && s_lines < 400)
        {
            ++s_lines;
            std::fprintf(stderr, "[pad] keyboard / mouse: PS2 buttons 0x%04x (was 0x%04x) (port 6407)\n", pressed, s_last);
        }
        s_last = pressed;
    }
    return pressed;
}

// One controller (raylib slot): the PS2 buttons held (bits set = pressed).
uint16_t ps2xControlsController(int pad)
{
    std::lock_guard<std::mutex> lock(g_mutex);
    refresh();
    uint16_t pressed = 0;
    for (int a = 0; a < kButtonActions; ++a)
        for (int b : g_bindings.pads[a])
            if (ps2xPadButtonDown(pad, b))
            {
                pressed |= kActions[a].ps2Mask;
                break;
            }
    return pressed;
}

// ------------------------------------------------------------------ port 7940: the in-game CONTROLS page
// 12-10: "make it more appropriately fit our setup to where we can set things to anything. Closer to how our
// Launcher is setup". The game's Options > CONTROLS screen was the disc's fixed pad picture (controls_norm.xml /
// controls_combat.xml over sho_con_*.jpg). It now opens a page drawn like PC SETTINGS (ps2_runtime.cpp) with every
// action, its keyboard / mouse keys and its controller buttons, as the launcher's Controls tab (port 3800 / 4000).
// What it changes is written to controls.ini straight away (the launcher's format) and used at once. This part is
// the list and the binding itself: the page asks for a binding (ps2xCtlStart7940), and on the window's thread each
// frame ps2xCtlPoll7940 waits for every key / button to be let go, then takes the next key, mouse button or
// controller button pressed (Esc stops, Delete clears it, 6 s and it stops by itself). Meanwhile, and until that
// press is let go again, the game is given nothing (ps2xCtlBlocked7940, ps2_pad.cpp), so the press doesn't also act
// in the menu. PS2X_7940_OFF=1: the game's own controls picture, as before (ps2_runtime.cpp).
namespace
{
    // the launcher's names and help lines (sho_launcher.cpp kCtlActions), in kActions' order
    constexpr const char *kLabels7940[kActionCount][2] = {
        {"Switch Weapon Type", "D-pad Up: switches the weapon type. Also moves up in menus."},
        {"Reload", "D-pad Down: reloads, with a weapon ready. Also moves down in menus."},
        {"Previous Weapon / Target", "D-pad Left: the previous weapon, or with a weapon ready the target to the left. Also moves left in menus."},
        {"Next Weapon / Target", "D-pad Right: the next weapon, or with a weapon ready the target to the right. Also moves right in menus."},
        {"Interact / Attack", "Cross (A on Xbox): examines, opens, picks up, and attacks with a weapon ready. Confirms in menus."},
        {"Flashlight", "Circle (B on Xbox): turns the flashlight on or off."},
        {"Run", "Square (X on Xbox): run while it's held."},
        {"Map", "Triangle (Y on Xbox): the map."},
        {"Centre Camera", "L1 (LB on Xbox): puts the camera behind Travis."},
        {"Ready Weapon (hold)", "R1 (RB on Xbox): hold it to ready the weapon; then Interact / Attack attacks."},
        {"L2 (not used)", "L2: the game doesn't use it."},
        {"R2 (not used)", "R2: the game doesn't use it."},
        {"L3 (not used)", "L3 (pressing the left stick in): the game doesn't use it."},
        {"R3 (not used)", "R3 (pressing the right stick in): the game doesn't use it."},
        {"Pause", "Start: the pause menu. Also skips the opening movie."},
        {"Inventory", "Select (Back / View on Xbox): the inventory."},
        {"Move Forward", "The left stick: moves Travis. The controller's left stick always moves him too."},
        {"Move Back", "The left stick: moves Travis. The controller's left stick always moves him too."},
        {"Move Left", "The left stick: moves Travis. The controller's left stick always moves him too."},
        {"Move Right", "The left stick: moves Travis. The controller's left stick always moves him too."},
        {"Right Stick Up (not used)", "The right stick: the game doesn't use it."},
        {"Right Stick Down (not used)", "The right stick: the game doesn't use it."},
        {"Right Stick Left (not used)", "The right stick: the game doesn't use it."},
        {"Right Stick Right (not used)", "The right stick: the game doesn't use it."},
    };

    struct Capture7940
    {
        int action = -1; // waiting for a press for this action, or -1
        bool pad = false, add = false, released = false;
        bool settle = false; // the press that ended it (or started it) still held: the game gets nothing yet
        std::chrono::steady_clock::time_point at{};
    };
    std::mutex g_capMutex7940;
    Capture7940 g_cap7940;
    std::atomic<bool> g_blocked7940{false};
    std::atomic<long long> g_polledMs7940{0}; // when ps2xCtlPoll7940 last ran (the window's frames)

    // a name for a code (the first one listed: the Xbox names for the controller, as the launcher writes them)
    const char *nameOf7940(int code, bool pad)
    {
        for (const Named &n : pad ? padNames() : keyNames())
            if (n.code == code)
                return n.name;
        return nullptr;
    }

    // controls.ini as the launcher writes it (sho_launcher.cpp ctlSave), from these bindings
    bool write7940(const Bindings &b)
    {
        auto join = [](const std::vector<int> &codes, bool pad)
        {
            std::string s;
            for (int c : codes)
                if (const char *n = nameOf7940(c, pad))
                    s += (s.empty() ? "" : ",") + std::string(n);
            return s;
        };
        const std::filesystem::path path = controlsPath();
        std::filesystem::path tmp = path;
        tmp += ".tmp";
        {
            std::ofstream out(tmp, std::ios::binary | std::ios::trunc);
            out << "# Silent Hill: Origins (recompiled) -- controls (port 3107). The launcher's Controls tab changes these.\n"
                   "# key_ = keyboard keys or mouse buttons (MouseLeft, MouseRight, MouseMiddle, MouseBack, MouseForward),\n"
                   "# pad_ = controller buttons (A B X Y, DpadUp/Down/Left/Right, LB RB LT RT, LS RS, Back, Start).\n"
                   "# Several names: comma-separated. Empty = nothing. Delete this file to get the defaults back.\n"
                   "version=2\n";
            for (int a = 0; a < kActionCount; ++a)
                out << "key_" << kActions[a].name << "=" << join(b.keys[a], false) << "  # " << kLabels7940[a][0] << "\n";
            for (int a = 0; a < kButtonActions; ++a)
                out << "pad_" << kActions[a].name << "=" << join(b.pads[a], true) << "  # " << kLabels7940[a][0] << "\n";
            if (!out)
                return false;
        }
        std::error_code ec;
        std::filesystem::rename(tmp, path, ec);
        if (ec)
        {
            std::fprintf(stderr, "[controls] port 7940: couldn't replace %s (%s)\n", path.string().c_str(), ec.message().c_str());
            return false;
        }
        return true;
    }

    // under g_mutex: use these bindings now, and keep them in controls.ini
    void use7940(const Bindings &b, const char *what)
    {
        g_bindings = b;
        g_loaded = true;
        const bool ok = write7940(b);
        std::error_code ec;
        g_fileTime = std::filesystem::last_write_time(controlsPath(), ec);
        std::fprintf(stderr, "[controls] port 7940: %s%s\n", what, ok ? " (controls.ini saved)" : " (controls.ini NOT saved)");
    }

    // any key, mouse button or controller button held now (or pressed in the last 80 ms, port 6407)
    bool rawDown7940(int code)
    {
        if (code >= kMouseBase)
            return app::IsMouseButtonDown(code - kMouseBase) || pressedLately6407(kKeySlots6407 + (code - kMouseBase));
        return app::IsKeyDown(code) || pressedLately6407(code);
    }
    bool anyHeld7940()
    {
        for (const Named &n : keyNames())
            if (rawDown7940(n.code))
                return true;
        for (int p = 0; p < 4; ++p)
            if (ps2xPadAvailable(p))
                for (const Named &n : padNames())
                    if (ps2xPadButtonDown(p, n.code))
                        return true;
        return false;
    }

    // under g_capMutex7940: the binding got its press (code), or was cleared (code < 0)
    void put7940(int code)
    {
        const int a = g_cap7940.action;
        {
            std::lock_guard<std::mutex> lock(g_mutex);
            refresh();
            Bindings b = g_bindings;
            std::vector<int> &v = g_cap7940.pad ? b.pads[a] : b.keys[a];
            if (code < 0)
                v.clear();
            else if (!g_cap7940.add)
                v.assign(1, code);
            else if (std::find(v.begin(), v.end(), code) == v.end())
                v.push_back(code);
            char what[160];
            const char *n = code < 0 ? "nothing" : nameOf7940(code, g_cap7940.pad);
            std::snprintf(what, sizeof what, "%s %s %s: %s", kLabels7940[a][0], g_cap7940.pad ? "controller" : "keyboard / mouse",
                          code < 0 ? "cleared" : g_cap7940.add ? "added" : "set", n ? n : "?");
            use7940(b, what);
        }
        g_cap7940.action = -1;
        g_cap7940.settle = true;
    }
}

int ps2xCtlCount7940() { return kActionCount; }
bool ps2xCtlHasPad7940(int a) { return a >= 0 && a < kButtonActions; }
const char *ps2xCtlLabel7940(int a) { return a >= 0 && a < kActionCount ? kLabels7940[a][0] : ""; }
const char *ps2xCtlHelp7940(int a) { return a >= 0 && a < kActionCount ? kLabels7940[a][1] : ""; }
bool ps2xCtlRightStick7940(int a) { return a >= kRStickUp && a <= kRStickRight; }

// the names bound to an action now (controls.ini's names: "E", "MouseLeft", "A", "DpadUp" ...)
std::vector<std::string> ps2xCtlNames7940(int a, bool pad)
{
    std::vector<std::string> out;
    if (a < 0 || a >= kActionCount || (pad && a >= kButtonActions))
        return out;
    std::lock_guard<std::mutex> lock(g_mutex);
    refresh();
    for (int c : pad ? g_bindings.pads[a] : g_bindings.keys[a])
        if (const char *n = nameOf7940(c, pad))
            out.push_back(n);
    return out;
}

// wait for the next press for this action (add: as one more, else in place of what it has)
void ps2xCtlStart7940(int a, bool pad, bool add)
{
    if (a < 0 || a >= kActionCount || (pad && a >= kButtonActions))
        return;
    std::lock_guard<std::mutex> lock(g_capMutex7940);
    g_cap7940.action = a;
    g_cap7940.pad = pad;
    g_cap7940.add = add;
    g_cap7940.released = false;
    g_cap7940.at = std::chrono::steady_clock::now();
    g_polledMs7940.store(nowMs6407(), std::memory_order_relaxed);
    g_blocked7940.store(true, std::memory_order_relaxed);
    std::fprintf(stderr, "[controls] port 7940: waiting for a %s for %s%s\n", pad ? "controller button" : "key or mouse button",
                 kLabels7940[a][0], add ? " (one more)" : "");
}

// the action waiting for its press, or -1 (pad: a controller button is wanted)
int ps2xCtlWaiting7940(bool &pad)
{
    std::lock_guard<std::mutex> lock(g_capMutex7940);
    pad = g_cap7940.pad;
    return g_cap7940.action;
}

// stop waiting (the page closed)
void ps2xCtlStop7940()
{
    std::lock_guard<std::mutex> lock(g_capMutex7940);
    if (g_cap7940.action >= 0)
    {
        g_cap7940.action = -1;
        g_cap7940.settle = true;
    }
}

void ps2xCtlClear7940(int a, bool pad)
{
    if (a < 0 || a >= kActionCount || (pad && a >= kButtonActions))
        return;
    std::lock_guard<std::mutex> lock(g_capMutex7940);
    g_cap7940.action = a;
    g_cap7940.pad = pad;
    g_cap7940.add = false;
    put7940(-1);
    g_cap7940.settle = false; // (from a press: the game's own pad read ends that press as usual)
}

// every key and button back to the standard ones (the launcher's Default Controls)
void ps2xCtlDefaults7940()
{
    std::lock_guard<std::mutex> lock(g_mutex);
    refresh();
    use7940(defaults(), "every key and button back to the standard ones");
}

// the game is given no buttons or sticks while a binding waits, and until its press is let go
// (only while the page's frames poll it: if they stop for half a second, the game gets its input back whatever happens)
bool ps2xCtlBlocked7940()
{
    return g_blocked7940.load(std::memory_order_relaxed) && nowMs6407() - g_polledMs7940.load(std::memory_order_relaxed) < 500;
}

// each frame on the window's thread (the page's drawing): take the press a binding waits for
void ps2xCtlPoll7940()
{
    std::lock_guard<std::mutex> lock(g_capMutex7940);
    g_polledMs7940.store(nowMs6407(), std::memory_order_relaxed);
    if (g_cap7940.action < 0)
    {
        if (g_cap7940.settle && !anyHeld7940())
            g_cap7940.settle = false;
        g_blocked7940.store(g_cap7940.settle, std::memory_order_relaxed);
        return;
    }
    g_blocked7940.store(true, std::memory_order_relaxed);
    if (std::chrono::steady_clock::now() - g_cap7940.at > std::chrono::seconds(6))
    {
        std::fprintf(stderr, "[controls] port 7940: nothing pressed in 6 s: %s kept as it was\n", kLabels7940[g_cap7940.action][0]);
        g_cap7940.action = -1;
        g_cap7940.settle = true;
        return;
    }
    if (!g_cap7940.released) // the press that started it has to be let go first
    {
        if (!anyHeld7940())
            g_cap7940.released = true;
        return;
    }
    if (rawDown7940(app::KEY_ESCAPE)) // Esc stops (the binding stays as it was)
    {
        g_cap7940.action = -1;
        g_cap7940.settle = true;
        return;
    }
    if (rawDown7940(app::KEY_DELETE)) // Delete clears it
    {
        put7940(-1);
        return;
    }
    if (!g_cap7940.pad)
    {
        for (const Named &n : keyNames())
            if (rawDown7940(n.code))
            {
                put7940(n.code);
                return;
            }
        return;
    }
    for (int p = 0; p < 4; ++p)
        if (ps2xPadAvailable(p))
            for (const Named &n : padNames())
                if (ps2xPadButtonDown(p, n.code))
                {
                    put7940(n.code);
                    return;
                }
}

// port 7944 (12-10: "have it show the controller and what it does and be able to change the control on the
// button itself"): the CONTROLS page is the game's own controller picture; each button on it says what it does, and
// that's changed on the button. Button b (0..15) is the controller button of the game's button b (kActions' order:
// D-pad up, down, left, right, cross, circle, square, triangle, L1, R1, L2, R2, L3, R3, Start, Select).
namespace
{
    int padCode7944(int b)
    {
        if (b < 0 || b >= kButtonActions)
            return -1;
        const std::vector<int> v = parseList(kActions[b].padDefault, padNames(), "the defaults");
        return v.empty() ? -1 : v.front();
    }
    // the game's buttons that do something (L2 / R2 / L3 / R3: the game has no use for them: "nothing")
    bool useful7944(int a) { return (a >= kUp && a <= kR1) || a == kStart || a == kSelect; }
}

// what controller button b does now: the game's button (an action, 0..15) or -1 (nothing)
int ps2xCtlPadDoes7944(int b)
{
    const int code = padCode7944(b);
    if (code < 0)
        return -1;
    std::lock_guard<std::mutex> lock(g_mutex);
    refresh();
    for (int a = 0; a < kButtonActions; ++a)
        if (useful7944(a) && std::find(g_bindings.pads[a].begin(), g_bindings.pads[a].end(), code) != g_bindings.pads[a].end())
            return a;
    return -1;
}

// controller button b does a (-1: nothing) from now on. The buttons that did a get what b did before (the two swap),
// so nothing the game needs is left without a button unless b did nothing. Saved to controls.ini at once.
void ps2xCtlPadSet7944(int b, int a)
{
    const int code = padCode7944(b);
    if (code < 0 || a >= kButtonActions || (a >= 0 && !useful7944(a)))
        return;
    std::lock_guard<std::mutex> lock(g_mutex);
    refresh();
    Bindings nb = g_bindings;
    int old = -1;
    for (int x = 0; x < kButtonActions && old < 0; ++x)
        if (useful7944(x) && std::find(nb.pads[x].begin(), nb.pads[x].end(), code) != nb.pads[x].end())
            old = x;
    if (old == a)
        return;
    for (int x = 0; x < kButtonActions; ++x) // b leaves whatever it did
        nb.pads[x].erase(std::remove(nb.pads[x].begin(), nb.pads[x].end(), code), nb.pads[x].end());
    // port 14513 (12-26: "allow controls to use multiple buttons instead of swapping them out"): b joins the
    // buttons that already do a, and they keep it (nothing swaps). PS2X_14513_OFF=1: as before (the two swap)
    static const bool keep14513 = [] { const char *e = std::getenv("PS2X_14513_OFF"); return !(e && e[0] == '1'); }();
    std::vector<int> others;
    if (a >= 0 && keep14513)
        nb.pads[a].push_back(code);
    else if (a >= 0)
    {
        others = nb.pads[a];
        nb.pads[a].assign(1, code);
    }
    else if (b == kL2 || b == kR2 || b == kL3 || b == kR3) // nothing: its own unused game button again, as the defaults
        nb.pads[b].assign(1, code);
    if (old >= 0)
        for (int c : others)
            if (std::find(nb.pads[old].begin(), nb.pads[old].end(), c) == nb.pads[old].end())
                nb.pads[old].push_back(c);
    char what[200];
    std::snprintf(what, sizeof what, "port 7944: controller %s now does %s%s%s", nameOf7940(code, true) ? nameOf7940(code, true) : "?",
                  a >= 0 ? kLabels7940[a][0] : "nothing", old >= 0 && !others.empty() ? "; the button that did it does " : "",
                  old >= 0 && !others.empty() ? kLabels7940[old][0] : "");
    use7940(nb, what);
}

// port 8602: whether a keyboard key (app::KEY_*) is bound to any action in controls.ini now. ps2x_mouse_menu.cpp
// makes Space and Backspace the menus' ACCEPT and back only while they are bound to nothing (else they are the
// player's own keys and do what controls.ini says).
bool ps2xCtlKeyBound8602(int code)
{
    std::lock_guard<std::mutex> lock(g_mutex);
    refresh();
    for (int a = 0; a < kActionCount; ++a)
        if (std::find(g_bindings.keys[a].begin(), g_bindings.keys[a].end(), code) != g_bindings.keys[a].end())
            return true;
    return false;
}
