// port 6612: the window / keys / mouse / controllers / sound-device layer (ps2x_app.h) on SDL3 directly, our own
// code: raylib is gone from the build. Each call does what raylib 5.5 did for it on its SDL backend (rcore.c +
// platforms/rcore_desktop_sdl.c with the game's 6601 / 6601b changes; zlib licence, Copyright (c) 2013-2024 Ramon
// Santamaria, @raysan5; this is an altered version written for this game, not the original): the same window and
// OpenGL 3.3 core context, key codes, per-frame key / mouse / controller state, frame timing (SDL's millisecond clock,
// sleep then a short busy wait), and full screen calls. Two differences, both on purpose:
//   - focus and minimize are tracked from the window's events (IsWindowFocused / IsWindowMinimized), as raylib's GLFW
//     window did before 6601; raylib's SDL backend never updated them, so "full screen minimizes when it loses the
//     focus" (patch 0114) had stopped working since 6601.
//   - sound (only used when SDL3's own sound for the game, port 5200, doesn't start) is SDL3 audio streams instead of
//     raylib's miniaudio.
// Drawing is the drawing layer's (gfx/ps2x_gfx_ogl.h): InitWindow starts it in the new context.
#include "ps2x_profile.h" // port 6629
#include "ps2x_app.h"
#include "ps2x_app_sdl3.h"
#include "../gfx/ps2x_gfx_ogl.h"
#if defined(PS2X_GLGPU)
#include "../gfx/ps2x_glgpu.h" // port 6622: RENDERER VULKAN / DIRECTX 12 (OpenGL answered on SDL_GPU)
#include "../gfx/ps2x_gfx_vk.h" // port 8501: RENDERER VULKAN drawn with Vulkan itself
#endif
#include <SDL3/SDL.h>
#include "../native/ps2x_split_8900.h" // port 8900: where each window frame's time goes (log only)
#include "../native/ps2x_render.h" // port 10510: OpenGL through the shared renderer base
#if !defined(PS2X_LAUNCHER_9624)
#include "../native/ps2x_gl46_13900.h" // port 13900: OpenGL 4.6 asked first
#endif
#include <string>
#include <vector>
#include <cctype>
#include <cmath>
#include <algorithm>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <random>
#if defined(__linux__)
#include <unistd.h>
#endif

#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wunused-parameter"
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#endif
#define SINFL_IMPLEMENTATION
#include "third_party/sinfl.h" // (raylib 5.5's DEFLATE reader / writer: same bytes as before)
#define SDEFL_IMPLEMENTATION
#include "third_party/sdefl.h"
#if defined(PS2X_LAUNCHER_9624) // port 10513: the launcher has no DIRECTX 9 backend (d3d9Native is never set there)
#define pxrD3d9Resize10513(w, h) ((void)0)
#define pxrD3d9Vsync10513(on) ((void)0)
#define pxrD3d9Present10513() ((void)0)
#define pxrD3d9Stop10513() ((void)0)
#endif
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

#if defined(_WIN32)
extern "C" __declspec(dllimport) unsigned long __stdcall GetModuleFileNameA(void *module, char *name, unsigned long size);
#endif

namespace app = ps2x::app;
namespace gfx = ps2x::gfx;

unsigned char *ps2xDecodePngRgba7404(const unsigned char *data, int size, int *w, int *h); // ps2x_gfx_ogl.cpp
// port 11001: set by ps2x_sweep.cpp in automatic test runs only (outside the unnamed namespace below: ps2x_sweep.cpp links to it)
bool (*g_ps2xShotHook11001)(std::string &path) = nullptr;

