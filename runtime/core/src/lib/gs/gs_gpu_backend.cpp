// GS drawing on the GPU (sho patch 0049); see gs_gpu_backend.h.
#include "runtime/gs/gs_gpu_backend.h"
#include "ps2x_debug_tools.h" // port 6404: debug / test switches need debug\sho_debug.dll
#include "runtime/gs/gs_flashlight.h"
#include "runtime/gs/ps2_gs_common.h"
#include "runtime/gs/ps2_gs_memory.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <iostream>
#include <map>
#include <mutex>
#include <string>
#include <vector>

#include "runtime/ps2x_ui2d.h" // sho patch 0173

// sho patch 0176: the game call chain of the GS work running on this thread (gs_tricks.inc, gs_tricks=1 only)
extern std::atomic<bool> g_ps2xGsTricks;
extern thread_local std::array<uint32_t, 6> t_ps2xGsIssuer;
extern const char *(*g_ps2xGsTricksName)(uint32_t addr, uint32_t *offset);
// sho patch 0179: which thread asks for the picture (ps2_vif1_interpreter.cpp)
extern thread_local bool t_ps2xGfxThread;
bool ps2xGsThreadEnabled();
bool ps2xLibrwAlone(); // sho patch 0188 (ps2_runtime.cpp): RENDERER = LIBRW ALONE: nothing drawn here
// sho-decomp-clean port 3205: false while nothing shows the GS picture (librw's picture fills the window, no F3, F9,
// F11 or GS box): Present then hands the 2D to librw as before but makes no picture, so the GL thread doesn't copy GS
// memory back and wait for the GPU, and the window thread doesn't convert it. Set by the window every frame
// (ps2_runtime.cpp). GS memory and the drawing are untouched.
std::atomic<bool> g_ps2xGsPictureWanted{true};
// sho-decomp-clean port 3206: true while the GS picture is only the small PS2RECOMP box (GPU + LIBRW, librw main, no
// F9 / F11): it is made every 4th present (PS2X_GS_BOX_EVERY=N, 1 = every one), its GPU copy started the present
// before, so it never waits. Set by the window every frame (ps2_runtime.cpp).
std::atomic<bool> g_ps2xGsPictureBoxOnly{false};
bool ps2xGameTexturesOff(); // sho patch 0145 (ps2_runtime.cpp): F7/F8's Textures switched off

using namespace GSInternal;

// ============================================================================ OpenGL, loaded by hand
// (raylib's loader only covers GL 3.3; this needs 4.5 compute and keeps to its own context)
namespace
{
#if defined(_WIN32)
#define GSGL_APIENTRY __stdcall
#else
#define GSGL_APIENTRY
#endif
    using GLenum = unsigned int;
    using GLuint = unsigned int;
    using GLint = int;
    using GLsizei = int;
    using GLboolean = unsigned char;
    using GLbitfield = unsigned int;
    using GLchar = char;
    using GLsizeiptr = std::ptrdiff_t;
    using GLintptr = std::ptrdiff_t;
    using GLubyte = unsigned char;
    using GLsync = void *;    // sho patch 0179
    using GLuint64 = unsigned long long;

    constexpr GLenum GL_COMPUTE_SHADER = 0x91B9;
    constexpr GLenum GL_COMPILE_STATUS = 0x8B81;
    constexpr GLenum GL_LINK_STATUS = 0x8B82;
    constexpr GLenum GL_SHADER_STORAGE_BUFFER = 0x90D2;
    // sho patch 0179: the picture's GS memory copied on the GPU into a read-back buffer, picked up a frame later
    constexpr GLenum GL_COPY_READ_BUFFER = 0x8F36, GL_COPY_WRITE_BUFFER = 0x8F37, GL_STREAM_READ = 0x88E1,
                     GL_SYNC_GPU_COMMANDS_COMPLETE = 0x9117, GL_TIMEOUT_EXPIRED = 0x911B, GL_WAIT_FAILED = 0x911D;
    constexpr GLbitfield GL_SYNC_FLUSH_COMMANDS_BIT = 0x1;
    constexpr GLenum GL_DYNAMIC_DRAW = 0x88E8;
    constexpr GLenum GL_STREAM_DRAW = 0x88E0;
    constexpr GLenum GL_DYNAMIC_READ = 0x88E9;
    constexpr GLbitfield GL_SHADER_STORAGE_BARRIER_BIT = 0x00002000;
    constexpr GLbitfield GL_BUFFER_UPDATE_BARRIER_BIT = 0x00000200;
    constexpr GLbitfield GL_ALL_BARRIER_BITS = 0xFFFFFFFF;
    constexpr GLenum GL_VERSION = 0x1F02;
    constexpr GLenum GL_RENDERER = 0x1F01;
    constexpr GLenum GL_VENDOR = 0x1F00; // sho patch 1091
    // sho patch 0070
    constexpr GLenum GL_TEXTURE_2D = 0x0DE1, GL_RGBA8 = 0x8058, GL_TEXTURE_MIN_FILTER = 0x2801, GL_TEXTURE_MAG_FILTER = 0x2800,
                     GL_LINEAR = 0x2601, GL_TEXTURE_WRAP_S = 0x2802, GL_TEXTURE_WRAP_T = 0x2803, GL_CLAMP_TO_EDGE = 0x812F,
                     GL_WRITE_ONLY = 0x88B9;

    struct GL
    {
        GLuint(GSGL_APIENTRY *CreateShader)(GLenum);
        void(GSGL_APIENTRY *ShaderSource)(GLuint, GLsizei, const GLchar *const *, const GLint *);
        void(GSGL_APIENTRY *CompileShader)(GLuint);
        void(GSGL_APIENTRY *GetShaderiv)(GLuint, GLenum, GLint *);
        void(GSGL_APIENTRY *GetShaderInfoLog)(GLuint, GLsizei, GLsizei *, GLchar *);
        GLuint(GSGL_APIENTRY *CreateProgram)();
        void(GSGL_APIENTRY *AttachShader)(GLuint, GLuint);
        void(GSGL_APIENTRY *LinkProgram)(GLuint);
        void(GSGL_APIENTRY *MaxShaderCompilerThreads)(GLuint) = nullptr; // sho patch 0116 (optional)
        void(GSGL_APIENTRY *GetProgramiv)(GLuint, GLenum, GLint *);
        void(GSGL_APIENTRY *GetProgramInfoLog)(GLuint, GLsizei, GLsizei *, GLchar *);
        void(GSGL_APIENTRY *UseProgram)(GLuint);
        void(GSGL_APIENTRY *GenBuffers)(GLsizei, GLuint *);
        void(GSGL_APIENTRY *BindBuffer)(GLenum, GLuint);
        void(GSGL_APIENTRY *BufferData)(GLenum, GLsizeiptr, const void *, GLenum);
        void(GSGL_APIENTRY *BufferSubData)(GLenum, GLintptr, GLsizeiptr, const void *);
        void(GSGL_APIENTRY *GetBufferSubData)(GLenum, GLintptr, GLsizeiptr, void *);
        void(GSGL_APIENTRY *BindBufferBase)(GLenum, GLuint, GLuint);
        void(GSGL_APIENTRY *DispatchCompute)(GLuint, GLuint, GLuint);
        void(GSGL_APIENTRY *MemBarrier)(GLbitfield);
        void(GSGL_APIENTRY *Finish)();
        void(GSGL_APIENTRY *Flush)();
        GLenum(GSGL_APIENTRY *GetError)();
        const GLubyte *(GSGL_APIENTRY *GetString)(GLenum);
        // sho patch 0070
        void(GSGL_APIENTRY *GenTextures)(GLsizei, GLuint *);
        void(GSGL_APIENTRY *DeleteTextures)(GLsizei, const GLuint *);
        void(GSGL_APIENTRY *BindTexture)(GLenum, GLuint);
        void(GSGL_APIENTRY *TexStorage2D)(GLenum, GLsizei, GLenum, GLsizei, GLsizei);
        void(GSGL_APIENTRY *TexParameteri)(GLenum, GLenum, GLint);
        void(GSGL_APIENTRY *BindImageTexture)(GLuint, GLuint, GLint, GLboolean, GLint, GLenum, GLenum);
        // sho patch 0092: the shader cache (optional)
        void(GSGL_APIENTRY *ProgramParameteri)(GLuint, GLenum, GLint);
        void(GSGL_APIENTRY *GetProgramBinary)(GLuint, GLsizei, GLsizei *, GLenum *, void *);
        void(GSGL_APIENTRY *ProgramBinary)(GLuint, GLenum, const void *, GLsizei);
        void(GSGL_APIENTRY *DeleteProgram)(GLuint);
        void(GSGL_APIENTRY *DeleteShader)(GLuint);
        // sho patch 0179 (optional: without them the picture is read back as before)
        void(GSGL_APIENTRY *CopyBufferSubData)(GLenum, GLenum, GLintptr, GLintptr, GLsizeiptr) = nullptr;
        void(GSGL_APIENTRY *Uniform1ui)(GLint, GLuint) = nullptr; // sho patch 1097 (optional)
        GLsync(GSGL_APIENTRY *FenceSync)(GLenum, GLbitfield) = nullptr;
        GLenum(GSGL_APIENTRY *ClientWaitSync)(GLsync, GLbitfield, GLuint64) = nullptr;
        void(GSGL_APIENTRY *DeleteSync)(GLsync) = nullptr;
    };
    constexpr GLenum GL_PROGRAM_BINARY_RETRIEVABLE_HINT = 0x8257, GL_PROGRAM_BINARY_LENGTH = 0x8741;

    GSGpuContextHooks s_hooks;
}

void GSGpuSetContextHooks(const GSGpuContextHooks &hooks) { s_hooks = hooks; }

// ---- sho patch 0070: hi-res scale (host -> backend) and the hi-res picture (GL thread -> host)
namespace
{
    std::mutex s_hiScaleMutex;
    float s_hiWantSx = 1.0f, s_hiWantSy = 1.0f;
    std::chrono::steady_clock::time_point s_hiWantSince{};
    std::mutex s_hiFrameMutex;
    GSGpuHiResFrame s_hiFrame;
    std::atomic<uint32_t> s_hiWantRows{0}; // sho patch 0075: the rows of it that are the picture
    std::atomic<uint64_t> s_hiWanted{0}; // serial of the hi-res picture the last presentation wants (0: none)
    // sho patch 0173: the size the picture is shown at on the screen (GSGpuSetHiResOutput; 0: as drawn), and the
    // shown picture's rows per hi-res row (for s_hiWantRows)
    std::atomic<uint32_t> s_hiOutW{0}, s_hiOutH{0};
    std::atomic<float> s_hiOutPerRow{1.0f};
    // sho patch 0173: hi-res drawn at a whole number of hi-res pixels per PS2 pixel, the same across and down, and
    // scaled to the shown size by area (PS2X_HIRES_EVEN=0: 0070's way, the shown size's own fractions)
    bool hiResEven()
    {
        static const bool on = []
        {
            const char *e = std::getenv("PS2X_HIRES_EVEN");
            return !(e && e[0] == '0');
        }();
        return on;
    }
    bool hiResAllowed()
    {
        static const bool on = []
        {
            const char *e = std::getenv("PS2X_HIRES");
            return !(e && e[0] == '0');
        }();
        return on;
    }
    // sho patch 0085: hi-res frames the game may queue ahead of the GL thread (PS2X_GPU_FRAMES_AHEAD, default 1)
    size_t framesAhead()
    {
        static const size_t n = []
        {
            const char *e = std::getenv("PS2X_GPU_FRAMES_AHEAD");
            const int v = e ? std::atoi(e) : 1;
            return static_cast<size_t>(std::clamp(v, 1, 3));
        }();
        return n;
    }
    float hiResMax()
    {
        static const float m = []
        {
            const char *e = std::getenv("PS2X_HIRES_MAX");
            const float v = e ? static_cast<float>(std::atof(e)) : 6.0f;
            return std::clamp(v > 0.0f ? v : 6.0f, 1.0f, 8.0f);
        }();
        return m;
    }
}
void GSGpuSetHiResScale(float sx, float sy)
{
    if (!std::isfinite(sx) || !std::isfinite(sy))
        return;
    std::lock_guard<std::mutex> lock(s_hiScaleMutex);
    if (std::fabs(sx - s_hiWantSx) > 0.005f * s_hiWantSx || std::fabs(sy - s_hiWantSy) > 0.005f * s_hiWantSy)
    {
        s_hiWantSx = sx;
        s_hiWantSy = sy;
        s_hiWantSince = std::chrono::steady_clock::now();
    }
}
void GSGpuSetHiResOutput(uint32_t w, uint32_t h)
{
    s_hiOutW.store(w, std::memory_order_relaxed);
    s_hiOutH.store(h, std::memory_order_relaxed);
}
bool GSGpuHiResLatest(GSGpuHiResFrame &out)
{
    const uint64_t want = s_hiWanted.load(std::memory_order_acquire);
    if (want == 0u)
        return false;
    std::lock_guard<std::mutex> lock(s_hiFrameMutex);
    // the newest hi-res picture, if it isn't from before a stretch shown without hi-res (the GL thread may be
    // a few frames behind)
    if (s_hiFrame.texture == 0u || s_hiFrame.serial + 8u < want)
        return false;
    out = s_hiFrame;
    // (sho patch 0173: s_hiWantRows counts hi-res rows; the picture may be scaled to the shown size)
    const uint32_t rows = static_cast<uint32_t>(std::lround(s_hiWantRows.load(std::memory_order_relaxed) * s_hiOutPerRow.load(std::memory_order_relaxed)));
    if (rows != 0u && rows < out.usedHeight)
        out.usedHeight = rows;
    return true;
}
bool GSGpuHasContextHooks() { return s_hooks.makeCurrent && s_hooks.getProc; }
// port 5300: the draw shaders (draw, hi-res draw and hi-res's helpers) left out at start, for a run where the GS
// draws nothing (LIBRW ALONE, 4887's default). On the ROG Ally X's AMD driver the draw shader alone took ~41 s to load
// (11-28 log: "the draw shader took 48.14 s to load from the cache"; the driver loads each program binary one at a
// time, so the 6 small ones waited behind it). If a draw comes anyway it's built then (logged).
namespace { std::atomic<bool> s_drawLater5300{false}; }
void GSGpuSetDrawShadersLater(bool later) { s_drawLater5300.store(later); }
bool GSGpuDrawShadersLater() { return s_drawLater5300.load(); }

// ============================================================================ GS memory layout tables
namespace
{
    // the same tables as ps2_gs_memory.cpp: block ids [y][x] and column offsets [y][x]
    const uint8_t kBlockC32[4][8] = {{0, 1, 4, 5, 16, 17, 20, 21}, {2, 3, 6, 7, 18, 19, 22, 23}, {8, 9, 12, 13, 24, 25, 28, 29}, {10, 11, 14, 15, 26, 27, 30, 31}};
    const uint8_t kBlockZ32[4][8] = {{24, 25, 28, 29, 8, 9, 12, 13}, {26, 27, 30, 31, 10, 11, 14, 15}, {16, 17, 20, 21, 0, 1, 4, 5}, {18, 19, 22, 23, 2, 3, 6, 7}};
    const uint8_t kBlockC16[8][4] = {{0, 2, 8, 10}, {1, 3, 9, 11}, {4, 6, 12, 14}, {5, 7, 13, 15}, {16, 18, 24, 26}, {17, 19, 25, 27}, {20, 22, 28, 30}, {21, 23, 29, 31}};
    const uint8_t kBlockC16S[8][4] = {{0, 2, 16, 18}, {1, 3, 17, 19}, {8, 10, 24, 26}, {9, 11, 25, 27}, {4, 6, 20, 22}, {5, 7, 21, 23}, {12, 14, 28, 30}, {13, 15, 29, 31}};
    const uint8_t kBlockZ16[8][4] = {{24, 26, 16, 18}, {25, 27, 17, 19}, {28, 30, 20, 22}, {29, 31, 21, 23}, {8, 10, 0, 2}, {9, 11, 1, 3}, {12, 14, 4, 6}, {13, 15, 5, 7}};
    const uint8_t kBlockZ16S[8][4] = {{24, 26, 8, 10}, {25, 27, 9, 11}, {16, 18, 0, 2}, {17, 19, 1, 3}, {28, 30, 12, 14}, {29, 31, 13, 15}, {20, 22, 4, 6}, {21, 23, 5, 7}};
    const uint8_t kBlockP8[4][8] = {{0, 1, 4, 5, 16, 17, 20, 21}, {2, 3, 6, 7, 18, 19, 22, 23}, {8, 9, 12, 13, 24, 25, 28, 29}, {10, 11, 14, 15, 26, 27, 30, 31}};
    const uint8_t kBlockP4[8][4] = {{0, 2, 8, 10}, {1, 3, 9, 11}, {4, 6, 12, 14}, {5, 7, 13, 15}, {16, 18, 24, 26}, {17, 19, 25, 27}, {20, 22, 28, 30}, {21, 23, 29, 31}};
    const uint16_t kCol32[8][8] = {{0, 1, 4, 5, 8, 9, 12, 13}, {2, 3, 6, 7, 10, 11, 14, 15}, {16, 17, 20, 21, 24, 25, 28, 29}, {18, 19, 22, 23, 26, 27, 30, 31}, {32, 33, 36, 37, 40, 41, 44, 45}, {34, 35, 38, 39, 42, 43, 46, 47}, {48, 49, 52, 53, 56, 57, 60, 61}, {50, 51, 54, 55, 58, 59, 62, 63}};
    const uint16_t kCol16[8][16] = {
        {0, 2, 8, 10, 16, 18, 24, 26, 1, 3, 9, 11, 17, 19, 25, 27},
        {4, 6, 12, 14, 20, 22, 28, 30, 5, 7, 13, 15, 21, 23, 29, 31},
        {32, 34, 40, 42, 48, 50, 56, 58, 33, 35, 41, 43, 49, 51, 57, 59},
        {36, 38, 44, 46, 52, 54, 60, 62, 37, 39, 45, 47, 53, 55, 61, 63},
        {64, 66, 72, 74, 80, 82, 88, 90, 65, 67, 73, 75, 81, 83, 89, 91},
        {68, 70, 76, 78, 84, 86, 92, 94, 69, 71, 77, 79, 85, 87, 93, 95},
        {96, 98, 104, 106, 112, 114, 120, 122, 97, 99, 105, 107, 113, 115, 121, 123},
        {100, 102, 108, 110, 116, 118, 124, 126, 101, 103, 109, 111, 117, 119, 125, 127}};
    const uint16_t kCol8[16][16] = {
        {0, 4, 16, 20, 32, 36, 48, 52, 2, 6, 18, 22, 34, 38, 50, 54},
        {8, 12, 24, 28, 40, 44, 56, 60, 10, 14, 26, 30, 42, 46, 58, 62},
        {33, 37, 49, 53, 1, 5, 17, 21, 35, 39, 51, 55, 3, 7, 19, 23},
        {41, 45, 57, 61, 9, 13, 25, 29, 43, 47, 59, 63, 11, 15, 27, 31},
        {96, 100, 112, 116, 64, 68, 80, 84, 98, 102, 114, 118, 66, 70, 82, 86},
        {104, 108, 120, 124, 72, 76, 88, 92, 106, 110, 122, 126, 74, 78, 90, 94},
        {65, 69, 81, 85, 97, 101, 113, 117, 67, 71, 83, 87, 99, 103, 115, 119},
        {73, 77, 89, 93, 105, 109, 121, 125, 75, 79, 91, 95, 107, 111, 123, 127},
        {128, 132, 144, 148, 160, 164, 176, 180, 130, 134, 146, 150, 162, 166, 178, 182},
        {136, 140, 152, 156, 168, 172, 184, 188, 138, 142, 154, 158, 170, 174, 186, 190},
        {161, 165, 177, 181, 129, 133, 145, 149, 163, 167, 179, 183, 131, 135, 147, 151},
        {169, 173, 185, 189, 137, 141, 153, 157, 171, 175, 187, 191, 139, 143, 155, 159},
        {224, 228, 240, 244, 192, 196, 208, 212, 226, 230, 242, 246, 194, 198, 210, 214},
        {232, 236, 248, 252, 200, 204, 216, 220, 234, 238, 250, 254, 202, 206, 218, 222},
        {193, 197, 209, 213, 225, 229, 241, 245, 195, 199, 211, 215, 227, 231, 243, 247},
        {201, 205, 217, 221, 233, 237, 249, 253, 203, 207, 219, 223, 235, 239, 251, 255}};
    const uint16_t kCol4[16][32] = {
        {0, 8, 32, 40, 64, 72, 96, 104, 2, 10, 34, 42, 66, 74, 98, 106, 4, 12, 36, 44, 68, 76, 100, 108, 6, 14, 38, 46, 70, 78, 102, 110},
        {16, 24, 48, 56, 80, 88, 112, 120, 18, 26, 50, 58, 82, 90, 114, 122, 20, 28, 52, 60, 84, 92, 116, 124, 22, 30, 54, 62, 86, 94, 118, 126},
        {65, 73, 97, 105, 1, 9, 33, 41, 67, 75, 99, 107, 3, 11, 35, 43, 69, 77, 101, 109, 5, 13, 37, 45, 71, 79, 103, 111, 7, 15, 39, 47},
        {81, 89, 113, 121, 17, 25, 49, 57, 83, 91, 115, 123, 19, 27, 51, 59, 85, 93, 117, 125, 21, 29, 53, 61, 87, 95, 119, 127, 23, 31, 55, 63},
        {192, 200, 224, 232, 128, 136, 160, 168, 194, 202, 226, 234, 130, 138, 162, 170, 196, 204, 228, 236, 132, 140, 164, 172, 198, 206, 230, 238, 134, 142, 166, 174},
        {208, 216, 240, 248, 144, 152, 176, 184, 210, 218, 242, 250, 146, 154, 178, 186, 212, 220, 244, 252, 148, 156, 180, 188, 214, 222, 246, 254, 150, 158, 182, 190},
        {129, 137, 161, 169, 193, 201, 225, 233, 131, 139, 163, 171, 195, 203, 227, 235, 133, 141, 165, 173, 197, 205, 229, 237, 135, 143, 167, 175, 199, 207, 231, 239},
        {145, 153, 177, 185, 209, 217, 241, 249, 147, 155, 179, 187, 211, 219, 243, 251, 149, 157, 181, 189, 213, 221, 245, 253, 151, 159, 183, 191, 215, 223, 247, 255},
        {256, 264, 288, 296, 320, 328, 352, 360, 258, 266, 290, 298, 322, 330, 354, 362, 260, 268, 292, 300, 324, 332, 356, 364, 262, 270, 294, 302, 326, 334, 358, 366},
        {272, 280, 304, 312, 336, 344, 368, 376, 274, 282, 306, 314, 338, 346, 370, 378, 276, 284, 308, 316, 340, 348, 372, 380, 278, 286, 310, 318, 342, 350, 374, 382},
        {321, 329, 353, 361, 257, 265, 289, 297, 323, 331, 355, 363, 259, 267, 291, 299, 325, 333, 357, 365, 261, 269, 293, 301, 327, 335, 359, 367, 263, 271, 295, 303},
        {337, 345, 369, 377, 273, 281, 305, 313, 339, 347, 371, 379, 275, 283, 307, 315, 341, 349, 373, 381, 277, 285, 309, 317, 343, 351, 375, 383, 279, 287, 311, 319},
        {448, 456, 480, 488, 384, 392, 416, 424, 450, 458, 482, 490, 386, 394, 418, 426, 452, 460, 484, 492, 388, 396, 420, 428, 454, 462, 486, 494, 390, 398, 422, 430},
        {464, 472, 496, 504, 400, 408, 432, 440, 466, 474, 498, 506, 402, 410, 434, 442, 468, 476, 500, 508, 404, 412, 436, 444, 470, 478, 502, 510, 406, 414, 438, 446},
        {385, 393, 417, 425, 449, 457, 481, 489, 387, 395, 419, 427, 451, 459, 483, 491, 389, 397, 421, 429, 453, 461, 485, 493, 391, 399, 423, 431, 455, 463, 487, 495},
        {401, 409, 433, 441, 465, 473, 497, 505, 403, 411, 435, 443, 467, 475, 499, 507, 405, 413, 437, 445, 469, 477, 501, 509, 407, 415, 439, 447, 471, 479, 503, 511}};

