// ps2x_debug_host.cpp (sho-origins-native port 6400): sho.exe's side of the optional debug tools
// (ps2x_debug_api.h, ps2x_debug_tools.h). Loads <exe folder>\debug\sho_debug.dll (Linux: debug/libsho_debug.so) when
// it is there, gives it the host table and keeps its tool table. Without the file the game runs as it always does
// and every debug tool is off: one log line says which.
#include "ps2x_debug_tools.h"

#include <cstdio>

// port 6405: the diagnostic report lines' stream (ps2x_debug_tools.h), in a release build too
std::FILE *ps2xDiagLog()
{
    if (ps2xDebugTools())
        return stderr;
#if defined(_WIN32)
    static std::FILE *const s_null = std::fopen("NUL", "w");
#else
    static std::FILE *const s_null = std::fopen("/dev/null", "w");
#endif
    return s_null ? s_null : stderr;
}

#if PS2X_DEBUG_TOOLS

#include "../platform/ps2x_dynlib.h"
#include "runtime/ps2_memory_constants.h"
#include "../gfx/ps2x_gfx.h" // port 6610: all drawing goes through the drawing layer
#include "../platform/ps2x_app.h" // port 6610: window, input, clock and sound device (raylib is behind these two now)
namespace gfx = ps2x::gfx;
namespace app = ps2x::app;

#include <atomic>
#include <chrono>
#include <cstdio>
#include <mutex>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <functional>
#include <string>
#include <system_error>

std::string ps2xUserDir();                    // ps2_runtime.cpp (0112)
std::string ps2xGuestNameText(uint32_t addr); // ps2x_names.cpp (0128): " (name+0x10)" or ""
extern void (*g_ps2xSpu2Tap)(int16_t left, int16_t right); // iop iop_spu2.cpp (3100)
extern bool g_ps2xIopDebugTools;                            // iop iop_spu2.cpp (port 6404)
std::string ps2xLibrwPreviewZone6004();                     // ps2x_librw_bridge.cpp (port 6004): the room the camera last drew
bool ps2xPadButtonDown(int pad, int raylibButton);          // ps2x_pad_host.cpp
float ps2xPadAxis(int pad, int raylibAxis);
#include "../native/ps2x_dbg_12800.h" // port 12800: the in-game debugger's switches
#include "../native/ps2x_rec_12600.h" // port 12800: the frame recorder read live
#include "../native/ps2x_spot_12603.h"
#include "../native/ps2x_render.h"

bool g_ps2xDebugToolsOn = false;
const Ps2xDebugTools *g_ps2xDebugToolTable = nullptr;

namespace
{
    std::string g_userDir, g_logsDir;
    std::atomic<uint8_t *> g_rdram{nullptr};
    std::atomic<uint8_t *> g_gsMemory{nullptr};
    std::atomic<uint64_t> g_frames{0};
    std::function<uint64_t()> g_vsync;
    Ps2xDebugHost g_host{};

