// ps2x_platform.h (sho patch 4841): everything the game needs from the machine it runs on, in one small
// interface: a window with an OpenGL context, the keyboard, mouse and pads (with rumble), a sound output, the time,
// folders and the clipboard. The game side calls only this; a platform (SDL3 now, a console later) implements it.
// Today the game still uses raylib directly; this is the seam the raylib-to-SDL3 swap (SDL3_LIBRW_PLAN.md phase B)
// moves its calls onto, one area at a time.
#pragma once
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace ps2x::platform
{
    // ---- window + OpenGL
    enum class WindowMode : uint8_t { Windowed, Borderless, Fullscreen };
    struct WindowDesc
    {
        const char *title = "Silent Hill: Origins";
        int width = 1280, height = 720;
        WindowMode mode = WindowMode::Windowed;
        int display = 0;     // which monitor
        bool vsync = true;
        int glMajor = 3, glMinor = 3; // core profile
    };
    struct DisplayInfo
    {
        std::string name;
        int x = 0, y = 0, width = 0, height = 0;
        float refreshHz = 0.0f;
    };

    // ---- input: keys by what they are, not by any platform's codes
    enum class Key : uint16_t
    {
        Unknown = 0,
        A, B, C, D, E, F, G, H, I, J, K, L, M, N, O, P, Q, R, S, T, U, V, W, X, Y, Z,
        Num0, Num1, Num2, Num3, Num4, Num5, Num6, Num7, Num8, Num9,
        Return, Escape, Backspace, Tab, Space, Minus, Equals, LeftBracket, RightBracket, Backslash, Semicolon,
        Apostrophe, Grave, Comma, Period, Slash,
        F1, F2, F3, F4, F5, F6, F7, F8, F9, F10, F11, F12,
        Right, Left, Down, Up, Insert, Delete, Home, End, PageUp, PageDown,
        LeftCtrl, LeftShift, LeftAlt, RightCtrl, RightShift, RightAlt,
        Count
    };
    // a pad in PS2 terms
    enum class PadButton : uint8_t
    {
        Cross, Circle, Square, Triangle, L1, R1, L2, R2, L3, R3, Select, Start, Up, Down, Left, Right, Count
    };
    enum class PadKind : uint8_t { Unknown, PlayStation, Xbox, Nintendo, Other };
    struct PadState
    {
        bool connected = false;
        PadKind kind = PadKind::Unknown;
        std::string name;
        bool buttons[static_cast<int>(PadButton::Count)]{};
        float lx = 0, ly = 0, rx = 0, ry = 0; // -1 .. 1, down/right positive
        float l2 = 0, r2 = 0;                 // 0 .. 1
    };
    struct MouseState
    {
        float x = 0, y = 0; // in window pixels
        bool left = false, right = false, middle = false;
        float wheel = 0;    // this frame
    };

    // ---- sound: the game hands samples to the device; the device's appetite paces the mixer
    struct AudioDesc
    {
        int rate = 48000;
        int channels = 2; // interleaved signed 16-bit
    };

    class Platform
    {
    public:
        virtual ~Platform() = default;
        virtual const char *name() const = 0;

        virtual bool openWindow(const WindowDesc &desc) = 0;
        virtual void closeWindow() = 0;
        virtual void setWindowMode(WindowMode mode, int display) = 0;
        virtual void windowSize(int &w, int &h) const = 0;       // drawable size in pixels
        virtual std::vector<DisplayInfo> displays() const = 0;
        virtual void *glProcAddress(const char *name) const = 0;
        virtual void swapBuffers() = 0;
        virtual void setTitle(const char *title) = 0;

        // events: call once a frame; false once the window was asked to close
        virtual bool pumpEvents() = 0;
        virtual bool keyDown(Key k) const = 0;
        virtual bool keyPressed(Key k) const = 0;  // went down since the last pumpEvents
        virtual MouseState mouse() const = 0;
        virtual int padCount() const = 0;        // slots (up to 4)
        virtual PadState pad(int slot) const = 0;
        virtual bool rumble(int slot, float low, float high, uint32_t ms) = 0;

        virtual bool openAudio(const AudioDesc &desc) = 0;
        virtual void closeAudio() = 0;
        // queue samples (frames x channels int16); returns how many sample frames are waiting in the device
        virtual size_t pushAudio(const int16_t *samples, size_t frames) = 0;
        virtual size_t queuedAudioFrames() const = 0;

        virtual uint64_t timeNs() const = 0;     // monotonic: the game's clock (ps2x_clock) runs on it
        virtual std::string basePath() const = 0; // the folder the program is in
        virtual std::string prefPath() const = 0; // a folder for settings / saves
        virtual std::string clipboardText() const = 0;
        virtual void setClipboardText(const std::string &text) = 0;
        virtual std::string lastError() const = 0; // why the last call failed, in the platform's words
    };

    // the platform this build uses (null when it was built without one)
    Platform *get();
}