    // per class: the offset in pixels of (x, y) within a page whose first block is 0 (PixelStorageTraits::
    // InitPageLookupTable for block 0: BlockId * pixels per block + ColumnId)
    std::vector<uint32_t> buildSwizzleTables()
    {
        std::vector<uint32_t> t;
        auto add = [&](uint32_t pw, uint32_t ph, uint32_t colW, uint32_t colH, uint32_t blkW, uint32_t blkH, auto block, auto column)
        {
            for (uint32_t y = 0; y < ph; ++y)
                for (uint32_t x = 0; x < pw; ++x)
                    t.push_back(block((y / colH) % blkH, (x / colW) % blkW) * (colW * colH) + column(y % colH, x % colW));
        };
        auto b32 = [](const uint8_t (&b)[4][8]) { return [&b](uint32_t y, uint32_t x) { return static_cast<uint32_t>(b[y][x]); }; };
        auto b16 = [](const uint8_t (&b)[8][4]) { return [&b](uint32_t y, uint32_t x) { return static_cast<uint32_t>(b[y][x]); }; };
        auto c32 = [](uint32_t y, uint32_t x) { return static_cast<uint32_t>(kCol32[y][x]); };
        auto c16 = [](uint32_t y, uint32_t x) { return static_cast<uint32_t>(kCol16[y][x]); };
        auto c8 = [](uint32_t y, uint32_t x) { return static_cast<uint32_t>(kCol8[y][x]); };
        auto c4 = [](uint32_t y, uint32_t x) { return static_cast<uint32_t>(kCol4[y][x]); };
        add(64, 32, 8, 8, 8, 4, b32(kBlockC32), c32);      // 0 C32 (C24, P8H, P4HL, P4HH)
        add(64, 32, 8, 8, 8, 4, b32(kBlockZ32), c32);      // 1 Z32 (Z24)
        add(64, 64, 16, 8, 4, 8, b16(kBlockC16), c16);     // 2 C16
        add(64, 64, 16, 8, 4, 8, b16(kBlockC16S), c16);    // 3 C16S
        add(64, 64, 16, 8, 4, 8, b16(kBlockZ16), c16);     // 4 Z16
        add(64, 64, 16, 8, 4, 8, b16(kBlockZ16S), c16);    // 5 Z16S
        add(128, 64, 16, 16, 8, 4, b32(kBlockP8), c8);     // 6 P8
        add(128, 128, 32, 16, 4, 8, b16(kBlockP4), c4);    // 7 P4
        return t;
    }

#include "gs_gpu_shaders.inc"

    // primitive record layout (see the shader's W_* names)
    enum : uint32_t
    {
        W_TYPE = 0, W_BB0 = 1, W_BB1 = 2, W_FBP = 3, W_FMT = 4, W_FBMSK = 5, W_ZBP = 6, W_TEST = 7, W_ALPHA = 8,
        W_MISC = 9, W_FOG = 10, W_TEX0 = 11, W_TEXWH = 12, W_TEX1 = 13, W_TEX2 = 14, W_CLAMP0 = 15, W_CLAMP1 = 16,
        W_G = 20,
    };
    constexpr uint32_t F_IIP = 0x100u, F_TME = 0x200u, F_FGE = 0x400u, F_ABE = 0x800u, F_FST = 0x1000u,
                       F_PABE = 0x2000u, F_LINEAR = 0x4000u, F_TEXAA = 0x8000u;
    // sho patch 0089: flat 2D drawn about 1:1 -- text, HUD, menu pictures (see uiFlat2D below)
    constexpr uint32_t F_UI2D = 0x10000u;
    // about 1:1 and square to the screen: du/dx, dv/dy between 0.45 and 2.2 texels per pixel, du/dy and dv/dx ~0
    inline bool uiOneToOne(float dudx, float dvdx, float dudy, float dvdy)
    {
        const float ku = std::fabs(dudx), kv = std::fabs(dvdy);
        return ku > 0.45f && ku < 2.2f && kv > 0.45f && kv < 2.2f && std::fabs(dvdx) < 0.05f && std::fabs(dudy) < 0.05f;
    }
    constexpr uint32_t kTileShift = 4u; // 16x16 pixel tiles
    constexpr uint32_t kTileGrid = 2048u >> kTileShift;
    constexpr uint32_t kHiTileGrid = 4096u >> kTileShift; // sho patch 0070
    constexpr uint32_t W_HI = 17;
    constexpr uint32_t kMaxBatchPrims = 16384u;

    uint32_t fbits(float f)
    {
        uint32_t u;
        std::memcpy(&u, &f, 4);
        return u;
    }

    std::pair<uint32_t, uint32_t> bufferRange(uint32_t basePage, uint32_t widthIn64, uint32_t heightPx, uint32_t psm)
    {
        const bool sixteen = (psm & 0xFu) == 0x2u || (psm & 0xFu) == 0xAu;
        const uint32_t pageH = sixteen ? 64u : 32u;
        const uint32_t pages = std::max(1u, widthIn64) * std::max(1u, (heightPx + pageH - 1u) / pageH);
        const uint32_t start = (basePage * 8192u) & (GSMem::MEMORY_SIZE - 1u);
        return {start, start + pages * 8192u};
    }
    bool isFourBitIndexedPsm(uint8_t psm) { return psm == GS_PSM_T4 || psm == GS_PSM_T4HL || psm == GS_PSM_T4HH; }
    bool isEightBitIndexedPsm(uint8_t psm) { return psm == GS_PSM_T8 || psm == GS_PSM_T8H; }
}

// ============================================================================ the GL side
struct GSGpuBackend::Impl
{
    GL gl{};
    bool ok = false;
    GLuint progDraw = 0, progUpload = 0, progCopy = 0, progClut = 0, progFlash = 0;
    bool drawLater = false, drawLateTried = false; // port 5300: the draw shader left out at start / built since
    GLuint progClutBatch = 0, bufClutOps = 0; // sho patch 0093
    GLuint progUploadBatch = 0, bufUpPrm = 0; // sho patch 1097 (optional)
    size_t capUpPrm = 0;
    size_t capClutOps = 0;
    // sho patch 0070: hi-res
    GLuint progDrawHi = 0, progHiUp = 0, progHiPresent = 0, progFlashHi = 0, bufHi = 0;
    size_t capHi = 0;
    std::vector<uint32_t> hiTileCount, hiTileStart, hiTouched, hiTiles, hiList, hiPrims;
    GLuint presentTex[3] = {};
    uint32_t presentW = 0, presentH = 0, presentNext = 0;
    std::vector<std::pair<GLuint, int>> retiredTex; // textures still maybe on screen: deleted a while later
    GLuint bufVram = 0, bufSwz = 0, bufPrim = 0, bufTile = 0, bufList = 0, bufClut = 0, bufData = 0, bufParam = 0;
    size_t capPrim = 0, capTile = 0, capList = 0, capData = 0;
    // binning scratch
    std::vector<uint32_t> tileCount, tileStart, touched;
    std::vector<uint32_t> tiles, list;

    template <typename F>
    bool load(F &f, const char *name)
    {
        f = reinterpret_cast<F>(s_hooks.getProc(name));
        if (!f)
            std::cerr << "[GS GPU] missing GL function " << name << std::endl;
        return f != nullptr;
    }
    bool loadAll()
    {
        bool r = true;
        r &= load(gl.CreateShader, "glCreateShader");
        r &= load(gl.ShaderSource, "glShaderSource");
        r &= load(gl.CompileShader, "glCompileShader");
        r &= load(gl.GetShaderiv, "glGetShaderiv");
        r &= load(gl.GetShaderInfoLog, "glGetShaderInfoLog");
        r &= load(gl.CreateProgram, "glCreateProgram");
        r &= load(gl.AttachShader, "glAttachShader");
        r &= load(gl.LinkProgram, "glLinkProgram");
        r &= load(gl.GetProgramiv, "glGetProgramiv");
        r &= load(gl.GetProgramInfoLog, "glGetProgramInfoLog");
        r &= load(gl.UseProgram, "glUseProgram");
        r &= load(gl.GenBuffers, "glGenBuffers");
        r &= load(gl.BindBuffer, "glBindBuffer");
        r &= load(gl.BufferData, "glBufferData");
        r &= load(gl.BufferSubData, "glBufferSubData");
        r &= load(gl.GetBufferSubData, "glGetBufferSubData");
        r &= load(gl.BindBufferBase, "glBindBufferBase");
        r &= load(gl.DispatchCompute, "glDispatchCompute");
        r &= load(gl.MemBarrier, "glMemoryBarrier");
        r &= load(gl.Finish, "glFinish");
        r &= load(gl.Flush, "glFlush");
        r &= load(gl.GetError, "glGetError");
        r &= load(gl.GetString, "glGetString");
        r &= load(gl.GenTextures, "glGenTextures");
        r &= load(gl.DeleteTextures, "glDeleteTextures");
        r &= load(gl.BindTexture, "glBindTexture");
        r &= load(gl.TexStorage2D, "glTexStorage2D");
        r &= load(gl.TexParameteri, "glTexParameteri");
        r &= load(gl.BindImageTexture, "glBindImageTexture");
        // sho patch 0092: optional -- without them every start builds the shaders again
        gl.ProgramParameteri = reinterpret_cast<decltype(gl.ProgramParameteri)>(s_hooks.getProc("glProgramParameteri"));
        gl.GetProgramBinary = reinterpret_cast<decltype(gl.GetProgramBinary)>(s_hooks.getProc("glGetProgramBinary"));
        gl.ProgramBinary = reinterpret_cast<decltype(gl.ProgramBinary)>(s_hooks.getProc("glProgramBinary"));
        gl.DeleteProgram = reinterpret_cast<decltype(gl.DeleteProgram)>(s_hooks.getProc("glDeleteProgram"));
        gl.DeleteShader = reinterpret_cast<decltype(gl.DeleteShader)>(s_hooks.getProc("glDeleteShader"));
        // sho patch 0179: optional
        gl.CopyBufferSubData = reinterpret_cast<decltype(gl.CopyBufferSubData)>(s_hooks.getProc("glCopyBufferSubData"));
        gl.Uniform1ui = reinterpret_cast<decltype(gl.Uniform1ui)>(s_hooks.getProc("glUniform1ui")); // sho patch 1097
        gl.FenceSync = reinterpret_cast<decltype(gl.FenceSync)>(s_hooks.getProc("glFenceSync"));
        gl.ClientWaitSync = reinterpret_cast<decltype(gl.ClientWaitSync)>(s_hooks.getProc("glClientWaitSync"));
        gl.DeleteSync = reinterpret_cast<decltype(gl.DeleteSync)>(s_hooks.getProc("glDeleteSync"));
        // sho patch 0116: optional (GL_KHR_parallel_shader_compile / GL_ARB_parallel_shader_compile)
        gl.MaxShaderCompilerThreads = reinterpret_cast<decltype(gl.MaxShaderCompilerThreads)>(s_hooks.getProc("glMaxShaderCompilerThreadsKHR"));
        if (!gl.MaxShaderCompilerThreads)
            gl.MaxShaderCompilerThreads = reinterpret_cast<decltype(gl.MaxShaderCompilerThreads)>(s_hooks.getProc("glMaxShaderCompilerThreadsARB"));
        return r;
    }
    // sho patch 0116: the shaders are built side by side. start() looks in the disk cache (0092) and otherwise
    // hands the driver the compile and link without waiting for them; finish() then waits. With
    // GL_KHR_parallel_shader_compile (NVIDIA, AMD, Mesa) the driver builds them on its own threads, so the start-up
    // after a new driver or a changed shader waits for the slowest one instead of all of them in turn (NVIDIA:
    // ~45 s for the two draw shaders one after the other).
    struct PendingProgram
    {
        const char *name = "";
        GLuint prog = 0, shader = 0;
        bool ready = false, cacheable = false;
        bool fromCache = false; // sho patch 2052: loaded from the disk cache, link status not asked yet
        const char *part = "", *defines = "";
        std::string cachePath;
        std::chrono::steady_clock::time_point t0;
    };
    // sho patch 2052: the compile and link handed to the driver (programStart's second half, also the fallback when a
    // cached program doesn't load)
    void programCompile(PendingProgram &pd)
    {
        const char *src[3] = {kGsGlslCommon, pd.defines, pd.part};
        const GLuint sh = gl.CreateShader(GL_COMPUTE_SHADER);
        gl.ShaderSource(sh, 3, src, nullptr);
        gl.CompileShader(sh);
        const GLuint p = gl.CreateProgram();
        if (pd.cacheable)
            gl.ProgramParameteri(p, GL_PROGRAM_BINARY_RETRIEVABLE_HINT, 1);
        gl.AttachShader(p, sh);
        gl.LinkProgram(p);
        pd.prog = p;
        pd.shader = sh;
    }
    PendingProgram programStart(const char *part, const char *name, const char *defines = "")
    {
        const char *src[3] = {kGsGlslCommon, defines, part};
        PendingProgram pd;
        pd.name = name;
        pd.t0 = std::chrono::steady_clock::now();
        const bool cacheable = gl.ProgramParameteri && gl.GetProgramBinary && gl.ProgramBinary;
        if (cacheable)
        {
            uint64_t h = 1469598103934665603ull;
            auto mix = [&h](const char *t)
            {
                for (; t && *t; ++t)
                {
                    h ^= static_cast<unsigned char>(*t);
                    h *= 1099511628211ull;
                }
                h ^= 0xFFu;
                h *= 1099511628211ull;
            };
            mix(kGsGlslCommon);
            mix(defines);
            mix(part);
            mix(reinterpret_cast<const char *>(gl.GetString(GL_RENDERER)));
            mix(reinterpret_cast<const char *>(gl.GetString(GL_VERSION)));
            char file[64];
            std::snprintf(file, sizeof file, "gs_shaders/%016llx.bin", static_cast<unsigned long long>(h));
            pd.cachePath = file;
            if (std::FILE *f = std::fopen(pd.cachePath.c_str(), "rb"))
            {
                std::vector<uint8_t> blob;
                uint32_t format = 0;
                if (std::fread(&format, 4, 1, f) == 1)
                {
                    std::fseek(f, 0, SEEK_END);
                    const long size = std::ftell(f) - 4;
                    std::fseek(f, 4, SEEK_SET);
                    if (size > 0)
                    {
                        blob.resize(static_cast<size_t>(size));
                        if (std::fread(blob.data(), 1, blob.size(), f) != blob.size())
                            blob.clear();
                    }
                }
                std::fclose(f);
                if (!blob.empty())
                {
                    // sho patch 2052: the link status is asked in programFinish, after every program has been handed
                    // over: asking here waited for each one in turn (the AMD driver on the ROG Ally X rebuilds a
                    // cached program from its binary, 24-59 s for all of them one after the other)
                    const GLuint p = gl.CreateProgram();
                    gl.ProgramBinary(p, format, blob.data(), static_cast<GLsizei>(blob.size()));
                    pd.prog = p;
                    pd.fromCache = true;
                    pd.part = part;
                    pd.defines = defines;
                    pd.cacheable = cacheable;
                    return pd;
                }
            }
        }
        pd.cacheable = cacheable;
        pd.part = part;
        pd.defines = defines;
        programCompile(pd); // sho patch 2052: (was here)
        return pd;
    }
    GLuint programFinish(PendingProgram &pd)
    {
        if (pd.ready)
            return pd.prog;
        if (pd.fromCache) // sho patch 2052
        {
            GLint ok = 0;
            gl.GetProgramiv(pd.prog, GL_LINK_STATUS, &ok);
            const double secs = std::chrono::duration<double>(std::chrono::steady_clock::now() - pd.t0).count();
            if (secs > 0.5)
                std::cerr << "[GS GPU] the " << pd.name << " shader took " << secs << " s to load from the cache" << std::endl;
            if (ok)
                return pd.prog;
            if (gl.DeleteProgram)
                gl.DeleteProgram(pd.prog);
            pd.fromCache = false; // the saved copy didn't load (a driver change the key missed): built again
            pd.t0 = std::chrono::steady_clock::now();
            programCompile(pd);
        }
        GLint okc = 0;
        gl.GetShaderiv(pd.shader, GL_COMPILE_STATUS, &okc);
        if (!okc)
        {
            char log[8192];
            gl.GetShaderInfoLog(pd.shader, sizeof(log), nullptr, log);
            std::cerr << "[GS GPU] " << pd.name << " shader: " << log << std::endl;
            return 0;
        }
        GLint okl = 0;
        gl.GetProgramiv(pd.prog, GL_LINK_STATUS, &okl);
        // sho patch 0089: a shader that took the driver long to build is named (a hang at start-up shows where)
        const double secs = std::chrono::duration<double>(std::chrono::steady_clock::now() - pd.t0).count();
        if (secs > 0.5)
            std::cerr << "[GS GPU] the " << pd.name << " shader took " << secs << " s to build" << std::endl;
        if (!okl)
        {
            char log[8192];
            gl.GetProgramInfoLog(pd.prog, sizeof(log), nullptr, log);
            std::cerr << "[GS GPU] " << pd.name << " program: " << log << std::endl;
            return 0;
        }
        const GLuint p = pd.prog;
        if (pd.cacheable)
        {
            GLint length = 0;
            gl.GetProgramiv(p, GL_PROGRAM_BINARY_LENGTH, &length);
            if (length > 0)
            {
                std::vector<uint8_t> blob(static_cast<size_t>(length));
                GLsizei got = 0;
                GLenum format = 0;
                gl.GetProgramBinary(p, length, &got, &format, blob.data());
                std::error_code ec;
                std::filesystem::create_directories("gs_shaders", ec);
                if (got > 0)
                    if (std::FILE *f = std::fopen(pd.cachePath.c_str(), "wb"))
                    {
                        const uint32_t fmt = format;
                        std::fwrite(&fmt, 4, 1, f);
                        std::fwrite(blob.data(), 1, static_cast<size_t>(got), f);
                        std::fclose(f);
                    }
            }
        }
        return p;
    }
    // port 5300: a draw came in a run that started without the draw shader: built now, once (the GS thread waits)
    bool drawShaderLate()
    {
        if (drawLateTried)
            return progDraw != 0;
        drawLateTried = true;
        const auto t0 = std::chrono::steady_clock::now();
        PendingProgram pd = programStart(kGsGlslDraw, "draw");
        progDraw = programFinish(pd);
        std::cerr << "[GS GPU] port 5300: a draw came after all: the draw shader built now in "
                  << std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count() << " s" << (progDraw ? "" : " (FAILED: nothing drawn)")
                  << "; no hi-res this run" << std::endl;
        return progDraw != 0;
    }
    GLuint buffer(size_t bytes, const void *data, GLenum usage)
    {
        GLuint b = 0;
        gl.GenBuffers(1, &b);
        gl.BindBuffer(GL_SHADER_STORAGE_BUFFER, b);
        gl.BufferData(GL_SHADER_STORAGE_BUFFER, static_cast<GLsizeiptr>(bytes), data, usage);
        return b;
    }
    void ensure(GLuint &b, size_t &cap, size_t bytes)
    {
        if (bytes <= cap)
            return;
        cap = std::max<size_t>(bytes, cap * 2u);
        gl.BindBuffer(GL_SHADER_STORAGE_BUFFER, b);
        gl.BufferData(GL_SHADER_STORAGE_BUFFER, static_cast<GLsizeiptr>(cap), nullptr, GL_STREAM_DRAW);
    }
    void upload(GLuint b, const void *data, size_t bytes, size_t offset = 0)
    {
        gl.BindBuffer(GL_SHADER_STORAGE_BUFFER, b);
        gl.BufferSubData(GL_SHADER_STORAGE_BUFFER, static_cast<GLintptr>(offset), static_cast<GLsizeiptr>(bytes), data);
    }
    void params(const uint32_t *p, uint32_t n) { upload(bufParam, p, n * 4u); }