    void hostLog(const char *line)
    {
        if (!line)
            return;
        const size_t n = std::strlen(line);
        std::fprintf(stderr, "%s%s", line, n && line[n - 1] == '\n' ? "" : "\n");
    }
    const char *hostUserDir() { return g_userDir.c_str(); }
    const char *hostLogsDir() { return g_logsDir.c_str(); }
    int hostWriteLogFile(const char *name, const void *data, size_t size)
    {
        if (!name || (!data && size))
            return 0;
        const std::string full = g_logsDir + name;
        std::FILE *f = std::fopen(full.c_str(), "wb");
        if (!f)
            return 0;
        const bool ok = size == 0 || std::fwrite(data, 1, size, f) == size;
        return (std::fclose(f) == 0 && ok) ? 1 : 0;
    }
    const char *hostGetenv(const char *name) { return name ? std::getenv(name) : nullptr; }
    uint8_t *hostEeRam(uint32_t *size)
    {
        if (size)
            *size = g_ps2xRamBytes9711; // port 9714: 32 MB + the game heap in the window (9713)
        return g_rdram.load(std::memory_order_acquire);
    }
    uint8_t *hostIopRam(uint32_t *size)
    {
        if (size)
            *size = 0;
        return nullptr; // not reachable from here yet (no tool needs it)
    }
    uint8_t *hostGsMemory(uint32_t *size)
    {
        if (size)
            *size = 4u * 1024u * 1024u;
        return g_gsMemory.load(std::memory_order_acquire);
    }
    int hostReadGuest(uint32_t address, void *out, uint32_t size)
    {
        uint8_t *ram = g_rdram.load(std::memory_order_acquire);
        const uint32_t a = ps2xRamOff9711(address); // port 9714: the window (the game heap too)
        if (!ram || !out || size > g_ps2xRamBytes9711 || a > g_ps2xRamBytes9711 - size)
            return 0;
        std::memcpy(out, ram + a, size);
        return 1;
    }
    int hostWriteGuest(uint32_t address, const void *data, uint32_t size)
    {
        uint8_t *ram = g_rdram.load(std::memory_order_acquire);
        const uint32_t a = ps2xRamOff9711(address); // port 9714: the window (the game heap too)
        if (!ram || !data || size > g_ps2xRamBytes9711 || a > g_ps2xRamBytes9711 - size)
            return 0;
        std::memcpy(ram + a, data, size);
        return 1;
    }
    uint64_t hostFrameNumber() { return g_frames.load(std::memory_order_relaxed); }
    uint64_t hostVsyncCount() { return g_vsync ? g_vsync() : 0u; }
    // port 12800: the room the main camera last drew (port 6004's name, lower case), asked again at most twice a second
    std::mutex g_roomMutex12800;
    std::string g_room12800;
    const char *hostCurrentRoom()
    {
        static std::chrono::steady_clock::time_point s_at{};
        static thread_local std::string s_copy;
        const auto now = std::chrono::steady_clock::now();
        std::lock_guard<std::mutex> lock(g_roomMutex12800);
        if (now - s_at > std::chrono::milliseconds(500))
        {
            g_room12800 = ps2xLibrwPreviewZone6004();
            s_at = now;
        }
        s_copy = g_room12800;
        return s_copy.c_str();
    }
    const char *hostGuestName(uint32_t pc, char *out, uint32_t outSize)
    {
        if (!out || outSize == 0u)
            return "";
        const std::string s = ps2xGuestNameText(pc);
        std::snprintf(out, outSize, "%s", s.c_str());
        return out;
    }
    void hostSetSoundTap(void (*tap)(int16_t, int16_t)) { g_ps2xSpu2Tap = tap; }
    int hostKeyDown(int key) { return app::IsKeyDown(key) ? 1 : 0; }
    int hostKeyPressed(int key) { return app::IsKeyPressed(key) ? 1 : 0; }