namespace
{
// port 7404 (12-05, requested: the exes are never edited): the icon the launcher's Import Icons saved from the player's own
// disc (icons\<exe name>.ico next to the exe, or in PS2X_HOME) becomes the window and taskbar icon at start. Without
// it the exe's own (placeholder, port 7402) icon stays. Only PNG pictures in the .ico are read (psp_tool writes those).
// port 14900 (12-27, the tester on Linux: "it's just a square"): Linux exes carry no icon of their own (the .ico in the
// Windows exes is a resource, port 7402), so with no imported icon the window had none at all. CMake builds our own
// placeholder icons (res/sho_placeholder.ico, res/launcher_placeholder.ico: nothing from the game) into the program on
// Linux; they are used when icons/<exe name>.ico isn't there. PS2X_14900_OFF=1: as before.
#if defined(PS2X_ICON_FALLBACK_14900)
#include "ps2x_icon_fallback_14900.inc" // kShoIcon14900[], kLauncherIcon14900[] (made by CMake from res/*.ico)
#endif
[[maybe_unused]] bool off14900()
{
    const char *e = std::getenv("PS2X_14900_OFF");
    return e && *e == '1';
}

// the biggest PNG picture in an .ico becomes the window's icon (psp_tool and res/*.ico write PNG pictures only)
bool setIconFromIco7404(SDL_Window *win, const std::vector<unsigned char> &ico, const char *what)
{
    auto u16 = [&](size_t o) { return o + 2 <= ico.size() ? unsigned(ico[o] | ico[o + 1] << 8) : 0u; };
    auto u32 = [&](size_t o) { return o + 4 <= ico.size() ? (u16(o) | u16(o + 2) << 16) : 0u; };
    if (u16(2) != 1)
        return false;
    // the biggest picture (width 0 = 256)
    size_t best = 0;
    unsigned bestW = 0;
    for (unsigned i = 0, count = u16(4); i < count; i++)
    {
        const size_t e = 6 + 16 * static_cast<size_t>(i);
        if (e + 16 > ico.size())
            break;
        const unsigned w = ico[e] ? ico[e] : 256;
        const unsigned size = u32(e + 8), off = u32(e + 12);
        if (static_cast<unsigned long long>(off) + size > ico.size() || size < 8 || std::memcmp(&ico[off], "\x89PNG", 4) != 0)
            continue;
        if (w > bestW)
            bestW = w, best = e;
    }
    if (!bestW)
        return false;
    int w = 0, h = 0;
    unsigned char *rgba = ps2xDecodePngRgba7404(&ico[u32(best + 12)], static_cast<int>(u32(best + 8)), &w, &h);
    if (!rgba)
        return false;
    bool ok = false;
    if (SDL_Surface *s = SDL_CreateSurfaceFrom(w, h, SDL_PIXELFORMAT_RGBA32, rgba, w * 4))
    {
        ok = SDL_SetWindowIcon(win, s);
        if (ok)
            std::fprintf(stderr, "[window] %s (%dx%d)\n", what, w, h);
        else
            std::fprintf(stderr, "[window] %s could not be set: %s\n", what, SDL_GetError());
        SDL_DestroySurface(s);
    }
    std::free(rgba);
    return ok;
}

void applyImportedIcon7404(SDL_Window *win)
{
    if (!win)
        return;
    std::string dir;
    if (const char *home = std::getenv("PS2X_HOME"); home && *home)
        dir = std::string(home) + "/";
    else
        dir = app::GetApplicationDirectory();
    char exe[4096] = {};
#if defined(_WIN32)
    const unsigned long n = GetModuleFileNameA(nullptr, exe, sizeof exe - 1);
#else
    const long n = static_cast<long>(readlink("/proc/self/exe", exe, sizeof exe - 1));
#endif
    if (n <= 0)
        return;
    exe[n] = 0;
    std::string stem = exe;
    if (const size_t cut = stem.find_last_of("/\\"); cut != std::string::npos)
        stem.erase(0, cut + 1);
    if (const size_t dot = stem.rfind('.'); dot != std::string::npos && dot > 0)
        stem.erase(dot);
    for (char &c : stem)
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    if (stem != "sho" && stem != "launcher")
        return;
    std::vector<unsigned char> ico;
    if (std::FILE *f = std::fopen((dir + "icons/" + stem + ".ico").c_str(), "rb"))
    {
        unsigned char buf[65536];
        for (size_t got; (got = std::fread(buf, 1, sizeof buf, f)) > 0 && ico.size() < (16u << 20);)
            ico.insert(ico.end(), buf, buf + got);
        std::fclose(f);
    }
    const std::string what = "port 7404: imported icon icons/" + stem + ".ico";
    if (!ico.empty() && setIconFromIco7404(win, ico, what.c_str()))
        return;
#if defined(PS2X_ICON_FALLBACK_14900)
    if (!off14900())
    {
        const bool sho = stem == "sho";
        const unsigned char *p = sho ? kShoIcon14900 : kLauncherIcon14900;
        const size_t n = sho ? sizeof kShoIcon14900 : sizeof kLauncherIcon14900;
        const std::vector<unsigned char> own(p, p + n);
        setIconFromIco7404(win, own, sho ? "port 14900: own icon (no imported icons/sho.ico)"
                                         : "port 14900: own icon (no imported icons/launcher.ico)");
    }
#endif
}
constexpr int kMaxKeys = 512, kMaxMouseButtons = 8, kMaxPads = 4, kMaxPadButtons = 32, kMaxPadAxes = 8, kKeyQueue = 16;

const int kScancodeToKey[232] = {
#include "ps2x_app_sdl3_keys.inc"
};

struct Core
{
    SDL_Window *win = nullptr;
    SDL_GLContext gl = nullptr;
    bool gpu = false; // port 6622: drawing on SDL_GPU (glgpu), no OpenGL context
    bool vkNative = false; // port 8501: drawing on Vulkan itself (ps2x_gfx_vk.h)
    bool d3d9Native = false; // port 10513: DIRECTX 9 as the shared base's own backend (ps2x_render_d3d9.cpp)
    SDL_WindowID winId = 0;
    bool ready = false, shouldClose = false;
    unsigned int flags = 0;
    int screenW = 0, screenH = 0;
    char title[256] = {};
    int logLevel = app::LOG_INFO;
    // keys
    unsigned char keyCur[kMaxKeys] = {}, keyPrev[kMaxKeys] = {}, keyRepeat[kMaxKeys] = {};
    int keyQueue[kKeyQueue] = {}, keyQueueCount = 0;
    int exitKey = app::KEY_ESCAPE;
    // mouse
    unsigned char mouseCur[kMaxMouseButtons] = {}, mousePrev[kMaxMouseButtons] = {};
    gfx::Vector2 mousePos{0, 0}, mousePrevPos{0, 0};
    float wheelX = 0.0f, wheelY = 0.0f;
    bool cursorOnScreen = false, cursorHidden = false;
    // controllers (slots 0..3, opened by SDL3's ID into a free slot: port 6601b)
    SDL_Gamepad *pad[kMaxPads] = {};
    bool padReady[kMaxPads] = {};
    char padName[kMaxPads][64] = {};
    unsigned char padCur[kMaxPads][kMaxPadButtons] = {}, padPrev[kMaxPads][kMaxPadButtons] = {};
    float padAxis[kMaxPads][kMaxPadAxes] = {};
    int lastPadButton = 0;
    // time
    double timeCurrent = 0, timePrevious = 0, timeUpdate = 0, timeDraw = 0, timeFrame = 0, timeTarget = 0;
    unsigned long long frameCounter = 0;
    int screenshotCounter = 0;
    void (*eventHook)(const void *) = nullptr;
} C;

std::mt19937 g_rng(1u);

void logf(int level, const char *fmt, ...)
{
    if (level < C.logLevel)
        return;
    std::va_list ap;
    va_start(ap, fmt);
    std::fputs(level >= app::LOG_WARNING ? "WARNING: " : "INFO: ", stdout);
    std::vprintf(fmt, ap);
    std::fputc('\n', stdout);
    va_end(ap);
}

int keyOf(SDL_Scancode s)
{
    switch (s) // port 7914: the keys only Japanese / ISO keyboards have (no raylib names: codes 400-405)
    {
    case SDL_SCANCODE_INTERNATIONAL1: return app::KEY_JP_RO;
    case SDL_SCANCODE_INTERNATIONAL2: return app::KEY_JP_KANA;
    case SDL_SCANCODE_INTERNATIONAL3: return app::KEY_JP_YEN;
    case SDL_SCANCODE_INTERNATIONAL4: return app::KEY_JP_HENKAN;
    case SDL_SCANCODE_INTERNATIONAL5: return app::KEY_JP_MUHENKAN;
    case SDL_SCANCODE_NONUSBACKSLASH: return app::KEY_ISO_BACKSLASH;
    default: break;
    }
    return (s >= 0 && s < 232) ? kScancodeToKey[s] : app::KEY_NULL;
}

int monitorCount()
{
    int n = 0;
    SDL_DisplayID *d = SDL_GetDisplays(&n);
    SDL_free(d);
    return n;
}
SDL_DisplayID displayId(int monitor) // (raylib's SDL monitor numbers are places in SDL's display list)
{
    int n = 0;
    SDL_DisplayID *d = SDL_GetDisplays(&n);
    const SDL_DisplayID id = (d && monitor >= 0 && monitor < n) ? d[monitor] : 0;
    SDL_free(d);
    return id;
}
int windowMonitor()
{
    const SDL_DisplayID id = SDL_GetDisplayForWindow(C.win);
    int n = 0, index = 0;
    SDL_DisplayID *d = SDL_GetDisplays(&n);
    for (int i = 0; i < n; ++i)
        if (d[i] == id)
            index = i;
    SDL_free(d);
    return index;
}

int padSlot(SDL_JoystickID id)
{
    for (int i = 0; i < kMaxPads; ++i)
        if (C.pad[i] && SDL_GetGamepadID(C.pad[i]) == id)
            return i;
    return -1;
}
void padOpen(SDL_JoystickID id)
{
    if (!SDL_IsGamepad(id) || padSlot(id) >= 0)
        return;
    for (int i = 0; i < kMaxPads; ++i)
    {
        if (C.pad[i])
            continue;
        C.pad[i] = SDL_OpenGamepad(id);
        if (!C.pad[i])
        {
            logf(app::LOG_WARNING, "PLATFORM: Unable to open game controller [ERROR: %s]", SDL_GetError());
            return;
        }
        const char *name = SDL_GetGamepadName(C.pad[i]);
        C.padReady[i] = true;
        C.padAxis[i][app::GAMEPAD_AXIS_LEFT_TRIGGER] = -1.0f;
        C.padAxis[i][app::GAMEPAD_AXIS_RIGHT_TRIGGER] = -1.0f;
        std::strncpy(C.padName[i], name ? name : "Gamepad", 63);
        C.padName[i][63] = '\0';
        return;
    }
}
void padClose(SDL_JoystickID id)
{
    const int i = padSlot(id);
    if (i < 0)
        return;
    SDL_CloseGamepad(C.pad[i]);
    C.pad[i] = nullptr;
    C.padReady[i] = false;
    std::memset(C.padName[i], 0, 64);
}
int padButton(int sdlButton)
{
    switch (sdlButton)
    {
    case SDL_GAMEPAD_BUTTON_NORTH: return app::GAMEPAD_BUTTON_RIGHT_FACE_UP;
    case SDL_GAMEPAD_BUTTON_EAST: return app::GAMEPAD_BUTTON_RIGHT_FACE_RIGHT;
    case SDL_GAMEPAD_BUTTON_SOUTH: return app::GAMEPAD_BUTTON_RIGHT_FACE_DOWN;
    case SDL_GAMEPAD_BUTTON_WEST: return app::GAMEPAD_BUTTON_RIGHT_FACE_LEFT;
    case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER: return app::GAMEPAD_BUTTON_LEFT_TRIGGER_1;
    case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER: return app::GAMEPAD_BUTTON_RIGHT_TRIGGER_1;
    case SDL_GAMEPAD_BUTTON_BACK: return app::GAMEPAD_BUTTON_MIDDLE_LEFT;
    case SDL_GAMEPAD_BUTTON_GUIDE: return app::GAMEPAD_BUTTON_MIDDLE;
    case SDL_GAMEPAD_BUTTON_START: return app::GAMEPAD_BUTTON_MIDDLE_RIGHT;
    case SDL_GAMEPAD_BUTTON_DPAD_UP: return app::GAMEPAD_BUTTON_LEFT_FACE_UP;
    case SDL_GAMEPAD_BUTTON_DPAD_RIGHT: return app::GAMEPAD_BUTTON_LEFT_FACE_RIGHT;
    case SDL_GAMEPAD_BUTTON_DPAD_DOWN: return app::GAMEPAD_BUTTON_LEFT_FACE_DOWN;
    case SDL_GAMEPAD_BUTTON_DPAD_LEFT: return app::GAMEPAD_BUTTON_LEFT_FACE_LEFT;
    case SDL_GAMEPAD_BUTTON_LEFT_STICK: return app::GAMEPAD_BUTTON_LEFT_THUMB;
    case SDL_GAMEPAD_BUTTON_RIGHT_STICK: return app::GAMEPAD_BUTTON_RIGHT_THUMB;
    default: return -1;
    }
}

// port 7600 (12-06, thread "Find what the SDL switch broke in timing"): the game thread has only ~3 ms spare in each
// 16.6 ms vsync (12-06 log: game code 12.6 ms), while this window thread ran ~240 frames/s and spun the last 5% of every
// frame cap in a busy wait, taking a CPU core the game, sound and loading threads need. SDL3 sleeps on a
// high-resolution waitable timer on Windows (well under 1 ms late), so the busy wait is no longer needed: sleep the whole
// wait. PS2X_7600_OFF=1: raylib's sleep + busy wait as before.
bool on7600()
{
    static const bool on = [] {
        const char *e = std::getenv("PS2X_7600_OFF");
        const bool o = !(e && *e == '1');
        std::fprintf(stderr, "[frame] port 7600: frame cap sleeps without a busy wait, window spikes over 30 ms logged by part (PS2X_7600_OFF=1: as before)%s\n", o ? "" : " - OFF");
        return o;
    }();
    return on;
}

// port 7609 (12-06 after 7608: outdoors "it's like a frame that is behind"): with FPS LIMIT 60 (his sho_pc.ini,
// vsync off) 7600's one SDL_DelayNS per frame woke ~0.35 ms late every frame: the window ran 58.9 frames a second
// (every log since 12-06 03:15Z: 17.0 ms a frame) against the game's 60 vsyncs, so the game's frames (a new picture
// every 2 vsyncs, 30 a second: 150 flips in 5 s) were shown 2, 2, ..., then 1 or 3 window frames -- once or twice a
// second a picture stayed up a frame too long or too short, seen as a jump back outdoors where the camera moves. (At 240,
// or with raylib's busy wait, the cap was exact.) Now:
// - the cap keeps an absolute schedule (a late wake makes the next wait shorter: the rate is exact on average);
// - with the limit near the game's rate (59 to 61) the window locks to the game's finished frames: it measures how long
//   a game frame lasts (G), shows each one round(G / limit) times at even steps from the moment it was finished, then
//   waits (polling every 0.5 ms, no busy wait) for the next one. Each game picture is up for the same time.
// PS2X_7609_OFF=1: 7600's cap as before.
uint64_t (*g_newestFrame7609)() = nullptr;
// port 7658 (12-10 on 7657: PSP pacing "looks fast instead of smooth", the FPS counter showed ~80 with FPS
// LIMIT 60). 7609's lock was made for the PS2's 30 game frames a second: it measures how long a game frame lasts (G)
// and shows each one round(G / limit) times, plus 7614 shows a new one early. When the game makes 60 a second, G is
// wrong for a while after any slow stretch (and after Home switches 30 <-> 60), so it puts in repeats 12-13 ms after a
// frame and then shows the next game frame early: 86 window frames a second, uneven, each game picture up for a
// different time. Now, with PSP pacing on: each new game frame is shown once, as soon as it is finished (not sooner
// than half a frame after the last window frame), and nothing else; only when none comes within 3 frames (loading, a
// stall) is the last one shown again. "[frame] port 7658" line every 30 s: the time between the game's new frames as
// the window sees them. PS2X_7658_OFF=1: 7609 / 7614 as before.
bool (*g_pacingPsp7658)() = nullptr;
// port 7660 (12-10 on 7659: "20-22 fps at 30fps limit, 40-44 fps at 60"; his log: the game made 58 frames a
// second but the window showed 42, 51 ms "cap wait" frames, 7658 gaps mostly 12-20 or 60+ ms). 7658 waited for the
// newest frame number librw's 2D recorder has (ps2xUi2DLatestFlipNo), but that only moves when the WINDOW takes the
// queued flips while drawing, so the wait never saw a new game frame and ran to its 3-frame give-up (50 ms). Now with
// PSP pacing the wait watches the game thread's own display flip count (g_ps2xGsDisplayFlips), and once it moves waits
// 1 ms more (both display circuits flip, and the flip reaches the 2D recorder through the GS thread) before drawing.
// PS2X_7660_OFF=1: 7658's wait as it was.
uint64_t (*g_gameFlips7660)() = nullptr;
// port 7662: with in-between frames (librw bridge) and PS2 pacing the window does NOT lock to the game's frames: it
// draws on 7609's even schedule at the FPS LIMIT and every picture is blended to its own moment
bool (*g_interp7662)() = nullptr;
bool on7660()
{
    static const bool on = [] {
        const char *e = std::getenv("PS2X_7660_OFF");
        const bool o = !(e && e[0] && e[0] != '0');
        std::fprintf(stderr, "[frame] port 7660: PSP frame lock watches the game's own flips (PS2X_7660_OFF=1: as 7658)%s\n", o ? "" : " - OFF");
        return o;
    }();
    return on;
}
bool on7658()
{
    static const bool on = [] {
        const char *e = std::getenv("PS2X_7658_OFF");
        const bool o = !(e && e[0] && e[0] != '0');
        std::fprintf(stderr, "[frame] port 7658: with PSP pacing each game frame shown once, when finished (PS2X_7658_OFF=1: as 7609)%s\n",
                     o ? "" : " - OFF");
        return o;
    }();
    return on;
}
unsigned long long g_gap7658[6] = {};
bool off7659() // port 7659 (ps2_runtime.cpp's PS2X_7659_OFF too)
{
    static const bool off = [] { const char *e = std::getenv("PS2X_7659_OFF"); return e && e[0] && e[0] != '0'; }();
    return off;
} // new game frame gaps: <12, 12-20, 20-28, 28-36, 36-60, 60+ ms
bool on7609()
{
    static const bool on = [] {
        const char *e = std::getenv("PS2X_7609_OFF");
        const bool o = !(e && *e == '1');
        std::fprintf(stderr, "[frame] port 7609: frame cap on a fixed schedule, locked to the game's frames at its rate (PS2X_7609_OFF=1: as 7600)%s\n",
                     o ? "" : " - OFF");
        return o;
    }();
    return on;
}
struct Cap7609
{
    double deadline = 0.0, lastEnd = 0.0;
    uint64_t lastGameFrame = 0;
    double flipAt = 0.0, G = 0.0; // when the newest game frame was seen; how long a game frame lasts (smoothed)
    double freshAt = 0.0;          // port 7610: when the newest game frame was seen (flipAt moves on a wait without one)
    int sub = 0;                   // window frames shown of it so far, after the first
    bool saidSync = false, saidSchedule = false;
    unsigned long long frames = 0, fresh = 0, timeouts = 0, skipped = 0;
    double lastLog = 0.0;
} g_cap7609;
void sleepUntil7609(double t)
{
    const double now = app::GetTime();
    if (t > now)
        SDL_DelayNS(static_cast<Uint64>((t - now) * 1e9));
}
// (window thread, after the swap) waits for this frame's turn; true when it did (false: the old cap is used)
bool capWait7609()
{
    if (!on7600() || !on7609() || C.timeTarget <= 0.0)
        return false;
    Cap7609 &c = g_cap7609;
    const double T = C.timeTarget;
    const double now = app::GetTime();
    if (c.lastEnd <= 0.0 || now - c.lastEnd > 4.0 * T)
        c.lastEnd = now - T; // (first frame, or after a long stall: no catching up)
    // port 7658: with PSP pacing every FPS LIMIT from 59 up locks to the game's frames (120: each shown twice, evenly)
    const bool psp7658 = on7658() && g_pacingPsp7658 && g_pacingPsp7658();
    // port 7659: with PSP pacing ANY FPS LIMIT locks to the game's frames: under 59 the game itself waits
    // ceil(59.94 / limit) vblanks a picture (ps2_runtime.cpp ps2xPspVblanks7659, same sum), so each is shown once
    const bool sync = g_newestFrame7609 && T > (psp7658 ? 0.0 : 1.0 / 61.0) && (psp7658 || T < 1.0 / 59.0) &&
                      (psp7658 || !(g_interp7662 && g_interp7662())); // port 7662
    const int n7659 = !psp7658 || T <= 1.0 / 59.0 || off7659() ? 1 : std::max(1, std::min(4, static_cast<int>(std::ceil(59.94 * T - 0.05))));
    if (sync)
    {
        if (!c.saidSync)
        {
            c.saidSync = true;
            std::fprintf(stderr, "[frame] port 7609: FPS LIMIT %.0f is the game's rate: each game frame shown for the same time, from when it is finished\n", 1.0 / T);
        }
        if (c.G <= 0.0)
            c.G = 2.0 * T, c.flipAt = now;
        // port 7658: with PSP pacing a game frame lasts one vblank (1/59.94 s), not a measured G: the measured one is
        // off after slow stretches and Home switches, which put in early repeats (86 window frames a second at 60)
        const double Gk = psp7658 ? n7659 / 59.94 : c.G; // (port 7659: n7659 vblanks under a low FPS LIMIT)
        const int k = std::max(1, std::min(psp7658 ? 8 : 4, static_cast<int>(std::lround(Gk / T))));
        const double slot = Gk / k;
        // port 7614 (12-06 on 7611/7612: still "a frame behind" at some outdoor spots; 7609's line there: 22-49
        // game frames in 30 s "never shown", while 7613 shows the game's own frames all one flip apart): the game's
        // frames come on its PS2 clock but at uneven PC times (one a little late, the next soon after). 7611 slept
        // through the repeat of the last frame and drew nothing sooner than a whole frame after the last, so a game
        // frame that came early was replaced by the next before the window drew it: a skipped picture. Now the window
        // watches for a new game frame the whole time (from half a frame after its last one, every 0.5 ms) and shows it
        // at once, dropping a repeat still due; repeats and the limit stay as 7611 otherwise.
        const bool repeatDue = c.sub + 1 < k;
        const double repeatAt = !repeatDue ? 0.0
                              : psp7658 ? std::max(c.lastEnd + 0.5 * T, c.flipAt + (c.sub + 1) * slot) // port 7658: even steps
                                        : std::max(c.lastEnd + T, c.flipAt + (c.sub + 1) * slot);
        const double giveUp = psp7658 ? std::max(c.lastEnd + 0.5 * T, c.flipAt + 3.0 * Gk) // port 7658: only a stall repeats
                                      : std::max(c.lastEnd + T, c.flipAt + c.G + 0.5 * slot);
        sleepUntil7609(c.lastEnd + 0.5 * T);
        int what = 0; // 1 a new game frame, 2 the repeat, 3 none in time
        for (;;)
        {
            const bool flips7660 = psp7658 && g_gameFlips7660 && on7660(); // port 7660
            uint64_t f = flips7660 ? g_gameFlips7660() : g_newestFrame7609();
            if (flips7660 && f != c.lastGameFrame)
            {
                SDL_DelayNS(1000000); // port 7660: let the flip's other circuit and the GS thread's post catch up
                f = g_gameFlips7660();
            }
            const double t = app::GetTime();
            if (f != c.lastGameFrame)
            {
                if (c.lastGameFrame != 0 && f > c.lastGameFrame)
                {
                    if (c.freshAt > 0.0) // port 7658: the time since the last new game frame was seen
                    {
                        const double ms = (t - c.freshAt) * 1000.0;
                        ++g_gap7658[ms < 12.0 ? 0 : ms < 20.0 ? 1 : ms < 28.0 ? 2 : ms < 36.0 ? 3 : ms < 60.0 ? 4 : 5];
                    }
                    // port 7610: from when the last one was SEEN
                    const double per = (t - c.freshAt) / static_cast<double>(f - c.lastGameFrame);
                    if (c.freshAt > 0.0 && per > 0.9 * T && per < 6.0 * T)
                        c.G = 0.9 * c.G + 0.1 * per;
                    if (f > c.lastGameFrame + 1 && !(psp7658 && g_gameFlips7660 && on7660())) // (7660: flips come in pairs)
                        c.skipped += f - c.lastGameFrame - 1;
                }
                c.lastGameFrame = f;
                c.flipAt = t;
                c.freshAt = t;
                what = 1;
                break;
            }
            if (repeatDue && t >= repeatAt)
            {
                what = 2;
                break;
            }
            if (!repeatDue && t >= giveUp)
            {
                what = 3;
                break;
            }
            SDL_DelayNS(500000);
        }
        if (what == 1)
        {
            c.sub = 0;
            ++c.fresh;
        }
        else if (what == 2)
            ++c.sub;
        else
        { // (no new game frame: loading, a stall) next try one step later
            ++c.timeouts;
            c.flipAt = app::GetTime() - (Gk - slot);
            c.sub = k - 1;
        }
        ++c.frames;
        c.deadline = 0.0;
    }
    else
    {
        if (!c.saidSchedule)
        {
            c.saidSchedule = true;
            std::fprintf(stderr, "[frame] port 7609: FPS LIMIT %.0f on a fixed schedule\n", 1.0 / T);
        }
        if (c.deadline <= 0.0 || now - c.deadline > T || c.deadline - now > 2.0 * T)
            c.deadline = c.lastEnd + T;
        sleepUntil7609(c.deadline);
        c.deadline += T;
    }
    c.lastEnd = app::GetTime();
    if (sync && c.lastEnd - c.lastLog >= 30.0)
    {
        if (c.lastLog > 0.0)
            std::fprintf(stderr, "[frame] port 7609: last 30 s: %llu window frames, %llu new game frames (one every %.1f ms), %llu waits with no new game frame (loading / stalls), %llu game frames never shown\n",
                         c.frames, c.fresh, c.G * 1000.0, c.timeouts, c.skipped);
        if (c.lastLog > 0.0)
            std::fprintf(stderr, "[frame] port 7658: last 30 s (pacing %s): new game frames came after <12 ms %llu, 12-20 %llu, 20-28 %llu, 28-36 %llu, 36-60 %llu, 60+ %llu\n",
                         g_pacingPsp7658 && g_pacingPsp7658() ? "PSP" : "PS2", g_gap7658[0], g_gap7658[1], g_gap7658[2], g_gap7658[3], g_gap7658[4], g_gap7658[5]);
        for (unsigned long long &n : g_gap7658)
            n = 0;
        c.lastLog = c.lastEnd;
        c.frames = c.fresh = c.timeouts = c.skipped = 0;
    }
    return true;
}

void waitTime(double seconds) // (rcore WaitTime: sleep 95%, then a busy wait on the millisecond clock)
{
    if (seconds < 0)
        return;
    if (on7600())
    {
        SDL_DelayNS(static_cast<Uint64>(seconds * 1e9));
        return;
    }
    const double destination = app::GetTime() + seconds;
    const double sleepSeconds = seconds - seconds * 0.05;
    if (sleepSeconds > 0)
        SDL_DelayNS(static_cast<Uint64>(sleepSeconds * 1e9));
    while (app::GetTime() < destination)
    {
    }
}

void windowResized() // (raylib: SetupViewport + screen / framebuffer sizes from the event; here the drawable size)
{
    int w = 0, h = 0;
    SDL_GetWindowSizeInPixels(C.win, &w, &h);
    if (w <= 0 || h <= 0)
        return;
    ps2x::gfxogl::setRenderSize(w, h);
#if defined(PS2X_GLGPU)
    if (C.vkNative) // port 8501
        ps2x::gfxvk::windowResized(w, h);
    if (C.gpu)
        ps2x::glgpu::windowResized(w, h);
#endif
    if (C.d3d9Native) // port 10513
        pxrD3d9Resize10513(w, h);
    C.screenW = w;
    C.screenH = h;
}

void takeScreenshot() // (raylib's F12 screenshot, kept: screenshotNNN.png next to the exe)
{
    gfx::Image shot = gfx::LoadImageFromScreen();
    char path[1024];
    std::snprintf(path, sizeof path, "%sscreenshot%03i.png", app::GetApplicationDirectory(), C.screenshotCounter);
    gfx::ExportImage(shot, path);
    gfx::UnloadImage(shot);
    logf(app::LOG_INFO, "SYSTEM: [%s] Screenshot taken successfully", path);
    ++C.screenshotCounter;
}

void setSwapInterval(int on) // port 6622: OpenGL's swap interval, or the SDL_GPU swapchain's present mode
{
#if defined(PS2X_GLGPU)
    if (C.vkNative) // port 8501
    {
        ps2x::gfxvk::setVsync(on != 0);
        return;
    }
    if (C.gpu)
    {
        ps2x::glgpu::setVsync(on != 0);
        return;
    }
#endif
    if (C.d3d9Native) // port 10513
    {
        pxrD3d9Vsync10513(on);
        return;
    }
    SDL_GL_SetSwapInterval(on);
}

char g_gpuDriver[32] = {}; // port 6622: app::SetGraphicsDriver ("" = OpenGL)

// port 8900 (12-12: CPU-bound, GPU-bound or waiting?): its GPU timestamps on the OpenGL renderer only
bool gl8900()
{
    if (C.gpu || C.vkNative || C.d3d9Native || !ps2xSplit8900On()) // (port 10513: no OpenGL on DIRECTX 9)
        return false;
    static bool s_gl = false;
    if (!s_gl)
    {
        s_gl = true;
        ps2xSplit8900Gl(reinterpret_cast<void *>(SDL_GL_GetProcAddress("glGenQueries")), reinterpret_cast<void *>(SDL_GL_GetProcAddress("glQueryCounter")),
                        reinterpret_cast<void *>(SDL_GL_GetProcAddress("glGetQueryObjectiv")),
                        reinterpret_cast<void *>(SDL_GL_GetProcAddress("glGetQueryObjectui64v")));
    }
    return true;
}

// port 10603 (log only): which part of the window frame this thread is in, read by the launcher's stuck-window log
extern "C" const char *volatile ps2xWindowPhase10603 = "starting";

void beginFrame() // (BeginDrawing's timing)
{
    C.timeCurrent = app::GetTime();
    C.timeUpdate = C.timeCurrent - C.timePrevious;
    C.timePrevious = C.timeCurrent;
    if (gl8900()) // port 8900
        ps2xSplit8900Mark(0);
}

void endFrame() // (EndDrawing after the batch is drawn: swap, frame wait, events)
{
    if (gl8900()) // port 8900: the frame's drawing is all sent
        ps2xSplit8900Mark(1);
    ps2xWindowPhase10603 = "swap"; // port 10603
    const double t7600a = app::GetTime(); // port 7600: parts of a slow window frame
    {
        PS2X_ZONE("swap"); // port 6629 (Tracy)
#if defined(PS2X_GLGPU)
        if (C.vkNative) // port 8501
            ps2x::gfxvk::present();
        else if (C.gpu)
            ps2x::glgpu::present();
        else
#endif
        if (C.d3d9Native) // port 10513
            pxrD3d9Present10513();
        else
            SDL_GL_SwapWindow(C.win);
    }
    PS2X_FRAME(); // port 6629: Tracy's frame = one window frame
    C.timeCurrent = app::GetTime();
    const double t7600s = C.timeCurrent; // port 7600
    C.timeDraw = C.timeCurrent - C.timePrevious;
    C.timePrevious = C.timeCurrent;
    C.timeFrame = C.timeUpdate + C.timeDraw;
    bool capped7609 = false;
    {
        PS2X_ZONE("frame cap wait"); // port 6629
        capped7609 = capWait7609(); // port 7609
    }
    if (capped7609)
    {
        C.timeCurrent = app::GetTime();
        const double waited = C.timeCurrent - C.timePrevious;
        C.timePrevious = C.timeCurrent;
        C.timeFrame += waited;
    }
    else if (C.timeFrame < C.timeTarget)
    {
        PS2X_ZONE("frame cap wait"); // port 6629
        waitTime(C.timeTarget - C.timeFrame);
        C.timeCurrent = app::GetTime();
        const double waited = C.timeCurrent - C.timePrevious;
        C.timePrevious = C.timeCurrent;
        C.timeFrame += waited;
    }
    const double t7600b = app::GetTime();
    ps2xWindowPhase10603 = "events/pads"; // port 10603
    app::PollInputEvents();
    ps2xWindowPhase10603 = "after events"; // port 10603
    if (on7600())
    {
        // port 7600: a window frame over 30 ms says which part took it: before drawing (game lock, copies),
        // drawing (librw, 2D), the swap itself (driver / vsync), the frame cap wait, or SDL's events + controllers
        const double t7600c = app::GetTime();
        const double outsideMs = C.timeUpdate * 1000.0, swapMs = (t7600s - t7600a) * 1000.0;
        const double drawMs = C.timeDraw * 1000.0 - swapMs, capMs = (t7600b - t7600s) * 1000.0;
        const double pollMs = (t7600c - t7600b) * 1000.0;
        const double totalMs = outsideMs + drawMs + swapMs + capMs + pollMs;
        static double s_lastLog = 0.0;
        static int s_quiet = 0;
        if (totalMs > 30.0)
        {
            if (t7600c - s_lastLog >= 1.0)
            {
                std::fprintf(stderr, "[frame] port 7600: slow window frame %.1f ms = before drawing %.1f + drawing %.1f + swap %.1f + cap wait %.1f + events/pads %.1f (%d more not logged)\n",
                             totalMs, outsideMs, drawMs, swapMs, capMs, pollMs, s_quiet);
                s_lastLog = t7600c;
                s_quiet = 0;
            }
            else
                ++s_quiet;
        }
    }
    if (ps2xSplit8900On()) // port 8900 (log only): this frame's parts, as 7600 splits a slow one
    {
        const double t8900 = app::GetTime(), swap8900 = (t7600s - t7600a) * 1000.0;
        ps2xSplit8900Frame(C.timeUpdate * 1000.0, C.timeDraw * 1000.0 - swap8900, swap8900, (t7600b - t7600s) * 1000.0,
                           (t8900 - t7600b) * 1000.0, SDL_GetNumLogicalCPUCores());
    }
    if (app::IsKeyPressed(app::KEY_F12) && !app::IsKeyDown(app::KEY_LEFT_CONTROL))
        takeScreenshot();
    if (g_ps2xShotHook11001) // port 11001: a shot an automatic test run's script asked for, of the frame just shown
    {
        std::string path11001;
        if (g_ps2xShotHook11001(path11001))
        {
            gfx::Image shot = gfx::LoadImageFromScreen();
            const bool ok = shot.data != nullptr && gfx::ExportImage(shot, path11001.c_str());
            gfx::UnloadImage(shot);
            std::fprintf(stderr, "[sweep] port 11001: shot %s %s (%dx%d)\n", path11001.c_str(), ok ? "saved" : "FAILED", shot.width, shot.height);
        }
    }
    ++C.frameCounter;
}

// ---- sound (SDL3 audio streams; raylib's miniaudio before) ----
SDL_AudioDeviceID g_audioDevice = 0;
unsigned int g_streamBufferFrames = 0;

struct StreamObj
{
    SDL_AudioStream *stream = nullptr;
    app::AudioCallback callback = nullptr;
    unsigned int frameBytes = 0, chunkFrames = 0;
    unsigned char *chunk = nullptr;
    bool bound = false;
};
struct SoundObj
{
    SDL_AudioStream *stream = nullptr;
    unsigned char *data = nullptr;
    int bytes = 0;
    bool bound = false;
};

SDL_AudioFormat formatOf(unsigned int sampleSize) { return sampleSize == 8 ? SDL_AUDIO_U8 : sampleSize == 32 ? SDL_AUDIO_F32 : SDL_AUDIO_S16; }

void SDLCALL streamPull(void *user, SDL_AudioStream *stream, int additional, int)
{
    StreamObj *s = static_cast<StreamObj *>(user);
    if (!s->callback)
        return;
    while (additional > 0)
    {
        s->callback(s->chunk, s->chunkFrames);
        const int bytes = static_cast<int>(s->chunkFrames * s->frameBytes);
        SDL_PutAudioStreamData(stream, s->chunk, bytes);
        additional -= bytes;
    }
}
} // namespace

