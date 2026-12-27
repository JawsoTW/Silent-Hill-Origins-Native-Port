// ps2x_gl_window.cpp (port 6601): see ps2x_gl_window.h. SDL3 when PS2X_SDL3_WINDOW is defined (the PC game, port
// 6613: our own SDL3 window layer, ps2x_app_sdl3.cpp); else nothing (Vita / Android).
#include "ps2x_gl_window.h"

#include <algorithm>
#include <atomic>
#include <memory>
#include <mutex>

#if defined(PS2X_SDL3_WINDOW)
#include <SDL3/SDL.h>
#include "ps2x_app_sdl3.h"
#endif
#if defined(PS2X_GLGPU)
#include "../gfx/ps2x_glgpu.h" // port 6622
#include "../gfx/ps2x_gfx_vk.h" // port 8501
#endif
#include "../native/ps2x_glstate_9602.h" // port 9602
#include "../native/ps2x_render.h" // port 8503: the shared renderer base (pxrGlProc)
#include "../native/ps2x_gl46_13900.h" // port 13900

namespace ps2x::glw
{
#if defined(PS2X_SDL3_WINDOW)
namespace
{
    // SDL keeps a window and its context apart; a Context here is the pair. The game window's pair (made by the window layer)
    // is added the first time it's seen current.
    struct Pair
    {
        SDL_Window *win = nullptr;
        SDL_GLContext gl = nullptr;
    };
    std::mutex g_pairsMutex;
    std::vector<std::unique_ptr<Pair>> g_pairs;

    Pair *pairOf(SDL_Window *win, SDL_GLContext gl)
    {
        std::lock_guard<std::mutex> lock(g_pairsMutex);
        for (const auto &p : g_pairs)
            if (p->gl == gl)
                return p.get();
        g_pairs.push_back(std::make_unique<Pair>(Pair{win, gl}));
        return g_pairs.back().get();
    }

    // SDL's key positions to raylib's key codes (raylib's are GLFW's numbers; letters and digits are ASCII)
    int rayKey(SDL_Scancode s)
    {
        if (s >= SDL_SCANCODE_A && s <= SDL_SCANCODE_Z)
            return 'A' + (s - SDL_SCANCODE_A);
        if (s >= SDL_SCANCODE_1 && s <= SDL_SCANCODE_9)
            return '1' + (s - SDL_SCANCODE_1);
        if (s >= SDL_SCANCODE_F1 && s <= SDL_SCANCODE_F12)
            return 290 + (s - SDL_SCANCODE_F1);
        if (s >= SDL_SCANCODE_KP_1 && s <= SDL_SCANCODE_KP_9)
            return 321 + (s - SDL_SCANCODE_KP_1);
        switch (s)
        {
        case SDL_SCANCODE_0: return '0';
        case SDL_SCANCODE_SPACE: return 32;
        case SDL_SCANCODE_APOSTROPHE: return 39;
        case SDL_SCANCODE_COMMA: return 44;
        case SDL_SCANCODE_MINUS: return 45;
        case SDL_SCANCODE_PERIOD: return 46;
        case SDL_SCANCODE_SLASH: return 47;
        case SDL_SCANCODE_SEMICOLON: return 59;
        case SDL_SCANCODE_EQUALS: return 61;
        case SDL_SCANCODE_LEFTBRACKET: return 91;
        case SDL_SCANCODE_BACKSLASH: return 92;
        case SDL_SCANCODE_RIGHTBRACKET: return 93;
        case SDL_SCANCODE_GRAVE: return 96;
        case SDL_SCANCODE_ESCAPE: return 256;
        case SDL_SCANCODE_RETURN: return 257;
        case SDL_SCANCODE_TAB: return 258;
        case SDL_SCANCODE_BACKSPACE: return 259;
        case SDL_SCANCODE_INSERT: return 260;
        case SDL_SCANCODE_DELETE: return 261;
        case SDL_SCANCODE_RIGHT: return 262;
        case SDL_SCANCODE_LEFT: return 263;
        case SDL_SCANCODE_DOWN: return 264;
        case SDL_SCANCODE_UP: return 265;
        case SDL_SCANCODE_PAGEUP: return 266;
        case SDL_SCANCODE_PAGEDOWN: return 267;
        case SDL_SCANCODE_HOME: return 268;
        case SDL_SCANCODE_END: return 269;
        case SDL_SCANCODE_CAPSLOCK: return 280;
        case SDL_SCANCODE_SCROLLLOCK: return 281;
        case SDL_SCANCODE_NUMLOCKCLEAR: return 282;
        case SDL_SCANCODE_PRINTSCREEN: return 283;
        case SDL_SCANCODE_PAUSE: return 284;
        case SDL_SCANCODE_KP_0: return 320;
        case SDL_SCANCODE_KP_PERIOD: return 330;
        case SDL_SCANCODE_KP_DIVIDE: return 331;
        case SDL_SCANCODE_KP_MULTIPLY: return 332;
        case SDL_SCANCODE_KP_MINUS: return 333;
        case SDL_SCANCODE_KP_PLUS: return 334;
        case SDL_SCANCODE_KP_ENTER: return 335;
        case SDL_SCANCODE_KP_EQUALS: return 336;
        case SDL_SCANCODE_LSHIFT: return 340;
        case SDL_SCANCODE_LCTRL: return 341;
        case SDL_SCANCODE_LALT: return 342;
        case SDL_SCANCODE_LGUI: return 343;
        case SDL_SCANCODE_RSHIFT: return 344;
        case SDL_SCANCODE_RCTRL: return 345;
        case SDL_SCANCODE_RALT: return 346;
        case SDL_SCANCODE_RGUI: return 347;
        case SDL_SCANCODE_APPLICATION: return 348;
        default: return 0;
        }
    }