    bool init()
    {
        if (!GSGpuHasContextHooks() || !s_hooks.makeCurrent(s_hooks.user))
            return false;
        if (!loadAll())
            return false;
        const char *version = reinterpret_cast<const char *>(gl.GetString(GL_VERSION));
        const char *renderer = reinterpret_cast<const char *>(gl.GetString(GL_RENDERER));
        std::cerr << "[GS GPU] OpenGL " << (version ? version : "?") << " on " << (renderer ? renderer : "?") << std::endl;
        // sho patch 0116: all started first (built side by side where the driver can), then waited for
        if (gl.MaxShaderCompilerThreads)
            gl.MaxShaderCompilerThreads(0xFFFFFFFFu); // as many threads as the driver likes
        drawLater = GSGpuDrawShadersLater(); // port 5300
        const bool hi = hiResAllowed() && !drawLater; // (sho patch 0089: --nohires doesn't even build them; port 5300: nor a run that draws nothing)
        PendingProgram pDraw;
        if (!drawLater) // port 5300
            pDraw = programStart(kGsGlslDraw, "draw");
        PendingProgram pDrawHi;
        if (hi)
            pDrawHi = programStart(kGsGlslDraw, "hi-res draw", "#define HIRES 1\n");
        PendingProgram pUpload = programStart(kGsGlslUpload, "upload");
        PendingProgram pUploadBatch = programStart(kGsGlslUpload, "upload batch", "#define BATCH 1\n"); // sho patch 1097 (optional)
        PendingProgram pCopy = programStart(kGsGlslLocalCopy, "local copy");
        PendingProgram pClut = programStart(kGsGlslClut, "palette");
        PendingProgram pClutBatch = programStart(kGsGlslClutBatch, "palette batch"); // sho patch 0093 (optional)
        PendingProgram pFlash = programStart(kGsGlslFlashlight, "flashlight");      // sho patch 0064 (optional)
        PendingProgram pHiUp, pHiPresent, pFlashHi;
        if (hi) // sho patch 0070 (optional: no hi-res without them)
        {
            pHiUp = programStart(kGsGlslHiUp, "hi-res fill");
            pHiPresent = programStart(kGsGlslHiPresent, "hi-res present");
            pFlashHi = programStart(kGsGlslFlashlight, "hi-res flashlight", "#define HIRES 1\n");
        }
        if (!drawLater) // port 5300
            progDraw = programFinish(pDraw);
        else
            std::cerr << "[GS GPU] port 5300: the draw shaders aren't built (LIBRW ALONE: the GS draws nothing; built if a draw comes; PS2X_5300_OFF=1 builds them at start)" << std::endl;
        progUpload = programFinish(pUpload);
        progUploadBatch = programFinish(pUploadBatch);
        progCopy = programFinish(pCopy);
        progClut = programFinish(pClut);
        progClutBatch = programFinish(pClutBatch);
        progFlash = programFinish(pFlash); // (0 = no flashlight)
        if (hi)
        {
            progDrawHi = programFinish(pDrawHi);
            progHiUp = programFinish(pHiUp);
            progHiPresent = programFinish(pHiPresent);
            progFlashHi = programFinish(pFlashHi);
        }
        if ((!progDraw && !drawLater) || !progUpload || !progCopy || !progClut) // (port 5300: no draw shader yet is fine)
            return false;
        hiTileCount.assign(kHiTileGrid * kHiTileGrid, 0u);
        hiTileStart.assign(kHiTileGrid * kHiTileGrid, 0u);
        const std::vector<uint32_t> swz = buildSwizzleTables();
        bufVram = buffer(GSMem::MEMORY_SIZE, nullptr, GL_DYNAMIC_DRAW);
        bufSwz = buffer(swz.size() * 4u, swz.data(), GL_DYNAMIC_DRAW);
        capPrim = 1u << 20;
        bufPrim = buffer(capPrim, nullptr, GL_STREAM_DRAW);
        capTile = 1u << 18;
        bufTile = buffer(capTile, nullptr, GL_STREAM_DRAW);
        capList = 1u << 20;
        bufList = buffer(capList, nullptr, GL_STREAM_DRAW);
        std::vector<uint32_t> zero((kClutSlots + 1u) * 512u, 0u);
        bufClut = buffer(zero.size() * 4u, zero.data(), GL_DYNAMIC_DRAW);
        capData = 1u << 20;
        bufData = buffer(capData, nullptr, GL_STREAM_DRAW);
        bufParam = buffer(256, nullptr, GL_STREAM_DRAW);
        gl.BindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, bufVram);
        gl.BindBufferBase(GL_SHADER_STORAGE_BUFFER, 1, bufSwz);
        gl.BindBufferBase(GL_SHADER_STORAGE_BUFFER, 5, bufClut);
        gl.BindBufferBase(GL_SHADER_STORAGE_BUFFER, 7, bufParam);
        tileCount.assign(kTileGrid * kTileGrid, 0u);
        tileStart.assign(kTileGrid * kTileGrid, 0u);
        ok = gl.GetError() == 0;
        return ok;
    }
    // sho patch 1097: after a compute pass only what GS memory's users need is made visible: the next compute pass
    // (shader storage) and the buffer copies and reads (buffer update). A full barrier also flushes the texture, image,
    // framebuffer and vertex caches, which on an Intel iGPU costs a stall per pass and the game makes hundreds of passes
    // a frame. The hi-res picture written as an image (hiPresent) and writeAll keep the full barrier.
    // PS2X_GPU_FULL_BARRIERS=1: a full barrier after every pass, as before.
    static bool fullBarriers()
    {
        static const bool on = []
        {
            const char *e = std::getenv("PS2X_GPU_FULL_BARRIERS");
            return e && e[0] == '1';
        }();
        return on;
    }
    void barrier() { gl.MemBarrier(fullBarriers() ? GL_ALL_BARRIER_BITS : (GL_SHADER_STORAGE_BARRIER_BIT | GL_BUFFER_UPDATE_BARRIER_BIT)); }
    void barrierFull() { gl.MemBarrier(GL_ALL_BARRIER_BITS); }

    // ---- jobs
    struct HiParams
    {
        uint32_t w = 0, h = 0;
        float sx = 1.0f, sy = 1.0f;
    };
    void draw(const std::vector<uint32_t> &prims, const HiParams &hp)
    {
        drawLo(prims);
        if (hp.w != 0u && progDrawHi && bufHi)
            drawHi(prims, hp);
    }
    // sho patch 0070: the primitives that have a hi-res slot, again, binned by hi-res tile (bufPrim is the
    // same upload)
    void drawHi(const std::vector<uint32_t> &prims, const HiParams &hp)
    {
        const uint32_t n = static_cast<uint32_t>(prims.size() / kPrimWords);
        hiTouched.clear();
        hiPrims.clear();
        auto box = [&](const uint32_t *p, uint32_t &tx0, uint32_t &ty0, uint32_t &tx1, uint32_t &ty1)
        {
            const float x0 = static_cast<float>(p[W_BB0] & 0xFFFFu), y0 = static_cast<float>(p[W_BB0] >> 16u);
            const float x1 = static_cast<float>(p[W_BB1] & 0xFFFFu), y1 = static_cast<float>(p[W_BB1] >> 16u);
            const uint32_t X0 = static_cast<uint32_t>(std::max(0.0f, std::floor(x0 * hp.sx)));
            const uint32_t Y0 = static_cast<uint32_t>(std::max(0.0f, std::floor(y0 * hp.sy)));
            const uint32_t X1 = std::min(hp.w - 1u, static_cast<uint32_t>(std::ceil((x1 + 1.0f) * hp.sx)));
            const uint32_t Y1 = std::min(hp.h - 1u, static_cast<uint32_t>(std::ceil((y1 + 1.0f) * hp.sy)));
            tx0 = X0 >> kTileShift;
            ty0 = Y0 >> kTileShift;
            tx1 = X1 >> kTileShift;
            ty1 = Y1 >> kTileShift;
            return X0 < hp.w && Y0 < hp.h && X0 <= X1 && Y0 <= Y1;
        };
        for (uint32_t i = 0; i < n; ++i)
        {
            const uint32_t *p = &prims[i * kPrimWords];
            if ((p[W_HI] & 0xFFu) == 0u)
                continue;
            uint32_t tx0, ty0, tx1, ty1;
            if (!box(p, tx0, ty0, tx1, ty1))
                continue;
            hiPrims.push_back(i);
            for (uint32_t ty = ty0; ty <= ty1; ++ty)
                for (uint32_t tx = tx0; tx <= tx1; ++tx)
                {
                    uint32_t &c = hiTileCount[ty * kHiTileGrid + tx];
                    if (c++ == 0u)
                        hiTouched.push_back(ty * kHiTileGrid + tx);
                }
        }
        if (hiPrims.empty())
            return;
        hiTiles.resize(hiTouched.size() * 4u);
        uint32_t total = 0;
        for (size_t k = 0; k < hiTouched.size(); ++k)
        {
            const uint32_t t = hiTouched[k];
            hiTileStart[t] = total;
            hiTiles[k * 4u + 0u] = (t % kHiTileGrid) | ((t / kHiTileGrid) << 16u);
            hiTiles[k * 4u + 1u] = total;
            hiTiles[k * 4u + 2u] = hiTileCount[t];
            hiTiles[k * 4u + 3u] = 0u;
            total += hiTileCount[t];
        }
        hiList.resize(total);
        for (uint32_t i : hiPrims)
        {
            uint32_t tx0, ty0, tx1, ty1;
            box(&prims[i * kPrimWords], tx0, ty0, tx1, ty1);
            for (uint32_t ty = ty0; ty <= ty1; ++ty)
                for (uint32_t tx = tx0; tx <= tx1; ++tx)
                    hiList[hiTileStart[ty * kHiTileGrid + tx]++] = i;
        }
        for (uint32_t t : hiTouched)
            hiTileCount[t] = 0u;
        ensure(bufTile, capTile, hiTiles.size() * 4u);
        ensure(bufList, capList, std::max<size_t>(hiList.size(), 1u) * 4u);
        upload(bufTile, hiTiles.data(), hiTiles.size() * 4u);
        upload(bufList, hiList.data(), hiList.size() * 4u);
        gl.BindBufferBase(GL_SHADER_STORAGE_BUFFER, 2, bufPrim);
        gl.BindBufferBase(GL_SHADER_STORAGE_BUFFER, 3, bufTile);
        gl.BindBufferBase(GL_SHADER_STORAGE_BUFFER, 4, bufList);
        // sho patch 0089: prm[5] bit 0 = flat 2D sampled as at 1x (PS2X_UI_NATIVE=0 turns it off)
        static const uint32_t uiNative = []
        {
            const char *e = std::getenv("PS2X_UI_NATIVE");
            return (e && e[0] == '0') ? 0u : 1u;
        }();
        const uint32_t prm[6] = {hp.w, hp.h, fbits(hp.sx), fbits(hp.sy), hp.w * hp.h, uiNative};
        params(prm, 6);
        gl.UseProgram(progDrawHi);
        for (size_t first = 0; first < hiTouched.size(); first += 65535u)
            gl.DispatchCompute(static_cast<GLuint>(std::min<size_t>(hiTouched.size() - first, 65535u)), 1, 1);
        barrier();
    }
    void hiAlloc(uint32_t w, uint32_t h, int slots)
    {
        const size_t bytes = static_cast<size_t>(w) * h * 4u * static_cast<size_t>(slots);
        if (!bufHi)
            gl.GenBuffers(1, &bufHi);
        if (bytes > capHi || bytes < capHi / 2u)
        {
            gl.BindBuffer(GL_SHADER_STORAGE_BUFFER, bufHi);
            gl.BufferData(GL_SHADER_STORAGE_BUFFER, static_cast<GLsizeiptr>(std::max<size_t>(bytes, 4u)), nullptr, GL_DYNAMIC_DRAW);
            capHi = bytes;
        }
        gl.BindBufferBase(GL_SHADER_STORAGE_BUFFER, 8, bufHi);
    }
    void hiFill(const std::array<uint32_t, 11> &p)
    {
        if (!progHiUp || !bufHi)
            return;
        params(p.data(), 11);
        gl.UseProgram(progHiUp);
        gl.DispatchCompute((p[0] + 15u) / 16u, (p[1] + 15u) / 16u, 1);
        barrier();
    }
    void hiRead(uint32_t offset, uint32_t count, uint32_t *dst)
    {
        gl.BindBuffer(GL_SHADER_STORAGE_BUFFER, bufHi);
        gl.GetBufferSubData(GL_SHADER_STORAGE_BUFFER, static_cast<GLintptr>(offset) * 4, static_cast<GLsizeiptr>(count) * 4, dst);
    }
    // the slot to a texture the host draws (shared context), finished before it's handed over
    void hiPresent(uint32_t offset, uint32_t w, uint32_t h, uint32_t rows, uint64_t serial)
    {
        if (!progHiPresent || !bufHi)
            return;
        // sho patch 0173: the picture is made at the size it's shown at (the window's DrawTexturePro then maps it
        // 1:1), scaled by area from the hi-res copy; the drawn size when that isn't known or with PS2X_HIRES_EVEN=0
        const uint32_t srcW = w, srcH = h;
        {
            const uint32_t ow = s_hiOutW.load(std::memory_order_relaxed), oh = s_hiOutH.load(std::memory_order_relaxed);
            if (hiResEven() && ow >= 64u && oh >= 64u && ow <= 8192u && oh <= 8192u)
            {
                w = ow;
                h = oh;
                rows = std::max<uint32_t>(1u, std::min<uint32_t>(h, static_cast<uint32_t>(std::lround(static_cast<double>(rows) * oh / srcH))));
            }
        }
        s_hiOutPerRow.store(static_cast<float>(h) / static_cast<float>(srcH), std::memory_order_relaxed);
        for (auto it = retiredTex.begin(); it != retiredTex.end();)
        {
            if (--it->second <= 0)
            {
                gl.DeleteTextures(1, &it->first);
                it = retiredTex.erase(it);
            }
            else
                ++it;
        }
        if (presentW != w || presentH != h)
        {
            for (GLuint &t : presentTex)
                if (t)
                {
                    retiredTex.push_back({t, 30});
                    t = 0;
                }
            for (GLuint &t : presentTex)
            {
                gl.GenTextures(1, &t);
                gl.BindTexture(GL_TEXTURE_2D, t);
                gl.TexStorage2D(GL_TEXTURE_2D, 1, GL_RGBA8, static_cast<GLsizei>(w), static_cast<GLsizei>(h));
                gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
                gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
                gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
                gl.TexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
            }
            gl.BindTexture(GL_TEXTURE_2D, 0);
            presentW = w;
            presentH = h;
        }
        const GLuint tex = presentTex[presentNext];
        presentNext = (presentNext + 1u) % 3u;
        gl.BindImageTexture(0, tex, 0, 0, 0, GL_WRITE_ONLY, GL_RGBA8);
        const uint32_t prm[6] = {w, rows, offset, srcW, srcH, rows == h ? srcH : std::min(srcH, static_cast<uint32_t>(std::lround(static_cast<double>(rows) * srcH / h)))}; // sho patch 0173
        params(prm, 6);
        gl.UseProgram(progHiPresent);
        gl.DispatchCompute((w + 15u) / 16u, (rows + 15u) / 16u, 1);
        barrierFull(); // sho patch 1097
        gl.Finish();
        std::lock_guard<std::mutex> lock(s_hiFrameMutex);
        s_hiFrame.texture = tex;
        s_hiFrame.width = w;
        s_hiFrame.height = h;
        s_hiFrame.usedWidth = w;
        s_hiFrame.usedHeight = rows;
        s_hiFrame.serial = serial;
    }
    void flashlightHi(const std::vector<uint32_t> &prm)
    {
        if (!progFlashHi || !bufHi)
            return;
        params(prm.data(), static_cast<uint32_t>(prm.size()));
        gl.UseProgram(progFlashHi);
        gl.DispatchCompute((prm[5] + 15u) / 16u, (prm[6] + 15u) / 16u, 1);
        barrier();
    }
    void drawLo(const std::vector<uint32_t> &prims)
    {
        const uint32_t n = static_cast<uint32_t>(prims.size() / kPrimWords);
        if (n == 0u)
            return;
        // bin into tiles: count, offsets, fill (primitive order kept within each tile)
        touched.clear();
        for (uint32_t i = 0; i < n; ++i)
        {
            const uint32_t *p = &prims[i * kPrimWords];
            const uint32_t tx0 = (p[W_BB0] & 0xFFFFu) >> kTileShift, ty0 = (p[W_BB0] >> 16u) >> kTileShift;
            const uint32_t tx1 = std::min((p[W_BB1] & 0xFFFFu) >> kTileShift, kTileGrid - 1u), ty1 = std::min((p[W_BB1] >> 16u) >> kTileShift, kTileGrid - 1u);
            for (uint32_t ty = ty0; ty <= ty1; ++ty)
                for (uint32_t tx = tx0; tx <= tx1; ++tx)
                {
                    uint32_t &c = tileCount[ty * kTileGrid + tx];
                    if (c++ == 0u)
                        touched.push_back(ty * kTileGrid + tx);
                }
        }
        tiles.resize(touched.size() * 4u);
        uint32_t total = 0;
        for (size_t k = 0; k < touched.size(); ++k)
        {
            const uint32_t t = touched[k];
            tileStart[t] = total;
            tiles[k * 4u + 0u] = (t % kTileGrid) | ((t / kTileGrid) << 16u);
            tiles[k * 4u + 1u] = total;
            tiles[k * 4u + 2u] = tileCount[t];
            tiles[k * 4u + 3u] = 0u;
            total += tileCount[t];
        }
        list.resize(total);
        for (uint32_t i = 0; i < n; ++i)
        {
            const uint32_t *p = &prims[i * kPrimWords];
            const uint32_t tx0 = (p[W_BB0] & 0xFFFFu) >> kTileShift, ty0 = (p[W_BB0] >> 16u) >> kTileShift;
            const uint32_t tx1 = std::min((p[W_BB1] & 0xFFFFu) >> kTileShift, kTileGrid - 1u), ty1 = std::min((p[W_BB1] >> 16u) >> kTileShift, kTileGrid - 1u);
            for (uint32_t ty = ty0; ty <= ty1; ++ty)
                for (uint32_t tx = tx0; tx <= tx1; ++tx)
                    list[tileStart[ty * kTileGrid + tx]++] = i;
        }
        for (uint32_t t : touched)
            tileCount[t] = 0u;
        ensure(bufPrim, capPrim, prims.size() * 4u);
        ensure(bufTile, capTile, tiles.size() * 4u);
        ensure(bufList, capList, std::max<size_t>(list.size(), 1u) * 4u);
        upload(bufPrim, prims.data(), prims.size() * 4u);
        upload(bufTile, tiles.data(), tiles.size() * 4u);
        if (!list.empty())
            upload(bufList, list.data(), list.size() * 4u);
        gl.BindBufferBase(GL_SHADER_STORAGE_BUFFER, 2, bufPrim);
        gl.BindBufferBase(GL_SHADER_STORAGE_BUFFER, 3, bufTile);
        gl.BindBufferBase(GL_SHADER_STORAGE_BUFFER, 4, bufList);
        if (!progDraw && !drawShaderLate()) // port 5300
            return;
        gl.UseProgram(progDraw);
        for (size_t first = 0; first < touched.size(); first += 65535u)
        {
            // more than 65535 tiles can't happen (128x128 grid); kept simple
            gl.DispatchCompute(static_cast<GLuint>(std::min<size_t>(touched.size() - first, 65535u)), 1, 1);
        }
        barrier();
    }
    void uploadImage(const uint32_t *prm, const std::vector<uint8_t> &bytes)
    {
        ensure(bufData, capData, bytes.size() + 4u);
        upload(bufData, bytes.data(), bytes.size());
        gl.BindBufferBase(GL_SHADER_STORAGE_BUFFER, 6, bufData);
        params(prm, 9);
        gl.UseProgram(progUpload);
        gl.DispatchCompute((prm[7] + 63u) / 64u, 1, 1);
        barrier();
    }
    // sho patch 1097: many transfers as one job. The data and the 9 values of each go up at once; each group (no two
    // transfers in it write the same page) is one pass, or a few when the sizes differ a lot, with a barrier after it.
    bool uploadBatchOk() const { return progUploadBatch && gl.Uniform1ui; }
    void uploadBatch(const std::vector<uint32_t> &prms, const std::vector<uint32_t> &groups, const std::vector<uint8_t> &bytes)
    {
        const uint32_t n = static_cast<uint32_t>(prms.size() / 9u);
        ensure(bufData, capData, bytes.size() + 4u);
        upload(bufData, bytes.data(), bytes.size());
        gl.BindBufferBase(GL_SHADER_STORAGE_BUFFER, 6, bufData);
        if (!bufUpPrm)
        {
            capUpPrm = std::max<size_t>(prms.size() * 4u, 4096u);
            bufUpPrm = buffer(capUpPrm, nullptr, GL_STREAM_DRAW);
        }
        ensure(bufUpPrm, capUpPrm, prms.size() * 4u);
        upload(bufUpPrm, prms.data(), prms.size() * 4u);
        gl.BindBufferBase(GL_SHADER_STORAGE_BUFFER, 7, bufUpPrm);
        gl.UseProgram(progUploadBatch);
        auto pass = [&](uint32_t k0, uint32_t k1, uint32_t groupsX)
        {
            for (uint32_t k = k0; k < k1; k += 65535u)
            {
                gl.Uniform1ui(0, k);
                gl.DispatchCompute(groupsX, std::min<uint32_t>(k1 - k, 65535u), 1);
            }
        };
        for (size_t g = 0; g < groups.size(); ++g)
        {
            const uint32_t g0 = groups[g], g1 = g + 1 < groups.size() ? groups[g + 1] : n;
            uint32_t k0 = g0, maxX = 0, sumX = 0;
            for (uint32_t k = g0; k < g1; ++k)
            {
                const uint32_t x = (prms[k * 9u + 7u] + 63u) / 64u;
                const uint32_t m = std::max(maxX, x);
                if (k > k0 && static_cast<uint64_t>(k - k0 + 1u) * m > 2ull * (sumX + x) + 64u)
                {
                    pass(k0, k, maxX); // (same group: no barrier needed between these)
                    k0 = k;
                    maxX = x;
                    sumX = x;
                    continue;
                }
                maxX = m;
                sumX += x;
            }
            pass(k0, g1, maxX);
            barrier();
        }
        gl.BindBufferBase(GL_SHADER_STORAGE_BUFFER, 7, bufParam);
    }
    void localCopy(const uint32_t *prm)
    {
        params(prm, 13);
        gl.UseProgram(progCopy);
        gl.DispatchCompute((prm[10] * prm[11] + 63u) / 64u, 1, 1);
        barrier();
    }
    // sho patch 0093: ops = 11 words per palette load / copy, done in order in one dispatch
    void clutBatch(const std::vector<uint32_t> &ops)
    {
        const uint32_t n = static_cast<uint32_t>(ops.size() / 11u);
        if (n == 0u)
            return;
        if (!progClutBatch)
        {
            for (uint32_t k = 0; k < n; ++k)
                clut(&ops[k * 11u]);
            return;
        }
        if (!bufClutOps)
        {
            gl.GenBuffers(1, &bufClutOps);
            capClutOps = 0;
        }
        ensure(bufClutOps, capClutOps, (ops.size() + 1u) * 4u);
        gl.BindBuffer(GL_SHADER_STORAGE_BUFFER, bufClutOps);
        gl.BufferSubData(GL_SHADER_STORAGE_BUFFER, 0, 4, &n);
        gl.BufferSubData(GL_SHADER_STORAGE_BUFFER, 4, static_cast<GLsizeiptr>(ops.size() * 4u), ops.data());
        gl.BindBufferBase(GL_SHADER_STORAGE_BUFFER, 7, bufClutOps);
        gl.UseProgram(progClutBatch);
        gl.DispatchCompute(1, 1, 1);
        barrier();
        gl.BindBufferBase(GL_SHADER_STORAGE_BUFFER, 7, bufParam);
    }
    void clut(const uint32_t *prm)
    {
        params(prm, 11);
        gl.UseProgram(progClut);
        gl.DispatchCompute(1, 1, 1);
        barrier();
    }
    void flashlight(const std::vector<uint32_t> &prm) // sho patch 0064
    {
        if (!progFlash)
            return;
        params(prm.data(), static_cast<uint32_t>(prm.size()));
        gl.UseProgram(progFlash);
        gl.DispatchCompute((prm[5] + 15u) / 16u, (prm[6] + 15u) / 16u, 1);
        barrier();
    }
    void readAll(uint8_t *dst)
    {
        gl.BindBuffer(GL_SHADER_STORAGE_BUFFER, bufVram);
        gl.GetBufferSubData(GL_SHADER_STORAGE_BUFFER, 0, GSMem::MEMORY_SIZE, dst);
    }
    // sho patch 0179: the picture without waiting for the GPU. lateStart copies all of GS memory, on the GPU, into
    // read-back buffer `slot` after everything queued so far and drops a fence; lateFinish (a frame later, when the
    // copy has long been done) takes the bytes out. glGetBufferSubData on GS memory itself (readAll) waits for every
    // draw queued before it to finish first: 2-3.5 ms a frame with nothing drawn, 9-15 ms in busy rooms.
    GLuint lateBuf[2] = {0, 0};
    bool lateOff = false; // sho patch 1091: the late copy is wrong on this driver (SelfTest) (1099: no longer for any Intel driver)
    GLsync lateFence[2] = {nullptr, nullptr};
    bool lateOk() const { return gl.CopyBufferSubData && gl.FenceSync && gl.ClientWaitSync && gl.DeleteSync; }
    void lateStart(int slot)
    {
        if (!lateBuf[slot])
        {
            gl.GenBuffers(1, &lateBuf[slot]);
            gl.BindBuffer(GL_COPY_WRITE_BUFFER, lateBuf[slot]);
            gl.BufferData(GL_COPY_WRITE_BUFFER, GSMem::MEMORY_SIZE, nullptr, GL_STREAM_READ);
        }
        barrier(); // the compute shaders' writes to GS memory, seen by the copy
        gl.BindBuffer(GL_COPY_READ_BUFFER, bufVram);
        gl.BindBuffer(GL_COPY_WRITE_BUFFER, lateBuf[slot]);
        gl.CopyBufferSubData(GL_COPY_READ_BUFFER, GL_COPY_WRITE_BUFFER, 0, 0, GSMem::MEMORY_SIZE);
        if (lateFence[slot])
            gl.DeleteSync(lateFence[slot]);
        lateFence[slot] = gl.FenceSync(GL_SYNC_GPU_COMMANDS_COMPLETE, 0);
        gl.Flush();
    }
    void lateFinish(int slot, uint8_t *dst)
    {
        if (lateFence[slot])
        {
            GLenum r;
            do
                r = gl.ClientWaitSync(lateFence[slot], GL_SYNC_FLUSH_COMMANDS_BIT, 1000000000ull);
            while (r == GL_TIMEOUT_EXPIRED);
            gl.DeleteSync(lateFence[slot]);
            lateFence[slot] = nullptr;
            if (r == GL_WAIT_FAILED)
            {
                readAll(dst);
                return;
            }
        }
        gl.BindBuffer(GL_COPY_READ_BUFFER, lateBuf[slot]);
        gl.GetBufferSubData(GL_COPY_READ_BUFFER, 0, GSMem::MEMORY_SIZE, dst);
    }
    void writeAll(const uint8_t *src)
    {
        upload(bufVram, src, GSMem::MEMORY_SIZE);
        barrierFull(); // sho patch 1097
    }
};

// ============================================================================ the GL thread
// sho patch 0088: what the GL thread spends its time on, by kind of job (in the [GS GPU] line every 5 s)
namespace
{
    enum JobKind
    {
        kJobDraw, kJobUpload, kJobClut, kJobCopy, kJobReadback, kJobWriteAll, kJobHiFill, kJobHiPresent, kJobHiRead,
        kJobFlashlight, kJobOther, kJobKinds
    };
    const char *const kJobNames[kJobKinds] = {"draw", "upload", "clut", "copy", "readback", "writeback", "hi-fill",
                                              "hi-present", "hi-read", "flashlight", "other"};
    std::atomic<uint64_t> s_jobNs[kJobKinds];
    std::atomic<uint32_t> s_jobCount[kJobKinds];
    std::atomic<uint64_t> s_drawPrims{0};
    // sho patch 0136: flat 2D (F_UI2D) encoded, for the 5 s report: [0] point-sampled triangles, [1] filtered
    // triangles, [2] point-sampled sprites, [3] filtered sprites
    std::atomic<uint32_t> s_flat2d[4];
    // sho patch 0176: why each draw job was cut (a draw job is one GPU pass with a full barrier after it, so a
    // frame cut into thousands of them is slow however few pixels it has). Counted for the [GS GPU] "jobs split by"
    // line; with gs_tricks=1 also the game functions behind each reason. s_cutWhy is set, under m_mutex, just
    // before CutBatchUnlocked, which takes it and puts it back to "other".
    enum CutWhy
    {
        kCutOther, kCutTexOverTarget, kCutTargetOverlap, kCutFull, kCutClutSlots, kCutClutFromTarget, kCutTransfer,
        kCutClear, kCutTexflush, kCutFlush, kCutPicture, kCutHiRes, kCutCpuAccess, kCutFlashlight, kCutKinds
    };
    const char *const kCutNames[kCutKinds] = {"other", "texture over a target", "targets overlap", "batch full",
                                              "palette slots", "palette from a target", "transfer", "clear",
                                              "TEXFLUSH", "flush (picture/FINISH)", "picture", "hi-res slot",
                                              "CPU access", "flashlight"};
    int s_cutWhy = kCutOther;
    std::atomic<uint32_t> s_cutCount[kCutKinds];
    std::atomic<uint32_t> s_cutTexLoose{0}; // texture-over-target cuts that unpadded pages wouldn't have made
    std::atomic<uint32_t> s_texflushSkipped{0};
    std::mutex s_cutWhoMutex;
    std::map<std::array<uint32_t, 6>, uint32_t> s_cutWho[kCutKinds];
    // PS2X_GPU_TEXFLUSH_CUT=0 (test switch, default on as before): TEXFLUSH doesn't end the draw job. The GPU reads
    // textures straight from GS memory when the job runs and every upload already ends the job, so TEXFLUSH has
    // nothing left to flush here; off only to measure what it costs.
    bool texflushCuts()
    {
        static const bool on = []
        {
            const char *e = std::getenv("PS2X_GPU_TEXFLUSH_CUT");
            return !(e && e[0] == '0');
        }();
        return on;
    }
    // sho patch 0179: PS2X_GPU_LATE_PICTURE=0 -- the window waits for the GPU each frame (as before 0179)
    bool latePictureOn()
    {
        static const bool on = []
        {
            const char *e = std::getenv("PS2X_GPU_LATE_PICTURE");
            return !(e && e[0] == '0');
        }();
        return on;
    }
    std::atomic<uint32_t> s_lateFrames{0}, s_waitFrames{0}; // pictures shown a frame late / waited for (report)
    std::atomic<uint32_t> s_gsPictureSkipped{0};             // port 3205: presents with no GS picture made (report)
    uint32_t s_boxFrame = 0;                                  // port 3206: presents counted while only the box shows it
    uint32_t gsBoxEvery()
    {
        static const uint32_t n = []
        {
            const char *e = std::getenv("PS2X_GS_BOX_EVERY");
            const long v = e ? std::strtol(e, nullptr, 10) : 4;
            return static_cast<uint32_t>(v < 1 ? 1 : v > 60 ? 60 : v);
        }();
        return n;
    }
    // the two copies in turn (under m_mutex): the request each was taken with, and its presentation serial (0: none)
    int s_lateNext = 0;
    GSPresentationRequest s_lateReq[2];
    uint64_t s_lateSerial[2] = {0u, 0u};
    template <class F>
    std::function<void()> timedJob(int kind, F &&f)
    {
        return [kind, f = std::forward<F>(f)]() mutable
        {
            const auto t0 = std::chrono::steady_clock::now();
            f();
            s_jobNs[kind].fetch_add(static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::nanoseconds>(
                                        std::chrono::steady_clock::now() - t0).count()),
                                    std::memory_order_relaxed);
            s_jobCount[kind].fetch_add(1u, std::memory_order_relaxed);
        };
    }
}