// port 7609: the game's newest finished frame (its display flip count), for the frame cap at the game's rate
void ps2xSetNewestFrame7609(uint64_t (*fn)()) { g_newestFrame7609 = fn; }
// port 7658: whether PSP picture pacing is on (ps2_runtime.cpp's ps2xPspPacing7656)
void ps2xSetPacing7658(bool (*fn)()) { g_pacingPsp7658 = fn; }
// port 7660: the game thread's display flip count
void ps2xSetGameFlips7660(uint64_t (*fn)()) { g_gameFlips7660 = fn; }
// port 7662: whether the window draws in-between frames
void ps2xSetInterp7662(bool (*fn)()) { g_interp7662 = fn; }

// ---- the SDL3 extras (ps2x_app_sdl3.h) ----
void *app::sdlWindow() { return C.win; }
void *app::sdlGlContext() { return C.gl; }
void app::SetGraphicsDriver(const char *driver) // port 6622
{
    std::snprintf(g_gpuDriver, sizeof g_gpuDriver, "%s", driver ? driver : "");
}
const char *app::graphicsDriver() // port 6622
{
    if (C.vkNative) // port 8501 (only ever set in PS2X_GLGPU builds)
        return "vulkan";
    if (C.d3d9Native) // port 10513
        return "direct3d9";
#if defined(PS2X_GLGPU)
    if (C.gpu)
        return ps2x::glgpu::driverName();
#endif
    return "opengl";
}
void app::setEventHook(void (*hook)(const void *)) { C.eventHook = hook; }

