// ps2x_gl_window.h (port 6601): the few things the game asks of its window's OpenGL beyond what raylib does --
// OpenGL function addresses, hidden helper contexts that share the window's objects (the GS's own GL thread, 0049;
// librw's shader builds, 5301), switching contexts, the window's pixel size, the screen's modes, and key / mouse-button
// presses as they happen (6407). PS2X_SDL3_WINDOW (the PC game): SDL3, the window being our own SDL3 window layer's
// (platform/ps2x_app_sdl3.cpp, port 6613; raylib on its SDL backend 6601-6612). Otherwise (Vita / Android) these do
// nothing (raylib's GLFW, the PC window before 6601, is gone). Nothing here may be called before the window exists
// (app::InitWindow), and create / destroy only on the window's own thread.
#pragma once
#include <vector>

namespace ps2x::glw
{
    using Context = void *; // a window + its OpenGL context (opaque; nullptr = none)

    // an OpenGL function's address in the current context's driver (nullptr if it has none)
    void *proc(const char *name);
    // the context current on this thread (the game window's, on the window's thread)
    Context current();
    // make it current on this thread (nullptr: none current); false if that failed
    bool makeCurrent(Context c);
    // a hidden 16 x 16 window with an OpenGL major.minor core context, sharing the current context's objects when
    // share is true (nullptr when the driver can't); the current context stays current
    Context createHidden(int major, int minor, bool share, const char *title);
    void destroy(Context c);
    // the window's drawable size in pixels (Windows display scaling included)
    void pixelSize(Context c, int &w, int &h);
    // the native window handle librw adopts (SDL_Window *)
    void *nativeWindow(Context c);

    struct Mode
    {
        int w = 0, h = 0, hz = 0;
    };
    // a screen's modes (the sizes fullscreen can use, in pixels): screen = raylib's monitor number (GetCurrentMonitor),
    // -1 or one that isn't there = the main screen; and the main screen's mode now
    std::vector<Mode> screenModes(int screen = -1);
    bool screenModeNow(Mode &m);
    // port 6602: the screen mode the window takes in EXCLUSIVE full screen (raylib's ToggleFullscreen): the screen's
    // real mode closest to w x h (at the desktop's refresh rate), applied at once if the window is in it already;
    // w = 0: none, so full screen is the desktop's own (BORDERLESS). got = the mode used. False where the window
    // system can't (raylib's GLFW: its ToggleFullscreen takes the window's size instead)
    bool fullscreenMode(Context c, int w, int h, Mode &got);

    // key / mouse-button presses as the window gets them (raylib key codes, raylib mouse buttons), before raylib's own
    // per-frame state: so an instant tap is still seen (port 6407). Called on the window's thread.
    using KeyPress = void (*)(int rayKey);
    using MousePress = void (*)(int rayButton);
    bool watchPresses(KeyPress key, MousePress mouse);

    // which one this build uses: "SDL3" (or "none": Vita / Android)
    const char *backendName();
}