// sho patch 0105: at most this many jobs waiting for the GL thread. A scene the GPU couldn't keep up with (the fog
// with the game's own random numbers: 200k primitives, 34k draw jobs a frame, 0.85 s of GPU work each) let the queue
// grow to 43k jobs and their primitive lists until the GS thread ran out of memory ("job failed: bad allocation"):
// work was lost, a DMA completion with it, and RenderWare waited for it forever. Now the GS thread waits for the
// GL thread to catch up instead (the game slows down; nothing is dropped). PS2X_GPU_MAX_JOBS changes it.
static uint64_t ps2xGpuMaxQueuedJobs()
{
    static const uint64_t n = []
    {
        const char *e = std::getenv("PS2X_GPU_MAX_JOBS");
        const uint64_t v = e ? std::strtoull(e, nullptr, 0) : 0u;
        return v >= 64u ? v : 8192u;
    }();
    return n;
}

void GSGpuBackend::ThrottleQueue() const
{
    const uint64_t limit = ps2xGpuMaxQueuedJobs();
    std::unique_lock<std::mutex> lock(m_jobMutex);
    if (m_jobsQueued - m_jobsDone <= limit || std::this_thread::get_id() == m_glThreadId)
        return;
    static std::atomic<int> s_logged{0};
    if (s_logged.fetch_add(1) < 3)
        std::fprintf(stderr, "[GS GPU] %llu jobs waiting for the GL thread: the GS thread waits for it to catch up\n",
                     static_cast<unsigned long long>(m_jobsQueued - m_jobsDone));
    m_doneCv.wait(lock, [&] { return m_quit || m_jobsQueued - m_jobsDone <= limit / 2u; });
}

// sho patch 0093: the palette ops recorded so far go to the GL thread (as one job) ahead of anything else
void GSGpuBackend::FlushClutOps() const
{
    if (m_clutOps.empty())
        return;
    std::vector<uint32_t> ops;
    ops.swap(m_clutOps);
    Impl *impl = m_impl.get();
    std::function<void()> job = timedJob(kJobClut, [impl, ops = std::move(ops)] { impl->clutBatch(ops); });
    {
        std::lock_guard<std::mutex> lock(m_jobMutex);
        m_jobs.push_back(std::move(job));
        ++m_jobsQueued;
    }
    m_jobCv.notify_one();
}

// sho patch 1095: the pieces of one image transfer (the game sends a movie frame as ~800 small ones) go to the GL
// thread as one upload job instead of one each: each job is a dispatch and a full memory barrier, and on an Intel iGPU
// ~800 of them a frame (with the picture's read-back waiting for them) took 20-27 ms, more than a frame, so the GL
// thread fell ever further behind and the window kept an old picture (the main menu never showed). The pieces are
// joined while each carries on where the last one ended in the same transfer; anything else queued, and any palette
// load, sends them first, so the order of work is as before. PS2X_GPU_JOIN_UPLOADS=0: one job per piece, as before.
namespace
{
    bool joinUploadsOn()
    {
        static const bool on = []
        {
            const char *e = std::getenv("PS2X_GPU_JOIN_UPLOADS");
            return !(e && e[0] == '0');
        }();
        return on;
    }
    // sho patch 1097: one image transfer after another (the game sends a movie frame as ~800 transfers of one block
    // each, with their own positions, so 1095 had nothing to join) goes to the GL thread as one job: ~800 passes, each
    // with its own data and parameter update and a barrier, took the Intel iGPU 20-28 ms a frame. Transfers that write
    // none of the same pages as the ones before them in the group run in one pass; one that does starts a new group,
    // after a barrier, so a later transfer still lands on top. PS2X_GPU_BATCH_UPLOADS=0: one job per transfer.
    bool batchUploadsOn()
    {
        static const bool on = []
        {
            const char *e = std::getenv("PS2X_GPU_BATCH_UPLOADS");
            return !(e && e[0] == '0');
        }();
        return on;
    }
    // the 8 KiB pages of GS memory the transfer's pixels land on (the GPU's pixelByte: a pixel is in its page, or the
    // next one when the buffer starts part way into a page), as 512 bits
    std::array<uint64_t, 8> uploadPages(const std::array<uint32_t, 9> &p)
    {
        std::array<uint64_t, 8> m{};
        uint32_t pw, ph;
        switch (p[2])
        {
        case 0x02u: case 0x0Au: case 0x32u: case 0x3Au: pw = 64u; ph = 64u; break;
        case 0x13u: pw = 128u; ph = 64u; break;
        case 0x14u: pw = 128u; ph = 128u; break;
        default: pw = 64u; ph = 32u; break;
        }
        const uint32_t rrw = std::max<uint32_t>(p[5], 1u);
        const uint32_t y0 = p[4] + p[6] / rrw, y1 = p[4] + (p[6] + p[7] - 1u) / rrw;
        const uint32_t x0 = p[7] <= rrw && p[6] / rrw == (p[6] + p[7] - 1u) / rrw ? p[3] + p[6] % rrw : p[3];
        const uint32_t x1 = p[7] <= rrw && p[6] / rrw == (p[6] + p[7] - 1u) / rrw ? p[3] + (p[6] + p[7] - 1u) % rrw : p[3] + rrw - 1u;
        const uint32_t perRow = (p[1] * 64u) / pw;
        if (static_cast<uint64_t>(y1 / ph - y0 / ph + 1u) * (x1 / pw - x0 / pw + 1u) > 512u)
        {
            m.fill(~0ull);
            return m;
        }
        for (uint32_t r = y0 / ph; r <= y1 / ph; ++r)
            for (uint32_t c = x0 / pw; c <= x1 / pw; ++c)
                for (uint32_t d = 0; d < 2u; ++d)
                {
                    const uint32_t page = (p[0] / 32u + r * perRow + c + d) & 511u;
                    m[page >> 6u] |= 1ull << (page & 63u);
                }
        return m;
    }
    bool pagesMeet(const std::array<uint64_t, 8> &a, const std::array<uint64_t, 8> &b)
    {
        for (size_t i = 0; i < 8; ++i)
            if (a[i] & b[i])
                return true;
        return false;
    }
}
void GSGpuBackend::FlushUpload() const
{
    if (!m_upPending)
        return;
    m_upPending = false;
    std::vector<uint8_t> bytes;
    bytes.swap(m_upBytes);
    bytes.resize((bytes.size() + 3u) & ~static_cast<size_t>(3u), 0u);
    const std::array<uint32_t, 9> p = m_upPrm;
    Impl *impl = m_impl.get();
    std::function<void()> job;
    if (!m_upDone.empty()) // sho patch 1097: a batch
    {
        std::vector<uint32_t> prms;
        prms.swap(m_upDone);
        prms.insert(prms.end(), p.begin(), p.end());
        std::vector<uint32_t> groups;
        groups.swap(m_upGroups);
        job = timedJob(kJobUpload, [impl, prms = std::move(prms), groups = std::move(groups), bytes = std::move(bytes)]
                       {
                           if (impl->uploadBatchOk())
                               impl->uploadBatch(prms, groups, bytes);
                           else
                               for (size_t k = 0; k + 9u <= prms.size(); k += 9u)
                                   impl->uploadImage(prms.data() + k, bytes);
                       });
    }
    else
        job = timedJob(kJobUpload, [impl, p, bytes = std::move(bytes)] { impl->uploadImage(p.data(), bytes); });
    m_upGroups.clear();
    {
        std::lock_guard<std::mutex> lock(m_jobMutex);
        m_jobs.push_back(std::move(job));
        ++m_jobsQueued;
    }
    m_jobCv.notify_one();
}

void GSGpuBackend::Enqueue(std::function<void()> job) const
{
    ThrottleQueue(); // sho patch 0105
    FlushUpload();   // sho patch 1095
    FlushClutOps();
    {
        std::lock_guard<std::mutex> lock(m_jobMutex);
        m_jobs.push_back(std::move(job));
        ++m_jobsQueued;
    }
    m_jobCv.notify_one();
}

uint64_t GSGpuBackend::EnqueueTicket(std::function<void()> job) const
{
    ThrottleQueue(); // sho patch 0105
    FlushUpload();   // sho patch 1095
    FlushClutOps();
    uint64_t ticket;
    {
        std::lock_guard<std::mutex> lock(m_jobMutex);
        m_jobs.push_back(std::move(job));
        ticket = ++m_jobsQueued;
    }
    m_jobCv.notify_one();
    return ticket;
}

void GSGpuBackend::WaitTicket(uint64_t ticket) const
{
    std::unique_lock<std::mutex> lock(m_jobMutex);
    m_doneCv.wait(lock, [&] { return m_jobsDone >= ticket; });
}

void GSGpuBackend::RunAndWait(std::function<void()> job) const
{
    FlushUpload(); // sho patch 1095
    FlushClutOps();
    uint64_t ticket;
    {
        std::lock_guard<std::mutex> lock(m_jobMutex);
        m_jobs.push_back(std::move(job));
        ticket = ++m_jobsQueued;
    }
    m_jobCv.notify_one();
    std::unique_lock<std::mutex> lock(m_jobMutex);
    m_doneCv.wait(lock, [&] { return m_jobsDone >= ticket; });
}

void GSGpuBackend::ThreadMain()
{
    {
        std::lock_guard<std::mutex> lock(m_jobMutex);
        m_glThreadId = std::this_thread::get_id(); // sho patch 0105
    }
    for (;;)
    {
        std::function<void()> job;
        {
            std::unique_lock<std::mutex> lock(m_jobMutex);
            m_jobCv.wait(lock, [&] { return m_quit || !m_jobs.empty(); });
            if (m_jobs.empty())
                return;
            job = std::move(m_jobs.front());
            m_jobs.pop_front();
        }
        const auto jobStart = std::chrono::steady_clock::now();
        job();
        // sho patch 0076: how long the GL thread works per frame (the [GS GPU] line every 5 s)
        const uint64_t jobNs = static_cast<uint64_t>(
            std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now() - jobStart).count());
        m_glBusyNs.fetch_add(jobNs, std::memory_order_relaxed);
        {
            std::lock_guard<std::mutex> lock(m_jobMutex);
            ++m_jobsDone;
        }
        m_doneCv.notify_all();
    }
}

// ============================================================================ the backend
GSGpuBackend::GSGpuBackend() : m_impl(std::make_unique<Impl>())
{
    m_clutSlotBatch.assign(kClutSlots, 0u);
}

GSGpuBackend::~GSGpuBackend()
{
    if (m_started)
    {
        {
            std::lock_guard<std::mutex> lock(m_jobMutex);
            m_quit = true;
        }
        m_jobCv.notify_all();
        m_doneCv.notify_all(); // sho patch 0105: a GS thread waiting in ThrottleQueue
        m_thread.join();
    }
}

bool GSGpuBackend::Start()
{
    if (m_started)
        return m_impl->ok;
    m_started = true;
    m_thread = std::thread([this] { ThreadMain(); });
    bool ok = false;
    RunAndWait([&] { ok = m_impl->init(); });
    if (!ok)
        std::cerr << "[GS GPU] not available; drawing stays on the CPU" << std::endl;
    return ok;
}

void GSGpuBackend::Initialize(uint8_t *vram, uint32_t vramSize)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    CutBatchUnlocked();
    m_vram = vram;
    m_vramSize = vramSize;
    m_cpu.Initialize(vram, vramSize);
    m_transfer = {};
    m_transfer.direction = 3u;
    m_transferState = {};
    m_transferState.direction = 3u;
    m_clutDirty = true;
    m_clutCbp.fill(0u);
    if (m_vram)
    {
        m_mirrorValid = true;
        MirrorToGpuUnlocked();
    }
    HiInvalidateAllUnlocked(); // sho patch 0070
}

void GSGpuBackend::Reset()
{
    std::lock_guard<std::mutex> lock(m_mutex);
    CutBatchUnlocked();
    m_transfer = {};
    m_transfer.direction = 3u;
    m_transferState = {};
    m_transferState.direction = 3u;
    m_localToHostBuffer.clear();
    m_localToHostReadPos = 0u;
    m_clutDirty = true;
    m_clutCbp.fill(0u);
}

extern "C" void ps2xMemStackLine9709(const char *what); // port 9709 (native/ps2x_mem_9700.c)
void GSGpuBackend::MirrorFromGpuUnlocked() const
{
    if (m_mirrorValid || !m_vram)
        return;
    ps2xMemStackLine9709("all of GS memory read back from the GPU (MirrorFromGpuUnlocked)"); // port 9709: who asked
    uint8_t *dst = m_vram;
    Impl *impl = m_impl.get();
    RunAndWait(timedJob(kJobReadback, [impl, dst] { impl->readAll(dst); }));
    m_mirrorValid = true;
}

void GSGpuBackend::MirrorToGpuUnlocked()
{
    if (!m_vram)
        return;
    std::vector<uint8_t> copy(m_vram, m_vram + GSMem::MEMORY_SIZE);
    Impl *impl = m_impl.get();
    Enqueue(timedJob(kJobWriteAll, [impl, copy = std::move(copy)] { impl->writeAll(copy.data()); }));
}

// ---- primitives
void GSGpuBackend::CutBatchUnlocked()
{
    const int why = s_cutWhy; // sho patch 0176
    s_cutWhy = kCutOther;
    if (m_prims.empty())
    {
        m_pendingTargets.clear();
        m_batchKey = ~0u;
        return;
    }
    std::vector<uint32_t> prims;
    prims.swap(m_prims);
    m_prims.reserve(prims.capacity());
    Impl *impl = m_impl.get();
    Impl::HiParams hp;
    if (m_hiOn)
    {
        hp.w = m_hiW;
        hp.h = m_hiH;
        hp.sx = m_hiSx;
        hp.sy = m_hiSy;
    }
    s_drawPrims.fetch_add(prims.size() / kPrimWords, std::memory_order_relaxed);
    s_cutCount[why].fetch_add(1u, std::memory_order_relaxed); // sho patch 0176
    if (g_ps2xGsTricks.load(std::memory_order_relaxed))
    {
        std::lock_guard<std::mutex> whoLock(s_cutWhoMutex);
        auto &m = s_cutWho[why];
        auto it = m.find(t_ps2xGsIssuer);
        if (it != m.end())
            ++it->second;
        else if (m.size() < 64u)
            m.emplace(t_ps2xGsIssuer, 1u);
    }
    Enqueue(timedJob(kJobDraw, [impl, hp, prims = std::move(prims)] { impl->draw(prims, hp); }));
    m_mirrorValid = false;
    m_pendingTargets.clear();
    m_batchKey = ~0u;
    ++m_batchNumber;
}

void GSGpuBackend::AddPrimUnlocked(const uint32_t *words)
{
    m_prims.insert(m_prims.end(), words, words + kPrimWords);
    m_prims[m_prims.size() - kPrimWords + W_HI] = m_curHi; // sho patch 0070
    if (m_prims.size() >= static_cast<size_t>(kMaxBatchPrims) * kPrimWords)
    {
        s_cutWhy = kCutFull; // sho patch 0176
        CutBatchUnlocked();
    }
}

bool GSGpuBackend::TextureOverlapsPendingUnlocked(const GSDrawState &state) const
{
    // as GSCpuBackend::TextureOverlapsPending
    if (m_pendingTargets.empty())
        return false;
    const auto &tex = state.context.tex0;
    const uint32_t w = 1u << tex.tw, h = 1u << tex.th;
    const uint32_t bits = (tex.psm & 0x7u) == 0x3u ? 8u : (tex.psm & 0x7u) == 0x4u ? 4u : (tex.psm & 0xFu) == 0x2u || (tex.psm & 0xFu) == 0xAu ? 16u : 32u;
    const uint32_t pageW = bits >= 16u ? 64u : 128u;
    const uint32_t pageH = bits == 32u ? 32u : bits == 16u ? 64u : bits == 8u ? 64u : 128u;
    const uint32_t rowPages = std::max(1u, std::max<uint32_t>(tex.tbw * 64u, w) / pageW + 1u);
    const uint32_t pages = rowPages * (h / pageH + 2u);
    const uint32_t start = (tex.tbp0 * 256u) & (GSMem::MEMORY_SIZE - 1u);
    const uint32_t end = start + pages * 8192u;
    for (const auto &r : m_pendingTargets)
        if (start < r.end && r.start < end)
            return true;
    return false;
}

// sho patch 0176 (report only): the same test with the texture's own pages, no padding -- its rows of pages are
// TBW wide, the first one may start partway into a page (one page more at the end). A cut this wouldn't make is
// counted as "would not with unpadded pages"; nothing is drawn differently.
namespace
{
template <class Targets>
bool textureOverlapsTight(const GSDrawState &state, const Targets &pending)
{
    if (pending.empty())
        return false;
    const auto &tex = state.context.tex0;
    const uint32_t w = 1u << tex.tw, h = 1u << tex.th;
    const uint32_t bits = (tex.psm & 0x7u) == 0x3u ? 8u : (tex.psm & 0x7u) == 0x4u ? 4u : (tex.psm & 0xFu) == 0x2u || (tex.psm & 0xFu) == 0xAu ? 16u : 32u;
    const uint32_t pageW = bits >= 16u ? 64u : 128u;
    const uint32_t pageH = bits == 32u ? 32u : bits == 16u ? 64u : bits == 8u ? 64u : 128u;
    const uint32_t rowPages = std::max(1u, (tex.tbw * 64u) / pageW);
    const uint32_t pageRows = (h + pageH - 1u) / pageH;
    const uint32_t lastRowPages = std::min(rowPages, (w + pageW - 1u) / pageW);
    const uint32_t start = (tex.tbp0 * 256u) & (GSMem::MEMORY_SIZE - 1u);
    const uint32_t end = start + ((pageRows - 1u) * rowPages + lastRowPages + 1u) * 8192u;
    for (const auto &r : pending)
        if (start < r.end && r.start < end)
            return true;
    return false;
}
} // namespace

// a buffer laid out differently over memory another buffer in this batch writes: the tiles could run in an
// order that matters, so that starts a new batch
bool GSGpuBackend::TargetConflictsUnlocked(const GSDrawState &state) const
{
    if (m_pendingTargets.empty())
        return false;
    const auto &ctx = state.context;
    // sho patch 0108: the rows the primitive can reach (its lowest vertex, in the scissor), not the scissor's
    const uint32_t height = m_curRows ? m_curRows : static_cast<uint32_t>(ctx.scissor.y1) + 1u;
    auto conflicts = [&](std::pair<uint32_t, uint32_t> r, uint32_t key)
    {
        for (const auto &e : m_pendingTargets)
            if (e.key != key && r.first < e.end && e.start < r.second)
                return true;
        return false;
    };
    const uint32_t fkey = ctx.frame.fbp | (ctx.frame.fbw << 9u) | (static_cast<uint32_t>(ctx.frame.psm) << 16u);
    if (conflicts(bufferRange(ctx.frame.fbp, ctx.frame.fbw, height, ctx.frame.psm), fkey))
        return true;
    if (((ctx.test >> 16) & 1u) != 0u && !ctx.zbuf.zmask)
    {
        const uint32_t zkey = ctx.zbuf.zbp | (ctx.frame.fbw << 9u) | (static_cast<uint32_t>(ctx.zbuf.psm) << 16u) | 0x80000000u;
        if (conflicts(bufferRange(ctx.zbuf.zbp, ctx.frame.fbw, height, ctx.zbuf.psm), zkey))
            return true;
    }
    return false;
}

void GSGpuBackend::NoteTargetsUnlocked(const GSDrawState &state)
{
    const auto &ctx = state.context;
    // sho patch 0108: the rows the primitive can reach (its lowest vertex, in the scissor), not the scissor's
    const uint32_t height = m_curRows ? m_curRows : static_cast<uint32_t>(ctx.scissor.y1) + 1u;
    auto add = [&](std::pair<uint32_t, uint32_t> r, uint32_t key)
    {
        for (const auto &e : m_pendingTargets)
            if (e.start == r.first && e.end == r.second && e.key == key)
                return;
        m_pendingTargets.push_back({r.first, r.second, key});
    };
    add(bufferRange(ctx.frame.fbp, ctx.frame.fbw, height, ctx.frame.psm), ctx.frame.fbp | (ctx.frame.fbw << 9u) | (static_cast<uint32_t>(ctx.frame.psm) << 16u));
    if (((ctx.test >> 16) & 1u) != 0u && !ctx.zbuf.zmask)
        add(bufferRange(ctx.zbuf.zbp, ctx.frame.fbw, height, ctx.zbuf.psm),
            ctx.zbuf.zbp | (ctx.frame.fbw << 9u) | (static_cast<uint32_t>(ctx.zbuf.psm) << 16u) | 0x80000000u);
}

uint32_t GSGpuBackend::PublishClutUnlocked()
{
    const uint32_t slot = (m_clutSlot + 1u) % kClutSlots;
    // still used by the batch being recorded (64 palette loads in one batch): send that batch first
    if (m_clutSlotBatch[slot] == m_batchNumber)
    {
        s_cutWhy = kCutClutSlots; // sho patch 0176
        CutBatchUnlocked();
    }
    const uint32_t prm[11] = {kClutSlots, 1u, slot};
    FlushUpload(); // sho patch 1095: an image piece before it goes first
    m_clutOps.insert(m_clutOps.end(), prm, prm + 11); // sho patch 0093: sent with the others as one job
    m_clutSlot = slot;
    m_clutDirty = false;
    return slot;
}

// sho patch 0067: texture anti-aliasing (PS2X_TEXAA=0 or PC SETTINGS > TEXTURE AA turns it off)
namespace
{
    std::atomic<bool> g_gsTextureAA{[] {
        const char *e = std::getenv("PS2X_TEXAA");
        return !(e && e[0] == '0');
    }()};
}
void GSGpuSetTextureAA(bool enabled) { g_gsTextureAA.store(enabled, std::memory_order_relaxed); }
bool GSGpuTextureAAEnabled() { return g_gsTextureAA.load(std::memory_order_relaxed); }

namespace
{
    // the fields every primitive record has
    void encodeState(uint32_t *w, const GSDrawState &state, uint32_t type, uint32_t clutSlot)
    {
        const auto &ctx = state.context;
        uint32_t flags = 0;
        if (state.prim.iip) flags |= F_IIP;
        // sho patch 0145: the game's Textures toggle off: triangles drawn with their colours only (sprites -- the
        // text, the HUD, the screen copies -- keep theirs)
        const bool tri = state.prim.type == GS_PRIM_TRIANGLE || state.prim.type == GS_PRIM_TRISTRIP ||
                         state.prim.type == GS_PRIM_TRIFAN;
        if (state.prim.tme && !(tri && ps2xGameTexturesOff())) flags |= F_TME;
        if (state.prim.fge) flags |= F_FGE;
        if (state.prim.abe) flags |= F_ABE;
        if (state.prim.fst) flags |= F_FST;
        if (state.pabe) flags |= F_PABE;
        if (state.linearFilter) flags |= F_LINEAR;
        if (state.linearFilter && GSGpuTextureAAEnabled()) flags |= F_TEXAA; // sho patch 0067
        w[W_TYPE] = type | flags;
        w[W_FBP] = framePageBaseToBlock(ctx.frame.fbp);
        w[W_FMT] = (ctx.frame.fbw & 0xFFu) | (static_cast<uint32_t>(ctx.frame.psm) << 8u) | (static_cast<uint32_t>(ctx.zbuf.psm) << 16u) |
                   ((ctx.zbuf.zmask ? 1u : 0u) << 24u);
        w[W_FBMSK] = ctx.frame.fbmsk;
        w[W_ZBP] = framePageBaseToBlock(ctx.zbuf.zbp);
        w[W_TEST] = static_cast<uint32_t>(ctx.test);
        w[W_ALPHA] = static_cast<uint32_t>(ctx.alpha & 0xFFu) | (static_cast<uint32_t>((ctx.alpha >> 32) & 0xFFu) << 8u);
        w[W_MISC] = static_cast<uint32_t>(ctx.fba & 1u) | (static_cast<uint32_t>(state.texa.ta0) << 8u) | ((state.texa.aem ? 1u : 0u) << 16u) |
                    (static_cast<uint32_t>(state.texa.ta1) << 24u);
        w[W_FOG] = state.fogR | (state.fogG << 8u) | (state.fogB << 16u);
        w[W_TEX0] = (ctx.tex0.tbp0 & 0xFFFFu) | (static_cast<uint32_t>(ctx.tex0.tbw) << 16u) | (static_cast<uint32_t>(ctx.tex0.psm) << 24u);
        w[W_TEXWH] = state.textureWidth | (static_cast<uint32_t>(state.textureHeight) << 16u);
        w[W_TEX1] = ctx.tex0.tcc | (static_cast<uint32_t>(ctx.tex0.tfx) << 8u) | (static_cast<uint32_t>(ctx.tex0.cpsm) << 16u) | (static_cast<uint32_t>(ctx.tex0.csm) << 24u);
        w[W_TEX2] = ctx.tex0.csa | (clutSlot << 8u);
        w[W_CLAMP0] = static_cast<uint32_t>(ctx.clamp);
        w[W_CLAMP1] = static_cast<uint32_t>(ctx.clamp >> 32);
    }
    void setBox(uint32_t *w, int x0, int y0, int x1, int y1)
    {
        w[W_BB0] = static_cast<uint32_t>(x0) | (static_cast<uint32_t>(y0) << 16u);
        w[W_BB1] = static_cast<uint32_t>(x1) | (static_cast<uint32_t>(y1) << 16u);
    }
    uint32_t packColor(const GSVertex &v) { return v.r | (v.g << 8u) | (v.b << 16u) | (static_cast<uint32_t>(v.a) << 24u); }
}

