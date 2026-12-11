// ps2x_platform_sdl3.cpp (sho patch 4841): the platform interface (ps2x_platform.h) on SDL3: window + OpenGL
// context, keyboard, mouse, pads with rumble (any pad SDL knows: Xbox, PlayStation over USB or Bluetooth,
// Switch...), a sound stream, the time, folders, clipboard. Built when PS2X_SDL3 is on; nothing in the game uses
// it yet (tools/sdl3_check tries every part of it on the machine).
#include "ps2x_platform.h"
#include "../native/ps2x_clock.h"
#include <SDL3/SDL.h>
#include <algorithm>
#include <cmath>
#include <cstring>

namespace ps2x::platform
{
    namespace
    {
        SDL_Scancode toScancode(Key k)
        {
            const int i = static_cast<int>(k);
            if (k >= Key::A && k <= Key::Z)
                return static_cast<SDL_Scancode>(SDL_SCANCODE_A + (i - static_cast<int>(Key::A)));
            if (k >= Key::Num1 && k <= Key::Num9)
                return static_cast<SDL_Scancode>(SDL_SCANCODE_1 + (i - static_cast<int>(Key::Num1)));
            if (k >= Key::F1 && k <= Key::F12)
                return static_cast<SDL_Scancode>(SDL_SCANCODE_F1 + (i - static_cast<int>(Key::F1)));
            switch (k)
            {
            case Key::Num0: return SDL_SCANCODE_0;
            case Key::Return: return SDL_SCANCODE_RETURN;
            case Key::Escape: return SDL_SCANCODE_ESCAPE;
            case Key::Backspace: return SDL_SCANCODE_BACKSPACE;
            case Key::Tab: return SDL_SCANCODE_TAB;
            case Key::Space: return SDL_SCANCODE_SPACE;
            case Key::Minus: return SDL_SCANCODE_MINUS;
            case Key::Equals: return SDL_SCANCODE_EQUALS;
            case Key::LeftBracket: return SDL_SCANCODE_LEFTBRACKET;
            case Key::RightBracket: return SDL_SCANCODE_RIGHTBRACKET;
            case Key::Backslash: return SDL_SCANCODE_BACKSLASH;
            case Key::Semicolon: return SDL_SCANCODE_SEMICOLON;
            case Key::Apostrophe: return SDL_SCANCODE_APOSTROPHE;
            case Key::Grave: return SDL_SCANCODE_GRAVE;
            case Key::Comma: return SDL_SCANCODE_COMMA;
            case Key::Period: return SDL_SCANCODE_PERIOD;
            case Key::Slash: return SDL_SCANCODE_SLASH;
            case Key::Right: return SDL_SCANCODE_RIGHT;
            case Key::Left: return SDL_SCANCODE_LEFT;
            case Key::Down: return SDL_SCANCODE_DOWN;
            case Key::Up: return SDL_SCANCODE_UP;
            case Key::Insert: return SDL_SCANCODE_INSERT;
            case Key::Delete: return SDL_SCANCODE_DELETE;
            case Key::Home: return SDL_SCANCODE_HOME;
            case Key::End: return SDL_SCANCODE_END;
            case Key::PageUp: return SDL_SCANCODE_PAGEUP;
            case Key::PageDown: return SDL_SCANCODE_PAGEDOWN;
            case Key::LeftCtrl: return SDL_SCANCODE_LCTRL;
            case Key::LeftShift: return SDL_SCANCODE_LSHIFT;
            case Key::LeftAlt: return SDL_SCANCODE_LALT;
            case Key::RightCtrl: return SDL_SCANCODE_RCTRL;
            case Key::RightShift: return SDL_SCANCODE_RSHIFT;
            case Key::RightAlt: return SDL_SCANCODE_RALT;
            default: return SDL_SCANCODE_UNKNOWN;
            }
        }

        uint64_t sdlTicks() { return SDL_GetTicksNS(); }

        class Sdl3Platform final : public Platform
        {
        public:
            Sdl3Platform()
            {
                m_ok = SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD | SDL_INIT_AUDIO);
                if (m_ok)
                    ps2x::clock::setHostSource(sdlTicks); // the game's clock runs on SDL's time from here on
            }
            ~Sdl3Platform() override
            {
                closeAudio();
                for (SDL_Gamepad *&p : m_pads)
                    if (p)
                        SDL_CloseGamepad(p), p = nullptr;
                closeWindow();
                if (m_ok)
                    SDL_Quit();
            }
            bool ok() const { return m_ok; }
            const char *name() const override { return "SDL3"; }

