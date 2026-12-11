// port 6610: the window, keyboard, mouse, clock and sound-device calls the game makes, behind one layer (renderer
// choices, 6600s). With ps2x::gfx (drawing) this is everything the game took from raylib. Names, arguments and
// values are raylib 5.5's. Port 6613: on PC the backend is our own SDL3 code (ps2x_app_sdl3.cpp), raylib is gone
// from the build; ps2x_app_raylib.cpp (each call handed to raylib) is kept for the Vita / Android builds only.
#pragma once
#if defined(PlaySound)
#error "windows.h renames PlaySound (A/W): keep windows.h out of files that use this header, as with raylib"
#endif
#include "../gfx/ps2x_gfx.h"

namespace ps2x::app
{
namespace gfx = ps2x::gfx;

// raylib's keyboard, mouse, gamepad, window-flag and log-level constants, with their values
inline constexpr int FLAG_BORDERLESS_WINDOWED_MODE = 32768;
inline constexpr int FLAG_FULLSCREEN_MODE = 2;
inline constexpr int FLAG_INTERLACED_HINT = 65536;
inline constexpr int FLAG_MSAA_4X_HINT = 32;
inline constexpr int FLAG_VSYNC_HINT = 64;
inline constexpr int FLAG_WINDOW_ALWAYS_RUN = 256;
inline constexpr int FLAG_WINDOW_HIDDEN = 128;
inline constexpr int FLAG_WINDOW_HIGHDPI = 8192;
inline constexpr int FLAG_WINDOW_MAXIMIZED = 1024;
inline constexpr int FLAG_WINDOW_MINIMIZED = 512;
inline constexpr int FLAG_WINDOW_MOUSE_PASSTHROUGH = 16384;
inline constexpr int FLAG_WINDOW_RESIZABLE = 4;
inline constexpr int FLAG_WINDOW_TOPMOST = 4096;
inline constexpr int FLAG_WINDOW_TRANSPARENT = 16;
inline constexpr int FLAG_WINDOW_UNDECORATED = 8;
inline constexpr int FLAG_WINDOW_UNFOCUSED = 2048;
inline constexpr int GAMEPAD_AXIS_LEFT_TRIGGER = 4;
inline constexpr int GAMEPAD_AXIS_LEFT_X = 0;
inline constexpr int GAMEPAD_AXIS_LEFT_Y = 1;
inline constexpr int GAMEPAD_AXIS_RIGHT_TRIGGER = 5;
inline constexpr int GAMEPAD_AXIS_RIGHT_X = 2;
inline constexpr int GAMEPAD_AXIS_RIGHT_Y = 3;
inline constexpr int GAMEPAD_BUTTON_LEFT_FACE_DOWN = 3;
inline constexpr int GAMEPAD_BUTTON_LEFT_FACE_LEFT = 4;
inline constexpr int GAMEPAD_BUTTON_LEFT_FACE_RIGHT = 2;
inline constexpr int GAMEPAD_BUTTON_LEFT_FACE_UP = 1;
inline constexpr int GAMEPAD_BUTTON_LEFT_THUMB = 16;
inline constexpr int GAMEPAD_BUTTON_LEFT_TRIGGER_1 = 9;
inline constexpr int GAMEPAD_BUTTON_LEFT_TRIGGER_2 = 10;
inline constexpr int GAMEPAD_BUTTON_MIDDLE = 14;
inline constexpr int GAMEPAD_BUTTON_MIDDLE_LEFT = 13;
inline constexpr int GAMEPAD_BUTTON_MIDDLE_RIGHT = 15;
inline constexpr int GAMEPAD_BUTTON_RIGHT_FACE_DOWN = 7;
inline constexpr int GAMEPAD_BUTTON_RIGHT_FACE_LEFT = 8;
inline constexpr int GAMEPAD_BUTTON_RIGHT_FACE_RIGHT = 6;
inline constexpr int GAMEPAD_BUTTON_RIGHT_FACE_UP = 5;
inline constexpr int GAMEPAD_BUTTON_RIGHT_THUMB = 17;
inline constexpr int GAMEPAD_BUTTON_RIGHT_TRIGGER_1 = 11;
inline constexpr int GAMEPAD_BUTTON_RIGHT_TRIGGER_2 = 12;
inline constexpr int GAMEPAD_BUTTON_UNKNOWN = 0;
inline constexpr int KEY_A = 65;
inline constexpr int KEY_APOSTROPHE = 39;
inline constexpr int KEY_B = 66;
inline constexpr int KEY_BACK = 4;
inline constexpr int KEY_BACKSLASH = 92;
inline constexpr int KEY_BACKSPACE = 259;
inline constexpr int KEY_C = 67;
inline constexpr int KEY_CAPS_LOCK = 280;
inline constexpr int KEY_COMMA = 44;
inline constexpr int KEY_D = 68;
inline constexpr int KEY_DELETE = 261;
inline constexpr int KEY_DOWN = 264;
inline constexpr int KEY_E = 69;
inline constexpr int KEY_EIGHT = 56;
inline constexpr int KEY_END = 269;
inline constexpr int KEY_ENTER = 257;
inline constexpr int KEY_EQUAL = 61;
inline constexpr int KEY_ESCAPE = 256;
inline constexpr int KEY_F = 70;
inline constexpr int KEY_F1 = 290;
inline constexpr int KEY_F10 = 299;
inline constexpr int KEY_F11 = 300;
inline constexpr int KEY_F12 = 301;
inline constexpr int KEY_F2 = 291;
inline constexpr int KEY_F3 = 292;
inline constexpr int KEY_F4 = 293;
inline constexpr int KEY_F5 = 294;
inline constexpr int KEY_F6 = 295;
inline constexpr int KEY_F7 = 296;
inline constexpr int KEY_F8 = 297;
inline constexpr int KEY_F9 = 298;
inline constexpr int KEY_FIVE = 53;
inline constexpr int KEY_FOUR = 52;
inline constexpr int KEY_G = 71;
inline constexpr int KEY_GRAVE = 96;
inline constexpr int KEY_H = 72;
inline constexpr int KEY_HOME = 268;
inline constexpr int KEY_I = 73;
inline constexpr int KEY_INSERT = 260;
inline constexpr int KEY_J = 74;
inline constexpr int KEY_K = 75;
inline constexpr int KEY_KB_MENU = 348;
inline constexpr int KEY_KP_0 = 320;
inline constexpr int KEY_KP_1 = 321;
inline constexpr int KEY_KP_2 = 322;
inline constexpr int KEY_KP_3 = 323;
inline constexpr int KEY_KP_4 = 324;
inline constexpr int KEY_KP_5 = 325;
inline constexpr int KEY_KP_6 = 326;
inline constexpr int KEY_KP_7 = 327;
inline constexpr int KEY_KP_8 = 328;
inline constexpr int KEY_KP_9 = 329;
inline constexpr int KEY_KP_ADD = 334;
inline constexpr int KEY_KP_DECIMAL = 330;
inline constexpr int KEY_KP_DIVIDE = 331;
inline constexpr int KEY_KP_ENTER = 335;
inline constexpr int KEY_KP_EQUAL = 336;
inline constexpr int KEY_KP_MULTIPLY = 332;
inline constexpr int KEY_KP_SUBTRACT = 333;
inline constexpr int KEY_L = 76;
inline constexpr int KEY_LEFT = 263;
inline constexpr int KEY_LEFT_ALT = 342;
inline constexpr int KEY_LEFT_BRACKET = 91;
inline constexpr int KEY_LEFT_CONTROL = 341;
inline constexpr int KEY_LEFT_SHIFT = 340;
inline constexpr int KEY_LEFT_SUPER = 343;
inline constexpr int KEY_M = 77;
inline constexpr int KEY_MENU = 5;
inline constexpr int KEY_MINUS = 45;
inline constexpr int KEY_N = 78;
inline constexpr int KEY_NINE = 57;
inline constexpr int KEY_NULL = 0;
inline constexpr int KEY_NUM_LOCK = 282;
inline constexpr int KEY_O = 79;
inline constexpr int KEY_ONE = 49;
inline constexpr int KEY_P = 80;
inline constexpr int KEY_PAGE_DOWN = 267;
inline constexpr int KEY_PAGE_UP = 266;
inline constexpr int KEY_PAUSE = 284;
inline constexpr int KEY_PERIOD = 46;
inline constexpr int KEY_PRINT_SCREEN = 283;
inline constexpr int KEY_Q = 81;
inline constexpr int KEY_R = 82;
inline constexpr int KEY_RIGHT = 262;
inline constexpr int KEY_RIGHT_ALT = 346;
inline constexpr int KEY_RIGHT_BRACKET = 93;
inline constexpr int KEY_RIGHT_CONTROL = 345;
inline constexpr int KEY_RIGHT_SHIFT = 344;
inline constexpr int KEY_RIGHT_SUPER = 347;
inline constexpr int KEY_S = 83;
inline constexpr int KEY_SCROLL_LOCK = 281;
inline constexpr int KEY_SEMICOLON = 59;
inline constexpr int KEY_SEVEN = 55;
inline constexpr int KEY_SIX = 54;
inline constexpr int KEY_SLASH = 47;
inline constexpr int KEY_SPACE = 32;
inline constexpr int KEY_T = 84;
inline constexpr int KEY_TAB = 258;
inline constexpr int KEY_THREE = 51;
inline constexpr int KEY_TWO = 50;
inline constexpr int KEY_U = 85;
inline constexpr int KEY_UP = 265;
inline constexpr int KEY_V = 86;
inline constexpr int KEY_VOLUME_DOWN = 25;
inline constexpr int KEY_VOLUME_UP = 24;
inline constexpr int KEY_W = 87;
inline constexpr int KEY_X = 88;
inline constexpr int KEY_Y = 89;
inline constexpr int KEY_Z = 90;
inline constexpr int KEY_ZERO = 48;
// port 7914 (not raylib's): the Japanese (JIS) keyboard's own keys and the ISO keyboards' extra key left of Z
inline constexpr int KEY_JP_RO = 400;       // ろ / _ (right of /, SDL INTERNATIONAL1)
inline constexpr int KEY_JP_KANA = 401;     // カタカナ / ひらがな (INTERNATIONAL2)
inline constexpr int KEY_JP_YEN = 402;      // ¥ / | (INTERNATIONAL3)
inline constexpr int KEY_JP_HENKAN = 403;   // 変換 (INTERNATIONAL4)
inline constexpr int KEY_JP_MUHENKAN = 404; // 無変換 (INTERNATIONAL5)
inline constexpr int KEY_ISO_BACKSLASH = 405; // < > (or \ |) left of Z on ISO keyboards (NONUSBACKSLASH)
inline constexpr int LOG_ALL = 0;
inline constexpr int LOG_DEBUG = 2;
inline constexpr int LOG_ERROR = 5;
inline constexpr int LOG_FATAL = 6;
inline constexpr int LOG_INFO = 3;
inline constexpr int LOG_NONE = 7;
inline constexpr int LOG_TRACE = 1;
inline constexpr int LOG_WARNING = 4;
inline constexpr int MOUSE_BUTTON_BACK = 6;
inline constexpr int MOUSE_BUTTON_EXTRA = 4;
inline constexpr int MOUSE_BUTTON_FORWARD = 5;
inline constexpr int MOUSE_BUTTON_LEFT = 0;
inline constexpr int MOUSE_BUTTON_MIDDLE = 2;
inline constexpr int MOUSE_BUTTON_RIGHT = 1;
inline constexpr int MOUSE_BUTTON_SIDE = 3;
inline constexpr int MOUSE_CURSOR_ARROW = 1;
inline constexpr int MOUSE_CURSOR_CROSSHAIR = 3;
inline constexpr int MOUSE_CURSOR_DEFAULT = 0;
inline constexpr int MOUSE_CURSOR_IBEAM = 2;
inline constexpr int MOUSE_CURSOR_NOT_ALLOWED = 10;
inline constexpr int MOUSE_CURSOR_POINTING_HAND = 4;
inline constexpr int MOUSE_CURSOR_RESIZE_ALL = 9;
inline constexpr int MOUSE_CURSOR_RESIZE_EW = 5;
inline constexpr int MOUSE_CURSOR_RESIZE_NESW = 8;
inline constexpr int MOUSE_CURSOR_RESIZE_NS = 6;
inline constexpr int MOUSE_CURSOR_RESIZE_NWSE = 7;
inline constexpr int MOUSE_LEFT_BUTTON = 0;
inline constexpr int MOUSE_RIGHT_BUTTON = 1;
inline constexpr int MOUSE_MIDDLE_BUTTON = 2;

struct AudioStream // (raylib's layout: its own buffers)
{
    void *buffer, *processor;
    unsigned int sampleRate, sampleSize, channels;
};
struct Wave // (raylib's layout)
{
    unsigned int frameCount, sampleRate, sampleSize, channels;
    void *data;
};
struct Sound // (raylib's layout)
{
    AudioStream stream;
    unsigned int frameCount;
};
typedef void (*AudioCallback)(void *bufferData, unsigned int frames);

const char *backendName(); // ("SDL3 (own code)"; "raylib" on Vita / Android)

bool IsKeyPressed(int key);
bool IsKeyPressedRepeat(int key);
bool IsKeyDown(int key);
int GetScreenWidth();
int GetScreenHeight();
void * MemAlloc(unsigned int size);
void MemFree(void *ptr);
double GetTime();
bool IsMouseButtonPressed(int button);
bool IsMouseButtonDown(int button);
float GetMouseWheelMove();
gfx::Vector2 GetMousePosition();
bool IsCursorOnScreen();
void HideCursor();
void ShowCursor();
bool IsAudioDeviceReady();
void InitAudioDevice();
void CloseAudioDevice();
void SetAudioStreamBufferSizeDefault(int size);
AudioStream LoadAudioStream(unsigned int sampleRate, unsigned int sampleSize, unsigned int channels);
void SetAudioStreamCallback(AudioStream stream, AudioCallback callback);
void PlayAudioStream(AudioStream stream);
void StopAudioStream(AudioStream stream);
void UnloadAudioStream(AudioStream stream);
void InitWindow(int width, int height, const char *title);
bool WindowShouldClose();
void CloseWindow();
bool IsWindowReady();
bool IsWindowFocused();
bool IsWindowMinimized();
bool IsWindowState(unsigned int flag);
void SetWindowState(unsigned int flags);
void ClearWindowState(unsigned int flags);
void SetWindowSize(int width, int height);
void SetWindowPosition(int x, int y);
void MinimizeWindow();
void ToggleFullscreen();
void ToggleBorderlessWindowed();
void SetTargetFPS(int fps);
void SetConfigFlags(unsigned int flags);
void SetExitKey(int key);
void SetTraceLogLevel(int logLevel);
void PollInputEvents();
int GetCurrentMonitor();
gfx::Vector2 GetMonitorPosition(int monitor);
int GetMonitorWidth(int monitor);
int GetMonitorHeight(int monitor);
const char * GetApplicationDirectory();
int GetRandomValue(int min, int max);
unsigned char * CompressData(const unsigned char *data, int dataSize, int *compDataSize);
unsigned char * DecompressData(const unsigned char *compData, int compDataSize, int *dataSize);
void SetClipboardText(const char *text);
Wave LoadWaveFromMemory(const char *fileType, const unsigned char *fileData, int dataSize);
void UnloadWave(Wave wave);
Sound LoadSoundFromWave(Wave wave);
void UnloadSound(Sound sound);
void PlaySound(Sound sound);
void StopSound(Sound sound);
bool IsSoundPlaying(Sound sound);
void SetSoundPitch(Sound sound, float pitch);
void SetSoundVolume(Sound sound, float volume);
bool IsGamepadAvailable(int gamepad);
const char * GetGamepadName(int gamepad);
bool IsGamepadButtonDown(int gamepad, int button);
float GetGamepadAxisMovement(int gamepad, int axis);
// port 6613: for the launcher (it used raylib directly before)
bool IsGamepadButtonPressed(int gamepad, int button);
int GetKeyPressed();
gfx::Vector2 GetWindowScaleDPI();
void SetWindowMinSize(int width, int height);
} // namespace ps2x::app