void GSGpuBackend::EncodeLine(const GSPrimitiveBatch &batch)
{
    // GSCpuBackend::DrawLine, as points
    const GSDrawState &state = batch.state;
    const GSVertex &v0 = batch.vertices[0], &v1 = batch.vertices[1];
    const auto &ctx = state.context;
    const int ofx = ctx.xyoffset.ofx >> 4, ofy = ctx.xyoffset.ofy >> 4;
    int x0 = static_cast<int>(v0.x) - ofx, y0 = static_cast<int>(v0.y) - ofy;
    const int x1 = static_cast<int>(v1.x) - ofx, y1 = static_cast<int>(v1.y) - ofy;
    const int dx = std::abs(x1 - x0), dy = -std::abs(y1 - y0);
    const int sx = x0 < x1 ? 1 : -1, sy = y0 < y1 ? 1 : -1;
    int err = dx + dy;
    int totalSteps = std::max(std::abs(x1 - x0), std::abs(y1 - y0));
    if (totalSteps == 0)
        totalSteps = 1;
    uint32_t w[kPrimWords] = {};
    encodeState(w, state, 0u, m_clutSlot);
    w[W_TYPE] &= ~(F_TME | F_IIP); // a line's points carry their colour
    for (int step = 0;; ++step)
    {
        const float t = static_cast<float>(step) / static_cast<float>(totalSteps);
        uint8_t r, g, b, a;
        if (state.prim.iip)
        {
            r = clampU8(static_cast<int>(v0.r + (v1.r - v0.r) * t));
            g = clampU8(static_cast<int>(v0.g + (v1.g - v0.g) * t));
            b = clampU8(static_cast<int>(v0.b + (v1.b - v0.b) * t));
            a = clampU8(static_cast<int>(v0.a + (v1.a - v0.a) * t));
        }
        else
        {
            r = v1.r;
            g = v1.g;
            b = v1.b;
            a = v1.a;
        }
        const double z = v0.z + (v1.z - v0.z) * t;
        const uint8_t fog = clampU8(static_cast<int>(v0.fog + (v1.fog - v0.fog) * t));
        if (x0 >= ctx.scissor.x0 && x0 <= ctx.scissor.x1 && y0 >= ctx.scissor.y0 && y0 <= ctx.scissor.y1)
        {
            setBox(w, x0, y0, x0, y0);
            w[W_G + 8] = static_cast<uint32_t>(z);
            w[W_G + 9] = r | (g << 8u) | (b << 16u) | (static_cast<uint32_t>(a) << 24u);
            w[W_G + 10] = fog;
            AddPrimUnlocked(w);
        }
        if (x0 == x1 && y0 == y1)
            break;
        const int e2 = 2 * err;
        if (e2 >= dy)
        {
            err += dy;
            x0 += sx;
        }
        if (e2 <= dx)
        {
            err += dx;
            y0 += sy;
        }
    }
}

void GSGpuBackend::EncodeAndAdd(const GSPrimitiveBatch &batch)
{
    const GSDrawState &state = batch.state;
    const auto &ctx = state.context;
    const int ofx = ctx.xyoffset.ofx >> 4, ofy = ctx.xyoffset.ofy >> 4;
    uint32_t w[kPrimWords] = {};
    switch (state.prim.type)
    {
    case GS_PRIM_SPRITE:
    {
        // GSCpuBackend::DrawSprite
        const GSVertex &v0 = batch.vertices[0], &v1 = batch.vertices[1];
        int x0 = static_cast<int>(v0.x) - ofx, y0 = static_cast<int>(v0.y) - ofy;
        int x1 = static_cast<int>(v1.x) - ofx, y1 = static_cast<int>(v1.y) - ofy;
        if (x0 > x1)
            std::swap(x0, x1);
        if (y0 > y1)
            std::swap(y0, y1);
        const int spanX = std::max(1, x1 - x0), spanY = std::max(1, y1 - y0);
        const int ux1 = x0 + spanX - 1, uy1 = y0 + spanY - 1;
        if (ux1 < ctx.scissor.x0 || x0 > ctx.scissor.x1 || uy1 < ctx.scissor.y0 || y0 > ctx.scissor.y1)
            return;
        encodeState(w, state, 6u, m_clutSlot);
        setBox(w, clampInt(x0, ctx.scissor.x0, ctx.scissor.x1), clampInt(y0, ctx.scissor.y0, ctx.scissor.y1),
               clampInt(ux1, ctx.scissor.x0, ctx.scissor.x1), clampInt(uy1, ctx.scissor.y0, ctx.scissor.y1));
        w[W_G + 0] = static_cast<uint32_t>(x0);
        w[W_G + 1] = static_cast<uint32_t>(y0);
        w[W_G + 2] = static_cast<uint32_t>(spanX);
        w[W_G + 3] = static_cast<uint32_t>(spanY);
        if (state.prim.tme)
        {
            float u0f, v0f, u1f, v1f;
            if (state.prim.fst)
            {
                u0f = static_cast<float>(v0.u) / 16.0f;
                v0f = static_cast<float>(v0.v) / 16.0f;
                u1f = static_cast<float>(v1.u) / 16.0f;
                v1f = static_cast<float>(v1.v) / 16.0f;
            }
            else
            {
                const float q0 = (std::fabs(v0.q) > 1.0e-8f) ? v0.q : 1.0f;
                const float q1 = (std::fabs(v1.q) > 1.0e-8f) ? v1.q : 1.0f;
                u0f = (v0.s / q0) * static_cast<float>(state.textureWidth);
                v0f = (v0.t / q0) * static_cast<float>(state.textureHeight);
                u1f = (v1.s / q1) * static_cast<float>(state.textureWidth);
                v1f = (v1.t / q1) * static_cast<float>(state.textureHeight);
            }
            w[W_G + 4] = fbits(u0f);
            w[W_G + 5] = fbits(v0f);
            w[W_G + 6] = fbits(u1f);
            w[W_G + 7] = fbits(v1f);
            if (uiOneToOne((u1f - u0f) / static_cast<float>(spanX), 0.0f, 0.0f, (v1f - v0f) / static_cast<float>(spanY)))
            {
                w[W_TYPE] |= F_UI2D; // sho patch 0089
                s_flat2d[(w[W_TYPE] & F_LINEAR) != 0u ? 3 : 2].fetch_add(1u, std::memory_order_relaxed);
            }
        }
        w[W_G + 8] = static_cast<uint32_t>(v1.z);
        w[W_G + 9] = packColor(v1);
        w[W_G + 10] = v1.fog;
        AddPrimUnlocked(w);
        return;
    }
    case GS_PRIM_TRIANGLE:
    case GS_PRIM_TRISTRIP:
    case GS_PRIM_TRIFAN:
    {
        // GSCpuBackend::DrawTriangle
        const GSVertex *v = batch.vertices.data();
        const float fx0 = v[0].x - static_cast<float>(ofx), fy0 = v[0].y - static_cast<float>(ofy);
        const float fx1 = v[1].x - static_cast<float>(ofx), fy1 = v[1].y - static_cast<float>(ofy);
        const float fx2 = v[2].x - static_cast<float>(ofx), fy2 = v[2].y - static_cast<float>(ofy);
        int minX = static_cast<int>(std::floor(std::min({fx0, fx1, fx2})));
        int maxX = static_cast<int>(std::ceil(std::max({fx0, fx1, fx2})));
        int minY = static_cast<int>(std::floor(std::min({fy0, fy1, fy2})));
        int maxY = static_cast<int>(std::ceil(std::max({fy0, fy1, fy2})));
        minX = clampInt(minX, ctx.scissor.x0, ctx.scissor.x1);
        maxX = clampInt(maxX, ctx.scissor.x0, ctx.scissor.x1);
        minY = clampInt(minY, ctx.scissor.y0, ctx.scissor.y1);
        maxY = clampInt(maxY, ctx.scissor.y0, ctx.scissor.y1);
        const float denom = (fy1 - fy2) * (fx0 - fx2) + (fx2 - fx1) * (fy0 - fy2);
        if (std::fabs(denom) < 0.001f)
            return;
        encodeState(w, state, 3u, m_clutSlot);
        setBox(w, minX, minY, maxX, maxY);
        w[W_G + 0] = fbits(fx0);
        w[W_G + 1] = fbits(fy0);
        w[W_G + 2] = fbits(fx1);
        w[W_G + 3] = fbits(fy1);
        w[W_G + 4] = fbits(fx2);
        w[W_G + 5] = fbits(fy2);
        w[W_G + 6] = fbits(denom < 0.0f ? -1.0f : 1.0f);
        w[W_G + 7] = fbits(1.0f / std::fabs(denom));
        for (int k = 0; k < 3; ++k)
        {
            uint32_t *o = &w[W_G + 8 + k * 9];
            uint64_t zb;
            std::memcpy(&zb, &v[k].z, 8);
            o[0] = static_cast<uint32_t>(zb);
            o[1] = static_cast<uint32_t>(zb >> 32);
            o[2] = packColor(v[k]);
            o[3] = fbits(v[k].s);
            o[4] = fbits(v[k].t);
            o[5] = fbits(v[k].q);
            o[6] = v[k].u | (static_cast<uint32_t>(v[k].v) << 16u);
            o[7] = v[k].fog;
        }
        // sho patch 0089: flat 2D -- the three corners at one depth, no perspective (UV, or the same Q), mapped about
        // 1:1 and square to the screen (RenderWare's Im2D text and HUD quads): the hi-res pass samples it as at 1x
        if (state.prim.tme && v[0].z == v[1].z && v[1].z == v[2].z &&
            (state.prim.fst || (v[0].q == v[1].q && v[1].q == v[2].q)))
        {
            const float sgn = denom < 0.0f ? -1.0f : 1.0f, inv = 1.0f / std::fabs(denom);
            const float d0x = (fy1 - fy2) * sgn * inv, d1x = (fy2 - fy0) * sgn * inv, d2x = -d0x - d1x;
            const float d0y = (fx2 - fx1) * sgn * inv, d1y = (fx0 - fx2) * sgn * inv, d2y = -d0y - d1y;
            float U[3], V[3];
            for (int k = 0; k < 3; ++k)
            {
                if (state.prim.fst)
                {
                    U[k] = static_cast<float>(v[k].u) / 16.0f;
                    V[k] = static_cast<float>(v[k].v) / 16.0f;
                }
                else
                {
                    const float q = std::fabs(v[0].q) > 1.0e-20f ? v[0].q : 1.0f;
                    U[k] = v[k].s / q * static_cast<float>(state.textureWidth);
                    V[k] = v[k].t / q * static_cast<float>(state.textureHeight);
                }
            }
            if (uiOneToOne(U[0] * d0x + U[1] * d1x + U[2] * d2x, V[0] * d0x + V[1] * d1x + V[2] * d2x,
                           U[0] * d0y + U[1] * d1y + U[2] * d2y, V[0] * d0y + V[1] * d1y + V[2] * d2y))
            {
                w[W_TYPE] |= F_UI2D;
                s_flat2d[(w[W_TYPE] & F_LINEAR) != 0u ? 1 : 0].fetch_add(1u, std::memory_order_relaxed);
            }
        }
        AddPrimUnlocked(w);
        return;
    }
    case GS_PRIM_LINE:
    case GS_PRIM_LINESTRIP:
        EncodeLine(batch);
        return;
    case GS_PRIM_POINT:
    {
        const GSVertex &v0 = batch.vertices[0];
        const int px = static_cast<int>(v0.x) - ofx, py = static_cast<int>(v0.y) - ofy;
        if (px < ctx.scissor.x0 || px > ctx.scissor.x1 || py < ctx.scissor.y0 || py > ctx.scissor.y1)
            return;
        encodeState(w, state, 0u, m_clutSlot);
        w[W_TYPE] &= ~(F_TME | F_IIP);
        setBox(w, px, py, px, py);
        w[W_G + 8] = static_cast<uint32_t>(v0.z);
        w[W_G + 9] = packColor(v0);
        w[W_G + 10] = v0.fog;
        AddPrimUnlocked(w);
        return;
    }
    default:
        return;
    }
}

void GSGpuBackend::Submit(const GSPrimitiveBatch &batch)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    if (!m_vram || batch.vertexCount == 0u)
        return;
    // sho patch 0212: ui2d may read GS memory back for a texture the game drew in 3D (the inventory's item pictures):
    // the batch so far sent, everything queued drawn, the GPU's memory copied (once until something is drawn again)
    if (!m_selfTest) // sho patch 1088
        ps2xUi2DSetGsMemoryReader([](void *self) -> const uint8_t *
    {
        GSGpuBackend *b = static_cast<GSGpuBackend *>(self);
        if (ps2xLibrwAlone() || !b->m_vram)
            return nullptr;
        s_cutWhy = kCutCpuAccess;
        b->CutBatchUnlocked();
        b->MirrorFromGpuUnlocked();
        return b->m_vram;
    }, this);
    if (!m_selfTest) // sho patch 1088
        ps2xUi2DPrimitive(batch); // sho patch 0173: the game's 2D kept for the librw picture (GPU + LIBRW only)
    if (ps2xLibrwAlone() && !m_selfTest)
        return; // sho patch 0188: LIBRW ALONE: the primitive goes to librw (above) and isn't drawn here
    {
        // sho patch 0070 (may send the batch so far first). The rows it can reach: its lowest vertex, in the scissor
        const auto &ctx = batch.state.context;
        float maxY = -1.0e9f;
        for (uint32_t i = 0; i < batch.vertexCount && i < 3u; ++i)
            maxY = std::max(maxY, batch.vertices[i].y);
        const int lowest = static_cast<int>(std::ceil(maxY)) - (ctx.xyoffset.ofy >> 4);
        const uint32_t rows = static_cast<uint32_t>(std::clamp(lowest, static_cast<int>(ctx.scissor.y0), static_cast<int>(ctx.scissor.y1))) + 1u;
        m_curHi = HiPlanUnlocked(batch.state, false, rows);
        // sho patch 0108: the mirror rooms' slowdown. The buffers a batch writes were taken as tall as the scissor;
        // some passes there use a 513x449 scissor (0x200 / 0x1C0, one past the 512x448 screen), so the frame buffer at
        // block 0xE00 "reached" one page row more -- into the depth buffer at 0x1C00 -- and every primitive conflicted
        // with the one before (a buffer over another one's memory): 2,300 one-primitive draw jobs a frame instead of
        // ~150, ~90 ms of GPU time. Now each primitive counts only the rows it can reach.
        m_curRows = rows;
    }
    // sho patch 0176: which of the two (texture first, as the test runs), for the report
    if (batch.state.prim.tme && TextureOverlapsPendingUnlocked(batch.state))
    {
        if (!textureOverlapsTight(batch.state, m_pendingTargets))
            s_cutTexLoose.fetch_add(1u, std::memory_order_relaxed);
        s_cutWhy = kCutTexOverTarget;
        CutBatchUnlocked();
    }
    else if (TargetConflictsUnlocked(batch.state))
    {
        s_cutWhy = kCutTargetOverlap;
        CutBatchUnlocked();
    }
    if (batch.state.prim.tme && (isFourBitIndexedPsm(batch.state.context.tex0.psm) || isEightBitIndexedPsm(batch.state.context.tex0.psm)) && m_clutDirty)
        PublishClutUnlocked();
    m_clutSlotBatch[m_clutSlot] = m_batchNumber;
    NoteTargetsUnlocked(batch.state);
    EncodeAndAdd(batch);
    m_curHi = 0u;
    m_curRows = 0u;
}

// ============================================================================ sho patch 0070: hi-res slots
// Recording side (under m_mutex). A slot is a hi-res copy of one frame or depth buffer (512 wide: fbw 8, the
// top 448 rows). It is "valid" while it holds what GS memory holds there, drawn finer: every draw to that
// buffer goes to both. Anything else that writes that memory (an image upload, a local copy, a draw laid out
// differently over it, the CPU) makes it stale, and its next use fills it again from GS memory (scaled up,
// bilinear) -- then drawing continues hi-res from there.
void GSGpuBackend::HiUpdateScaleUnlocked()
{
    float sx, sy;
    std::chrono::steady_clock::time_point since;
    {
        std::lock_guard<std::mutex> lock(s_hiScaleMutex);
        sx = s_hiWantSx;
        sy = s_hiWantSy;
        since = s_hiWantSince;
    }
    bool on = hiResAllowed() && s_hooks.sharesHostTextures && m_impl->progDrawHi && m_impl->progHiUp && m_impl->progHiPresent &&
              (sx > 1.02f || sy > 1.02f);
    uint32_t w = 0u, h = 0u;
    if (on)
    {
        const float maxS = hiResMax();
        sx = std::clamp(sx, 1.0f, maxS);
        sy = std::clamp(sy, 1.0f, maxS);
        w = static_cast<uint32_t>(std::lround(512.0f * sx));
        h = static_cast<uint32_t>(std::lround(448.0f * sy));
        // sho patch 0173: the UI shook at hi-res because the picture was drawn at the shown size's own scale, e.g.
        // 4 x 3.21 for 2560x1440: a PS2 pixel became 3 rows in some places and 4 in others, so a picture or a line of
        // text moving down one PS2 pixel changed shape as it went. Now n x n hi-res pixels per PS2 pixel (n: the larger
        // scale, rounded up from 0.2 past a whole number; at least 2, at most PS2X_HIRES_MAX and ~9 million pixels);
        // hiPresent scales that to the shown size by area, the same for every pixel on every frame.
        if (hiResEven())
        {
            int n = static_cast<int>(std::ceil(std::max(sx, sy) - 0.2f));
            n = std::clamp(n, 2, std::max(2, static_cast<int>(maxS)));
            while (n > 2 && 512.0 * n * 448.0 * n > 9.0e6)
                --n;
            w = 512u * static_cast<uint32_t>(n);
            h = 448u * static_cast<uint32_t>(n);
        }
        // at most ~9 million pixels per slot (a 4K picture)
        const double area = static_cast<double>(w) * h;
        if (area > 9.0e6)
        {
            const double k = std::sqrt(9.0e6 / area);
            w = static_cast<uint32_t>(w * k);
            h = static_cast<uint32_t>(h * k);
        }
        w = std::min(w, 4096u);
        h = std::min(h, 4096u);
    }
    if (on == m_hiOn && w == m_hiW && h == m_hiH)
        return;
    // a new size waits until the window has stopped changing (dragging its edge)
    if (m_hiOn && on && std::chrono::steady_clock::now() - since < std::chrono::milliseconds(400))
        return;
    s_cutWhy = kCutHiRes; // sho patch 0176
    CutBatchUnlocked();
    for (HiSlot &slot : m_hi)
        slot = HiSlot{};
    m_hiOn = on;
    m_hiW = w;
    m_hiH = h;
    m_hiSx = on ? static_cast<float>(w) / 512.0f : 1.0f;
    m_hiSy = on ? static_cast<float>(h) / 448.0f : 1.0f;
    if (on)
    {
        Impl *impl = m_impl.get();
        Enqueue([impl, w, h] { impl->hiAlloc(w, h, kHiSlots); });
    }
    else
        s_hiWanted.store(0u, std::memory_order_release);
    std::cerr << "[GS GPU] hi-res " << (on ? "on: " : "off") << (on ? std::to_string(w) + "x" + std::to_string(h) : std::string()) << std::endl;
}

void GSGpuBackend::HiInvalidateAllUnlocked()
{
    for (HiSlot &slot : m_hi)
        slot.valid = false;
}

namespace
{
    int hiLogBudget()
    {
        static int budget = []
        {
            const char *e = ps2xDebugEnv("PS2X_HIRES_LOG");
            return e ? std::atoi(e) : 0;
        }();
        return budget;
    }
    std::atomic<int> s_hiLogged{0};
    bool hiLog() { return s_hiLogged.fetch_add(1) < hiLogBudget(); }
}

void GSGpuBackend::HiInvalidateUnlocked(uint32_t start, uint32_t end, int keep1, int keep2)
{
    for (int k = 0; k < kHiSlots; ++k)
    {
        HiSlot &slot = m_hi[k];
        if (slot.used && slot.valid && k != keep1 && k != keep2 && start < slot.end && slot.start < end)
        {
            slot.valid = false;
            if (hiLog())
                std::cerr << "[hires] slot " << k << " (" << (slot.depth ? "depth" : "colour") << " block 0x" << std::hex << slot.block
                          << ") out of date: memory 0x" << start << "-0x" << end << " written" << std::dec << std::endl;
        }
    }
}

int GSGpuBackend::HiSlotUnlocked(uint32_t block, uint32_t fbw, uint32_t psm, bool depth)
{
    ++m_hiClock;
    // 32/24-bit (and Z32/Z24) share a layout
    auto layout = [](uint32_t p) { return p & ~1u; };
    int k = -1;
    for (int i = 0; i < kHiSlots; ++i)
        if (m_hi[i].used && m_hi[i].block == block && m_hi[i].depth == depth)
            k = i;
    if (k >= 0 && (m_hi[k].fbw != fbw || layout(m_hi[k].psm) != layout(psm)))
    {
        s_cutWhy = kCutHiRes; // sho patch 0176
        CutBatchUnlocked();
        m_hi[k].valid = false;
    }
    if (k < 0)
    {
        k = 0;
        for (int i = 0; i < kHiSlots; ++i)
        {
            if (!m_hi[i].used)
            {
                k = i;
                break;
            }
            if (m_hi[i].lastUse < m_hi[k].lastUse)
                k = i;
        }
        s_cutWhy = kCutHiRes; // sho patch 0176
        CutBatchUnlocked(); // the batch so far may use the slot being reused
        m_hi[k] = HiSlot{};
        m_hi[k].used = true;
    }
    HiSlot &slot = m_hi[k];
    slot.block = block;
    slot.fbw = fbw;
    slot.psm = psm;
    slot.depth = depth;
    const auto range = bufferRange(block / 32u, fbw, 448u, psm);
    slot.start = range.first;
    slot.end = range.second;
    slot.lastUse = m_hiClock;
    if (!slot.valid)
    {
        s_cutWhy = kCutHiRes; // sho patch 0176
        CutBatchUnlocked();
        if (hiLog())
            std::cerr << "[hires] slot " << k << " filled from " << (depth ? "depth" : "colour") << " block 0x" << std::hex << block
                      << " psm 0x" << psm << std::dec << " fbw " << fbw << std::endl;
        const std::array<uint32_t, 11> p = {m_hiW, m_hiH, fbits(m_hiSx), fbits(m_hiSy), static_cast<uint32_t>(k) * m_hiW * m_hiH,
                                            block, fbw, psm, depth ? 1u : 0u, 512u, 448u};
        Impl *impl = m_impl.get();
        Enqueue(timedJob(kJobHiFill, [impl, p] { impl->hiFill(p); }));
        slot.valid = true;
    }
    return k;
}

uint32_t GSGpuBackend::HiPlanUnlocked(const GSDrawState &state, bool colourOnly, uint32_t rows)
{
    if (m_selfTest) // sho patch 1088: drawn at 1x only
        return 0u;
    if (!m_hiEverChecked)
    {
        m_hiEverChecked = true;
        HiUpdateScaleUnlocked();
    }
    if (!m_hiOn)
        return 0u;
    const auto &ctx = state.context;
    const uint32_t height = std::max(rows, 1u);
    const uint32_t ztst = static_cast<uint32_t>((ctx.test >> 17) & 3u);
    const bool drawsAnything = colourOnly || ztst != 0u;
    const bool fbWrites = drawsAnything && ctx.frame.fbmsk != 0xFFFFFFFFu;
    const bool zReads = !colourOnly && ztst >= 2u;
    const bool zWrites = !colourOnly && drawsAnything && !ctx.zbuf.zmask;
    const auto fr = bufferRange(ctx.frame.fbp, ctx.frame.fbw, height, ctx.frame.psm);
    const auto zr = bufferRange(ctx.zbuf.zbp, ctx.frame.fbw, height, ctx.zbuf.psm);
    const uint32_t fpsm = ctx.frame.psm, zpsm = ctx.zbuf.psm;
    const bool zFormatOk = zpsm == GS_PSM_Z32 || zpsm == GS_PSM_Z24 || zpsm == GS_PSM_Z16 || zpsm == GS_PSM_Z16S;
    const bool eligible = drawsAnything && (fpsm == GS_PSM_CT32 || fpsm == GS_PSM_CT24) && ctx.frame.fbw == 8u &&
                          (!(zReads || zWrites) || zFormatOk);
    if (!eligible)
    {
        if (fbWrites)
            HiInvalidateUnlocked(fr.first, fr.second);
        if (zWrites)
            HiInvalidateUnlocked(zr.first, zr.second);
        return 0u;
    }
    const int c = HiSlotUnlocked(framePageBaseToBlock(ctx.frame.fbp), ctx.frame.fbw, fpsm, false);
    int z = -1;
    if (zReads || zWrites)
        z = HiSlotUnlocked(framePageBaseToBlock(ctx.zbuf.zbp), ctx.frame.fbw, zpsm, true);
    // another slot over the memory this draws to (a buffer laid out differently) is out of date now
    if (fbWrites)
        HiInvalidateUnlocked(fr.first, fr.second, c, z);
    if (zWrites)
        HiInvalidateUnlocked(zr.first, zr.second, c, z);
    int t = -1;
    if (state.prim.tme && (ctx.tex0.psm == GS_PSM_CT32 || ctx.tex0.psm == GS_PSM_CT24))
    {
        for (int i = 0; i < kHiSlots; ++i)
        {
            const HiSlot &slot = m_hi[i];
            if (slot.used && slot.valid && !slot.depth && slot.block == ctx.tex0.tbp0 && slot.fbw == ctx.tex0.tbw)
            {
                t = i;
                m_hi[i].lastUse = m_hiClock;
                break;
            }
        }
    }
    return static_cast<uint32_t>(c + 1) | (static_cast<uint32_t>(z + 1) << 8u) | (static_cast<uint32_t>(t + 1) << 16u);
}