    // raylib's SDL backend takes every window event as its own window's (no window check): the hidden helper windows'
    // own (shown / resized to 16 x 16 / ...) made the game think its window was 16 x 16. Their window events are
    // dropped before raylib sees them; while one is being made, every window event not of the game's window is.
    std::mutex g_hiddenMutex;
    std::vector<SDL_WindowID> g_hiddenIds;
    std::atomic<SDL_WindowID> g_mainId{0};
    std::atomic<int> g_creating{0};
    SDL_EventFilter g_prevFilter = nullptr;
    void *g_prevFilterData = nullptr;

    bool SDLCALL hiddenFilter(void *, SDL_Event *e)
    {
        if (e->type >= SDL_EVENT_WINDOW_FIRST && e->type <= SDL_EVENT_WINDOW_LAST)
        {
            const SDL_WindowID id = e->window.windowID;
            if (g_creating.load() && id != g_mainId.load())
                return false;
            std::lock_guard<std::mutex> lock(g_hiddenMutex);
            if (std::find(g_hiddenIds.begin(), g_hiddenIds.end(), id) != g_hiddenIds.end())
                return false;
        }
        return g_prevFilter ? g_prevFilter(g_prevFilterData, e) : true;
    }

    void filterHiddenWindows()
    {
        static std::once_flag once;
        std::call_once(once, []
                       {
                           SDL_GetEventFilter(&g_prevFilter, &g_prevFilterData);
                           SDL_SetEventFilter(hiddenFilter, nullptr); });
    }

    KeyPress g_keyPress = nullptr;
    MousePress g_mousePress = nullptr;