    // ---- port 12800: the in-game debugger ----
    std::atomic<bool> g_inOverlay12800{false};
    uint32_t hostUiTexture(const void *rgba, int w, int h)
    {
        if (!g_inOverlay12800.load() || !rgba || w <= 0 || h <= 0 || w > 4096 || h > 4096)
            return 0u;
        const unsigned id = gfx::rlLoadTexture(rgba, w, h, gfx::PIXELFORMAT_UNCOMPRESSED_R8G8B8A8, 1);
        if (id != 0u)
        {
            gfx::rlTextureParameters(id, gfx::RL_TEXTURE_MIN_FILTER, gfx::RL_TEXTURE_FILTER_NEAREST);
            gfx::rlTextureParameters(id, gfx::RL_TEXTURE_MAG_FILTER, gfx::RL_TEXTURE_FILTER_NEAREST);
        }
        return id;
    }
    void hostUiTriangles(const Ps2xUiVertex *v, int count, uint32_t texture)
    {
        if (!g_inOverlay12800.load() || !v || count < 3)
            return;
        gfx::rlSetTexture(texture != 0u ? texture : gfx::rlGetTextureIdDefault());
        gfx::rlBegin(gfx::RL_TRIANGLES);
        for (int i = 0; i + 2 < count; i += 3)
            for (int k = 0; k < 3; ++k)
            {
                const Ps2xUiVertex &p = v[i + k];
                gfx::rlColor4ub(p.r, p.g, p.b, p.a);
                gfx::rlTexCoord2f(p.u, p.v);
                gfx::rlVertex2f(p.x, p.y);
            }
        gfx::rlEnd();
        gfx::rlSetTexture(0);
    }
    void hostScreenSize(int *w, int *h)
    {
        if (w)
            *w = app::GetScreenWidth();
        if (h)
            *h = app::GetScreenHeight();
    }
    void hostMouse(float *x, float *y, int *buttons, float *wheel)
    {
        const gfx::Vector2 p = app::GetMousePosition();
        if (x)
            *x = p.x;
        if (y)
            *y = p.y;
        if (buttons)
            *buttons = (app::IsMouseButtonDown(app::MOUSE_BUTTON_LEFT) ? 1 : 0) | (app::IsMouseButtonDown(app::MOUSE_BUTTON_RIGHT) ? 2 : 0) |
                       (app::IsMouseButtonDown(app::MOUSE_BUTTON_MIDDLE) ? 4 : 0);
        if (wheel)
            *wheel = app::GetMouseWheelMove();
    }
    int hostNextKey() { return app::GetKeyPressed(); }
    int hostPadDown(int button) { return ps2xPadButtonDown(0, button) ? 1 : 0; }
    float hostPadAxis(int axis) { return ps2xPadAxis(0, axis); }
    void hostSetHold(int hold) { ps2xDbgSetHold12800(hold); }
    int hostHeld() { return ps2xDbgHeld12800(); }
    void hostAddSteps(int n) { ps2xDbgAddSteps12800(n); }
    void hostSetSpeed(double s) { ps2xDbgSetSpeed12800(s); }
    void hostSoundHold(int hold) { ps2xDbgSetSoundHold12800(hold); }
    void hostEatInput(int eat) { ps2xDbgSetEatInput12800(eat); }
    void hostWantCall(uint32_t pc, int on) { ps2xDbgWantCall12800(pc, on); }
    void hostWantNone() { ps2xDbgWantNone12800(); }
    void hostSetTrail(int on) { ps2xDbgSetTrail12800(on); }
    int hostGetTrail(uint32_t *t, uint32_t *s, int max) { return ps2xDbgTrailGet12800(t, s, max); }
    int hostSaveScreenshot(const char *path)
    {
        if (!g_inOverlay12800.load() || !path || !*path)
            return 0;
        gfx::rlDrawRenderBatchActive();
        gfx::Image shown = gfx::LoadImageFromScreen();
        if (!shown.data)
            return 0;
        gfx::ImageFormat(&shown, gfx::PIXELFORMAT_UNCOMPRESSED_R8G8B8);
        const bool ok = gfx::ExportImage(shown, path);
        gfx::UnloadImage(shown);
        return ok ? 1 : 0;
    }
    void hostRecKeep()
    {
        if (ps2xRecOn12600())
            return;
        ps2xRecKeep12800(g_logsDir.c_str());
        if (pxr())
            pxrUse(pxr()); // (wrapped by the recorder now)
    }
    int hostRecFrame(int back, Ps2xDbgFrame *out)
    {
        static_assert(sizeof(Ps2xDbgFrame) == sizeof(Ps2xRecFrameInfo12800), "port 12800: Ps2xDbgFrame = Ps2xRecFrameInfo12800");
        return ps2xRecFrameGet12800(back, reinterpret_cast<Ps2xRecFrameInfo12800 *>(out));
    }
    int hostRecDraws(int back, Ps2xDbgDraw *out, int max, uint32_t *total)
    {
        static_assert(sizeof(Ps2xDbgDraw) == sizeof(Ps2xRecDrawInfo12800), "port 12800: Ps2xDbgDraw = Ps2xRecDrawInfo12800");
        return ps2xRecDrawsGet12800(back, reinterpret_cast<Ps2xRecDrawInfo12800 *>(out), max, total);
    }
    int hostRecEvents(Ps2xDbgEvent *out, int max)
    {
        static_assert(sizeof(Ps2xDbgEvent) == sizeof(Ps2xRecEventInfo12800), "port 12800: Ps2xDbgEvent = Ps2xRecEventInfo12800");
        return ps2xRecEventsGet12800(reinterpret_cast<Ps2xRecEventInfo12800 *>(out), max);
    }
    void hostRecSkipDraw(uint32_t index, int on) { ps2xRecSkipDraw12800(index, on); }
    void hostRecSkipNone() { ps2xRecSkipNone12800(); }
    void hostRecRequest(const char *why) { ps2xRecRequest12600(why ? why : "debugger"); }
    void hostSpotLoad(const char *path)
    {
        if (path && *path)
            ps2xSpotAskLoad12603(path);
    }
    void hostSpotSave(const char *path)
    {
        if (path && *path)
            ps2xSpotAskSave12603(path);
    }
}

