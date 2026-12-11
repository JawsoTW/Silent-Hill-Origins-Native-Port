// sdl3_check (sho patch 4841): a small program that tries every piece of the SDL3 platform layer on this machine,
// so the swap off raylib can be checked per machine before the game uses it. It opens a window, lists the screens,
// pads and rumble, plays a short tone, and prints the clock and folders. Run it, press keys / buttons, Esc quits.
// Writes the same lines to sdl3_check.log next to the program.
#include "ps2x_platform.h"
#include "native/ps2x_clock.h"
#include <cmath>
#include <cstdio>
#include <cstdarg>
#include <cstdlib> // port 4843: atoi (llvm-mingw does not bring it in through <string>)
#include <string>
#include <vector>

using namespace ps2x::platform;

static FILE *g_log = nullptr;
static void say(const char *fmt, ...)
{
    char buf[1024];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    fputs(buf, stdout);
    fputc('\n', stdout);
    fflush(stdout);
    if (g_log) { fputs(buf, g_log); fputc('\n', g_log); fflush(g_log); }
}

int main(int argc, char **argv)
{
    int seconds = 20;
    for (int i = 1; i < argc; ++i)
        if (std::string(argv[i]) == "--seconds" && i + 1 < argc) seconds = std::atoi(argv[++i]);

    Platform *p = get();
    if (!p) { std::printf("sdl3_check: built without a platform\n"); return 1; }
    std::string base = p->basePath();
    g_log = std::fopen((base + "sdl3_check.log").c_str(), "w");
    say("[sdl3_check] platform %s", p->name());
    say("[sdl3_check] base path %s", base.c_str());
    say("[sdl3_check] pref path %s", p->prefPath().c_str());

    for (const DisplayInfo &d : p->displays())
        say("[sdl3_check] display '%s' %dx%d at %d,%d %.2f Hz", d.name.c_str(), d.width, d.height, d.x, d.y, d.refreshHz);

    WindowDesc wd;
    wd.title = "sdl3_check (Esc quits)";
    bool win = p->openWindow(wd);
    say("[sdl3_check] window %s%s", win ? "open" : "FAILED: ", win ? "" : p->lastError().c_str());
    if (win)
    {
        int w = 0, h = 0;
        p->windowSize(w, h);
        void *clear = p->glProcAddress("glClear");
        say("[sdl3_check] drawable %dx%d, glClear %s", w, h, clear ? "found" : "MISSING");
    }

    // tone: 440 Hz for 1 s at a quiet level
    AudioDesc ad;
    bool snd = p->openAudio(ad);
    say("[sdl3_check] sound %s (%d Hz, %d ch) %s", snd ? "open" : "FAILED", ad.rate, ad.channels, snd ? "" : p->lastError().c_str());
    if (snd)
    {
        std::vector<int16_t> tone(static_cast<size_t>(ad.rate) * ad.channels);
        for (int i = 0; i < ad.rate; ++i)
        {
            int16_t s = static_cast<int16_t>(3000.0 * std::sin(2.0 * 3.14159265358979 * 440.0 * i / ad.rate));
            for (int c = 0; c < ad.channels; ++c) tone[static_cast<size_t>(i) * ad.channels + c] = s;
        }
        size_t q = p->pushAudio(tone.data(), static_cast<size_t>(ad.rate));
        say("[sdl3_check] tone queued, %zu frames waiting", q);
    }

    // clear the window to a slow colour fade so it is plain the GL context draws
    using ClearColorFn = void (*)(float, float, float, float);
    using ClearFn = void (*)(unsigned);
    ClearColorFn glClearColor_ = win ? reinterpret_cast<ClearColorFn>(p->glProcAddress("glClearColor")) : nullptr;
    ClearFn glClear_ = win ? reinterpret_cast<ClearFn>(p->glProcAddress("glClear")) : nullptr;

    uint64_t t0 = p->timeNs();
    uint64_t lastReport = t0;
    bool padSeen[4]{};
    int frames = 0;
    bool clipDone = false;
    while (p->pumpEvents())
    {
        uint64_t now = p->timeNs();
        if (now - t0 > static_cast<uint64_t>(seconds) * 1000000000ull) break;
        if (p->keyPressed(Key::Escape)) break;
        for (int k = 1; k < static_cast<int>(Key::Count); ++k)
            if (p->keyPressed(static_cast<Key>(k))) say("[sdl3_check] key %d down", k);
        if (!clipDone)
        {
            p->setClipboardText("sdl3_check");
            say("[sdl3_check] clipboard round trip %s", p->clipboardText() == "sdl3_check" ? "ok" : "differs");
            clipDone = true;
        }
        for (int s = 0; s < p->padCount() && s < 4; ++s)
        {
            PadState ps = p->pad(s);
            if (ps.connected && !padSeen[s])
            {
                padSeen[s] = true;
                bool r = p->rumble(s, 0.5f, 0.5f, 300);
                say("[sdl3_check] pad %d '%s' kind %d, rumble %s", s, ps.name.c_str(), static_cast<int>(ps.kind),
                    r ? "ok" : "not supported");
            }
            if (!ps.connected) padSeen[s] = false;
            for (int b = 0; b < static_cast<int>(PadButton::Count); ++b)
                if (ps.buttons[b] && frames % 30 == 0) say("[sdl3_check] pad %d button %d held", s, b);
        }
        if (win)
        {
            if (glClearColor_ && glClear_)
            {
                float t = static_cast<float>((now - t0) % 4000000000ull) / 4000000000.0f;
                glClearColor_(0.3f + 0.3f * std::sin(6.2831853f * t), 0.05f, 0.05f, 1.0f);
                glClear_(0x00004000u); // GL_COLOR_BUFFER_BIT
            }
            p->swapBuffers();
        }
        ++frames;
        if (now - lastReport >= 1000000000ull)
        {
            say("[sdl3_check] %llu ms, %d frames, sound waiting %zu frames",
                static_cast<unsigned long long>((now - t0) / 1000000ull), frames, snd ? p->queuedAudioFrames() : 0);
            lastReport = now;
        }
    }
    say("[sdl3_check] done after %d frames", frames);
    if (snd) p->closeAudio();
    if (win) p->closeWindow();
    if (g_log) std::fclose(g_log);
    return 0;
}
