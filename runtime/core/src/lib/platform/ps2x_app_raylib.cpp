// port 6610: the window / input / sound-device layer's raylib backend (see ps2x_app.h): each call is the raylib call
// the game made before, with the same arguments. Port 6613: Vita / Android builds only (PC: ps2x_app_sdl3.cpp).
#include "ps2x_app.h"
#include "raylib.h"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <type_traits>

namespace app = ps2x::app;
namespace gfx = ps2x::gfx;

namespace
{
template <class To, class From> inline To gfxAs6610b(const From &f)
{
    static_assert(sizeof(To) == sizeof(From) && std::is_trivially_copyable<From>::value, "app type layout");
    To t;
    std::memcpy(&t, &f, sizeof t);
    return t;
}
static_assert(sizeof(app::Wave) == sizeof(::Wave) && offsetof(app::Wave, data) == offsetof(::Wave, data), "Wave");
static_assert(sizeof(app::Sound) == sizeof(::Sound) && offsetof(app::Sound, frameCount) == offsetof(::Sound, frameCount), "Sound");
static_assert(sizeof(app::AudioStream) == sizeof(::AudioStream) && offsetof(app::AudioStream, channels) == offsetof(::AudioStream, channels), "AudioStream");
} // namespace

const char *app::backendName() { return "raylib"; }