            bool openWindow(const WindowDesc &d) override
            {
                if (!m_ok)
                    return false;
                SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, d.glMajor);
                SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, d.glMinor);
                SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
                SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
                SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
                SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, 8);
                m_window = SDL_CreateWindow(d.title, d.width, d.height,
                                            SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY);
                if (!m_window)
                    return false;
                m_gl = SDL_GL_CreateContext(m_window);
                if (!m_gl)
                {
                    SDL_DestroyWindow(m_window);
                    m_window = nullptr;
                    return false;
                }
                SDL_GL_MakeCurrent(m_window, m_gl);
                SDL_GL_SetSwapInterval(d.vsync ? 1 : 0);
                setWindowMode(d.mode, d.display);
                return true;
            }
            void closeWindow() override
            {
                if (m_gl)
                    SDL_GL_DestroyContext(m_gl), m_gl = nullptr;
                if (m_window)
                    SDL_DestroyWindow(m_window), m_window = nullptr;
            }
            SDL_DisplayID displayId(int index) const
            {
                int n = 0;
                SDL_DisplayID *ids = SDL_GetDisplays(&n);
                SDL_DisplayID id = ids && n > 0 ? ids[std::clamp(index, 0, n - 1)] : SDL_GetPrimaryDisplay();
                SDL_free(ids);
                return id;
            }
            void setWindowMode(WindowMode mode, int display) override
            {
                if (!m_window)
                    return;
                const SDL_DisplayID id = displayId(display);
                if (mode == WindowMode::Windowed)
                {
                    SDL_SetWindowFullscreen(m_window, false);
                    SDL_SetWindowPosition(m_window, SDL_WINDOWPOS_CENTERED_DISPLAY(id), SDL_WINDOWPOS_CENTERED_DISPLAY(id));
                    return;
                }
                SDL_Rect r{};
                SDL_GetDisplayBounds(id, &r);
                SDL_SetWindowPosition(m_window, r.x, r.y);
                // borderless = fullscreen at the desktop's own mode; fullscreen = the display's mode set exclusively
                const SDL_DisplayMode *dm = mode == WindowMode::Fullscreen ? SDL_GetDesktopDisplayMode(id) : nullptr;
                SDL_SetWindowFullscreenMode(m_window, dm);
                SDL_SetWindowFullscreen(m_window, true);
            }
            void windowSize(int &w, int &h) const override
            {
                w = h = 0;
                if (m_window)
                    SDL_GetWindowSizeInPixels(m_window, &w, &h);
            }
            std::vector<DisplayInfo> displays() const override
            {
                std::vector<DisplayInfo> out;
                int n = 0;
                SDL_DisplayID *ids = SDL_GetDisplays(&n);
                for (int k = 0; k < n; ++k)
                {
                    DisplayInfo d;
                    const char *nm = SDL_GetDisplayName(ids[k]);
                    d.name = nm ? nm : "";
                    SDL_Rect r{};
                    if (SDL_GetDisplayBounds(ids[k], &r))
                        d.x = r.x, d.y = r.y, d.width = r.w, d.height = r.h;
                    if (const SDL_DisplayMode *m = SDL_GetCurrentDisplayMode(ids[k]))
                        d.refreshHz = m->refresh_rate;
                    out.push_back(d);
                }
                SDL_free(ids);
                return out;
            }
            void *glProcAddress(const char *n) const override
            {
                return reinterpret_cast<void *>(SDL_GL_GetProcAddress(n));
            }
            void swapBuffers() override
            {
                if (m_window)
                    SDL_GL_SwapWindow(m_window);
            }
            void setTitle(const char *t) override
            {
                if (m_window)
                    SDL_SetWindowTitle(m_window, t);
            }

            bool pumpEvents() override
            {
                std::memcpy(m_prevKeys, m_keys, sizeof(m_keys));
                m_wheel = 0;
                SDL_Event e;
                while (SDL_PollEvent(&e))
                {
                    switch (e.type)
                    {
                    case SDL_EVENT_QUIT:
                    case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
                        m_quit = true;
                        break;
                    case SDL_EVENT_MOUSE_WHEEL:
                        m_wheel += e.wheel.y;
                        break;
                    case SDL_EVENT_GAMEPAD_ADDED:
                        addPad(e.gdevice.which);
                        break;
                    case SDL_EVENT_GAMEPAD_REMOVED:
                        for (SDL_Gamepad *&p : m_pads)
                            if (p && SDL_GetGamepadID(p) == e.gdevice.which)
                                SDL_CloseGamepad(p), p = nullptr;
                        break;
                    default:
                        break;
                    }
                }
                int n = 0;
                const bool *ks = SDL_GetKeyboardState(&n);
                for (int k = 1; k < static_cast<int>(Key::Count); ++k)
                {
                    const SDL_Scancode sc = toScancode(static_cast<Key>(k));
                    m_keys[k] = ks && sc != SDL_SCANCODE_UNKNOWN && sc < n && ks[sc];
                }
                return !m_quit;
            }
            void addPad(SDL_JoystickID id)
            {
                for (SDL_Gamepad *p : m_pads)
                    if (p && SDL_GetGamepadID(p) == id)
                        return;
                for (SDL_Gamepad *&p : m_pads)
                    if (!p)
                    {
                        p = SDL_OpenGamepad(id);
                        return;
                    }
            }
            bool keyDown(Key k) const override { return m_keys[static_cast<int>(k)]; }
            bool keyPressed(Key k) const override
            {
                const int i = static_cast<int>(k);
                return m_keys[i] && !m_prevKeys[i];
            }
            MouseState mouse() const override
            {
                MouseState m;
                const SDL_MouseButtonFlags b = SDL_GetMouseState(&m.x, &m.y);
                m.left = (b & SDL_BUTTON_LMASK) != 0;
                m.right = (b & SDL_BUTTON_RMASK) != 0;
                m.middle = (b & SDL_BUTTON_MMASK) != 0;
                m.wheel = m_wheel;
                return m;
            }
            int padCount() const override { return 4; }
            PadState pad(int slot) const override
            {
                PadState s;
                if (slot < 0 || slot >= 4 || !m_pads[slot])
                    return s;
                SDL_Gamepad *p = m_pads[slot];
                s.connected = SDL_GamepadConnected(p);
                const char *nm = SDL_GetGamepadName(p);
                s.name = nm ? nm : "";
                switch (SDL_GetGamepadType(p))
                {
                case SDL_GAMEPAD_TYPE_PS3:
                case SDL_GAMEPAD_TYPE_PS4:
                case SDL_GAMEPAD_TYPE_PS5: s.kind = PadKind::PlayStation; break;
                case SDL_GAMEPAD_TYPE_XBOX360:
                case SDL_GAMEPAD_TYPE_XBOXONE: s.kind = PadKind::Xbox; break;
                case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_PRO:
                case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_LEFT:
                case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_RIGHT:
                case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_PAIR: s.kind = PadKind::Nintendo; break;
                default: s.kind = PadKind::Other; break;
                }
                auto bt = [&](PadButton b, SDL_GamepadButton g) { s.buttons[static_cast<int>(b)] = SDL_GetGamepadButton(p, g); };
                bt(PadButton::Cross, SDL_GAMEPAD_BUTTON_SOUTH);
                bt(PadButton::Circle, SDL_GAMEPAD_BUTTON_EAST);
                bt(PadButton::Square, SDL_GAMEPAD_BUTTON_WEST);
                bt(PadButton::Triangle, SDL_GAMEPAD_BUTTON_NORTH);
                bt(PadButton::L1, SDL_GAMEPAD_BUTTON_LEFT_SHOULDER);
                bt(PadButton::R1, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER);
                bt(PadButton::L3, SDL_GAMEPAD_BUTTON_LEFT_STICK);
                bt(PadButton::R3, SDL_GAMEPAD_BUTTON_RIGHT_STICK);
                bt(PadButton::Select, SDL_GAMEPAD_BUTTON_BACK);
                bt(PadButton::Start, SDL_GAMEPAD_BUTTON_START);
                bt(PadButton::Up, SDL_GAMEPAD_BUTTON_DPAD_UP);
                bt(PadButton::Down, SDL_GAMEPAD_BUTTON_DPAD_DOWN);
                bt(PadButton::Left, SDL_GAMEPAD_BUTTON_DPAD_LEFT);
                bt(PadButton::Right, SDL_GAMEPAD_BUTTON_DPAD_RIGHT);
                auto ax = [&](SDL_GamepadAxis a) { return std::max(-1.0f, SDL_GetGamepadAxis(p, a) / 32767.0f); };
                s.lx = ax(SDL_GAMEPAD_AXIS_LEFTX);
                s.ly = ax(SDL_GAMEPAD_AXIS_LEFTY);
                s.rx = ax(SDL_GAMEPAD_AXIS_RIGHTX);
                s.ry = ax(SDL_GAMEPAD_AXIS_RIGHTY);
                s.l2 = std::max(0.0f, ax(SDL_GAMEPAD_AXIS_LEFT_TRIGGER));
                s.r2 = std::max(0.0f, ax(SDL_GAMEPAD_AXIS_RIGHT_TRIGGER));
                s.buttons[static_cast<int>(PadButton::L2)] = s.l2 > 0.5f;
                s.buttons[static_cast<int>(PadButton::R2)] = s.r2 > 0.5f;
                return s;
            }
            bool rumble(int slot, float low, float high, uint32_t ms) override
            {
                if (slot < 0 || slot >= 4 || !m_pads[slot])
                    return false;
                auto u16 = [](float v) { return static_cast<Uint16>(std::clamp(v, 0.0f, 1.0f) * 65535.0f); };
                return SDL_RumbleGamepad(m_pads[slot], u16(low), u16(high), ms);
            }

            bool openAudio(const AudioDesc &d) override
            {
                closeAudio();
                SDL_AudioSpec spec{};
                spec.format = SDL_AUDIO_S16;
                spec.channels = d.channels;
                spec.freq = d.rate;
                m_audio = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, nullptr, nullptr);
                if (!m_audio)
                    return false;
                m_channels = d.channels;
                SDL_ResumeAudioStreamDevice(m_audio);
                return true;
            }
            void closeAudio() override
            {
                if (m_audio)
                    SDL_DestroyAudioStream(m_audio), m_audio = nullptr;
            }
            size_t pushAudio(const int16_t *samples, size_t frames) override
            {
                if (!m_audio)
                    return 0;
                if (frames)
                    SDL_PutAudioStreamData(m_audio, samples, static_cast<int>(frames * m_channels * sizeof(int16_t)));
                return queuedAudioFrames();
            }
            size_t queuedAudioFrames() const override
            {
                if (!m_audio)
                    return 0;
                const int bytes = SDL_GetAudioStreamQueued(m_audio);
                return bytes > 0 ? static_cast<size_t>(bytes) / (m_channels * sizeof(int16_t)) : 0;
            }

            uint64_t timeNs() const override { return SDL_GetTicksNS(); }
            std::string lastError() const override
            {
                const char *e = SDL_GetError();
                return e ? e : "";
            }
            std::string basePath() const override
            {
                const char *p = SDL_GetBasePath();
                return p ? p : "";
            }
            std::string prefPath() const override
            {
                char *p = SDL_GetPrefPath("sho", "SilentHillOrigins");
                std::string s = p ? p : "";
                SDL_free(p);
                return s;
            }
            std::string clipboardText() const override
            {
                char *t = SDL_GetClipboardText();
                std::string s = t ? t : "";
                SDL_free(t);
                return s;
            }
            void setClipboardText(const std::string &text) override { SDL_SetClipboardText(text.c_str()); }

        private:
            bool m_ok = false, m_quit = false;
            SDL_Window *m_window = nullptr;
            SDL_GLContext m_gl = nullptr;
            SDL_Gamepad *m_pads[4]{};
            SDL_AudioStream *m_audio = nullptr;
            int m_channels = 2;
            bool m_keys[static_cast<int>(Key::Count)]{};
            bool m_prevKeys[static_cast<int>(Key::Count)]{};
            float m_wheel = 0;
        };
    }

    Platform *get()
    {
        static Sdl3Platform *s_p = [] {
            auto *p = new Sdl3Platform();
            if (!p->ok())
            {
                delete p;
                return static_cast<Sdl3Platform *>(nullptr);
            }
            return p;
        }();
        return s_p;
    }
}