const char *app::backendName() { return "SDL3 (own code)"; }

// ---- keys, mouse ----
bool app::IsKeyPressed(int key) { return key > 0 && key < kMaxKeys && C.keyPrev[key] == 0 && C.keyCur[key] == 1; }
bool app::IsKeyPressedRepeat(int key) { return key > 0 && key < kMaxKeys && C.keyRepeat[key] == 1; }
bool app::IsKeyDown(int key) { return key > 0 && key < kMaxKeys && C.keyCur[key] == 1; }
bool app::IsMouseButtonPressed(int button)
{
    return button >= 0 && button < kMaxMouseButtons && C.mouseCur[button] == 1 && C.mousePrev[button] == 0;
}
bool app::IsMouseButtonDown(int button) { return button >= 0 && button < kMaxMouseButtons && C.mouseCur[button] == 1; }
float app::GetMouseWheelMove() { return std::fabs(C.wheelX) > std::fabs(C.wheelY) ? C.wheelX : C.wheelY; }
gfx::Vector2 app::GetMousePosition() { return C.mousePos; }
bool app::IsCursorOnScreen() { return C.cursorOnScreen; }
void app::HideCursor()
{
    SDL_HideCursor();
    C.cursorHidden = true;
}
void app::ShowCursor()
{
    SDL_ShowCursor();
    C.cursorHidden = false;
}
void app::SetExitKey(int key) { C.exitKey = key; }