    bool SDLCALL pressWatch(void *, SDL_Event *e)
    {
        if (e->type == SDL_EVENT_KEY_DOWN && !e->key.repeat && g_keyPress)
        {
            if (const int k = rayKey(e->key.scancode))
                g_keyPress(k);
        }
        else if (e->type == SDL_EVENT_MOUSE_BUTTON_DOWN && g_mousePress)
        {
            // SDL: 1 left, 2 middle, 3 right, 4 / 5 the side buttons; raylib: 0 left, 1 right, 2 middle, 3 side, 4 extra
            static const int kRay[] = {-1, 0, 2, 1, 3, 4};
            const int b = e->button.button;
            if (b >= 1 && b <= 5)
                g_mousePress(kRay[b]);
        }
        return true; // (a watch can't drop events; raylib still gets every one)
    }
}

// port 6622: on RENDERER VULKAN / DIRECTX 12 there is no OpenGL context: OpenGL functions are SDL_GPU's (ps2x_glgpu.h),
// the window's "context" is the window alone (screen modes, presses), and no hidden helper contexts can be made
static bool onSdlGpu()
{
#if defined(PS2X_GLGPU)
    return ps2x::glgpu::running() || ps2x::gfxvk::on() || pxrD3d9On10513(); // port 8501: native VULKAN: no OpenGL context
                                                                             // either (port 10513: nor DIRECTX 9's own)
#else
    return false;
#endif
}

void *proc(const char *name)
{
#if defined(PS2X_GLGPU)
    if (ps2x::gfxvk::on()) // port 8501: native VULKAN: no OpenGL functions at all
        return pxrOff8503() ? nullptr : pxrGlProc(name); // port 8503: librw's OpenGL answered by the shared renderer base
    if (pxrGlBaseOn10510()) // port 10511: DIRECTX 9 / SDL_GPU through the shared base (test switch)
        return pxrGlProc(name);
    if (onSdlGpu())
        return ps2x::glgpu::getProc(name);
#endif
    if (pxrGlBaseOn10510()) // port 10510: OPENGL through the shared renderer base: its OpenGL front end answers
        return pxrGlProc(name);
    if (void *w = ps2xGl9602Proc(name)) // port 9602: a state function whose value is kept: the wrapper
        return w;
    return reinterpret_cast<void *>(SDL_GL_GetProcAddress(name));
}

Context current()
{
    if (onSdlGpu())
    {
        SDL_Window *win = static_cast<SDL_Window *>(ps2x::app::sdlWindow());
        return win ? pairOf(win, nullptr) : nullptr;
    }
    SDL_GLContext gl = SDL_GL_GetCurrentContext();
    return gl ? pairOf(SDL_GL_GetCurrentWindow(), gl) : nullptr;
}

bool makeCurrent(Context c)
{
    if (onSdlGpu())
        return c != nullptr && static_cast<const Pair *>(c)->gl == nullptr;
    ps2xGl9602Forget(); // port 9602: another context on this thread: its state isn't the kept one
    if (!c)
        return SDL_GL_MakeCurrent(SDL_GL_GetCurrentWindow(), nullptr);
    const Pair *p = static_cast<const Pair *>(c);
    return SDL_GL_MakeCurrent(p->win, p->gl);
}

Context createHidden(int major, int minor, bool share, const char *title)
{
    if (onSdlGpu())
        return nullptr;
    if (pxrGlBaseOn10510()) // port 10510: the base's OpenGL is the window thread's alone (helpers build there, as on VULKAN)
        return nullptr;
    Context was = current();
    // port 13900: a helper sharing the window's things asks for at least the window's own version (4.6 when it has it),
    // never less than its caller asked
    if (share && was && (ps2xGl13900Major() > major || (ps2xGl13900Major() == major && ps2xGl13900Minor() > minor)))
        major = ps2xGl13900Major(), minor = ps2xGl13900Minor();
    int oldMajor = 0, oldMinor = 0, oldProfile = 0; // (put back after: raylib's own window asked for 3.3 core)
    SDL_GL_GetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, &oldMajor);
    SDL_GL_GetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, &oldMinor);
    SDL_GL_GetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, &oldProfile);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, major);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, minor);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_SHARE_WITH_CURRENT_CONTEXT, share && was ? 1 : 0);
    if (was && !g_mainId.load())
        g_mainId = SDL_GetWindowID(static_cast<Pair *>(was)->win);
    filterHiddenWindows();
    ++g_creating;
    SDL_Window *win = SDL_CreateWindow(title, 16, 16, SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
    if (win)
    {
        std::lock_guard<std::mutex> lock(g_hiddenMutex);
        g_hiddenIds.push_back(SDL_GetWindowID(win));
    }
    --g_creating;
    SDL_GLContext gl = win ? SDL_GL_CreateContext(win) : nullptr; // (made current)
    SDL_GL_SetAttribute(SDL_GL_SHARE_WITH_CURRENT_CONTEXT, 0);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, oldMajor);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, oldMinor);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, oldProfile);
    if (was)
        makeCurrent(was);
    if (!gl)
    {
        if (win)
            SDL_DestroyWindow(win);
        return nullptr;
    }
    return pairOf(win, gl);
}

