// sho-decomp-clean port 6503: see ps2x_pad_host.h.
#include "ps2x_pad_host.h"
#include "gfx/ps2x_gfx.h" // port 6610: all drawing goes through the drawing layer
#include "platform/ps2x_app.h" // port 6610: window, input, clock and sound device (raylib is behind these two now)
namespace gfx = ps2x::gfx;
namespace app = ps2x::app;

#include <cctype>
#include <string>

// port 7910: without SDL3's controller types (PS2X_PADS_RAYLIB=1): a PlayStation pad by its name, else Xbox pictures
static int ps2xPadKindFromName7910(const char *name)
{
    std::string n;
    for (const char *c = name ? name : ""; *c; ++c)
        n.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(*c))));
    for (const char *k : {"playstation", "dualshock", "dualsense", "ps3", "ps4", "ps5", "sony", "wireless controller"})
        if (n.find(k) != std::string::npos)
            return 1;
    return 2;
}

#if defined(PS2X_HAS_SDL3_AUDIO) && (defined(__linux__) || defined(PS2X_SDL3_WINDOW)) // (port 6601: Windows too, with the window on SDL3)
#include <SDL3/SDL.h>

#include <cstdio>
#include <cstdlib>
#include <mutex>
#include <string>

namespace
{
    std::recursive_mutex g_mutex;
    int g_state = 0; // 0 = not started, 1 = SDL3 controllers, -1 = raylib's (PS2X_PADS_RAYLIB=1, or SDL3 failed)
    SDL_Gamepad *g_pads[4] = {};
    std::string g_names[4];
    Uint64 g_lastUpdate = 0, g_lastScan = 0;

    bool start()
    {
        if (g_state)
            return g_state > 0;
        const char *e = std::getenv("PS2X_PADS_RAYLIB");
        if (e && *e && *e != '0')
        {
            std::fprintf(stderr, "[pad] PS2X_PADS_RAYLIB=1: controllers through the window layer (port 6503 off)\n");
            g_state = -1;
            return false;
        }
        // the game reads the controllers itself, many times a second, whether its window has focus or not (as raylib)
        SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
#ifdef _WIN32
        // port 7004 (see ps2x_app_sdl3.cpp InitWindow): no raw input, in case the pads start here before the window
        {
            const char *off7004 = std::getenv("PS2X_7004_OFF");
            if (!(off7004 && *off7004 == '1'))
                SDL_SetHint(SDL_HINT_JOYSTICK_RAWINPUT, "0");
        }
#endif
        // port 11200: the new Steam Controller is read by SDL3 3.4 itself (no Steam needed). PS2X_11200_OFF=1: SDL3
        // leaves Valve's Steam Controllers alone (seen only through Steam Input, as before)
        {
            const char *off11200 = std::getenv("PS2X_11200_OFF");
            if (off11200 && *off11200 == '1')
                SDL_SetHint(SDL_HINT_JOYSTICK_HIDAPI_STEAM, "0");
        }
        if (!SDL_InitSubSystem(SDL_INIT_GAMEPAD))
        {
            std::fprintf(stderr, "[pad] SDL3 controllers did not start (%s): the window layer's instead (port 6503)\n", SDL_GetError());
            g_state = -1;
            return false;
        }
        // no event queue for them: the state is read straight from SDL3 after SDL_UpdateGamepads()
        SDL_SetGamepadEventsEnabled(false);
        SDL_SetJoystickEventsEnabled(false);
        std::fprintf(stderr, "[pad] controllers through SDL3 %d.%d.%d (port 6503; PS2X_PADS_RAYLIB=1 for raylib's)\n",
                     SDL_MAJOR_VERSION, SDL_MINOR_VERSION, SDL_MICRO_VERSION);
        g_state = 1;
        return true;
    }

    // port 11200: a Valve Steam Controller (the new one, also the old one / a Hori one if SDL3 opens it) that SDL3
    // reads itself. Not Steam Input's stand-in (that one is an Xbox pad to SDL3). Needs SDL3 3.4 (SDL_GAMEPAD_TYPE_STEAM)
    bool isSteamPad11200(SDL_Gamepad *p)
    {
#if SDL_VERSION_ATLEAST(3, 4, 0)
        return p && SDL_GetGamepadType(p) == SDL_GAMEPAD_TYPE_STEAM;
#else
        (void)p;
        return false;
#endif
    }