bool app::IsKeyPressed(int key) { return ::IsKeyPressed(key); }
bool app::IsKeyPressedRepeat(int key) { return ::IsKeyPressedRepeat(key); }
bool app::IsKeyDown(int key) { return ::IsKeyDown(key); }
int app::GetScreenWidth() { return ::GetScreenWidth(); }
int app::GetScreenHeight() { return ::GetScreenHeight(); }
void *app::MemAlloc(unsigned int size) { return ::MemAlloc(size); }
void app::MemFree(void * ptr) { ::MemFree(ptr); }
double app::GetTime() { return ::GetTime(); }
bool app::IsMouseButtonPressed(int button) { return ::IsMouseButtonPressed(button); }
bool app::IsMouseButtonDown(int button) { return ::IsMouseButtonDown(button); }
float app::GetMouseWheelMove() { return ::GetMouseWheelMove(); }
gfx::Vector2 app::GetMousePosition() { return gfxAs6610b<gfx::Vector2>(::GetMousePosition()); }
bool app::IsCursorOnScreen() { return ::IsCursorOnScreen(); }
void app::HideCursor() { ::HideCursor(); }
void app::ShowCursor() { ::ShowCursor(); }
bool app::IsAudioDeviceReady() { return ::IsAudioDeviceReady(); }
void app::InitAudioDevice() { ::InitAudioDevice(); }
void app::CloseAudioDevice() { ::CloseAudioDevice(); }
void app::SetAudioStreamBufferSizeDefault(int size) { ::SetAudioStreamBufferSizeDefault(size); }
app::AudioStream app::LoadAudioStream(unsigned int sampleRate, unsigned int sampleSize, unsigned int channels) { return gfxAs6610b<app::AudioStream>(::LoadAudioStream(sampleRate, sampleSize, channels)); }
void app::SetAudioStreamCallback(app::AudioStream stream, app::AudioCallback callback) { ::SetAudioStreamCallback(gfxAs6610b<::AudioStream>(stream), reinterpret_cast<::AudioCallback>(callback)); }
void app::PlayAudioStream(app::AudioStream stream) { ::PlayAudioStream(gfxAs6610b<::AudioStream>(stream)); }
void app::StopAudioStream(app::AudioStream stream) { ::StopAudioStream(gfxAs6610b<::AudioStream>(stream)); }
void app::UnloadAudioStream(app::AudioStream stream) { ::UnloadAudioStream(gfxAs6610b<::AudioStream>(stream)); }
void app::InitWindow(int width, int height, const char * title) { ::InitWindow(width, height, title); }
bool app::WindowShouldClose() { return ::WindowShouldClose(); }
void app::CloseWindow() { ::CloseWindow(); }
bool app::IsWindowReady() { return ::IsWindowReady(); }
bool app::IsWindowFocused() { return ::IsWindowFocused(); }
bool app::IsWindowMinimized() { return ::IsWindowMinimized(); }
bool app::IsWindowState(unsigned int flag) { return ::IsWindowState(flag); }
void app::SetWindowState(unsigned int flags) { ::SetWindowState(flags); }
void app::ClearWindowState(unsigned int flags) { ::ClearWindowState(flags); }
void app::SetWindowSize(int width, int height) { ::SetWindowSize(width, height); }
void app::SetWindowPosition(int x, int y) { ::SetWindowPosition(x, y); }
void app::MinimizeWindow() { ::MinimizeWindow(); }
void app::ToggleFullscreen() { ::ToggleFullscreen(); }
void app::ToggleBorderlessWindowed() { ::ToggleBorderlessWindowed(); }
void app::SetTargetFPS(int fps) { ::SetTargetFPS(fps); }
void app::SetConfigFlags(unsigned int flags) { ::SetConfigFlags(flags); }
void app::SetExitKey(int key) { ::SetExitKey(key); }
void app::SetTraceLogLevel(int logLevel) { ::SetTraceLogLevel(logLevel); }
void app::PollInputEvents() { ::PollInputEvents(); }
int app::GetCurrentMonitor() { return ::GetCurrentMonitor(); }
gfx::Vector2 app::GetMonitorPosition(int monitor) { return gfxAs6610b<gfx::Vector2>(::GetMonitorPosition(monitor)); }
int app::GetMonitorWidth(int monitor) { return ::GetMonitorWidth(monitor); }
int app::GetMonitorHeight(int monitor) { return ::GetMonitorHeight(monitor); }
const char *app::GetApplicationDirectory() { return ::GetApplicationDirectory(); }
int app::GetRandomValue(int min, int max) { return ::GetRandomValue(min, max); }
unsigned char *app::CompressData(const unsigned char * data, int dataSize, int * compDataSize) { return ::CompressData(data, dataSize, compDataSize); }
unsigned char *app::DecompressData(const unsigned char * compData, int compDataSize, int * dataSize) { return ::DecompressData(compData, compDataSize, dataSize); }
void app::SetClipboardText(const char * text) { ::SetClipboardText(text); }
app::Wave app::LoadWaveFromMemory(const char * fileType, const unsigned char * fileData, int dataSize) { return gfxAs6610b<app::Wave>(::LoadWaveFromMemory(fileType, fileData, dataSize)); }
void app::UnloadWave(app::Wave wave) { ::UnloadWave(gfxAs6610b<::Wave>(wave)); }
app::Sound app::LoadSoundFromWave(app::Wave wave) { return gfxAs6610b<app::Sound>(::LoadSoundFromWave(gfxAs6610b<::Wave>(wave))); }
void app::UnloadSound(app::Sound sound) { ::UnloadSound(gfxAs6610b<::Sound>(sound)); }
void app::PlaySound(app::Sound sound) { ::PlaySound(gfxAs6610b<::Sound>(sound)); }
void app::StopSound(app::Sound sound) { ::StopSound(gfxAs6610b<::Sound>(sound)); }
bool app::IsSoundPlaying(app::Sound sound) { return ::IsSoundPlaying(gfxAs6610b<::Sound>(sound)); }
void app::SetSoundPitch(app::Sound sound, float pitch) { ::SetSoundPitch(gfxAs6610b<::Sound>(sound), pitch); }
void app::SetSoundVolume(app::Sound sound, float volume) { ::SetSoundVolume(gfxAs6610b<::Sound>(sound), volume); }
bool app::IsGamepadAvailable(int gamepad) { return ::IsGamepadAvailable(gamepad); }
const char *app::GetGamepadName(int gamepad) { return ::GetGamepadName(gamepad); }
bool app::IsGamepadButtonDown(int gamepad, int button) { return ::IsGamepadButtonDown(gamepad, button); }
bool app::IsGamepadButtonPressed(int gamepad, int button) { return ::IsGamepadButtonPressed(gamepad, button); } // (port 6613)
int app::GetKeyPressed() { return ::GetKeyPressed(); }
gfx::Vector2 app::GetWindowScaleDPI() { return gfxAs6610b<gfx::Vector2>(::GetWindowScaleDPI()); }
void app::SetWindowMinSize(int width, int height) { ::SetWindowMinSize(width, height); }
float app::GetGamepadAxisMovement(int gamepad, int axis) { return ::GetGamepadAxisMovement(gamepad, axis); }

// port 7609: the frame cap at the game's rate is the SDL3 window's only (here: nothing)
void ps2xSetNewestFrame7609(uint64_t (*)()) {}