void destroy(Context c)
{
    if (!c)
        return;
    Pair *p = static_cast<Pair *>(c);
    if (!p->gl) // port 6622: the game window itself (on SDL_GPU): not ours to close
        return;
    if (SDL_GL_GetCurrentContext() == p->gl)
        SDL_GL_MakeCurrent(p->win, nullptr);
    SDL_GL_DestroyContext(p->gl);
    SDL_DestroyWindow(p->win); // (its window events are still dropped: the ID stays in g_hiddenIds)
    std::lock_guard<std::mutex> lock(g_pairsMutex);
    g_pairs.erase(std::remove_if(g_pairs.begin(), g_pairs.end(), [p](const std::unique_ptr<Pair> &q) { return q.get() == p; }), g_pairs.end());
}

void pixelSize(Context c, int &w, int &h)
{
    w = h = 0;
    if (c)
        SDL_GetWindowSizeInPixels(static_cast<Pair *>(c)->win, &w, &h);
}

void *nativeWindow(Context c) { return c ? static_cast<Pair *>(c)->win : nullptr; }

std::vector<Mode> screenModes(int screen)
{
    std::vector<Mode> out;
    SDL_DisplayID id = SDL_GetPrimaryDisplay();
    int count = 0;
    if (SDL_DisplayID *ids = SDL_GetDisplays(&count)) // (raylib's SDL monitor numbers are places in this list)
    {
        if (screen >= 0 && screen < count)
            id = ids[screen];
        SDL_free(ids);
    }
    int n = 0;
    if (SDL_DisplayMode **modes = SDL_GetFullscreenDisplayModes(id, &n))
    {
        for (int i = 0; i < n; ++i)
            out.push_back({static_cast<int>(modes[i]->w * modes[i]->pixel_density + 0.5f), static_cast<int>(modes[i]->h * modes[i]->pixel_density + 0.5f),
                           static_cast<int>(modes[i]->refresh_rate + 0.5f)});
        SDL_free(modes);
    }
    return out;
}

bool screenModeNow(Mode &m)
{
    const SDL_DisplayMode *d = SDL_GetDesktopDisplayMode(SDL_GetPrimaryDisplay());
    if (!d)
        return false;
    m = {static_cast<int>(d->w * d->pixel_density + 0.5f), static_cast<int>(d->h * d->pixel_density + 0.5f), static_cast<int>(d->refresh_rate + 0.5f)};
    return true;
}

bool fullscreenMode(Context c, int w, int h, Mode &got)
{
    got = {};
    if (!c)
        return false;
    SDL_Window *win = static_cast<Pair *>(c)->win;
    if (w <= 0 || h <= 0)
        return SDL_SetWindowFullscreenMode(win, nullptr);
    SDL_DisplayID id = SDL_GetDisplayForWindow(win);
    if (!id)
        id = SDL_GetPrimaryDisplay();
    SDL_DisplayMode mode{};
    if (!SDL_GetClosestFullscreenDisplayMode(id, w, h, 0.0f, false, &mode)) // (0: the desktop's refresh rate)
        return false;
    if (!SDL_SetWindowFullscreenMode(win, &mode))
        return false;
    got = {mode.w, mode.h, static_cast<int>(mode.refresh_rate + 0.5f)};
    return true;
}

bool watchPresses(KeyPress key, MousePress mouse)
{
    g_keyPress = key;
    g_mousePress = mouse;
    return SDL_AddEventWatch(pressWatch, nullptr);
}

const char *backendName() { return "SDL3"; }

#else // ---------------------------------------------------------------- no SDL3 window (port 6613: Vita / Android)
// (raylib's GLFW, the PC window before 6601, is gone with raylib: these do nothing there)
void *proc(const char *) { return nullptr; }
Context current() { return nullptr; }
bool makeCurrent(Context) { return false; }
Context createHidden(int, int, bool, const char *) { return nullptr; }
void destroy(Context) {}
void pixelSize(Context, int &w, int &h) { w = h = 0; }
void *nativeWindow(Context c) { return c; }
std::vector<Mode> screenModes(int) { return {}; }
bool screenModeNow(Mode &) { return false; }
bool fullscreenMode(Context, int, int, Mode &got)
{
    got = {};
    return false;
}
bool watchPresses(KeyPress, MousePress) { return false; }
const char *backendName() { return "none"; }
#endif
}