    // at most every 2 ms (one pad read asks for each controller and button in turn); new and removed controllers
    // every half second
    void update()
    {
        const Uint64 now = SDL_GetTicksNS();
        if (g_lastUpdate && now - g_lastUpdate < 2000000)
            return;
        g_lastUpdate = now;
        SDL_UpdateGamepads();
        if (g_lastScan && now - g_lastScan < 500000000)
            return;
        g_lastScan = now;
        for (int i = 0; i < 4; ++i)
            if (g_pads[i] && !SDL_GamepadConnected(g_pads[i]))
            {
                SDL_CloseGamepad(g_pads[i]);
                g_pads[i] = nullptr;
                g_names[i].clear();
            }
        int count = 0;
        SDL_JoystickID *ids = SDL_GetGamepads(&count);
        for (int k = 0; ids && k < count; ++k)
        {
            bool open = false;
            for (SDL_Gamepad *p : g_pads)
                if (p && SDL_GetGamepadID(p) == ids[k])
                    open = true;
            if (open)
                continue;
            for (int i = 0; i < 4; ++i)
                if (!g_pads[i])
                {
                    g_pads[i] = SDL_OpenGamepad(ids[k]);
                    if (g_pads[i])
                    {
                        const char *nm = SDL_GetGamepadName(g_pads[i]);
                        g_names[i] = nm ? nm : "?";
                        // port 11200: which controller went in which slot, and whether it is a Steam Controller
                        // read by SDL3 itself
                        const bool steam = isSteamPad11200(g_pads[i]);
                        std::fprintf(stderr, "[pad] slot %d: \"%s\" (vendor %04x product %04x)%s (port 11200)\n", i,
                                     g_names[i].c_str(), SDL_GetGamepadVendor(g_pads[i]), SDL_GetGamepadProduct(g_pads[i]),
                                     steam ? ": a Steam Controller read directly, no Steam needed; vibration through SDL3" : "");
                    }
                    break;
                }
        }
        SDL_free(ids);
    }

    SDL_Gamepad *pad(int i)
    {
        if (i < 0 || i >= 4)
            return nullptr;
        update();
        return g_pads[i];
    }

    // raylib's triggers run -1 (let go) to 1 (fully in); SDL3's 0 to 32767
    float trigger(SDL_Gamepad *p, SDL_GamepadAxis a)
    {
        return SDL_GetGamepadAxis(p, a) / 32767.0f * 2.0f - 1.0f;
    }
}

bool ps2xPadAvailable(int i)
{
    std::lock_guard<std::recursive_mutex> lock(g_mutex);
    if (!start())
        return app::IsGamepadAvailable(i);
    return pad(i) != nullptr;
}

const char *ps2xPadName(int i)
{
    std::lock_guard<std::recursive_mutex> lock(g_mutex);
    if (!start())
        return app::GetGamepadName(i);
    return pad(i) ? g_names[i].c_str() : "";
}

bool ps2xPadButtonDown(int i, int b)
{
    std::lock_guard<std::recursive_mutex> lock(g_mutex);
    if (!start())
        return app::IsGamepadButtonDown(i, b);
    SDL_Gamepad *p = pad(i);
    if (!p)
        return false;
    auto bt = [p](SDL_GamepadButton g) { return SDL_GetGamepadButton(p, g); };
    switch (b)
    {
    case app::GAMEPAD_BUTTON_LEFT_FACE_UP: return bt(SDL_GAMEPAD_BUTTON_DPAD_UP);
    case app::GAMEPAD_BUTTON_LEFT_FACE_RIGHT: return bt(SDL_GAMEPAD_BUTTON_DPAD_RIGHT);
    case app::GAMEPAD_BUTTON_LEFT_FACE_DOWN: return bt(SDL_GAMEPAD_BUTTON_DPAD_DOWN);
    case app::GAMEPAD_BUTTON_LEFT_FACE_LEFT: return bt(SDL_GAMEPAD_BUTTON_DPAD_LEFT);
    case app::GAMEPAD_BUTTON_RIGHT_FACE_UP: return bt(SDL_GAMEPAD_BUTTON_NORTH);
    case app::GAMEPAD_BUTTON_RIGHT_FACE_RIGHT: return bt(SDL_GAMEPAD_BUTTON_EAST);
    case app::GAMEPAD_BUTTON_RIGHT_FACE_DOWN: return bt(SDL_GAMEPAD_BUTTON_SOUTH);
    case app::GAMEPAD_BUTTON_RIGHT_FACE_LEFT: return bt(SDL_GAMEPAD_BUTTON_WEST);
    case app::GAMEPAD_BUTTON_LEFT_TRIGGER_1: return bt(SDL_GAMEPAD_BUTTON_LEFT_SHOULDER);
    case app::GAMEPAD_BUTTON_RIGHT_TRIGGER_1: return bt(SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER);
    // as raylib: a trigger counts as held past 0.1 on its -1..1 scale
    case app::GAMEPAD_BUTTON_LEFT_TRIGGER_2: return trigger(p, SDL_GAMEPAD_AXIS_LEFT_TRIGGER) > 0.1f;
    case app::GAMEPAD_BUTTON_RIGHT_TRIGGER_2: return trigger(p, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) > 0.1f;
    case app::GAMEPAD_BUTTON_MIDDLE_LEFT: return bt(SDL_GAMEPAD_BUTTON_BACK);
    case app::GAMEPAD_BUTTON_MIDDLE: return bt(SDL_GAMEPAD_BUTTON_GUIDE);
    case app::GAMEPAD_BUTTON_MIDDLE_RIGHT: return bt(SDL_GAMEPAD_BUTTON_START);
    case app::GAMEPAD_BUTTON_LEFT_THUMB: return bt(SDL_GAMEPAD_BUTTON_LEFT_STICK);
    case app::GAMEPAD_BUTTON_RIGHT_THUMB: return bt(SDL_GAMEPAD_BUTTON_RIGHT_STICK);
    default: return false;
    }
}