// ---- window ----
int app::GetScreenWidth() { return C.screenW; }
int app::GetScreenHeight() { return C.screenH; }
void app::SetConfigFlags(unsigned int flags) { C.flags |= flags; }
void app::SetTraceLogLevel(int logLevel) { C.logLevel = logLevel; }
void app::SetTargetFPS(int fps) { C.timeTarget = fps < 1 ? 0.0 : 1.0 / static_cast<double>(fps); }

void app::InitWindow(int width, int height, const char *title)
{
    C.screenW = width;
    C.screenH = height;
    std::snprintf(C.title, sizeof C.title, "%s", (title && title[0]) ? title : "");
    C.exitKey = KEY_ESCAPE;
    C.lastPadButton = GAMEPAD_BUTTON_UNKNOWN;
#ifdef _WIN32
    // port 7004: 12-05 ("button presses sticking when pausing or picking up", "the menu seemly getting stuck and
    // closing it by itself"). SDL3 on Windows reads Xbox pads through raw input by default, and raw input reaches SDL
    // only as window messages on the thread that started the pads: this window thread (SDL_Init below), in
    // PollInputEvents. 6503 reads the pads on the game thread, but the state it reads only moves when this thread pumps
    // its messages. The 12-05 log has this thread held up 95-225 ms around pickups and pauses ("[frame] window ...
    // worst"), so a button let go during one of those stays down for the game that long: a press runs on into the next
    // menu and closes it. With raw input off, Xbox pads go through XInput, which SDL_UpdateGamepads asks directly on the
    // game thread (no messages needed); PlayStation / Switch pads already use HIDAPI (read directly too).
    // PS2X_7004_OFF=1: SDL3's default (raw input).
    {
        const char *off7004 = std::getenv("PS2X_7004_OFF");
        if (!(off7004 && *off7004 == '1'))
        {
            SDL_SetHint(SDL_HINT_JOYSTICK_RAWINPUT, "0");
            std::fprintf(stderr, "[pad] port 7004: Xbox pads through XInput, read on the game thread (PS2X_7004_OFF=1: raw input)\n");
        }
    }
#endif
    // port 7607 (the raylib comparison, 12-06): with raylib's GLFW window only the window thread touched the pads and
    // the game read what it had seen. Since the SDL switch BOTH threads run SDL3's pad code: the game thread reads the
    // pads (6503, every 2 ms) and this thread's event pump updates every joystick again each frame, under the same SDL
    // joystick lock. When this pump goes through the devices (80-108 ms "events/pads" in the 7600 lines) the game
    // thread waits on that lock: the game held up, the sound running short. Now only the game thread updates the pads
    // (as it reads them anyway); this thread's pump no longer does. PS2X_7607_OFF=1: both, as before
    {
        const char *off7607 = std::getenv("PS2X_7607_OFF");
        if (!(off7607 && *off7607 == '1'))
        {
            SDL_SetHint(SDL_HINT_AUTO_UPDATE_JOYSTICKS, "0");
            std::fprintf(stderr, "[pad] port 7607: the pads updated by the game thread only, not by the window's event pump (PS2X_7607_OFF=1: both)\n");
        }
    }
    // port 11200 (12-20): SDL3 3.4 reads the new Steam Controller itself (USB, its wireless dongle, Bluetooth),
    // with Steam closed or not installed. PS2X_11200_OFF=1: SDL3 leaves Valve's Steam Controllers alone (Steam Input
    // only, as with 3.2.26)
    {
        const char *off11200 = std::getenv("PS2X_11200_OFF");
        if (off11200 && *off11200 == '1')
        {
            SDL_SetHint(SDL_HINT_JOYSTICK_HIDAPI_STEAM, "0");
            std::fprintf(stderr, "[pad] port 11200 off: Steam Controllers only through Steam Input (SDL3 %d.%d.%d)\n",
                         SDL_MAJOR_VERSION, SDL_MINOR_VERSION, SDL_MICRO_VERSION);
        }
        else
            std::fprintf(stderr, "[pad] port 11200: SDL3 %d.%d.%d%s (PS2X_11200_OFF=1: off)\n", SDL_MAJOR_VERSION,
                         SDL_MINOR_VERSION, SDL_MICRO_VERSION,
                         SDL_VERSION_ATLEAST(3, 4, 0) ? ": the new Steam Controller read directly, no Steam needed"
                                                      : ": too old for the new Steam Controller without Steam");
    }
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS | SDL_INIT_GAMEPAD))
    {
        logf(LOG_WARNING, "SDL: Failed to initialize SDL (%s)", SDL_GetError());
        return;
    }
    SDL_WindowFlags wf = SDL_WINDOW_OPENGL | SDL_WINDOW_INPUT_FOCUS | SDL_WINDOW_MOUSE_FOCUS | SDL_WINDOW_MOUSE_CAPTURE;
    if (C.flags & FLAG_FULLSCREEN_MODE)
        wf |= SDL_WINDOW_FULLSCREEN;
    if (C.flags & FLAG_WINDOW_UNDECORATED)
        wf |= SDL_WINDOW_BORDERLESS;
    if (C.flags & FLAG_WINDOW_RESIZABLE)
        wf |= SDL_WINDOW_RESIZABLE;
    if (C.flags & FLAG_WINDOW_MINIMIZED)
        wf |= SDL_WINDOW_MINIMIZED;
    if (C.flags & FLAG_WINDOW_MAXIMIZED)
        wf |= SDL_WINDOW_MAXIMIZED;
    if (C.flags & FLAG_WINDOW_UNFOCUSED)
        wf &= ~(SDL_WINDOW_INPUT_FOCUS | SDL_WINDOW_MOUSE_FOCUS);
    if (C.flags & FLAG_WINDOW_TOPMOST)
        wf |= SDL_WINDOW_ALWAYS_ON_TOP;
    if (C.flags & FLAG_WINDOW_MOUSE_PASSTHROUGH)
        wf &= ~SDL_WINDOW_MOUSE_CAPTURE;
    if (C.flags & FLAG_WINDOW_HIGHDPI)
        wf |= SDL_WINDOW_HIGH_PIXEL_DENSITY;
#if defined(PS2X_GLGPU)
    // port 8501: RENDERER VULKAN with vulkan_native=1 (test switch for now): the drawing layer on Vulkan itself, no
    // OpenGL and no SDL_GPU. If Vulkan can't start: the SDL_GPU way below (and OpenGL after that), as before
    if (std::strcmp(g_gpuDriver, "vulkan") == 0 && ps2x::gfxvk::wanted())
    {
        C.win = SDL_CreateWindow(C.title, width, height, (wf & ~SDL_WINDOW_OPENGL) | SDL_WINDOW_VULKAN);
        if (C.win && ps2x::gfxvk::start(C.win, (C.flags & FLAG_VSYNC_HINT) != 0))
        {
            C.vkNative = true;
            C.winId = SDL_GetWindowID(C.win);
            // port 14900: the native Vulkan window never got the imported icon (only DIRECTX 9, SDL_GPU and OpenGL
            // windows called 7404), so Vulkan players saw no icon even after Import Icons
            if (!off14900())
                applyImportedIcon7404(C.win);
            C.ready = true;
            // (port 10514: the drawing layer through the shared base's OpenGL front end, as on DIRECTX 9 / OPENGL)
            if (!ps2x::gfxogl::init(ps2x::gfxvk::layerOnBase10514() ? pxrGlProc : nullptr, width, height))
            {
                std::fprintf(stderr, "[window] port 8501: the drawing layer could not start on Vulkan\n");
                C.ready = false;
                return;
            }
        }
        else
        {
            std::fprintf(stderr, "[window] port 8501: Vulkan (native) couldn't start: the SDL_GPU way is used\n");
            ps2x::gfxvk::stop();
            if (C.win)
                SDL_DestroyWindow(C.win);
            C.win = nullptr;
        }
    }
#if !defined(PS2X_LAUNCHER_9624) // (the launcher's ImGui draws with OpenGL itself)
    // port 10513 (12-18: every renderer under the shared base): RENDERER DIRECTX 9 as the base's own backend on
    // Direct3D 9Ex: no OpenGL and no SDL_GPU; the drawing layer, librw and the universal calls go through the base's
    // OpenGL front end onto it, as OPENGL (10510) and native VULKAN do. If it can't start (or PS2X_10513_OFF=1):
    // DIRECTX 9 on SDL_GPU below, as before
    if (std::strcmp(g_gpuDriver, "direct3d9") == 0 && !C.vkNative && pxrD3d9Wanted10513())
    {
        C.win = SDL_CreateWindow(C.title, width, height, wf & ~SDL_WINDOW_OPENGL);
        void *hwnd10513 = C.win ? SDL_GetPointerProperty(SDL_GetWindowProperties(C.win), "SDL.window.win32.hwnd", nullptr) : nullptr;
        int pw10513 = width, ph10513 = height;
        if (C.win)
            SDL_GetWindowSizeInPixels(C.win, &pw10513, &ph10513);
        if (hwnd10513 && pxrD3d9Start10513(hwnd10513, pw10513, ph10513, (C.flags & FLAG_VSYNC_HINT) != 0))
        {
            C.d3d9Native = true;
            C.winId = SDL_GetWindowID(C.win);
            applyImportedIcon7404(C.win); // port 7404
            C.ready = true;
            if (!ps2x::gfxogl::init(pxrGlProc, width, height))
            {
                std::fprintf(stderr, "[window] port 10513: the drawing layer could not start on DIRECTX 9 (shared base)\n");
                C.ready = false;
                return;
            }
        }
        else
        {
            std::fprintf(stderr, "[window] port 10513: DIRECTX 9 (shared base) couldn't start: DIRECTX 9 on SDL_GPU is used\n");
            if (C.win)
                SDL_DestroyWindow(C.win);
            C.win = nullptr;
        }
    }