bool GSGpuBackend::DebugReadHiRes(uint32_t block, std::vector<uint8_t> &rgba, uint32_t &width, uint32_t &height)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    s_cutWhy = kCutCpuAccess; // sho patch 0176
    CutBatchUnlocked();
    rgba.clear();
    for (int k = 0; k < kHiSlots; ++k)
        if (m_hi[k].used && m_hi[k].valid && !m_hi[k].depth && m_hi[k].block == block)
        {
            width = m_hiW;
            height = m_hiH;
            rgba.resize(static_cast<size_t>(m_hiW) * m_hiH * 4u);
            Impl *impl = m_impl.get();
            const uint32_t offset = static_cast<uint32_t>(k) * m_hiW * m_hiH, count = m_hiW * m_hiH;
            uint32_t *dst = reinterpret_cast<uint32_t *>(rgba.data());
            RunAndWait(timedJob(kJobHiRead, [impl, offset, count, dst] { impl->hiRead(offset, count, dst); }));
            return true;
        }
    return false;
}

// ---- palettes
void GSGpuBackend::LoadClut(const GSTex0Reg &tex0, const GSTexClutReg &texclut)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    if (!m_vram || (!isFourBitIndexedPsm(tex0.psm) && !isEightBitIndexedPsm(tex0.psm)))
    {
        m_clutDirty = true;
        return;
    }
    switch (tex0.cld)
    {
    case 1u: break;
    case 2u: m_clutCbp[0] = tex0.cbp; break;
    case 3u: m_clutCbp[1] = tex0.cbp; break;
    case 4u:
        if (m_clutCbp[0] == tex0.cbp)
        {
            m_clutDirty = true;
            return;
        }
        m_clutCbp[0] = tex0.cbp;
        break;
    case 5u:
        if (m_clutCbp[1] == tex0.cbp)
        {
            m_clutDirty = true;
            return;
        }
        m_clutCbp[1] = tex0.cbp;
        break;
    default:
        m_clutDirty = true;
        return;
    }
    LoadClutUnlocked(tex0, texclut);
}

void GSGpuBackend::LoadClutUnlocked(const GSTex0Reg &tex0, const GSTexClutReg &texclut)
{
    m_clutDirty = true;
    const bool sixteen = tex0.cpsm == GS_PSM_CT16 || tex0.cpsm == GS_PSM_CT16S;
    const bool thirtyTwo = tex0.cpsm == GS_PSM_CT32 || tex0.cpsm == GS_PSM_CT24;
    if (!sixteen && !thirtyTwo)
        return;
    // the palette read sees what the primitives before it drew: if it's in memory they draw to, they go first
    const uint32_t cStart = (tex0.cbp * 256u) & (GSMem::MEMORY_SIZE - 1u), cEnd = cStart + 2u * 8192u;
    for (const auto &r : m_pendingTargets)
        if (cStart < r.end && r.start < cEnd)
        {
            s_cutWhy = kCutClutFromTarget; // sho patch 0176
            CutBatchUnlocked();
            break;
        }
    const uint32_t p[11] = {kClutSlots, 0u, 0u, tex0.psm, tex0.cpsm, tex0.csm, tex0.csa, tex0.cbp, texclut.cbw, texclut.cou, texclut.cov};
    FlushUpload(); // sho patch 1095: an image piece before it goes first
    m_clutOps.insert(m_clutOps.end(), p, p + 11); // sho patch 0093: sent with the others as one job
}

// ---- transfers
void GSGpuBackend::BeginTransfer(const GSTransferCommand &command)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    s_cutWhy = kCutTransfer; // sho patch 0176
    CutBatchUnlocked();
    // sho patch 0173: uploads also go to the librw picture's CPU copy of GS memory; local copies are noted there
    if (!m_selfTest) // sho patch 1088
    {
        if (command.direction == 2u)
            ps2xUi2DLocalCopy(command);
        else
            ps2xUi2DBeginTransfer(command);
    }
    m_transfer = command;
    m_transferState.x = command.trxpos.dsax;
    m_transferState.y = command.trxpos.dsay;
    m_transferState.totalPixels = static_cast<uint32_t>(command.trxreg.rrw) * static_cast<uint32_t>(command.trxreg.rrh);
    m_transferState.copiedPixels = 0u;
    m_transferState.direction = command.direction;
    m_transferState.localToHostPendingBytes = 0u;
    if (command.direction == 2u)
        PerformLocalToLocalUnlocked();
    else if (command.direction == 1u)
    {
        // sho patch 0188: LIBRW ALONE: the game reading GS memory back gets what uploads and copies left there, not
        // what it drew (nothing is drawn); said once (none seen in the 0129 inventory: the game doesn't do this)
        static bool s_aloneReadbackSaid = false;
        if (ps2xLibrwAlone() && !s_aloneReadbackSaid)
        {
            s_aloneReadbackSaid = true;
            std::fprintf(stderr, "[librw] LIBRW ALONE: the game read GS memory back (block 0x%X, %ux%u): it gets no drawing, as nothing is drawn\n",
                         command.bitbltbuf.sbp, command.trxreg.rrw, command.trxreg.rrh);
        }
        // local -> host: the CPU backend does it on the CPU copy
        MirrorFromGpuUnlocked();
        m_cpu.BeginTransfer(command);
        m_localToHostBuffer.clear();
        m_localToHostReadPos = 0u;
        std::vector<uint8_t> tmp(1u << 16);
        for (;;)
        {
            const uint32_t n = m_cpu.ConsumeLocalToHostBytes(tmp.data(), static_cast<uint32_t>(tmp.size()));
            if (n == 0u)
                break;
            m_localToHostBuffer.insert(m_localToHostBuffer.end(), tmp.begin(), tmp.begin() + n);
        }
        m_transferState.copiedPixels = m_transferState.totalPixels;
        m_transferState.localToHostPendingBytes = m_localToHostBuffer.size();
    }
}

void GSGpuBackend::PerformLocalToLocalUnlocked()
{
    const uint32_t rrw = m_transfer.trxreg.rrw, rrh = m_transfer.trxreg.rrh;
    const uint32_t total = rrw * rrh;
    if (total == 0u)
    {
        m_transferState.direction = 3u;
        return;
    }
    const auto &bb = m_transfer.bitbltbuf;
    const auto &pos = m_transfer.trxpos;
    // byte ranges the two rectangles can touch (whole pages); overlapping copies depend on their order
    auto range = [&](uint32_t bp, uint32_t bw, uint32_t psm, uint32_t sy, uint32_t h)
    {
        const uint32_t bits = GSInternal::bitsPerPixel(static_cast<uint8_t>(psm));
        const uint32_t pageH = bits == 32u ? 32u : bits == 16u ? 64u : bits == 8u ? 64u : 128u;
        const uint32_t rowPages = std::max(1u, bw) + 1u;
        const uint32_t start = ((bp / 32u) * 8192u + (sy / pageH) * rowPages * 8192u) & (GSMem::MEMORY_SIZE - 1u);
        return std::pair<uint32_t, uint32_t>(start, start + ((h + pageH - 1u) / pageH + 2u) * rowPages * 8192u);
    };
    const auto s = range(bb.sbp, bb.sbw, bb.spsm, pos.ssay, rrh);
    const auto d = range(bb.dbp, bb.dbw, bb.dpsm, pos.dsay, rrh);
    HiInvalidateUnlocked(d.first, d.second); // sho patch 0070
    if (s.first < d.second && d.first < s.second)
    {
        // in order, on the CPU copy
        MirrorFromGpuUnlocked();
        m_cpu.BeginTransfer(m_transfer);
        MirrorToGpuUnlocked();
    }
    else
    {
        std::array<uint32_t, 13> p = {bb.sbp, std::max<uint32_t>(bb.sbw, 1u), bb.spsm, pos.ssax, pos.ssay,
                                      bb.dbp, std::max<uint32_t>(bb.dbw, 1u), bb.dpsm, pos.dsax, pos.dsay, rrw, rrh, pos.dir};
        Impl *impl = m_impl.get();
        Enqueue(timedJob(kJobCopy, [impl, p] { impl->localCopy(p.data()); }));
        m_mirrorValid = false;
    }
    m_transferState.copiedPixels = total;
    m_transferState.direction = 3u;
}

void GSGpuBackend::UploadImage(const uint8_t *data, uint32_t sizeBytes)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    if (!data || sizeBytes == 0u || !m_vram || m_transferState.direction != 0u)
        return;
    if (m_transfer.trxreg.rrw == 0u || m_transfer.trxreg.rrh == 0u || m_transferState.totalPixels == 0u)
        return;
    s_cutWhy = kCutTransfer; // sho patch 0176
    CutBatchUnlocked();
    if (!m_selfTest) // sho patch 1088
        ps2xUi2DUpload(data, sizeBytes); // sho patch 0173
    const uint8_t dpsm = m_transfer.bitbltbuf.dpsm;
    const uint32_t rrw = m_transfer.trxreg.rrw;
    uint32_t bytesPerPixelX2; // bytes per pixel, times two (4-bit: 1)
    switch (dpsm)
    {
    case GS_PSM_CT32: case GS_PSM_Z32: bytesPerPixelX2 = 8u; break;
    case GS_PSM_CT24: case GS_PSM_Z24: bytesPerPixelX2 = 6u; break;
    case GS_PSM_CT16: case GS_PSM_CT16S: case GS_PSM_Z16: case GS_PSM_Z16S: bytesPerPixelX2 = 4u; break;
    case GS_PSM_T8: case GS_PSM_T8H: bytesPerPixelX2 = 2u; break;
    case GS_PSM_T4: case GS_PSM_T4HL: case GS_PSM_T4HH: bytesPerPixelX2 = 1u; break;
    default: return;
    }
    // as many whole pixels as the data has, up to the end of the transfer (GSCpuBackend::UploadImage)
    const uint32_t first = m_transferState.copiedPixels;
    const uint32_t remaining = m_transferState.totalPixels - first;
    uint32_t pixels = bytesPerPixelX2 == 1u ? sizeBytes * 2u : (sizeBytes * 2u) / bytesPerPixelX2;
    pixels = std::min(pixels, remaining);
    if (pixels == 0u)
        return;
    const uint32_t usedBytes = bytesPerPixelX2 == 1u ? (pixels + 1u) / 2u : pixels * bytesPerPixelX2 / 2u;
    {
        // sho patch 0070: the rows this part of the image lands on
        const uint32_t bits = GSInternal::bitsPerPixel(dpsm);
        const uint32_t pageH = bits == 32u || bits == 24u ? 32u : bits == 16u ? 64u : bits == 8u ? 64u : 128u;
        const uint32_t rowPages = std::max<uint32_t>(m_transfer.bitbltbuf.dbw, 1u) + 1u;
        const uint32_t y0 = m_transfer.trxpos.dsay + first / rrw, y1 = m_transfer.trxpos.dsay + (first + pixels - 1u) / rrw;
        const uint32_t start = ((m_transfer.bitbltbuf.dbp / 32u) * 8192u + (y0 / pageH) * rowPages * 8192u) & (GSMem::MEMORY_SIZE - 1u);
        HiInvalidateUnlocked(start, start + ((y1 / pageH) - (y0 / pageH) + 2u) * rowPages * 8192u);
    }
    std::array<uint32_t, 9> p = {m_transfer.bitbltbuf.dbp, std::max<uint32_t>(m_transfer.bitbltbuf.dbw, 1u), dpsm,
                                 m_transfer.trxpos.dsax, m_transfer.trxpos.dsay, rrw, first, pixels, 0u};
    // sho patch 1095: joined onto the piece before it when it carries on from it (a 4-bit piece only after an even
    // number of pixels: the bytes must line up); at most 4 MiB and one dispatch's worth of pixels at a time
    const bool joins = joinUploadsOn() && m_upPending && m_upPrm[0] == p[0] && m_upPrm[1] == p[1] && m_upPrm[2] == p[2] &&
                       m_upPrm[3] == p[3] && m_upPrm[4] == p[4] && m_upPrm[5] == p[5] && m_upPrm[6] + m_upPrm[7] == first &&
                       (bytesPerPixelX2 != 1u || (m_upPrm[7] & 1u) == 0u) && m_upBytes.size() + usedBytes <= GSMem::MEMORY_SIZE &&
                       m_upPrm[7] + pixels <= 65535u * 64u && // (one dispatch: at most 65535 groups of 64)
                       // sho patch 1097: and not onto a page another transfer of its group writes
                       (m_upDone.empty() || !pagesMeet(uploadPages({m_upPrm[0], m_upPrm[1], m_upPrm[2], m_upPrm[3], m_upPrm[4],
                                                                    m_upPrm[5], m_upPrm[6], m_upPrm[7] + pixels, m_upPrm[8]}),
                                                       m_upPagesGroup));
    if (joins)
    {
        m_upBytes.insert(m_upBytes.end(), data, data + usedBytes);
        m_upPrm[7] += pixels;
        if (!m_upDone.empty())
            m_upPagesLast = uploadPages(m_upPrm); // sho patch 1097
    }
    else if (joinUploadsOn() && batchUploadsOn() && m_upPending && m_upBytes.size() + usedBytes + 4u <= GSMem::MEMORY_SIZE &&
             m_upDone.size() < 9u * 8192u)
    {
        // sho patch 1097: a new transfer added to the batch; a new group when it writes a page the group already does
        std::array<uint32_t, 9> lastFull = m_upPrm;
        m_upDone.insert(m_upDone.end(), lastFull.begin(), lastFull.end());
        m_upBytes.resize((m_upBytes.size() + 3u) & ~static_cast<size_t>(3u), 0u);
        p[8] = static_cast<uint32_t>(m_upBytes.size());
        m_upBytes.insert(m_upBytes.end(), data, data + usedBytes);
        const std::array<uint64_t, 8> pages = uploadPages(p);
        for (size_t i = 0; i < 8; ++i)
            m_upPagesGroup[i] |= m_upPagesLast[i];
        if (pagesMeet(pages, m_upPagesGroup))
        {
            m_upGroups.push_back(static_cast<uint32_t>(m_upDone.size() / 9u));
            m_upPagesGroup.fill(0ull);
        }
        m_upPagesLast = pages;
        m_upPrm = p;
    }
    else
    {
        FlushUpload();
        ThrottleQueue(); // (as Enqueue does)
        FlushClutOps();  // palette loads before this piece go first
        m_upBytes.assign(data, data + usedBytes);
        m_upPrm = p;
        m_upPending = true;
        m_upGroups.assign(1, 0u); // sho patch 1097
        m_upPagesGroup.fill(0ull);
        m_upPagesLast = uploadPages(p);
    }
    if (!joinUploadsOn())
        FlushUpload();
    m_mirrorValid = false;
    // the transfer's progress, as the CPU backend counts it
    m_transferState.copiedPixels = first + pixels;
    if (m_transferState.copiedPixels >= m_transferState.totalPixels)
    {
        m_transferState.direction = 3u;
        m_transferState.totalPixels = 0u;
    }
    else
    {
        m_transferState.x = m_transfer.trxpos.dsax + (m_transferState.copiedPixels % rrw);
        m_transferState.y = m_transfer.trxpos.dsay + (m_transferState.copiedPixels / rrw);
    }
}

uint32_t GSGpuBackend::ConsumeLocalToHostBytes(uint8_t *dst, uint32_t maxBytes)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    if (!dst || maxBytes == 0u || m_localToHostReadPos >= m_localToHostBuffer.size())
        return 0u;
    const size_t count = std::min<size_t>(maxBytes, m_localToHostBuffer.size() - m_localToHostReadPos);
    std::memcpy(dst, m_localToHostBuffer.data() + m_localToHostReadPos, count);
    m_localToHostReadPos += count;
    m_transferState.localToHostPendingBytes = m_localToHostBuffer.size() - m_localToHostReadPos;
    return static_cast<uint32_t>(count);
}

GSTransferSnapshot GSGpuBackend::GetTransferSnapshot() const
{
    std::lock_guard<std::mutex> lock(m_mutex);
    GSTransferSnapshot r = m_transferState;
    r.localToHostPendingBytes = m_localToHostReadPos < m_localToHostBuffer.size() ? m_localToHostBuffer.size() - m_localToHostReadPos : 0u;
    return r;
}

// ---- the rest
bool GSGpuBackend::ClearFramebuffer(const GSContext &context, uint32_t rgba)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    if (!m_vram || context.frame.fbw == 0u)
        return false;
    const uint8_t psm = context.frame.psm;
    if (psm != GS_PSM_CT32 && psm != GS_PSM_CT24 && psm != GS_PSM_CT16 && psm != GS_PSM_CT16S)
        return false;
    ps2xUi2DClear(context, rgba); // sho patch 0195: librw's 2D sees the clear too (it isn't a primitive)
    if (ps2xLibrwAlone())
        return true; // sho patch 0188: LIBRW ALONE: not drawn (taken as done, so it isn't drawn as a sprite either)
    s_cutWhy = kCutClear; // sho patch 0176
    CutBatchUnlocked(); // (simplest: a batch of its own)
    uint8_t r = static_cast<uint8_t>(rgba), g = static_cast<uint8_t>(rgba >> 8u), b = static_cast<uint8_t>(rgba >> 16u), a = static_cast<uint8_t>(rgba >> 24u);
    if ((context.fba & 1ull) != 0ull && psm != GS_PSM_CT24)
        a |= 0x80u;
    uint32_t value;
    if (psm == GS_PSM_CT32 || psm == GS_PSM_CT24)
        value = r | (g << 8u) | (b << 16u) | (static_cast<uint32_t>(a) << 24u);
    else
        value = ((r >> 3) & 0x1Fu) | (((g >> 3) & 0x1Fu) << 5) | (((b >> 3) & 0x1Fu) << 10) | (a >= 0x40u ? 0x8000u : 0u);
    GSDrawState state{};
    state.context = context;
    m_curHi = HiPlanUnlocked(state, true, static_cast<uint32_t>(context.scissor.y1) + 1u); // sho patch 0070
    uint32_t w[kPrimWords] = {};
    encodeState(w, state, 7u, 0u);
    const uint32_t x0 = context.scissor.x0, y0 = context.scissor.y0;
    const uint32_t x1 = std::max<uint32_t>(x0, context.scissor.x1), y1 = std::max<uint32_t>(y0, context.scissor.y1);
    setBox(w, static_cast<int>(x0), static_cast<int>(y0), static_cast<int>(x1), static_cast<int>(y1));
    w[W_FBMSK] = psm == GS_PSM_CT16 || psm == GS_PSM_CT16S ? (context.frame.fbmsk & 0xFFFFu) : context.frame.fbmsk;
    w[W_G + 9] = value;
    AddPrimUnlocked(w);
    m_curHi = 0u;
    s_cutWhy = kCutClear; // sho patch 0176
    CutBatchUnlocked();
    return true;
}

void GSGpuBackend::Flush()
{
    std::lock_guard<std::mutex> lock(m_mutex);
    s_cutWhy = kCutFlush; // sho patch 0176
    CutBatchUnlocked();
}

void GSGpuBackend::TextureFlush()
{
    std::lock_guard<std::mutex> lock(m_mutex);
    if (!texflushCuts()) // sho patch 0176: PS2X_GPU_TEXFLUSH_CUT=0 (test switch)
    {
        if (!m_prims.empty())
            s_texflushSkipped.fetch_add(1u, std::memory_order_relaxed);
        return;
    }
    s_cutWhy = kCutTexflush; // sho patch 0176
    CutBatchUnlocked();
}

void GSGpuBackend::Sync(GSSyncReason)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    s_cutWhy = kCutFlush; // sho patch 0176
    CutBatchUnlocked();
}

// sho patch 0075: the picture for the window without holding up drawing.
// Before, every vsync the backend waited -- holding its lock, so the GS thread couldn't record anything -- for
// the GL thread to finish everything queued and copy all 4 MB of GS memory back, then converted the frame on
// the CPU. Now: (1) while the window shows hi-res frames of the same display setup, nothing is copied back at
// all (the window shows the hi-res copy; the 512x448 frame isn't needed); (2) otherwise the copy is queued
// under the lock but waited for outside it, into a buffer of its own, and converted outside it too, so the
// GS thread keeps recording the next frame meanwhile.
namespace
{
    bool hiResSlotFor(const GSPresentationRequest &request, uint32_t &fbp, uint32_t &fbw)
    {
        const bool en1 = (request.pmode & 1u) != 0u, en2 = (request.pmode & 2u) != 0u;
        // both circuits on the same frame a line apart (the PS2 anti-flicker blend): that frame
        const bool same = en1 && en2 && ((request.dispfb1 ^ request.dispfb2) & 0xFFFFFu) == 0u &&
                          ((request.dispfb1 >> 32) & 0x7FFu) == 0u && ((request.dispfb2 >> 32) & 0x7FFu) == 0u &&
                          ((request.dispfb1 >> 43) & 0x7FFu) <= 1u && ((request.dispfb2 >> 43) & 0x7FFu) <= 1u;
        if (!(en1 != en2 || same))
            return false;
        const uint64_t d = en1 ? request.dispfb1 : request.dispfb2;
        fbp = static_cast<uint32_t>(d & 0x1FFu);
        fbw = static_cast<uint32_t>((d >> 9) & 0x3Fu);
        const uint32_t psm = static_cast<uint32_t>((d >> 15) & 0x1Fu);
        const uint32_t dbx = static_cast<uint32_t>((d >> 32) & 0x7FFu), dby = same ? 0u : static_cast<uint32_t>((d >> 43) & 0x7FFu);
        return dbx == 0u && dby == 0u && fbw == 8u && (psm == GS_PSM_CT32 || psm == GS_PSM_CT24);
    }
}