const char *ps2xDebugEnv(const char *name)
{
    return g_ps2xDebugToolsOn && name ? std::getenv(name) : nullptr;
}

void ps2xDebugToolsLoad()
{
    static bool s_done = false;
    if (s_done)
        return;
    s_done = true;
    g_userDir = ps2xUserDir();
    {
        std::error_code ec;
        const std::filesystem::path logs = std::filesystem::path(std::u8string(g_userDir.begin(), g_userDir.end())) / "logs";
        const std::u8string u = (logs / "").u8string();
        g_logsDir.assign(u.begin(), u.end());
        (void)ec;
    }
#if defined(_WIN32)
    const char *rel = "debug\\sho_debug.dll";
#else
    const char *rel = "debug/libsho_debug.so";
#endif
    const std::string path = g_userDir + rel;
    if (!ps2x::platform::fileExists(path))
    {
        std::fprintf(stderr, "[debug] no debug tools (%s not found)\n", rel);
        return;
    }
    std::string err;
    void *lib = ps2x::platform::loadLibrary(path, &err);
    auto init = reinterpret_cast<Ps2xShoDebugInitFn>(ps2x::platform::librarySymbol(lib, PS2X_DEBUG_INIT_NAME));
    if (!lib || !init)
    {
        std::fprintf(stderr, "[debug] no debug tools (%s could not be loaded: %s)\n", rel,
                     !lib ? err.c_str() : "no " PS2X_DEBUG_INIT_NAME);
        return;
    }
    g_host.version = PS2X_DEBUG_API_VERSION;
    g_host.size = sizeof(Ps2xDebugHost);
    g_host.log = hostLog;
    g_host.userDir = hostUserDir;
    g_host.logsDir = hostLogsDir;
    g_host.writeLogFile = hostWriteLogFile;
    g_host.getenv = hostGetenv;
    g_host.eeRam = hostEeRam;
    g_host.iopRam = hostIopRam;
    g_host.gsMemory = hostGsMemory;
    g_host.readGuest = hostReadGuest;
    g_host.writeGuest = hostWriteGuest;
    g_host.frameNumber = hostFrameNumber;
    g_host.vsyncCount = hostVsyncCount;
    g_host.currentRoom = hostCurrentRoom;
    g_host.guestName = hostGuestName;
    g_host.setSoundTap = hostSetSoundTap;
    g_host.keyDown = hostKeyDown;
    g_host.keyPressed = hostKeyPressed;
    if (!ps2xDbgOff12800()) // port 12800: the in-game debugger's part (PS2X_12800_OFF=1: none of it)
    {
        g_host.uiTexture = hostUiTexture;
        g_host.uiTriangles = hostUiTriangles;
        g_host.screenSize = hostScreenSize;
        g_host.mouse = hostMouse;
        g_host.nextKey = hostNextKey;
        g_host.padDown = hostPadDown;
        g_host.padAxis = hostPadAxis;
        g_host.setHold = hostSetHold;
        g_host.held = hostHeld;
        g_host.addSteps = hostAddSteps;
        g_host.setSpeed = hostSetSpeed;
        g_host.soundHold = hostSoundHold;
        g_host.eatInput = hostEatInput;
        g_host.wantCall = hostWantCall;
        g_host.wantNone = hostWantNone;
        g_host.setTrail = hostSetTrail;
        g_host.getTrail = hostGetTrail;
        g_host.saveScreenshot = hostSaveScreenshot;
        g_host.recKeep = hostRecKeep;
        g_host.recFrame = hostRecFrame;
        g_host.recDraws = hostRecDraws;
        g_host.recEvents = hostRecEvents;
        g_host.recSkipDraw = hostRecSkipDraw;
        g_host.recSkipNone = hostRecSkipNone;
        g_host.recRequest = hostRecRequest;
        g_host.spotLoad = hostSpotLoad;
        g_host.spotSave = hostSpotSave;
    }
    const Ps2xDebugTools *t = init(&g_host);
    if (!t || t->version != PS2X_DEBUG_API_VERSION || t->size < sizeof(Ps2xDebugTools))
    {
        std::fprintf(stderr, "[debug] no debug tools (%s is version %u, sho.exe needs %u)\n", rel,
                     t ? t->version : 0u, PS2X_DEBUG_API_VERSION);
        return;
    }
    g_ps2xDebugToolTable = t;
    g_ps2xDebugToolsOn = true;
    g_ps2xIopDebugTools = true; // port 6404: the IOP's debug switches and log lines too
    std::fprintf(stderr, "[debug] tools loaded from %s\n", rel);
}