#endif
    // port 6622: RENDERER VULKAN / DIRECTX 12: a window without OpenGL, drawn through SDL_GPU (ps2x_glgpu.h); the drawing
    // layer's OpenGL calls are answered there. If the device or the window's swapchain can't be made: OpenGL, as before
    if (g_gpuDriver[0] && !C.vkNative && !C.d3d9Native) // (port 8501: not when Vulkan itself started above; 10513: nor DIRECTX 9)
    {
        C.win = SDL_CreateWindow(C.title, width, height, wf & ~SDL_WINDOW_OPENGL);
        if (C.win && ps2x::glgpu::start(C.win, g_gpuDriver, (C.flags & FLAG_VSYNC_HINT) != 0))
            C.gpu = true;
        else
        {
            std::fprintf(stderr, "[window] port 6622: %s couldn't start (%s): OPENGL used\n", g_gpuDriver, SDL_GetError());
            if (C.win)
                SDL_DestroyWindow(C.win);
            C.win = nullptr;
            g_gpuDriver[0] = 0;
        }
    }
    if (C.vkNative || C.d3d9Native) // port 8501 / 10513 (started above)
        ;
    else if (C.gpu)
    {
        C.winId = SDL_GetWindowID(C.win);
        applyImportedIcon7404(C.win); // port 7404
        C.ready = true;
        void *(*getProc10511)(const char *) = ps2x::glgpu::getProc;
#if !defined(PS2X_LAUNCHER_9624)
        if (pxrGpuBase10511(getProc10511)) // port 10511 (test switch PS2X_10511_ON=1): through the shared base too
            getProc10511 = pxrGlProc;
#endif
        if (!ps2x::gfxogl::init(getProc10511, width, height))
        {
            std::fprintf(stderr, "[window] port 6622: the drawing layer could not start on %s\n", ps2x::glgpu::driverName());
            C.ready = false;
            return;
        }
    }
    else
#endif
    {
        // port 13900: the newest OpenGL first (4.6 core), then older ones, each tried on the same window below; the
        // launcher (ImGui's OpenGL 3 code) stays on 3.3
        int versions13900[8][2] = {{3, 3}};
        int nVersions13900 = 1;
#if !defined(PS2X_LAUNCHER_9624)
        nVersions13900 = ps2xGl13900Versions(versions13900, 8);
#endif
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, versions13900[0][0]);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, versions13900[0][1]);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
        if (C.flags & FLAG_MSAA_4X_HINT)
        {
            SDL_GL_SetAttribute(SDL_GL_MULTISAMPLEBUFFERS, 1);
            SDL_GL_SetAttribute(SDL_GL_MULTISAMPLESAMPLES, 4);
        }
        C.win = SDL_CreateWindow(C.title, width, height, wf);
        if (!C.win && (C.flags & FLAG_MSAA_4X_HINT)) // (no 4x multisampled screen format: try again without it)
        {
            logf(LOG_WARNING, "DISPLAY: no 4x MSAA screen format (%s): window made without it", SDL_GetError());
            SDL_GL_SetAttribute(SDL_GL_MULTISAMPLEBUFFERS, 0);
            SDL_GL_SetAttribute(SDL_GL_MULTISAMPLESAMPLES, 0);
            C.win = SDL_CreateWindow(C.title, width, height, wf);
        }
        C.gl = nullptr;
        int got13900 = -1;
        for (int v = 0; C.win && !C.gl && v < nVersions13900; ++v) // port 13900: newest first
        {
            SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, versions13900[v][0]);
            SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, versions13900[v][1]);
            SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
            C.gl = SDL_GL_CreateContext(C.win);
            if (C.gl)
                got13900 = v;
            else if (v + 1 < nVersions13900)
                std::fprintf(stderr, "[window] port 13900: no OpenGL %d.%d core context here (%s): trying %d.%d\n", versions13900[v][0],
                             versions13900[v][1], SDL_GetError(), versions13900[v + 1][0], versions13900[v + 1][1]);
        }
        if (!C.win || !C.gl)
        {
            logf(LOG_WARNING, "PLATFORM: Failed to initialize graphics device (%s)", SDL_GetError());
            std::fprintf(stderr, "[window] port 6612: the window or its OpenGL context (3.3 or newer) could not be made: %s\n", SDL_GetError());
            return;
        }
#if !defined(PS2X_LAUNCHER_9624)
        { // port 13900: which one it is (the driver's own words beside it)
            ps2xGl13900Got(versions13900[got13900][0], versions13900[got13900][1]);
#if defined(_WIN32) && !defined(_WIN64)
            typedef const unsigned char *(__stdcall * GetString13900)(unsigned int);
#else
            typedef const unsigned char *(*GetString13900)(unsigned int);
#endif
            GetString13900 gs = reinterpret_cast<GetString13900>(SDL_GL_GetProcAddress("glGetString"));
            const unsigned char *ver = gs ? gs(0x1F02 /* GL_VERSION */) : nullptr;
            std::fprintf(stderr, "[window] port 13900: OpenGL %d.%d core context made (newest asked first); the driver says \"%s\"\n",
                         versions13900[got13900][0], versions13900[got13900][1], ver ? reinterpret_cast<const char *>(ver) : "?");
        }
#else
        (void)got13900;
#endif
        C.winId = SDL_GetWindowID(C.win);
        applyImportedIcon7404(C.win); // port 7404
        C.ready = true;
        SDL_GL_SetSwapInterval((C.flags & FLAG_VSYNC_HINT) ? 1 : 0);
        // port 10510: the game's OpenGL through the shared renderer base (its OpenGL backend on this context), as native
        // VULKAN goes onto Vulkan; PS2X_10510_OFF=1 (or the base can't start): straight to the driver as before
        void *(*getProc10510)(const char *) = reinterpret_cast<void *(*)(const char *)>(SDL_GL_GetProcAddress);
#if !defined(PS2X_LAUNCHER_9624) // (the launcher's ImGui draws with OpenGL itself: the launcher stays on the driver)
        if (pxrGlBase10510(getProc10510))
            getProc10510 = pxrGlProc;
#endif
        // (InitWindow: rlglInit + SetupViewport at the asked size, then the built-in font and the shapes texture)
        if (!ps2x::gfxogl::init(getProc10510, width, height))
        {
            std::fprintf(stderr, "[window] port 6612: the drawing layer could not start on this OpenGL context\n");
            C.ready = false;
            return;
        }
    }
    ps2x::gfxogl::setFrameHooks(beginFrame, endFrame);
    {
        int n = 0;
        SDL_JoystickID *pads = SDL_GetGamepads(&n);
        for (int k = 0; pads && k < n; ++k)
            padOpen(pads[k]);
        SDL_free(pads);
    }
    SDL_SetHint(SDL_HINT_TOUCH_MOUSE_EVENTS, "0");
    C.timePrevious = GetTime();
    g_rng.seed(static_cast<unsigned int>(std::time(nullptr)));
    logf(LOG_INFO, "DISPLAY: Device initialized successfully (SDL3, port 6612)");
}

bool app::WindowShouldClose() { return C.ready ? C.shouldClose : true; }
void app::CloseWindow()
{
    ps2x::gfxogl::shutdown();
#if defined(PS2X_GLGPU)
    if (C.vkNative) // port 8501
        ps2x::gfxvk::stop();
    C.vkNative = false;
    if (C.gpu)
        ps2x::glgpu::stop();
    C.gpu = false;
#endif
    if (C.d3d9Native) // port 10513
        pxrD3d9Stop10513();
    C.d3d9Native = false;
    for (int i = 0; i < kMaxPads; ++i)
        if (C.pad[i])
        {
            SDL_CloseGamepad(C.pad[i]);
            C.pad[i] = nullptr;
            C.padReady[i] = false;
        }
    if (C.gl)
        SDL_GL_DestroyContext(C.gl);
    if (C.win)
        SDL_DestroyWindow(C.win);
    C.gl = nullptr;
    C.win = nullptr;
    SDL_Quit();
    C.ready = false;
}
bool app::IsWindowReady() { return C.ready; }
bool app::IsWindowFocused() { return (C.flags & FLAG_WINDOW_UNFOCUSED) == 0; }
bool app::IsWindowMinimized() { return (C.flags & FLAG_WINDOW_MINIMIZED) != 0; }
bool app::IsWindowState(unsigned int flag)
{
    // port 6615: maximized as the window really is (Windows can open it so, e.g. from the shortcut's or the starting
    // program's "maximized", with no event to say so)
    if ((flag & FLAG_WINDOW_MAXIMIZED) && C.win && (SDL_GetWindowFlags(C.win) & SDL_WINDOW_MAXIMIZED))
        return true;
    return (C.flags & flag) != 0;
}

void app::SetWindowState(unsigned int flags)
{
    C.flags |= flags;
    if (flags & FLAG_VSYNC_HINT)
        setSwapInterval(1);
    if (flags & FLAG_FULLSCREEN_MODE)
    {
        const int m = windowMonitor();
        if (m >= 0 && m < monitorCount())
            SDL_SetWindowFullscreen(C.win, true);
    }
    if (flags & FLAG_WINDOW_RESIZABLE)
        SDL_SetWindowResizable(C.win, true);
    if (flags & FLAG_WINDOW_UNDECORATED)
        SDL_SetWindowBordered(C.win, false);
    if (flags & FLAG_WINDOW_HIDDEN)
        SDL_HideWindow(C.win);
    if (flags & FLAG_WINDOW_MINIMIZED)
        SDL_MinimizeWindow(C.win);
    if (flags & FLAG_WINDOW_MAXIMIZED)
        SDL_MaximizeWindow(C.win);
    if (flags & FLAG_WINDOW_TOPMOST)
    {
        // port 6616b: on top for real (it passed false, as raylib's SDL backend does, so 6616's borderless window
        // never went in front of the taskbar); ClearWindowState still passes false
        SDL_SetWindowAlwaysOnTop(C.win, true);
        SDL_RaiseWindow(C.win);
    }
    if (flags & FLAG_BORDERLESS_WINDOWED_MODE)
    {
        const int m = windowMonitor();
        if (m >= 0 && m < monitorCount())
            SDL_SetWindowFullscreen(C.win, true);
    }
    if (flags & FLAG_MSAA_4X_HINT)
    {
        SDL_GL_SetAttribute(SDL_GL_MULTISAMPLEBUFFERS, 1);
        SDL_GL_SetAttribute(SDL_GL_MULTISAMPLESAMPLES, 4);
    }
}
void app::ClearWindowState(unsigned int flags)
{
    C.flags &= ~flags;
    if (flags & FLAG_VSYNC_HINT)
        setSwapInterval(0);
    if (flags & FLAG_FULLSCREEN_MODE)
        SDL_SetWindowFullscreen(C.win, false);
    if (flags & FLAG_WINDOW_RESIZABLE)
        SDL_SetWindowResizable(C.win, false);
    if (flags & FLAG_WINDOW_UNDECORATED)
        SDL_SetWindowBordered(C.win, true);
    if (flags & FLAG_WINDOW_HIDDEN)
        SDL_ShowWindow(C.win);
    if (flags & (FLAG_WINDOW_MINIMIZED | FLAG_WINDOW_MAXIMIZED))
        SDL_RestoreWindow(C.win);
    if (flags & FLAG_WINDOW_TOPMOST)
        SDL_SetWindowAlwaysOnTop(C.win, false);
    if (flags & FLAG_BORDERLESS_WINDOWED_MODE)
        SDL_SetWindowFullscreen(C.win, false);
    if (flags & FLAG_MSAA_4X_HINT)
    {
        SDL_GL_SetAttribute(SDL_GL_MULTISAMPLEBUFFERS, 0);
        SDL_GL_SetAttribute(SDL_GL_MULTISAMPLESAMPLES, 0);
    }
}
void app::SetWindowSize(int width, int height)
{
    SDL_SetWindowSize(C.win, width, height);
    C.screenW = width;
    C.screenH = height;
}
void app::SetWindowPosition(int x, int y) { SDL_SetWindowPosition(C.win, x, y); }
void app::MinimizeWindow()
{
    SDL_MinimizeWindow(C.win);
    C.flags |= FLAG_WINDOW_MINIMIZED;
}
void app::ToggleFullscreen() // (EXCLUSIVE: the screen mode is set first, ps2x::glw::fullscreenMode, port 6602)
{
    const int m = windowMonitor();
    if (m < 0 || m >= monitorCount())
    {
        logf(LOG_WARNING, "SDL: Failed to find selected monitor");
        return;
    }
    if (C.flags & FLAG_FULLSCREEN_MODE)
    {
        SDL_SetWindowFullscreen(C.win, false);
        C.flags &= ~FLAG_FULLSCREEN_MODE;
    }
    else
    {
        SDL_SetWindowFullscreen(C.win, true);
        C.flags |= FLAG_FULLSCREEN_MODE;
    }
}
void app::ToggleBorderlessWindowed() // (BORDERLESS: SDL's full screen at the desktop's own mode)
{
    const int m = windowMonitor();
    if (m < 0 || m >= monitorCount())
    {
        logf(LOG_WARNING, "SDL: Failed to find selected monitor");
        return;
    }
    if (C.flags & FLAG_BORDERLESS_WINDOWED_MODE)
    {
        SDL_SetWindowFullscreen(C.win, false);
        C.flags &= ~FLAG_BORDERLESS_WINDOWED_MODE;
    }
    else
    {
        SDL_SetWindowFullscreen(C.win, true);
        C.flags |= FLAG_BORDERLESS_WINDOWED_MODE;
    }
}
int app::GetCurrentMonitor() { return C.win ? windowMonitor() : 0; }
gfx::Vector2 app::GetMonitorPosition(int monitor)
{
    if (monitor >= 0 && monitor < monitorCount())
    {
        SDL_Rect r{};
        if (SDL_GetDisplayUsableBounds(displayId(monitor), &r))
            return gfx::Vector2{static_cast<float>(r.x), static_cast<float>(r.y)};
    }
    return gfx::Vector2{0.0f, 0.0f};
}
int app::GetMonitorWidth(int monitor)
{
    if (monitor >= 0 && monitor < monitorCount())
        if (const SDL_DisplayMode *m = SDL_GetCurrentDisplayMode(displayId(monitor)))
            return m->w;
    return 0;
}
int app::GetMonitorHeight(int monitor)
{
    if (monitor >= 0 && monitor < monitorCount())
        if (const SDL_DisplayMode *m = SDL_GetCurrentDisplayMode(displayId(monitor)))
            return m->h;
    return 0;
}