float ps2xPadAxis(int i, int a)
{
    std::lock_guard<std::recursive_mutex> lock(g_mutex);
    if (!start())
        return app::GetGamepadAxisMovement(i, a);
    SDL_Gamepad *p = pad(i);
    if (!p)
        return 0.0f;
    auto stick = [p](SDL_GamepadAxis x)
    {
        const float v = SDL_GetGamepadAxis(p, x) / 32767.0f;
        return v < -1.0f ? -1.0f : v;
    };
    switch (a)
    {
    case app::GAMEPAD_AXIS_LEFT_X: return stick(SDL_GAMEPAD_AXIS_LEFTX);
    case app::GAMEPAD_AXIS_LEFT_Y: return stick(SDL_GAMEPAD_AXIS_LEFTY);
    case app::GAMEPAD_AXIS_RIGHT_X: return stick(SDL_GAMEPAD_AXIS_RIGHTX);
    case app::GAMEPAD_AXIS_RIGHT_Y: return stick(SDL_GAMEPAD_AXIS_RIGHTY);
    case app::GAMEPAD_AXIS_LEFT_TRIGGER: return trigger(p, SDL_GAMEPAD_AXIS_LEFT_TRIGGER);
    case app::GAMEPAD_AXIS_RIGHT_TRIGGER: return trigger(p, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER);
    default: return 0.0f;
    }
}

int ps2xPadKind(int i)
{
    std::lock_guard<std::recursive_mutex> lock(g_mutex);
    if (!start())
    {
        if (!app::IsGamepadAvailable(i))
            return 0;
        return ps2xPadKindFromName7910(app::GetGamepadName(i));
    }
    SDL_Gamepad *p = pad(i);
    if (!p)
        return 0;
    switch (SDL_GetGamepadType(p))
    {
    case SDL_GAMEPAD_TYPE_PS3:
    case SDL_GAMEPAD_TYPE_PS4:
    case SDL_GAMEPAD_TYPE_PS5: return 1;
    default: return 2; // Xbox 360 / One, and generic, unknown, Switch, ...: Xbox pictures (12-10)
    }
}

// port 11200: called by PadRumble.cpp's worker with the motors it sends (after VIBRATION STRENGTH). Its own ways
// (XInput, DualShock 4 / DualSense USB HID, Linux evdev) can't reach a Steam Controller that SDL3 reads itself, so
// those get the same motors through SDL_RumbleGamepad: large -> low-frequency (heavy) motor, small -> high-frequency
// motor. Other pads are left to PadRumble as before (no double vibration). The worker refreshes a running motor every
// 0.5 s, so 1 s is enough; SDL3 stops it itself if the refreshes stop.
void ps2xPadRumbleSdl11200(unsigned small, unsigned large)
{
    std::lock_guard<std::recursive_mutex> lock(g_mutex);
    if (g_state <= 0) // SDL3 pads not started (or PS2X_PADS_RAYLIB=1): nothing of ours to vibrate
        return;
    const Uint16 lo = static_cast<Uint16>((large > 255u ? 255u : large) * 257u);
    const Uint16 hi = static_cast<Uint16>((small > 255u ? 255u : small) * 257u);
    for (SDL_Gamepad *p : g_pads)
        if (isSteamPad11200(p))
            SDL_RumbleGamepad(p, lo, hi, 1000);
}

#else // Windows, macOS, or no SDL3: raylib's, as before

void ps2xPadRumbleSdl11200(unsigned, unsigned) {}

bool ps2xPadAvailable(int i) { return app::IsGamepadAvailable(i); }
const char *ps2xPadName(int i) { return app::GetGamepadName(i); }
bool ps2xPadButtonDown(int i, int b) { return app::IsGamepadButtonDown(i, b); }
float ps2xPadAxis(int i, int a) { return app::GetGamepadAxisMovement(i, a); }
int ps2xPadKind(int i) { return app::IsGamepadAvailable(i) ? ps2xPadKindFromName7910(app::GetGamepadName(i)) : 0; }

#endif