// (sho patch 0085's dynamic resolution was taken out again in 0087: lowering the hi-res size, even to about 1x,
// didn't lower the GL thread's load -- it isn't the pixels -- and it only made the picture soft.)
// sho patch 0076: every ~5 s, how busy the GL thread is per frame and how far behind it runs
void GSGpuBackend::reportGlLoad(uint64_t serial)
{
    static const bool quiet = []
    {
        const char *e = ps2xDebugEnv("PS2X_GPU_LOG");
        return e && e[0] == '0';
    }();
    const auto now = std::chrono::steady_clock::now();
    if (m_glReportFrames == 0u)
        m_glReportStart = now;
    ++m_glReportFrames;
    uint64_t behind;
    {
        std::lock_guard<std::mutex> lock(m_jobMutex);
        behind = m_jobsQueued - m_jobsDone;
    }
    m_glReportMaxBehind = std::max<uint64_t>(m_glReportMaxBehind, behind);
    const double seconds = std::chrono::duration<double>(now - m_glReportStart).count();
    if (seconds < 5.0)
        return;
    const double busyMs = static_cast<double>(m_glBusyNs.exchange(0u, std::memory_order_relaxed)) / 1.0e6 / static_cast<double>(m_glReportFrames);
    if (!quiet)
    {
        std::fprintf(stderr, "[GS GPU] GL thread busy %.1f ms per frame (%u frames in %.1f s), up to %llu jobs queued%s%s\n", busyMs,
                     m_glReportFrames, seconds, static_cast<unsigned long long>(m_glReportMaxBehind),
                     m_hiOn ? ", hi-res " : "", m_hiOn ? (std::to_string(m_hiW) + "x" + std::to_string(m_hiH)).c_str() : "");
        // sho patch 0088: per frame, by kind of job: how many, and the GL thread's time on them
        std::string kinds;
        const double frames = static_cast<double>(std::max(1u, m_glReportFrames));
        for (int k = 0; k < kJobKinds; ++k)
        {
            const uint32_t n = s_jobCount[k].exchange(0u, std::memory_order_relaxed);
            const uint64_t ns = s_jobNs[k].exchange(0u, std::memory_order_relaxed);
            if (n == 0u)
                continue;
            char part[96];
            std::snprintf(part, sizeof part, " %s %.0f (%.2f ms)", kJobNames[k], n / frames, ns / 1.0e6 / frames);
            kinds += part;
        }
        const uint64_t prims = s_drawPrims.exchange(0u, std::memory_order_relaxed);
        std::fprintf(stderr, "[GS GPU]   per frame:%s; %.0f primitives drawn\n", kinds.c_str(), prims / frames);
        // sho patch 0176: why the draw jobs were cut, per frame, most first
        {
            uint32_t cuts[kCutKinds];
            uint32_t total = 0u;
            for (int k = 0; k < kCutKinds; ++k)
                total += (cuts[k] = s_cutCount[k].exchange(0u, std::memory_order_relaxed));
            const uint32_t loose = s_cutTexLoose.exchange(0u, std::memory_order_relaxed);
            const uint32_t skipped = s_texflushSkipped.exchange(0u, std::memory_order_relaxed);
            int order[kCutKinds];
            for (int k = 0; k < kCutKinds; ++k)
                order[k] = k;
            std::sort(order, order + kCutKinds, [&](int a, int b) { return cuts[a] > cuts[b]; });
            std::string why;
            for (int i = 0; i < kCutKinds && cuts[order[i]] != 0u; ++i)
            {
                char part[160];
                if (order[i] == kCutTexOverTarget && loose != 0u)
                    std::snprintf(part, sizeof part, "%s %s %.1f (%.1f of them not with unpadded pages)", i ? "," : "",
                                  kCutNames[order[i]], cuts[order[i]] / frames, loose / frames);
                else
                    std::snprintf(part, sizeof part, "%s %s %.1f", i ? "," : "", kCutNames[order[i]], cuts[order[i]] / frames);
                why += part;
            }
            std::string tail;
            if (!texflushCuts())
            {
                char part[96];
                std::snprintf(part, sizeof part, " (TEXFLUSH cuts off: %.1f skipped)", skipped / frames);
                tail = part;
            }
            if (total != 0u)
                std::fprintf(stderr, "[GS GPU]   draw jobs per frame %.1f, split by:%s%s\n", total / frames, why.c_str(), tail.c_str());
            // sho patch 0179: pictures shown from the copy a frame late, and ones that waited for the GPU
            const uint32_t lateN = s_lateFrames.exchange(0u, std::memory_order_relaxed);
            const uint32_t waitN = s_waitFrames.exchange(0u, std::memory_order_relaxed);
            const uint32_t skipN = s_gsPictureSkipped.exchange(0u, std::memory_order_relaxed); // port 3205
            if (lateN + waitN + skipN != 0u)
                std::fprintf(stderr, "[GS GPU]   window pictures from GS memory: %u a frame late (no wait), %u waited for the GPU, %u not made (not shown: port 3205)%s\n",
                             lateN, waitN, skipN, latePictureOn() ? "" : " (PS2X_GPU_LATE_PICTURE=0)");
            // with gs_tricks=1: the game call chains behind the two biggest reasons (3 each)
            if (g_ps2xGsTricks.load(std::memory_order_relaxed) && total != 0u)
            {
                std::lock_guard<std::mutex> whoLock(s_cutWhoMutex);
                for (int i = 0; i < 2 && cuts[order[i]] != 0u; ++i)
                {
                    const auto &m = s_cutWho[order[i]];
                    std::vector<std::pair<uint32_t, std::array<uint32_t, 6>>> list;
                    for (const auto &e : m)
                        list.emplace_back(e.second, e.first);
                    std::sort(list.begin(), list.end(), [](const auto &a, const auto &b) { return a.first > b.first; });
                    std::string from;
                    for (size_t j = 0; j < list.size() && j < 3u; ++j)
                    {
                        char head[48];
                        std::snprintf(head, sizeof head, "%s%.1f from", j ? " | " : "", list[j].first / frames);
                        from += head;
                        for (uint32_t a : list[j].second)
                        {
                            if (a == 0u)
                                break;
                            uint32_t off = 0u;
                            const char *name = g_ps2xGsTricksName ? g_ps2xGsTricksName(a, &off) : nullptr;
                            char part[96];
                            if (name)
                                std::snprintf(part, sizeof part, " 0x%X (%s+0x%X)", a, name, off);
                            else
                                std::snprintf(part, sizeof part, " 0x%X", a);
                            from += part;
                        }
                    }
                    std::fprintf(stderr, "[GS GPU]     %s: %s\n", kCutNames[order[i]], from.empty() ? "(no game call chain)" : from.c_str());
                }
                for (auto &m : s_cutWho)
                    m.clear();
            }
        }
        // sho patch 0136: the kinds of flat 2D (text, HUD, menus: F_UI2D) drawn, so which hi-res path drew them
        uint32_t flat[4];
        for (int k = 0; k < 4; ++k)
            flat[k] = s_flat2d[k].exchange(0u, std::memory_order_relaxed);
        if (m_hiOn && (flat[0] | flat[1] | flat[2] | flat[3]) != 0u)
            std::fprintf(stderr, "[GS GPU]   flat 2D per frame: triangles %.0f filtered, %.0f point-sampled; sprites %.0f filtered, %.0f point-sampled\n",
                         flat[1] / frames, flat[0] / frames, flat[3] / frames, flat[2] / frames);
    }
    (void)serial;
    m_glReportFrames = 0u;
    m_glReportMaxBehind = 0u;
}

PresentationFrame GSGpuBackend::Present(const GSPresentationRequest &request)
{
    thread_local std::vector<uint8_t> snapshot;
    uint64_t ticket = 0u;
    uint64_t serial = 0u;
    int slot = -1;
    uint32_t fbp = 0u, fbw = 0u;
    bool copied = false;
    bool fast = false;
    PresentationFrame fastFrame;
    GSPresentationRequest shownRequest{}; // sho patch 0179: the request of the frame shown a frame late
    bool lateShown = false;
    uint64_t waitFor = 0u;
    uint32_t hiH = 0u;
    float hiSy = 1.0f;
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        s_cutWhy = kCutPicture; // sho patch 0176
        CutBatchUnlocked();
        ps2xUi2DPresent(request); // sho patch 0173: the shown frame's 2D handed to the librw picture
        if (ps2xLibrwAlone())
            return {}; // sho patch 0188: LIBRW ALONE: no GS picture (nothing was drawn; librw's is shown)
        // port 3206: only the box shows it: of every N presents, N-2 make nothing, the next starts the GPU copy, the
        // last shows that copy (a frame late, as 0179's pictures are)
        int boxStep = 0; // 0 a picture as before, 1 none, 2 the copy started only
        if (g_ps2xGsPictureBoxOnly.load(std::memory_order_relaxed) && gsBoxEvery() > 1u)
        {
            const uint32_t n = gsBoxEvery(), k = s_boxFrame++ % n;
            boxStep = k + 2u < n ? 1 : k + 2u == n ? 2 : 0;
        }
        else
            s_boxFrame = 0;
        if (!g_ps2xGsPictureWanted.load(std::memory_order_relaxed) || boxStep == 1)
        {
            // port 3205: no one is looking at the GS picture. The late copies' chain starts over (the next picture
            // shown is this frame's own, waited for once), and no hi-res frame is counted as shown.
            s_lateSerial[0] = s_lateSerial[1] = 0u;
            m_frameTickets.clear();
            m_hiPresentStreak = 0;
            s_gsPictureSkipped.fetch_add(1u, std::memory_order_relaxed);
            return {};
        }
        HiUpdateScaleUnlocked(); // sho patch 0070
        m_hiEverChecked = true;
        serial = ++m_presentSerial; // every presentation counts: an old hi-res picture is never shown
        hiH = m_hiH;
        hiSy = m_hiSy;
        if (!m_vram)
            return {};
        // sho patch 0070: one circuit showing a 512-wide 32-bit frame from its top-left corner, and that frame
        // drawn hi-res: the hi-res copy goes to the window
        if (m_hiOn && s_hooks.sharesHostTextures && hiResSlotFor(request, fbp, fbw))
        {
            for (int k = 0; k < kHiSlots; ++k)
            {
                const HiSlot &h = m_hi[k];
                if (h.used && h.valid && !h.depth && h.block == framePageBaseToBlock(fbp) && h.fbw == fbw)
                    slot = k;
            }
        }
        if (slot >= 0)
        {
            const uint32_t offset = static_cast<uint32_t>(slot) * m_hiW * m_hiH, w = m_hiW, h = m_hiH;
            Impl *impl = m_impl.get();
            const uint64_t ticket = EnqueueTicket(timedJob(kJobHiPresent, [impl, offset, w, h, serial] { impl->hiPresent(offset, w, h, h, serial); }));
            // sho patch 0076: at most N frames queued ahead of the GL thread (wait for the oldest below); 0085:
            // N = 1 by default (was 2), so the game is never more than a frame ahead of what's on screen
            m_frameTickets.push_back(ticket);
            while (m_frameTickets.size() > framesAhead())
            {
                waitFor = m_frameTickets.front();
                m_frameTickets.pop_front();
            }
            // (1) the same setup as the last frames shown hi-res: no 512x448 frame needed
            if (m_hiPresentStreak >= 2 && request.pmode == m_hiLastRequest.pmode && request.dispfb1 == m_hiLastRequest.dispfb1 &&
                request.dispfb2 == m_hiLastRequest.dispfb2 && request.display1 == m_hiLastRequest.display1 &&
                request.display2 == m_hiLastRequest.display2 && request.smode2 == m_hiLastRequest.smode2)
            {
                PresentationFrame frame;
                frame.width = m_hiLastWidth;
                frame.height = m_hiLastHeight;
                frame.displayFbp = frame.sourceFbp = fbp;
                frame.pixels.assign(640u * 512u * 4u, 0u); // (not shown: the window draws the hi-res copy)
                s_hiWantRows.store(std::min(h, static_cast<uint32_t>(std::lround(frame.height * m_hiSy))), std::memory_order_relaxed);
                fastFrame = std::move(frame);
                fast = true;
            }
        }
        if (slot < 0)
            m_frameTickets.clear();
        // (2) GS memory copied back for the CPU conversion: queued here, waited for below
        if (!fast)
        {
            snapshot.resize(GSMem::MEMORY_SIZE);
            // sho patch 0179: the window's picture with no hi-res copy for it (1x, or a frame hi-res doesn't draw):
            // this frame's GS memory is copied on the GPU (lateStart) and the copy queued a frame ago is shown, with
            // the request it was taken with. The GPU is a frame ahead of what the window waits for, so the wait is
            // short; the picture is a frame (16.7 ms) later. Not for the GS thread's early latch (0109: the frame
            // before it is cleared, now) or without the GS thread.
            Impl *impl = m_impl.get();
            const bool late = latePictureOn() && !impl->lateOff && slot < 0 && !t_ps2xGfxThread && ps2xGsThreadEnabled() && impl->lateOk();
            if (late)
            {
                const int cur = s_lateNext;
                const int prev = cur ^ 1;
                Enqueue(timedJob(kJobReadback, [impl, cur] { impl->lateStart(cur); }));
                s_lateReq[cur] = request;
                s_lateSerial[cur] = serial;
                s_lateNext = prev;
                if (s_lateSerial[prev] != 0u && s_lateSerial[prev] + 1u == serial)
                {
                    uint8_t *dst = snapshot.data();
                    ticket = EnqueueTicket(timedJob(kJobReadback, [impl, prev, dst] { impl->lateFinish(prev, dst); }));
                    shownRequest = s_lateReq[prev];
                    lateShown = true;
                }
                s_lateSerial[prev] = 0u;
            }
            else
            {
                s_lateSerial[0] = s_lateSerial[1] = 0u; // a copy started before this isn't the frame before the next
            }
            if (boxStep == 2 && !lateShown) // port 3206: the copy is started; the next present shows it
            {
                s_gsPictureSkipped.fetch_add(1u, std::memory_order_relaxed);
                return {};
            }
            if (!lateShown)
            {
                if (m_mirrorValid)
                {
                    std::memcpy(snapshot.data(), m_vram, GSMem::MEMORY_SIZE);
                    copied = true;
                }
                else
                {
                    uint8_t *dst = snapshot.data();
                    ticket = EnqueueTicket(timedJob(kJobReadback, [impl, dst] { impl->readAll(dst); }));
                }
            }
        }
    }
    reportGlLoad(serial);
    if (fast)
    {
        if (waitFor != 0u)
            WaitTicket(waitFor);
        s_hiWanted.store(serial, std::memory_order_release);
        return fastFrame;
    }
    if (!copied)
        WaitTicket(ticket);
    (lateShown ? s_lateFrames : s_waitFrames).fetch_add(1u, std::memory_order_relaxed); // sho patch 0179
    thread_local GSCpuBackend presenter;
    presenter.Initialize(snapshot.data(), static_cast<uint32_t>(snapshot.size()));
    PresentationFrame frame = presenter.Present(lateShown ? shownRequest : request);

    uint64_t want = 0u;
    if (slot >= 0 && frame && !frame.usedPreferred && frame.sourceFbp == fbp && frame.width == 512u && frame.height <= 448u)
    {
        want = serial;
        s_hiWantRows.store(std::min(hiH, static_cast<uint32_t>(std::lround(frame.height * hiSy))), std::memory_order_relaxed);
    }
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (want != 0u)
        {
            ++m_hiPresentStreak;
            m_hiLastRequest = request;
            m_hiLastWidth = frame.width;
            m_hiLastHeight = frame.height;
        }
        else
            m_hiPresentStreak = 0;
    }
    if (hiLog())
        std::cerr << "[hires] present: pmode 0x" << std::hex << request.pmode << " dispfb1 0x" << request.dispfb1 << " dispfb2 0x"
                  << request.dispfb2 << std::dec << " frame " << frame.width << "x" << frame.height << " source " << frame.sourceFbp
                  << (frame.usedPreferred ? " (preferred)" : "") << (want ? " -> hi-res" : "") << std::endl;
    s_hiWanted.store(want, std::memory_order_release);
    return frame;
}

uint32_t GSGpuBackend::ReadVram(uint32_t psm, uint32_t base, uint32_t bw, uint32_t x, uint32_t y) const
{
    std::lock_guard<std::mutex> lock(m_mutex);
    s_cutWhy = kCutCpuAccess; // sho patch 0176
    const_cast<GSGpuBackend *>(this)->CutBatchUnlocked();
    MirrorFromGpuUnlocked();
    return m_cpu.ReadVram(psm, base, bw, x, y);
}

void GSGpuBackend::WriteVram(uint32_t psm, uint32_t base, uint32_t bw, uint32_t x, uint32_t y, uint32_t value)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    s_cutWhy = kCutCpuAccess; // sho patch 0176
    CutBatchUnlocked();
    MirrorFromGpuUnlocked();
    m_cpu.WriteVram(psm, base, bw, x, y, value);
    MirrorToGpuUnlocked();
    HiInvalidateAllUnlocked(); // sho patch 0070
}

void GSGpuBackend::SnapshotVram(std::vector<uint8_t> &out) const
{
    std::lock_guard<std::mutex> lock(m_mutex);
    s_cutWhy = kCutCpuAccess; // sho patch 0176
    const_cast<GSGpuBackend *>(this)->CutBatchUnlocked();
    MirrorFromGpuUnlocked();
    if (!m_vram)
    {
        out.clear();
        return;
    }
    out.assign(m_vram, m_vram + m_vramSize);
}

// sho patch 0064: light the frame buffer with the flashlight, in order with the drawing around it
void GSGpuBackend::ApplyFlashlight(const GSFlashlightPass &pass)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    if (!m_vram || pass.width == 0u || pass.height == 0u)
        return;
    s_cutWhy = kCutFlashlight; // sho patch 0176
    CutBatchUnlocked();
    std::vector<uint32_t> prm(52u, 0u);
    auto putf = [&](size_t k, float v) { std::memcpy(&prm[k], &v, 4u); };
    auto put3 = [&](size_t k, const float *v) { putf(k, v[0]); putf(k + 1u, v[1]); putf(k + 2u, v[2]); };
    const GSFlashlightParams &p = pass.params;
    prm[0] = pass.fbBlock;
    prm[1] = pass.fbw;
    prm[2] = pass.fpsm;
    prm[3] = pass.zBlock;
    prm[4] = pass.zpsm;
    prm[5] = pass.width;
    prm[6] = pass.height;
    prm[7] = static_cast<uint32_t>(std::clamp(p.lightCount, 0, GSFlashlightParams::kMaxLights));
    put3(8u, p.camRight);
    put3(11u, p.camUp);
    put3(14u, p.camAt);
    put3(17u, p.camPos);
    putf(20u, p.viewWindow[0]);
    putf(21u, p.viewWindow[1]);
    putf(22u, p.zScale);
    putf(23u, p.zShift);
    putf(24u, pass.strength);
    prm[25] = pass.psp ? 1u : 0u; // sho patch 0160: FLASHLIGHT = PSP
    putf(26u, p.lightScale);
    for (int i = 0; i < GSFlashlightParams::kMaxLights; ++i)
    {
        const size_t b = 28u + static_cast<size_t>(i) * 12u;
        put3(b, p.lights[i].pos);
        put3(b + 3u, p.lights[i].dir);
        putf(b + 6u, p.lights[i].cosOuter);
        put3(b + 7u, p.lights[i].color);
        putf(b + 10u, p.apexBack[i]); // sho patch 0160
        putf(b + 11u, p.tanHalf[i]);
    }
    // sho patch 0070: the same on the hi-res copies (if both buffers have one), else that copy is out of date
    int c = -1, z = -1;
    for (int k = 0; k < kHiSlots; ++k)
    {
        const HiSlot &slot = m_hi[k];
        if (!slot.used || !slot.valid)
            continue;
        if (!slot.depth && slot.block == pass.fbBlock && slot.fbw == pass.fbw)
            c = k;
        if (slot.depth && slot.block == pass.zBlock && slot.fbw == pass.fbw)
            z = k;
    }
    std::vector<uint32_t> prmHi;
    if (m_hiOn && c >= 0 && z >= 0)
    {
        prmHi = prm;
        prmHi.resize(56u, 0u);
        prmHi[5] = m_hiW;
        prmHi[6] = m_hiH;
        prmHi[52] = static_cast<uint32_t>(c) * m_hiW * m_hiH;
        prmHi[53] = static_cast<uint32_t>(z) * m_hiW * m_hiH;
        prmHi[54] = static_cast<uint32_t>(std::max(1L, std::lround(std::max(m_hiSx, m_hiSy))));
    }
    else if (c >= 0)
        m_hi[c].valid = false;
    Impl *impl = m_impl.get();
    Enqueue(timedJob(kJobFlashlight, [impl, prm = std::move(prm), prmHi = std::move(prmHi)]
            {
                impl->flashlight(prm);
                if (!prmHi.empty())
                    impl->flashlightHi(prmHi);
            }));
    m_mirrorValid = false;
}

// ============================================================================ sho patch 1088: start-up self-test
// The GPU backend was only ever checked on NVIDIA. On an Intel iGPU (RaptorLake, OpenGL 4.5) GS memory itself came
// out damaged (pictures speckled in blocks, the Konami logo as outlines only), and the librw picture with it. So
// before the GPU backend takes over, the same work is done here on the GPU and on the CPU backend, each on a
// scratch copy of GS memory: image uploads in every format, local copies, palettes, sprites (point and bilinear,
// 32- and 16-bit frame buffers, blending) and triangles (Gouraud, depth tests, perspective and filtered textures,
// alpha test, fog). The two copies must match byte for byte after every step. If they don't, the log names the
// step and the first bytes that differ, and the GS stays on the CPU backend (a correct picture, at CPU speed).
// PS2X_GS_GPU_SELFTEST=0 skips it; =force keeps the GPU backend even when a step fails (to see the damage).
namespace
{
    struct SelfTestRng
    {
        uint32_t s = 0x2545F491u;
        uint32_t next()
        {
            s ^= s << 13;
            s ^= s >> 17;
            s ^= s << 5;
            return s;
        }
        void fill(std::vector<uint8_t> &v)
        {
            for (auto &b : v)
                b = static_cast<uint8_t>(next() >> 7);
        }
    };
    uint32_t selfTestBytesPerPixelX2(uint8_t psm)
    {
        switch (psm)
        {
        case GS_PSM_CT32: case GS_PSM_Z32: return 8u;
        case GS_PSM_CT24: case GS_PSM_Z24: return 6u;
        case GS_PSM_CT16: case GS_PSM_CT16S: case GS_PSM_Z16: case GS_PSM_Z16S: return 4u;
        case GS_PSM_T8: case GS_PSM_T8H: return 2u;
        default: return 1u;
        }
    }
}