void app::PollInputEvents()
{
    C.keyQueueCount = 0;
    C.wheelX = C.wheelY = 0.0f;
    C.mousePrevPos = C.mousePos;
    for (int i = 0; i < kMaxKeys; ++i)
    {
        C.keyPrev[i] = C.keyCur[i];
        C.keyRepeat[i] = 0;
    }
    for (int i = 0; i < kMaxMouseButtons; ++i)
        C.mousePrev[i] = C.mouseCur[i];
    std::memcpy(C.padPrev, C.padCur, sizeof C.padPrev);
    SDL_Event e;
    while (SDL_PollEvent(&e))
    {
        if (C.eventHook)
            C.eventHook(&e);
        if (e.type >= SDL_EVENT_WINDOW_FIRST && e.type <= SDL_EVENT_WINDOW_LAST && e.window.windowID != C.winId)
            continue; // (the GS's / librw's hidden helper windows: not the game window)
        switch (e.type)
        {
        case SDL_EVENT_QUIT:
        case SDL_EVENT_WINDOW_CLOSE_REQUESTED: C.shouldClose = true; break;
        case SDL_EVENT_WINDOW_RESIZED:
        case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED: windowResized(); break;
        case SDL_EVENT_WINDOW_MOUSE_ENTER: C.cursorOnScreen = true; break;
        case SDL_EVENT_WINDOW_MOUSE_LEAVE: C.cursorOnScreen = false; break;
        case SDL_EVENT_WINDOW_FOCUS_GAINED: C.flags &= ~FLAG_WINDOW_UNFOCUSED; break;
        case SDL_EVENT_WINDOW_FOCUS_LOST: C.flags |= FLAG_WINDOW_UNFOCUSED; break;
        case SDL_EVENT_WINDOW_MINIMIZED: C.flags |= FLAG_WINDOW_MINIMIZED; break;
        case SDL_EVENT_WINDOW_MAXIMIZED:
            C.flags |= FLAG_WINDOW_MAXIMIZED;
            C.flags &= ~FLAG_WINDOW_MINIMIZED;
            break;
        case SDL_EVENT_WINDOW_RESTORED: C.flags &= ~(FLAG_WINDOW_MINIMIZED | FLAG_WINDOW_MAXIMIZED); break;
        case SDL_EVENT_KEY_DOWN:
        {
            const int key = keyOf(e.key.scancode);
            if (key != KEY_NULL)
            {
                if (C.keyCur[key] == 0 && C.keyQueueCount < kKeyQueue)
                    C.keyQueue[C.keyQueueCount++] = key;
                C.keyCur[key] = 1;
            }
            if (e.key.repeat)
                C.keyRepeat[key] = 1;
            if (C.keyCur[C.exitKey])
                C.shouldClose = true;
            break;
        }
        case SDL_EVENT_KEY_UP:
        {
            const int key = keyOf(e.key.scancode);
            if (key != KEY_NULL)
                C.keyCur[key] = 0;
            break;
        }
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
        case SDL_EVENT_MOUSE_BUTTON_UP:
        {
            int b = e.button.button - 1;
            if (b == 2)
                b = 1;
            else if (b == 1)
                b = 2;
            if (b >= 0 && b < kMaxMouseButtons)
                C.mouseCur[b] = e.type == SDL_EVENT_MOUSE_BUTTON_DOWN ? 1 : 0;
            break;
        }
        case SDL_EVENT_MOUSE_WHEEL:
            C.wheelX = e.wheel.x;
            C.wheelY = e.wheel.y;
            break;
        case SDL_EVENT_MOUSE_MOTION:
            C.mousePos.x = e.motion.x;
            C.mousePos.y = e.motion.y;
            break;
        case SDL_EVENT_JOYSTICK_ADDED: padOpen(e.jdevice.which); break;
        case SDL_EVENT_JOYSTICK_REMOVED: padClose(e.jdevice.which); break;
        case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
        case SDL_EVENT_GAMEPAD_BUTTON_UP:
        {
            const int button = padButton(e.gbutton.button), slot = padSlot(e.gbutton.which);
            if (button >= 0 && slot >= 0)
            {
                const bool down = e.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN;
                C.padCur[slot][button] = down ? 1 : 0;
                if (down)
                    C.lastPadButton = button;
                else if (C.lastPadButton == button)
                    C.lastPadButton = 0;
            }
            break;
        }
        case SDL_EVENT_GAMEPAD_AXIS_MOTION:
        {
            int axis = -1;
            switch (e.gaxis.axis)
            {
            case SDL_GAMEPAD_AXIS_LEFTX: axis = GAMEPAD_AXIS_LEFT_X; break;
            case SDL_GAMEPAD_AXIS_LEFTY: axis = GAMEPAD_AXIS_LEFT_Y; break;
            case SDL_GAMEPAD_AXIS_RIGHTX: axis = GAMEPAD_AXIS_RIGHT_X; break;
            case SDL_GAMEPAD_AXIS_RIGHTY: axis = GAMEPAD_AXIS_RIGHT_Y; break;
            case SDL_GAMEPAD_AXIS_LEFT_TRIGGER: axis = GAMEPAD_AXIS_LEFT_TRIGGER; break;
            case SDL_GAMEPAD_AXIS_RIGHT_TRIGGER: axis = GAMEPAD_AXIS_RIGHT_TRIGGER; break;
            default: break;
            }
            const int slot = padSlot(e.gaxis.which);
            if (axis >= 0 && slot >= 0)
            {
                const float value = static_cast<float>(e.gaxis.value) / 32767.0f;
                C.padAxis[slot][axis] = value;
                if (axis == GAMEPAD_AXIS_LEFT_TRIGGER || axis == GAMEPAD_AXIS_RIGHT_TRIGGER)
                {
                    const int button = axis == GAMEPAD_AXIS_LEFT_TRIGGER ? GAMEPAD_BUTTON_LEFT_TRIGGER_2 : GAMEPAD_BUTTON_RIGHT_TRIGGER_2;
                    const int pressed = value > 0.1f;
                    C.padCur[slot][button] = static_cast<unsigned char>(pressed);
                    if (pressed)
                        C.lastPadButton = button;
                    else if (C.lastPadButton == button)
                        C.lastPadButton = 0;
                }
            }
            break;
        }
        default: break;
        }
    }
}

// ---- controllers ----
bool app::IsGamepadAvailable(int gamepad) { return gamepad >= 0 && gamepad < kMaxPads && C.padReady[gamepad]; }
const char *app::GetGamepadName(int gamepad) { return (gamepad >= 0 && gamepad < kMaxPads) ? C.padName[gamepad] : ""; }
bool app::IsGamepadButtonDown(int gamepad, int button)
{
    return gamepad >= 0 && gamepad < kMaxPads && C.padReady[gamepad] && button >= 0 && button < kMaxPadButtons && C.padCur[gamepad][button] == 1;
}
bool app::IsGamepadButtonPressed(int gamepad, int button)
{
    return gamepad >= 0 && gamepad < kMaxPads && C.padReady[gamepad] && button >= 0 && button < kMaxPadButtons &&
           C.padPrev[gamepad][button] == 0 && C.padCur[gamepad][button] == 1;
}
int app::GetKeyPressed() // (raylib: the oldest key pressed this frame, taken off the queue; 0 when none)
{
    if (C.keyQueueCount <= 0)
        return 0;
    const int key = C.keyQueue[0];
    for (int i = 0; i < C.keyQueueCount - 1; ++i)
        C.keyQueue[i] = C.keyQueue[i + 1];
    C.keyQueue[--C.keyQueueCount] = 0;
    return key;
}
gfx::Vector2 app::GetWindowScaleDPI() // (raylib's SDL3 backend: the window's display scale, both ways)
{
    const float scale = C.win ? SDL_GetWindowDisplayScale(C.win) : 1.0f;
    return {scale > 0.0f ? scale : 1.0f, scale > 0.0f ? scale : 1.0f};
}
void app::SetWindowMinSize(int width, int height)
{
    if (C.win)
        SDL_SetWindowMinimumSize(C.win, width, height);
}
float app::GetGamepadAxisMovement(int gamepad, int axis)
{
    float value = (axis == GAMEPAD_AXIS_LEFT_TRIGGER || axis == GAMEPAD_AXIS_RIGHT_TRIGGER) ? -1.0f : 0.0f;
    if (gamepad >= 0 && gamepad < kMaxPads && C.padReady[gamepad] && axis >= 0 && axis < kMaxPadAxes)
    {
        const float movement = value < 0.0f ? C.padAxis[gamepad][axis] : std::fabs(C.padAxis[gamepad][axis]);
        if (movement > value)
            value = C.padAxis[gamepad][axis];
    }
    return value;
}