void ps2xDebugToolsStart(uint8_t *rdram, uint8_t *gsMemory, std::function<uint64_t()> vsync)
{
    g_rdram.store(rdram, std::memory_order_release);
    g_gsMemory.store(gsMemory, std::memory_order_release);
    g_vsync = std::move(vsync);
    if (g_ps2xDebugToolTable && g_ps2xDebugToolTable->onStart)
        g_ps2xDebugToolTable->onStart();
}

void ps2xDebugToolsFrame()
{
    const uint64_t f = g_frames.fetch_add(1u, std::memory_order_relaxed) + 1u;
    if (g_ps2xDebugToolTable && g_ps2xDebugToolTable->onFrame)
        g_ps2xDebugToolTable->onFrame(f);
}

void ps2xDebugToolsKey(int key)
{
    if (g_ps2xDebugToolTable && g_ps2xDebugToolTable->onKey)
        g_ps2xDebugToolTable->onKey(key);
}

// port 12800: the in-game debugger's turn each window frame (after the game's picture, before it is shown)
void ps2xDebugToolsOverlay()
{
    if (!g_ps2xDebugToolTable || !g_ps2xDebugToolTable->onOverlay)
        return;
    g_inOverlay12800.store(true);
    g_ps2xDebugToolTable->onOverlay();
    gfx::rlDrawRenderBatchActive();
    g_inOverlay12800.store(false);
}

// port 12800: a game call the debugger asked for (the game thread)
void ps2xDebugToolsGuestCall(uint32_t target, uint32_t source, const uint32_t args[8], float f12)
{
    if (g_ps2xDebugToolTable && g_ps2xDebugToolTable->onGuestCall)
        g_ps2xDebugToolTable->onGuestCall(target, source, args, f12);
}

void ps2xDebugToolsShutdown()
{
    static bool s_done = false;
    if (s_done || !g_ps2xDebugToolTable)
        return;
    s_done = true;
    if (g_ps2xDebugToolTable->onShutdown)
        g_ps2xDebugToolTable->onShutdown();
}

#endif // PS2X_DEBUG_TOOLS