bool GSGpuBackend::SelfTest()
{
    if (const char *e = std::getenv("PS2X_GS_GPU_SELFTEST"); e && e[0] == '0')
    {
        std::cerr << "[GS GPU] self-test skipped (PS2X_GS_GPU_SELFTEST=0)" << std::endl;
        return true;
    }
    const char *force = std::getenv("PS2X_GS_GPU_SELFTEST");
    const bool forced = force && std::strcmp(force, "force") == 0;
    const auto t0 = std::chrono::steady_clock::now();

    // sho patch 2051: a pass is remembered (gs_shaders/selftest_<key>.ok) for this graphics card, driver, shaders and
    // build, and later starts skip the test (26-70 s on the ROG Ally X's AMD driver). A new driver, a changed shader or
    // a new build makes a new key, so it runs again then. PS2X_GS_GPU_SELFTEST=1 runs it anyway.
    std::string passFile;
    {
        const char *renderer = nullptr, *version = nullptr;
        Impl *impl = m_impl.get();
        RunAndWait([&]
                   {
                       renderer = reinterpret_cast<const char *>(impl->gl.GetString(GL_RENDERER));
                       version = reinterpret_cast<const char *>(impl->gl.GetString(GL_VERSION)); });
        uint64_t h = 1469598103934665603ull;
        auto mix = [&h](const char *t)
        {
            for (; t && *t; ++t)
            {
                h ^= static_cast<unsigned char>(*t);
                h *= 1099511628211ull;
            }
            h ^= 0xFFu;
            h *= 1099511628211ull;
        };
        for (const char *t : {kGsGlslCommon, kGsGlslDraw, kGsGlslUpload, kGsGlslLocalCopy, kGsGlslClut, kGsGlslClutBatch,
                              kGsGlslFlashlight, kGsGlslHiUp, kGsGlslHiPresent, renderer, version, __DATE__, __TIME__})
            mix(t);
        if (GSGpuDrawShadersLater()) // port 5300: a pass without the drawing steps is its own (a run that draws runs them)
            mix("port 5300: no draws");
        char file[64];
        std::snprintf(file, sizeof file, "gs_shaders/selftest_%016llx.ok", static_cast<unsigned long long>(h));
        passFile = file;
        const bool rerun = force && force[0] == '1';
        if (!rerun && !forced)
            if (std::FILE *f = std::fopen(passFile.c_str(), "rb"))
            {
                char line[64] = {};
                const bool lateOffSaved = std::fgets(line, sizeof line, f) && std::strstr(line, "late_off=1");
                std::fclose(f);
                if (lateOffSaved)
                    RunAndWait([impl] { impl->lateOff = true; });
                std::cerr << "[GS GPU] self-test passed before with this driver and build: skipped (" << passFile
                          << "; PS2X_GS_GPU_SELFTEST=1 runs it)" << (lateOffSaved ? "; the window's picture is read back each frame" : "") << std::endl;
                return true;
            }
    }

    std::vector<uint8_t> gpuMem(GSMem::MEMORY_SIZE), cpuMem(GSMem::MEMORY_SIZE);
    SelfTestRng rng;
    rng.fill(gpuMem);
    cpuMem = gpuMem;
    GSCpuBackend ref;
    ref.Initialize(cpuMem.data(), GSMem::MEMORY_SIZE);
    m_selfTest = true;
    Initialize(gpuMem.data(), GSMem::MEMORY_SIZE);

    GSRasterBackend *both[2] = {this, &ref};
    auto upload = [&](uint32_t dbp, uint8_t dbw, uint8_t dpsm, uint16_t x, uint16_t y, uint16_t w, uint16_t h)
    {
        GSTransferCommand c;
        c.bitbltbuf.dbp = dbp;
        c.bitbltbuf.dbw = dbw;
        c.bitbltbuf.dpsm = dpsm;
        c.trxpos.dsax = x;
        c.trxpos.dsay = y;
        c.trxreg.rrw = w;
        c.trxreg.rrh = h;
        c.direction = 0u;
        const size_t pixels = static_cast<size_t>(w) * h;
        std::vector<uint8_t> data((pixels * selfTestBytesPerPixelX2(dpsm) + 1u) / 2u);
        rng.fill(data);
        for (GSRasterBackend *b : both)
        {
            b->BeginTransfer(c);
            // in pieces, as the game sends them (1008 bytes: whole pixels in every format)
            for (size_t off = 0; off < data.size(); off += 1008u)
                b->UploadImage(data.data() + off, static_cast<uint32_t>(std::min<size_t>(1008u, data.size() - off)));
        }
    };
    auto copy = [&](uint32_t sbp, uint8_t sbw, uint8_t spsm, uint16_t sx, uint16_t sy, uint32_t dbp, uint8_t dbw, uint8_t dpsm,
                    uint16_t dx, uint16_t dy, uint16_t w, uint16_t h)
    {
        GSTransferCommand c;
        c.bitbltbuf = {sbp, sbw, spsm, dbp, dbw, dpsm};
        c.trxpos.ssax = sx;
        c.trxpos.ssay = sy;
        c.trxpos.dsax = dx;
        c.trxpos.dsay = dy;
        c.trxreg.rrw = w;
        c.trxreg.rrh = h;
        c.direction = 2u;
        for (GSRasterBackend *b : both)
            b->BeginTransfer(c);
    };
    auto clut = [&](const GSTex0Reg &tex0, const GSTexClutReg &tc)
    {
        for (GSRasterBackend *b : both)
            b->LoadClut(tex0, tc);
    };
    const bool noDraws5300 = GSGpuDrawShadersLater(); // port 5300: no draw shader: the drawing steps are left out
    if (noDraws5300)
        std::cerr << "[GS GPU] port 5300: self-test without its drawing steps (the GS draws nothing this run)" << std::endl;
    auto submit = [&](const GSPrimitiveBatch &batch)
    {
        if (noDraws5300)
            return;
        for (GSRasterBackend *b : both)
            b->Submit(batch);
    };
    // the draw state most steps start from: a 128-wide frame buffer, no depth, no blending
    auto baseState = [](uint32_t fbp, uint8_t fpsm)
    {
        GSDrawState s;
        s.context.frame.fbp = fbp;
        s.context.frame.fbw = 2u;
        s.context.frame.psm = fpsm;
        s.context.scissor = {0u, 127u, 0u, 127u};
        s.context.zbuf.zbp = 0x100u;
        s.context.zbuf.psm = GS_PSM_Z32;
        s.context.zbuf.zmask = true;
        s.context.test = (1ull << 16) | (1ull << 17); // depth test on, ALWAYS
        s.texa.ta0 = 0x00u;
        s.texa.ta1 = 0x80u;
        return s;
    };
    auto setTexture = [](GSDrawState &s, uint32_t tbp, uint8_t tbw, uint8_t psm, uint8_t tw, uint8_t th)
    {
        s.prim.tme = true;
        s.context.tex0.tbp0 = tbp;
        s.context.tex0.tbw = tbw;
        s.context.tex0.psm = psm;
        s.context.tex0.tw = tw;
        s.context.tex0.th = th;
        s.textureWidth = static_cast<uint16_t>(1u << tw);
        s.textureHeight = static_cast<uint16_t>(1u << th);
    };
    auto sprite = [&](const GSDrawState &s, float x0, float y0, float x1, float y1, uint16_t u0, uint16_t v0, uint16_t u1, uint16_t v1,
                      uint32_t rgba, double z = 0.0)
    {
        GSPrimitiveBatch b;
        b.state = s;
        b.state.prim.type = GS_PRIM_SPRITE;
        b.vertexCount = 2u;
        GSVertex a, c;
        a.x = x0; a.y = y0; a.u = u0; a.v = v0;
        c.x = x1; c.y = y1; c.u = u1; c.v = v1;
        c.r = static_cast<uint8_t>(rgba); c.g = static_cast<uint8_t>(rgba >> 8); c.b = static_cast<uint8_t>(rgba >> 16); c.a = static_cast<uint8_t>(rgba >> 24);
        a.z = c.z = z;
        b.vertices[0] = a;
        b.vertices[1] = c;
        submit(b);
    };
    auto triangle = [&](const GSDrawState &s, const GSVertex &a, const GSVertex &b2, const GSVertex &c)
    {
        GSPrimitiveBatch b;
        b.state = s;
        b.state.prim.type = GS_PRIM_TRIANGLE;
        b.vertexCount = 3u;
        b.vertices = {a, b2, c};
        submit(b);
    };
    auto vtx = [&](float x, float y, double z, float s, float t, float q, uint16_t u, uint16_t v)
    {
        GSVertex o;
        o.x = x; o.y = y; o.z = z; o.s = s; o.t = t; o.q = q; o.u = u; o.v = v;
        const uint32_t c = rng.next();
        o.r = static_cast<uint8_t>(c); o.g = static_cast<uint8_t>(c >> 8); o.b = static_cast<uint8_t>(c >> 16); o.a = static_cast<uint8_t>((c >> 24) & 0x9Fu);
        o.fog = static_cast<uint8_t>(rng.next());
        return o;
    };

    std::string failed;
    auto check = [&](const char *step)
    {
        if (!failed.empty())
            return;
        std::vector<uint8_t> g, c;
        SnapshotVram(g);
        ref.SnapshotVram(c);
        if (g.size() != c.size() || g.empty())
        {
            failed = step;
            std::cerr << "[GS GPU] self-test: " << step << ": no GS memory to compare" << std::endl;
            return;
        }
        size_t diffs = 0, first = 0;
        for (size_t i = 0; i < g.size(); ++i)
            if (g[i] != c[i] && diffs++ == 0u)
                first = i;
        if (diffs == 0u)
            return;
        failed = step;
        char line[256];
        std::snprintf(line, sizeof line, "[GS GPU] self-test FAILED at \"%s\": %zu of %zu bytes differ from the CPU renderer, first at 0x%06zX (block 0x%04zX)",
                      step, diffs, g.size(), first, first / 256u);
        std::cerr << line << std::endl;
        std::string gs = "  GPU:", cs = "  CPU:";
        const size_t from = first & ~static_cast<size_t>(15u);
        for (size_t i = from; i < from + 32u && i < g.size(); ++i)
        {
            std::snprintf(line, sizeof line, " %02X", g[i]);
            gs += line;
            std::snprintf(line, sizeof line, " %02X", c[i]);
            cs += line;
        }
        std::cerr << "[GS GPU] self-test bytes from 0x" << std::hex << from << std::dec << ":" << std::endl
                  << "[GS GPU] " << gs << std::endl
                  << "[GS GPU] " << cs << std::endl;
    };

    // ---- 1. uploads, every format (in the same spot: each also has to leave the bits it doesn't own alone)
    static const struct
    {
        uint8_t psm;
        const char *name;
    } kFormats[] = {{GS_PSM_CT32, "upload CT32"}, {GS_PSM_CT24, "upload CT24"}, {GS_PSM_CT16, "upload CT16"},
                    {GS_PSM_CT16S, "upload CT16S"}, {GS_PSM_T8, "upload T8"}, {GS_PSM_T4, "upload T4"},
                    {GS_PSM_T8H, "upload T8H"}, {GS_PSM_T4HL, "upload T4HL"}, {GS_PSM_T4HH, "upload T4HH"},
                    {GS_PSM_Z32, "upload Z32"}, {GS_PSM_Z24, "upload Z24"}, {GS_PSM_Z16, "upload Z16"},
                    {GS_PSM_Z16S, "upload Z16S"}};
    for (const auto &f : kFormats)
    {
        upload(0x1000u, 2u, f.psm, 5u, 3u, 100u, 50u);
        check(f.name);
    }
    // ---- 1b. sho patch 1097: many small transfers back to back, as a movie frame comes (one batch on the GPU): blocks
    // side by side, some on top of earlier ones (the later one has to win), in a buffer that starts part way into a page
    for (int k = 0; k < 300; ++k)
    {
        static const uint8_t kPsm[4] = {GS_PSM_CT32, GS_PSM_CT16, GS_PSM_T8, GS_PSM_T4};
        const uint8_t psm = kPsm[(k / 75) & 3];
        const uint32_t r = rng.next();
        const uint16_t bx = static_cast<uint16_t>((r % 12u) * 16u + ((r >> 8) & 1u ? 8u : 0u));
        const uint16_t by = static_cast<uint16_t>(((r >> 4) % 10u) * 16u + ((r >> 9) & 1u ? 4u : 0u));
        upload(0x0805u + ((r >> 12) & 1u ? 0x20u : 0u), 4u, psm, bx, by, (r >> 13) & 1u ? 24u : 16u, 16u);
    }
    check("movie-style blocks");
    // ---- 2. local copies (apart)
    upload(0x1000u, 2u, GS_PSM_CT32, 0u, 0u, 128u, 64u);
    copy(0x1000u, 2u, GS_PSM_CT32, 3u, 2u, 0x2000u, 2u, GS_PSM_CT32, 1u, 5u, 90u, 40u);
    check("local copy CT32");
    copy(0x1000u, 2u, GS_PSM_CT16, 0u, 0u, 0x2400u, 2u, GS_PSM_CT16S, 7u, 1u, 64u, 33u);
    check("local copy CT16");
    copy(0x1000u, 2u, GS_PSM_T8, 9u, 4u, 0x2800u, 2u, GS_PSM_T8, 0u, 0u, 70u, 30u);
    check("local copy T8");
    copy(0x1000u, 2u, GS_PSM_T4, 1u, 7u, 0x2C00u, 2u, GS_PSM_T4, 2u, 3u, 80u, 60u);
    check("local copy T4");

    // textures: T8 and T4 (palette pictures), CT32 (a 64x64 picture), palettes CT32 and CT16
    upload(0x3000u, 1u, GS_PSM_CT32, 0u, 0u, 16u, 16u);     // 256-entry CT32 palette
    upload(0x3080u, 1u, GS_PSM_CT16, 0u, 0u, 16u, 32u);     // CT16 palettes (CSM1 layout, csa up to 31)
    upload(0x3200u, 2u, GS_PSM_T8, 0u, 0u, 64u, 64u);       // T8 picture
    upload(0x3400u, 2u, GS_PSM_T4, 0u, 0u, 64u, 64u);       // T4 picture
    upload(0x3600u, 1u, GS_PSM_CT32, 0u, 0u, 64u, 64u);     // CT32 picture
    upload(0x3800u, 4u, GS_PSM_CT16, 0u, 0u, 32u, 128u);    // CT16 palettes, CSM2 (a row of entries)
    check("texture uploads");

    // ---- 3. sprites into a CT32 frame buffer (page 0x40)
    {
        GSDrawState s = baseState(0x40u, GS_PSM_CT32);
        sprite(s, 0.0f, 0.0f, 128.0f, 128.0f, 0, 0, 0, 0, 0x80402010u); // untextured fill
        check("sprite fill");
        GSTex0Reg t{};
        t.psm = GS_PSM_T8; t.cpsm = GS_PSM_CT32; t.csm = 0u; t.cbp = 0x3000u; t.cld = 1u;
        clut(t, GSTexClutReg{});
        setTexture(s, 0x3200u, 2u, GS_PSM_T8, 6u, 6u);
        s.context.tex0.cpsm = GS_PSM_CT32; s.context.tex0.cbp = 0x3000u; s.context.tex0.tcc = 1u; s.context.tex0.tfx = 1u;
        s.prim.fst = true;
        sprite(s, 8.0f, 8.0f, 72.0f, 72.0f, 0, 0, 64u * 16u, 64u * 16u, 0x80808080u);
        check("sprite T8 + CT32 palette (decal)");
        // T4 with a CT16 palette (csa 3), modulated, alpha blended, clipped by the scissor
        GSTex0Reg t4{};
        t4.psm = GS_PSM_T4; t4.cpsm = GS_PSM_CT16; t4.csm = 0u; t4.csa = 3u; t4.cbp = 0x3080u; t4.cld = 1u;
        clut(t4, GSTexClutReg{});
        setTexture(s, 0x3400u, 2u, GS_PSM_T4, 6u, 6u);
        s.context.tex0.cpsm = GS_PSM_CT16; s.context.tex0.cbp = 0x3080u; s.context.tex0.csa = 3u; s.context.tex0.tfx = 0u;
        s.prim.abe = true;
        s.context.alpha = 0x44u; // (Cs - Cd) * As + Cd
        sprite(s, 70.0f, 40.0f, 134.0f, 104.0f, 0, 0, 64u * 16u, 64u * 16u, 0x60A0C080u);
        check("sprite T4 + CT16 palette (blended)");
        // CSM2 palette (CT16 only), T8
        GSTex0Reg t2{};
        t2.psm = GS_PSM_T8; t2.cpsm = GS_PSM_CT16; t2.csm = 1u; t2.cbp = 0x3800u; t2.cld = 1u;
        GSTexClutReg tc{};
        tc.cbw = 4u; tc.cou = 0u; tc.cov = 5u;
        clut(t2, tc);
        s = baseState(0x40u, GS_PSM_CT32);
        setTexture(s, 0x3200u, 2u, GS_PSM_T8, 6u, 6u);
        s.context.tex0.cpsm = GS_PSM_CT16; s.context.tex0.csm = 1u; s.context.tex0.cbp = 0x3800u; s.context.tex0.tcc = 1u; s.context.tex0.tfx = 1u;
        s.prim.fst = true;
        sprite(s, 0.0f, 80.0f, 48.0f, 128.0f, 16u * 16u, 0, 64u * 16u, 48u * 16u, 0x80808080u);
        check("sprite T8 + CSM2 palette");
        // bilinear, scaled (CT32 picture), frame-buffer mask
        s = baseState(0x40u, GS_PSM_CT32);
        setTexture(s, 0x3600u, 1u, GS_PSM_CT32, 6u, 6u);
        s.context.tex0.tcc = 1u; s.context.tex0.tfx = 0u;
        s.context.tex1 = 0x60u;
        s.linearFilter = true;
        s.prim.fst = true;
        s.context.frame.fbmsk = 0xFF000000u;
        sprite(s, 20.0f, 10.0f, 117.0f, 93.0f, 8u, 8u, 64u * 16u - 8u, 64u * 16u - 8u, 0x80808080u);
        check("sprite bilinear CT32");
    }
    // ---- 4. a 16-bit frame buffer (neighbouring pixels share a word)
    {
        GSDrawState s = baseState(0x60u, GS_PSM_CT16);
        sprite(s, 0.0f, 0.0f, 128.0f, 128.0f, 0, 0, 0, 0, 0x80204060u);
        sprite(s, 3.0f, 5.0f, 61.0f, 77.0f, 0, 0, 0, 0, 0x00F0A030u);
        check("sprite CT16 fill");
        GSTex0Reg t{};
        t.psm = GS_PSM_T8; t.cpsm = GS_PSM_CT32; t.cbp = 0x3000u; t.cld = 1u;
        clut(t, GSTexClutReg{});
        setTexture(s, 0x3200u, 2u, GS_PSM_T8, 6u, 6u);
        s.context.tex0.cpsm = GS_PSM_CT32; s.context.tex0.cbp = 0x3000u; s.context.tex0.tcc = 1u; s.context.tex0.tfx = 1u;
        s.prim.fst = true;
        s.prim.abe = true;
        s.context.alpha = 0x44u;
        sprite(s, 17.0f, 9.0f, 81.0f, 73.0f, 0, 0, 64u * 16u, 64u * 16u, 0x80808080u);
        check("sprite CT16 textured, blended");
    }
    // ---- 5. triangles: Gouraud, depth, perspective and filtered textures, alpha test, fog (CT32 + Z32 at page 0x80)
    {
        GSDrawState s = baseState(0x40u, GS_PSM_CT32);
        s.context.zbuf.zbp = 0x80u;
        s.context.zbuf.zmask = false;
        sprite(s, 0.0f, 0.0f, 128.0f, 128.0f, 0, 0, 0, 0, 0x00000000u, 1000.0); // depth cleared to 1000
        check("depth clear Z32");
        s.context.test = (1ull << 16) | (2ull << 17); // GEQUAL
        s.prim.iip = true;
        for (int i = 0; i < 24; ++i)
        {
            auto rf = [&](float lo, float hi) { return lo + (hi - lo) * static_cast<float>(rng.next() & 0xFFFFu) / 65535.0f; };
            const GSVertex a = vtx(rf(-8.0f, 136.0f), rf(-8.0f, 136.0f), rf(0.0f, 3.0e6f), 0, 0, 1, 0, 0);
            const GSVertex b = vtx(rf(-8.0f, 136.0f), rf(-8.0f, 136.0f), rf(0.0f, 3.0e6f), 0, 0, 1, 0, 0);
            const GSVertex c = vtx(rf(-8.0f, 136.0f), rf(-8.0f, 136.0f), rf(0.0f, 3.0e6f), 0, 0, 1, 0, 0);
            triangle(s, a, b, c);
        }
        check("triangles Gouraud + depth");
        setTexture(s, 0x3600u, 1u, GS_PSM_CT32, 6u, 6u);
        s.context.tex0.tcc = 1u; s.context.tex0.tfx = 0u;
        s.context.clamp = 1u | (1u << 2); // clamp both ways
        s.prim.fge = true;
        s.fogR = 0x30u; s.fogG = 0x50u; s.fogB = 0x70u;
        triangle(s, vtx(4.0f, 6.0f, 5.0e6, 0.0f, 0.0f, 1.0f, 0, 0), vtx(120.0f, 12.0f, 5.0e6, 2.0f, 0.0f, 2.0f, 0, 0),
                 vtx(30.0f, 125.0f, 5.0e6, 0.0f, 0.5f, 0.5f, 0, 0));
        check("triangle perspective texture + fog");
        s.prim.fge = false;
        s.prim.fst = true;
        s.linearFilter = true;
        s.context.tex1 = 0x60u;
        s.context.test = (1ull << 16) | (2ull << 17) | 1ull | (6ull << 1) | (0x40ull << 4) | (1ull << 12); // alpha >= 0x40, else frame only
        triangle(s, vtx(100.0f, 2.0f, 6.0e6, 0, 0, 1, 0, 0), vtx(126.0f, 90.0f, 6.0e6, 0, 0, 1, 1000, 30),
                 vtx(10.0f, 100.0f, 6.0e6, 0, 0, 1, 200, 1000));
        check("triangle bilinear + alpha test");
    }
    // ---- 6. a 16-bit frame buffer with a 16-bit depth buffer
    {
        GSDrawState s = baseState(0xA0u, GS_PSM_CT16S);
        s.context.zbuf.zbp = 0xC0u;
        s.context.zbuf.psm = GS_PSM_Z16;
        s.context.zbuf.zmask = false;
        sprite(s, 0.0f, 0.0f, 128.0f, 128.0f, 0, 0, 0, 0, 0x80000000u, 100.0);
        s.context.test = (1ull << 16) | (3ull << 17); // GREATER
        s.prim.iip = true;
        for (int i = 0; i < 12; ++i)
        {
            auto rf = [&](float lo, float hi) { return lo + (hi - lo) * static_cast<float>(rng.next() & 0xFFFFu) / 65535.0f; };
            triangle(s, vtx(rf(0.0f, 128.0f), rf(0.0f, 128.0f), rf(0.0f, 60000.0f), 0, 0, 1, 0, 0),
                     vtx(rf(0.0f, 128.0f), rf(0.0f, 128.0f), rf(0.0f, 60000.0f), 0, 0, 1, 0, 0),
                     vtx(rf(0.0f, 128.0f), rf(0.0f, 128.0f), rf(0.0f, 60000.0f), 0, 0, 1, 0, 0));
        }
        check("triangles CT16S + Z16");
    }

    // ---- 6b. (sho patch 1093) menu-style 2D: the game's menus and text are textured triangles with S/T/Q, bilinear,
    // palette pictures and blending (on Intel the menu came out dark and blocky while the steps above passed). Drawn
    // about 1:1, where texture AA (0067) samples exactly as the CPU's bilinear; many palette loads in one batch (0093).
    {
        GSDrawState s = baseState(0x40u, GS_PSM_CT32);
        sprite(s, 0.0f, 0.0f, 128.0f, 128.0f, 0, 0, 0, 0, 0x80101010u);
        for (int k = 0; k < 12; ++k)
        {
            const bool four = (k & 1) != 0;
            GSTex0Reg t{};
            t.psm = four ? GS_PSM_T4 : GS_PSM_T8;
            t.cpsm = (k & 2) ? GS_PSM_CT16 : GS_PSM_CT32;
            t.csa = static_cast<uint8_t>(four ? (k * 3) & 15 : 0);
            t.cbp = (k & 2) ? 0x3080u : 0x3000u;
            t.cld = 1u;
            clut(t, GSTexClutReg{});
            GSDrawState d = baseState(0x40u, GS_PSM_CT32);
            setTexture(d, four ? 0x3400u : 0x3200u, 2u, t.psm, 6u, 6u);
            d.context.tex0.cpsm = t.cpsm; d.context.tex0.cbp = t.cbp; d.context.tex0.csa = t.csa;
            d.context.tex0.tcc = 1u; d.context.tex0.tfx = static_cast<uint8_t>((k % 3) == 0 ? 0u : 2u);
            d.context.tex1 = 0x60u;
            d.linearFilter = (k % 4) != 3;
            d.prim.abe = true;
            d.context.alpha = (k & 4) ? 0x44u : (0x48u | (0x80ull << 32)); // (Cs-Cd)*As+Cd, or (Cs-0)*FIX+Cd
            d.prim.iip = (k & 1) != 0;
            d.pabe = k == 5;
            const float x0 = 4.0f + static_cast<float>(k * 9), y0 = 2.0f + static_cast<float>(k * 7);
            const float w = 40.0f + static_cast<float>(k), h = 24.0f + static_cast<float>(k % 5);
            const float q = (k & 1) ? 1.0f : 0.5f;
            const float s0 = 0.0625f * q, t0 = 0.125f * q, s1 = s0 + w / 64.0f * q, t1 = t0 + h / 64.0f * q;
            const GSVertex a = vtx(x0, y0, 0, s0, t0, q, 0, 0), b2 = vtx(x0 + w, y0, 0, s1, t0, q, 0, 0);
            const GSVertex c = vtx(x0, y0 + h, 0, s0, t1, q, 0, 0), e = vtx(x0 + w, y0 + h, 0, s1, t1, q, 0, 0);
            triangle(d, a, b2, c);
            triangle(d, b2, e, c);
        }
        check("menu-style 2D: bilinear S/T/Q palette triangles, blended");
    }

    // ---- 7. (sho patch 1091) the window's picture copied a frame late (sho patch 0179: lateStart / lateFinish). On the Intel iGPU the
    // menus went black with it on and showed fine with PS2X_GPU_LATE_PICTURE=0, so it's checked here too: two
    // copies in flight, GS memory changed between them, each read back has to be GS memory as it was at its start.
    std::string lateWhy;
    {
        Impl *impl = m_impl.get();
        bool lateOk = false;
        RunAndWait([&] { lateOk = impl->lateOk(); });
        if (failed.empty() && lateOk)
        {
            std::vector<uint8_t> want0, want1, got(GSMem::MEMORY_SIZE);
            SnapshotVram(want0);
            RunAndWait([impl] { impl->lateStart(0); });
            GSDrawState s = baseState(0x40u, GS_PSM_CT32);
            sprite(s, 0.0f, 0.0f, 128.0f, 128.0f, 0, 0, 0, 0, 0x8033CC66u);
            upload(0x2000u, 2u, GS_PSM_CT32, 0u, 0u, 64u, 32u);
            SnapshotVram(want1);
            RunAndWait([impl] { impl->lateStart(1); });
            sprite(s, 10.0f, 10.0f, 100.0f, 90.0f, 0, 0, 0, 0, 0x80FF0000u); // after both copies: in neither
            RunAndWait([&] { impl->lateFinish(0, got.data()); });
            const bool ok0 = got == want0;
            RunAndWait([&] { impl->lateFinish(1, got.data()); });
            const bool ok1 = got == want1;
            if (!ok0 || !ok1)
                lateWhy = std::string("the copy a frame late came back wrong (") + (ok0 ? "" : "first") + (!ok0 && !ok1 ? ", " : "") + (ok1 ? "" : "second") + ")";
            check("after the late copies");
        }
        // sho patch 1099: 1091's rule that turned it off for any Intel driver is gone: the black and stuck pictures on
        // the Intel iGPU were the GL thread falling behind (fixed by 1097) and then an old Intel driver (31.0.101.4502)
        // not showing finished frames (fixed by updating it). The check above still turns it off when it's wrong;
        // PS2X_GPU_LATE_PICTURE=0 still turns it off by hand.
        if (!lateWhy.empty())
        {
            RunAndWait([impl] { impl->lateOff = true; });
            std::cerr << "[GS GPU] the window's picture is read back each frame, not a frame late: " << lateWhy << std::endl;
        }
    }

    // back to no GS memory: the GS hands over the real one (setRasterBackend -> Initialize)
    Initialize(nullptr, 0u);
    m_selfTest = false;
    ref.Initialize(nullptr, 0u);
    const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
    if (failed.empty())
    {
        std::cerr << "[GS GPU] self-test passed: the GPU draws byte for byte as the CPU renderer (" << static_cast<int>(ms) << " ms)" << std::endl;
        if (!passFile.empty()) // sho patch 2051: remembered (see the top)
        {
            std::error_code ec;
            std::filesystem::create_directories("gs_shaders", ec);
            if (std::FILE *f = std::fopen(passFile.c_str(), "wb"))
            {
                std::fprintf(f, "late_off=%d\n", lateWhy.empty() ? 0 : 1);
                std::fclose(f);
            }
        }
        return true;
    }
    if (forced)
    {
        std::cerr << "[GS GPU] self-test failed, GPU kept anyway (PS2X_GS_GPU_SELFTEST=force)" << std::endl;
        return true;
    }
    std::cerr << "[GS GPU] this graphics driver draws GS memory wrongly: drawing stays on the CPU (PS2X_GS_GPU_SELFTEST=force keeps the GPU)" << std::endl;
    return false;
}