// ---- time, memory, files, misc ----
double app::GetTime() { return static_cast<double>(static_cast<unsigned int>(SDL_GetTicks())) / 1000; }
void *app::MemAlloc(unsigned int size) { return std::calloc(size, 1); }
void app::MemFree(void *ptr) { std::free(ptr); }
const char *app::GetApplicationDirectory()
{
    static char appDir[4096];
    std::memset(appDir, 0, sizeof appDir);
#if defined(_WIN32)
    const unsigned long len = GetModuleFileNameA(nullptr, appDir, 260);
    if (len > 0)
    {
        for (long i = static_cast<long>(len); i >= 0; --i)
            if (appDir[i] == '\\')
            {
                appDir[i + 1] = '\0';
                break;
            }
    }
    else
    {
        appDir[0] = '.';
        appDir[1] = '\\';
    }
#elif defined(__linux__)
    const ssize_t len = readlink("/proc/self/exe", appDir, sizeof appDir - 1);
    if (len > 0)
    {
        for (ssize_t i = len; i >= 0; --i)
            if (appDir[i] == '/')
            {
                appDir[i + 1] = '\0';
                break;
            }
    }
    else
    {
        appDir[0] = '.';
        appDir[1] = '/';
    }
#else
    if (const char *base = SDL_GetBasePath())
        std::snprintf(appDir, sizeof appDir, "%s", base);
#endif
    return appDir;
}
int app::GetRandomValue(int min, int max)
{
    if (min > max)
    {
        const int t = max;
        max = min;
        min = t;
    }
    std::uniform_int_distribution<int> d(min, max);
    return d(g_rng);
}
unsigned char *app::CompressData(const unsigned char *data, int dataSize, int *compDataSize) // (raw DEFLATE, level 8)
{
    sdefl *s = static_cast<sdefl *>(std::calloc(1, sizeof(sdefl)));
    const int bounds = sdefl_bound(dataSize);
    unsigned char *out = static_cast<unsigned char *>(std::calloc(static_cast<size_t>(bounds), 1));
    *compDataSize = sdeflate(s, out, data, dataSize, 8);
    std::free(s);
    return out;
}
unsigned char *app::DecompressData(const unsigned char *compData, int compDataSize, int *dataSize) // (raw DEFLATE, up to 64 MB)
{
    const int cap = 64 * 1024 * 1024;
    unsigned char *data = static_cast<unsigned char *>(std::calloc(static_cast<size_t>(cap), 1));
    const int length = sinflate(data, cap, compData, compDataSize);
    if (unsigned char *t = static_cast<unsigned char *>(std::realloc(data, static_cast<size_t>(length > 0 ? length : 1))))
        data = t;
    *dataSize = length;
    return data;
}
void app::SetClipboardText(const char *text) { SDL_SetClipboardText(text); }

// ---- sound device (only when SDL3's own game sound, port 5200, didn't start) ----
bool app::IsAudioDeviceReady() { return g_audioDevice != 0; }
void app::InitAudioDevice()
{
    if (g_audioDevice)
        return;
    if (!SDL_InitSubSystem(SDL_INIT_AUDIO))
    {
        logf(LOG_WARNING, "AUDIO: Failed to initialize SDL3 audio (%s)", SDL_GetError());
        return;
    }
    SDL_AudioSpec spec{SDL_AUDIO_F32, 2, 48000};
    g_audioDevice = SDL_OpenAudioDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec);
    if (!g_audioDevice)
    {
        logf(LOG_WARNING, "AUDIO: Failed to open the sound device (%s)", SDL_GetError());
        SDL_QuitSubSystem(SDL_INIT_AUDIO);
        return;
    }
    logf(LOG_INFO, "AUDIO: Device initialized successfully (SDL3 %s)", SDL_GetCurrentAudioDriver());
}
void app::CloseAudioDevice()
{
    if (!g_audioDevice)
        return;
    SDL_CloseAudioDevice(g_audioDevice);
    g_audioDevice = 0;
    SDL_QuitSubSystem(SDL_INIT_AUDIO);
}
void app::SetAudioStreamBufferSizeDefault(int size) { g_streamBufferFrames = size > 0 ? static_cast<unsigned int>(size) : 0; }
app::AudioStream app::LoadAudioStream(unsigned int sampleRate, unsigned int sampleSize, unsigned int channels)
{
    AudioStream out{nullptr, nullptr, sampleRate, sampleSize, channels};
    if (!g_audioDevice)
        return out;
    const SDL_AudioSpec src{formatOf(sampleSize), static_cast<int>(channels), static_cast<int>(sampleRate)};
    StreamObj *s = new StreamObj();
    s->stream = SDL_CreateAudioStream(&src, nullptr);
    s->frameBytes = (sampleSize / 8) * channels;
    s->chunkFrames = g_streamBufferFrames ? g_streamBufferFrames : 1024;
    s->chunk = static_cast<unsigned char *>(std::calloc(s->chunkFrames, s->frameBytes));
    out.buffer = s;
    return out;
}
void app::SetAudioStreamCallback(AudioStream stream, AudioCallback callback)
{
    if (StreamObj *s = static_cast<StreamObj *>(stream.buffer))
    {
        s->callback = callback;
        SDL_SetAudioStreamGetCallback(s->stream, streamPull, s);
    }
}
void app::PlayAudioStream(AudioStream stream)
{
    StreamObj *s = static_cast<StreamObj *>(stream.buffer);
    if (s && !s->bound && SDL_BindAudioStream(g_audioDevice, s->stream))
        s->bound = true;
}
void app::StopAudioStream(AudioStream stream)
{
    StreamObj *s = static_cast<StreamObj *>(stream.buffer);
    if (s && s->bound)
    {
        SDL_UnbindAudioStream(s->stream);
        SDL_ClearAudioStream(s->stream);
        s->bound = false;
    }
}
void app::UnloadAudioStream(AudioStream stream)
{
    StreamObj *s = static_cast<StreamObj *>(stream.buffer);
    if (!s)
        return;
    StopAudioStream(stream);
    SDL_DestroyAudioStream(s->stream);
    std::free(s->chunk);
    delete s;
}
app::Wave app::LoadWaveFromMemory(const char *fileType, const unsigned char *fileData, int dataSize) // (.wav, as 16-bit)
{
    Wave wave{0, 0, 0, 0, nullptr};
    if (!fileType || !fileData || dataSize <= 0 || (std::strcmp(fileType, ".wav") != 0 && std::strcmp(fileType, ".WAV") != 0))
        return wave;
    SDL_AudioSpec spec{};
    Uint8 *buf = nullptr;
    Uint32 len = 0;
    if (!SDL_LoadWAV_IO(SDL_IOFromConstMem(fileData, static_cast<size_t>(dataSize)), true, &spec, &buf, &len))
        return wave;
    const SDL_AudioSpec dst{SDL_AUDIO_S16, spec.channels, spec.freq};
    Uint8 *out = nullptr;
    int outLen = 0;
    const bool ok = SDL_ConvertAudioSamples(&spec, buf, static_cast<int>(len), &dst, &out, &outLen);
    SDL_free(buf);
    if (!ok)
        return wave;
    wave.channels = static_cast<unsigned int>(spec.channels);
    wave.sampleRate = static_cast<unsigned int>(spec.freq);
    wave.sampleSize = 16;
    wave.frameCount = static_cast<unsigned int>(outLen) / (2u * wave.channels);
    wave.data = out;
    return wave;
}
void app::UnloadWave(Wave wave) { SDL_free(wave.data); }
app::Sound app::LoadSoundFromWave(Wave wave)
{
    Sound snd{};
    if (!g_audioDevice || !wave.data || wave.frameCount == 0)
        return snd;
    const SDL_AudioSpec src{formatOf(wave.sampleSize), static_cast<int>(wave.channels), static_cast<int>(wave.sampleRate)};
    SoundObj *s = new SoundObj();
    s->stream = SDL_CreateAudioStream(&src, nullptr);
    s->bytes = static_cast<int>(wave.frameCount * wave.channels * (wave.sampleSize / 8));
    s->data = static_cast<unsigned char *>(std::malloc(static_cast<size_t>(s->bytes)));
    std::memcpy(s->data, wave.data, static_cast<size_t>(s->bytes));
    snd.stream = AudioStream{s, nullptr, wave.sampleRate, wave.sampleSize, wave.channels};
    snd.frameCount = wave.frameCount;
    return snd;
}
void app::UnloadSound(Sound sound)
{
    SoundObj *s = static_cast<SoundObj *>(sound.stream.buffer);
    if (!s)
        return;
    if (s->bound)
        SDL_UnbindAudioStream(s->stream);
    SDL_DestroyAudioStream(s->stream);
    std::free(s->data);
    delete s;
}
void app::PlaySound(Sound sound) // (from the start, as raylib)
{
    SoundObj *s = static_cast<SoundObj *>(sound.stream.buffer);
    if (!s)
        return;
    SDL_ClearAudioStream(s->stream);
    SDL_PutAudioStreamData(s->stream, s->data, s->bytes);
    SDL_FlushAudioStream(s->stream);
    if (!s->bound && SDL_BindAudioStream(g_audioDevice, s->stream))
        s->bound = true;
}
void app::StopSound(Sound sound)
{
    if (SoundObj *s = static_cast<SoundObj *>(sound.stream.buffer))
        SDL_ClearAudioStream(s->stream);
}
bool app::IsSoundPlaying(Sound sound)
{
    SoundObj *s = static_cast<SoundObj *>(sound.stream.buffer);
    return s && s->bound && (SDL_GetAudioStreamQueued(s->stream) > 0 || SDL_GetAudioStreamAvailable(s->stream) > 0);
}
void app::SetSoundPitch(Sound sound, float pitch)
{
    if (SoundObj *s = static_cast<SoundObj *>(sound.stream.buffer))
        SDL_SetAudioStreamFrequencyRatio(s->stream, pitch < 0.01f ? 0.01f : pitch > 100.0f ? 100.0f : pitch);
}
void app::SetSoundVolume(Sound sound, float volume)
{
    if (SoundObj *s = static_cast<SoundObj *>(sound.stream.buffer))
        SDL_SetAudioStreamGain(s->stream, volume);
}
