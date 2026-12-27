// sho patch 0094: the librw bridge, step 1 of the hybrid renderer (sho-decomp tools/recomp/LIBRW_PLAN.md).
//
// The game loads its models, worlds and texture dictionaries through RenderWare's stream readers, called from its
// RW Studio asset handlers (game/Manager_1 func_0019DE00 / func_0019DAC8 / func_0019E1F0):
//   RpClumpStreamRead          0x2559F8   (a0 = RwStream*)  -> RpClump*
//   RpWorldStreamRead          0x253DD8   (a0 = RwStream*)  -> RpWorld*
//   RwTexDictionaryStreamRead  0x223658   (a0 = RwStream*)  -> RwTexDictionary*
// When one is called, the same bytes are read again by librw and converted the way the PC port does it
// (pc/viewer.cpp, pc/game/level.cpp): PS2-native geometry un-instanced into plain geometry, world sectors rewritten
// as geometry. The librw object is kept under the guest object's address, for step 2 (drawing). Nothing in the game
// changes; each load is logged as "[librw] ...".
//
// The bytes: RwStream is { type, accessType, ..., union at +0xC }; a memory stream (type 3) has position +0xC,
// size +0x10 and the block +0x14 (RwStreamRead, 0x24D518), so the chunk is read straight out of guest memory. Any
// other stream (file / custom) is followed instead: every RwStreamRead on it during the call is recorded.
//
// librw is built without a graphics backend for now (RW_NULL). PS2X_LIBRW=0 turns the bridge off.
// sho-decomp-clean port 2100: built with its OpenGL 3 backend instead (PS2X_LIBRW_GL3, cmake/LibrwGl3.cmake),
// librw is started on the main thread as soon as the window is open (ps2xLibrwOpenOnWindow), in the window's own
// OpenGL context. It draws nothing yet: everything above is unchanged, the converting stays on the game's threads
// and makes no OpenGL objects (PS2 rasters and plain geometry only).
#include <cstdint>
#include "ps2x_debug_tools.h" // port 6405: repeated diagnostic lines only with debug\sho_debug.dll
#include "native/ps2x_rubble_14700.h" // port 14700
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <mutex>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <map>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <cctype>
#include <memory>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <deque>
#include <thread>
#include <array> // (port 9617)
#include <cmath>
#include "runtime/ps2x_librw_preview.h"
#include "runtime/ps2_memory_constants.h" // port 9712: ps2xRamOff9711 / g_ps2xRamBytes9711
#if __has_include("ps2x_mem_5900.h") // port 5605: counts into port 5900's RAM by kind once 5900 is in
#include "ps2x_mem_5900.h"
#define PS2X_MEM5900_5605 1
#endif
std::string ps2xGuestNameText(uint32_t addr); // sho patch 0128 (ps2x_names.cpp)
std::string ps2xUserDir(); // ps2_runtime.cpp (0112; port 7606: model_cache next to it)

#if defined(PS2X_HAS_LIBRW)
#include <rw.h>
#include <filesystem> // port 7606
#include <functional>
#include <zlib.h>
#include "runtime/ps2_iso.h"
#include "native/ps2x_jobs_9970.h" // port 9971: posing on the worker threads
#include "sho_arena.hpp"            // port 9972: the posing scratch from the thread's own arena
#include "native/ps2x_cpu_9980.h"   // port 9980: CPU time by part (draw list recording, taking the game frame)
#include "native/ps2x_round_11780.h" // port 11780: MODEL ROUNDING (plain C)
// port 5910 (ps2x_mem_count_5910.cpp): librw's memory functions, counted
void *ps2xRwMalloc5910(size_t n, uint32_t hint);
void *ps2xRwRealloc5910(void *p, size_t n, uint32_t hint);
void ps2xRwFree5910(void *p);
#if defined(_MSC_VER)
#include <excpt.h>
#endif
#if defined(PS2X_LIBRW_GL3)
namespace rw { namespace gl3 { extern int ps2xAdoptWindow; } } // (port 2100, cmake/LibrwGl3.cmake)
#if defined(PS2X_GLGPU) && defined(PS2X_LIBRW_GL3)
#include "gfx/ps2x_glgpu.h" // port 6625
#include "gfx/ps2x_gfx_vk.h"      // port 8503: gfxvk::on()
#include "native/ps2x_render.h" // port 8503: pxrGlProc
namespace rw { namespace gl3 { extern void *(*ps2xGetProc)(const char *); } } // (port 6625, cmake/LibrwGl3.cmake)
#endif
#endif
#endif

namespace
{
void wait6908(uint32_t key); // port 6908 (below, with 6906's helper thread)
void noteWorldShown7606();   // port 7606 (below)
bool on7606();               // port 7606 (below)
constexpr uint32_t kRpClumpStreamRead = 0x2559F8u;
constexpr uint32_t kRpWorldStreamRead = 0x253DD8u;
constexpr uint32_t kRwTexDictionaryStreamRead = 0x223658u;
constexpr uint32_t kRwStreamRead = 0x24D518u;
constexpr uint32_t kRwStreamSkip = 0x24D880u;
// The game's asset streams are zlib-compressed: a custom RwStream whose read (0x206680, thirdparty) inflates from an
// inner stream with inflate (0x212848; z_stream at data+0x2018, next_out at +0x10). The inner read is what waits for
// the disc; the inflate that then writes the caller's buffer doesn't wait, so the bytes are taken there, as written
// (by the time the waiting read is picked up later, the caller may have reused its buffer -- a chunk header on the
// stack, for one).
constexpr uint32_t kInflate = 0x212848u;
// the asset handlers' next call after the reader returns (Manager_1): the reader's result is in s0 / s1 by then.
// A reader that waited for the disc (a read blocked) comes back through the scheduler, not through the call that
// started it, so its end is seen here.
constexpr uint32_t kAfterClump = 0x19DE68u;   // func_0019DE00 -> func_001D8660, s0 = the clump
constexpr uint32_t kAfterWorld = 0x19DB14u;   // func_0019DAC8 -> func_002EE888, s1 = the world
constexpr uint32_t kAfterTexDict = 0x19E240u; // func_0019E1F0 -> func_0019F330, s1 = the dictionary
constexpr uint32_t kRamMask = 0x1FFFFFFu;
constexpr uint32_t kRamSize = 0x2000000u;

uint32_t rd32(const uint8_t *rdram, uint32_t addr)
{
    uint32_t v = 0;
    const uint32_t p = ps2xRamOff9711(addr);
    if (p + 4u <= g_ps2xRamBytes9711)
        std::memcpy(&v, rdram + p, 4);
    return v;
}

// sho patch 0124: the worlds the game's cameras draw. RenderWare's world plugin keeps a camera's world at
// camera + D_006B3668 (the plugin's offset) + 0xC: its camera begin-update (func_0025D100) copies it to curWorld
// (RwEngineInstance 0x730FC8 + 4) and the end-update (func_0025D148) clears that again, so curWorld is 0 outside a
// camera's update; the camera itself is read instead, when RwCameraBeginUpdate is called.
constexpr uint32_t kCameraWorldPluginOffset = 0x6B3668u;
std::mutex g_seenMutex;
std::unordered_map<uint32_t, int64_t> g_seenWorlds; // guest RpWorld -> when a camera last began drawing it (ns)
bool g_seenAny = false;
// sho patch 0138: the world the game's main camera (the one the preview's view comes from: *0x6F89DC, as the
// flashlight's snapshot takes it) is drawing, and when. Other cameras draw other worlds -- the flashlight's untextured
// copy of the level (one mesh, its own camera), the elevator car's zone (a box around its own origin), the inventory
// and map scenes -- and the preview drew them all from the main camera's view, on top of the level: in the hospital's
// floor 2 lift lobby the car's walls stood where the lift doors are (an open doorway into the lift).
constexpr uint32_t kMainCameraPtr = 0x6F89DCu;
uint32_t g_mainWorld = 0;
int64_t g_mainWorldNs = 0;
// sho patch 0216: torch rooms (zone mode 2 and 5, 0x178FF0) have a dark copy of their level (CZone +0x5C, the room's
// dim light in its vertex colours) and the main camera draws it every frame, before the normal one (+0x58), to build
// the light picture. It isn't the world the preview shows: the main camera's world stays the normal one, and the dark
// copy is kept here for librw's own light picture. (Before, the main camera's world flipped between the two.)
constexpr uint32_t kZoneManagerPtr = 0x33870Cu; // its +0xC: the current CZone
uint32_t g_darkWorld = 0;
uint32_t g_darkNormal9202 = 0; // port 9202: the torch room's normal level (the zone's +0x58) for that dark copy
int64_t g_darkWorldNs = 0;
std::string g_darkZone; // sho patch 0218: the zone's names (CZone +0x98 | +0x4C, lower case), for the PSP's room light
int64_t nowNs()
{
    return std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch())
        .count();
}

// sho patch 0141: the atomics the main camera draws, as the game's render callback is called for each
// (AtomicDefaultRenderCallBack 0x2544B8: the game's own callbacks, ClimaxT1 0x1DC350 and the deferred see-through list,
// end there): the geometry, where it is (its frame's LTM) and, for a character, its bones. A frame's list is handed
// over when the main camera begins its next update.
constexpr uint32_t kRwEngineInstance = 0x730FC8u; // +0: the camera being drawn (curCamera)
constexpr uint32_t kSkinGlobals = 0x67E6E0u;      // RpSkin's globals: +4 = its atomic plugin offset (the hierarchy)
struct DrawRec
{
    uint32_t atomic = 0, geo = 0, numVerts = 0;
    float ltm[16] = {};
    uint32_t hierFlags = 0, numBones = 0; // a character's RpHAnimHierarchy: flags, numNodes
    uint32_t boneAt = 0;                  // its matrices (16 floats each) in the frame's bone list
    bool hasHier = false;
    // sho patch 0172: its materials' MatFX UV transforms (the frame's uv list, kUvAnimStride floats per material),
    // and its first material's texture name (for the log of models the preview doesn't have)
    uint32_t uvAt = 0, uvMats = 0;
    char tex[24] = {};
    // sho patch 0205: the GS blend it was drawn with (RenderWare's copy of ALPHA_1 when the game called its render
    // callback: the truck's headlight beams 0x48, (Cs - 0) x As + Cd, added; the usual 0x44 see-through)
    uint32_t gsAlpha = 0x44u, gsFix = 0x80u;
    // sho patch 0211: its delta-morph weights (RpDMorph: the faces' mouth shapes and blinks), one per target
    uint32_t numMorph = 0;
    uint32_t morphAt = 0; // port 9620: its weights in the frame's morph list (was float morph[32] here)
    // sho patch 0214: its materials' colours now (RpMaterial +4), the first 16
    uint32_t numMatColors = 0;
    uint32_t matColorAt = 0; // port 9620: in the frame's colour list (was uint32_t matColor[16] here)
    uint32_t lightMask = 1u; // sho patch 0215: RpAtomic +0x62 (low byte), its light groups
    uint32_t renderGroups = 0u; // sho patch 0235: RpAtomic +0x63 (high byte), its render groups (0x25E908)
    // sho patch 0232: drawn by another camera into a raster (a CGroundShadow's shadow clump, posed by its character's
    // bones), not by the main camera: the preview poses it for that raster's picture only
    bool offscreen = false;
    uint32_t camera = 0u; // sho patch 0267: the camera that drew it there (offscreen only)
    bool camValid6300 = false; // port 6300: that camera's place as it drew this model (offscreen only)
    float camLtm6300[16] = {};
    float camWindow6300[2] = {1.0f, 1.0f};
    bool camParallel6300 = false;
    // sho patch 0234: the fog states at its render callback (RwRenderStateSet 14 / 15 as g_rs holds them), and its
    // vertices of the frame (in the frame's live list) when the game moved them on the CPU since it was last instanced
    uint8_t fogOn = 2;
    bool fogColourSet = false;
    uint32_t fogColour = 0u;
    uint32_t liveAt = 0, liveVerts = 0;
    uint8_t cullMode = 0; // sho patch 0292: RwRenderStateSet's CULLMODE (20) at its render callback (0 = never set)
    bool alphaPass = false; // port 4418: drawn inside the game's alpha pass (0x1DC6E8)
    uint64_t seq = 0;       // port 4423: its place among the game's model and Im3D draws
};
struct DrawFrame
{
    std::vector<DrawRec> recs;
    std::vector<float> bones;
    std::vector<float> uv; // sho patch 0172
    std::vector<float> live; // sho patch 0234: CPU-moved geometries' vertices of the frame (x y z each)
    // port 9620 (native graphics list, plan step 1: a compact per-frame list): the models' face weights and material
    // colours, which every record carried at full size (32 + 16 slots, ~190 of its ~520 bytes, mostly unused), are
    // kept here as long as each model needs, like the bones; a record keeps where its own start (morphAt, matColorAt)
    std::vector<float> morph;
    std::vector<uint32_t> matColors;
    // sho patch 0297: the main camera as the frame's models were drawn with it (its frame's LTM, read at each model:
    // by then the camera's begin has brought the LTM up to date) and its view window
    bool camValid = false;
    float camLtm[16] = {};
    float camWindow[2] = {};
    bool torchValid[2] = {false, false}; // the torches' frames (ps2xLibrwPreviewWatchFrames), read then too
    float torchLtm[2][16] = {};
    float torchSynced[2][16] = {}; // port 2147: worked out from the modelling matrices (F9)
    unsigned torchRootFlags[2] = {0u, 0u};
};
// port 2147: since the start: torch 0 reads, those with its root frame waiting to sync, the largest stored-vs-worked-out
// distance (mm)
std::atomic<unsigned> g_torchSyncReads{0u}, g_torchSyncDirty{0u}, g_torchSyncMaxMm{0u};
std::atomic<uint32_t> g_watchFrame[2] = {0u, 0u}; // sho patch 0297
// sho patch 0172: MatFX's material plugin offset (RpMatFXMaterialSetUVTransformMatrices 0x2811C8: lw -0x77E8($gp),
// gp 0x6BB070): RpMaterial + it = the MatFX data, two effects 0x40 bytes apart, each its type at +0x20 (4 dual: the
// texture +0, its blend +4 / +8; 5 UV transform: the base RwMatrix* +0, the dual's +4)
constexpr uint32_t kMatFXOffsetPtr = 0x6B3888u;
// sho patch 0211: RpDMorph's plugin offsets (registered at 0x27E1A4 / 0x27F05C, stored at -0x7810($gp) /
// -0x7804($gp), gp 0x6BB070): RpGeometry + the first = its RpDMorphGeometry (+0: how many targets); RpAtomic + the
// second = its RpDMorphAtomic (+0: the weights, a float per target, set each frame by the game's face animation)
constexpr uint32_t kDMorphGeoOffsetPtr = 0x6B3860u;
constexpr uint32_t kDMorphAtomicOffsetPtr = 0x6B386Cu;
std::mutex g_drawMutex;
DrawFrame g_drawCur, g_drawLast;
int64_t g_drawSwapNs = 0;
// sho patch 0295: the frame before the last one handed over (its models, effects and lights), each frame's tag -- the
// game thread's display flip count when its last model was drawn (ui2d tags the game's 2D lists the same way: the
// flips the GS had been given before the buffer's last draw) -- and which of the two the picture being drawn uses
// (see ps2xLibrwPreviewPickFrame). Under g_drawMutex
DrawFrame g_drawPrev;
uint64_t g_tagLast = 0, g_tagPrev = 0, g_tagCur = 0;
bool g_pickPrev = false;
// port 2149: 11-23 8:33 PM (F11 bursts 01-03, room 205, walking past the mirror): the torch's glow (the game's 2D,
// at the torch as the GS has it) sat off the reflected Travis's chest in most frames and on it in a few, so it bounced.
// The bursts' frame_pair lines: 3D frame tag one ahead of the 2D list's in 13 of 16 frames (8254 / 8253 ...) though
// 0295 had already taken the frame before (previous_3d=1): while the window runs ahead the game's newest 2D list can be
// two handed-over frames behind, and only two were kept. A third is kept now, and the picture takes the newest of the
// three whose tag the 2D list has reached. (2147's torch_ltm_sync: the torch's LTM itself was always current, off 0.)
// PS2X_LIBRW_TORCH_SYNC_OLD=1: two frames, as 0295
DrawFrame g_drawPrev2;
uint64_t g_tagPrev2 = 0;
int g_pick = 0; // 0 last, 1 prev, 2 prev2
// port 2171: 11-24: the torch's glow still pops off Travis's chest now and then, in librw only. The 8:33 PM bursts
// (keep_1123_2033, 01 / 02, the reflection walking past the mirror) measured: the reflected torch worked out from each
// picture's own camera and torch (the 3D frame's) lands within 1 px of the glow (the game's 2D) of the 2D list tagged
// one flip LATER -- 2D 8255 = 3D 8254, 8256 = 8255 ... 8259 = 8258, 2D 8254 = 3D 8252 (no 3D 8253) -- every frame of
// burst 01. A frame's models are drawn (their callbacks, which tag the 3D) before the flip showing the frame before it,
// its 2D reaches the GS after that flip (which tags the 2D), so the same game frame has tag_2d = tag_3d + 1. 0295 / 2149
// paired equal tags: the 3D one game frame ahead of the glow when the tags matched (7-12 px at walking speed), two
// when they didn't (17-27 px): the bounce. Now the newest 2D list is paired with the newest kept 3D frame tagged
// before it (three kept, 2149), and that 2D list is the one drawn. PS2X_2171_OFF=1: 0295 / 2149's pairing
bool pair2171Off()
{
    static const bool kOff = []
    {
        const char *e = std::getenv("PS2X_2171_OFF");
        return e && *e == '1';
    }();
    return kOff;
}
uint64_t g_pickTag3d2171 = 0; // port 2171: the picked 3D frame's tag (F9), 0 when 2171 didn't pick
unsigned long long g_pick2171Count[3] = {0ull, 0ull, 0ull}, g_pick2171Fallback = 0ull;
bool threeFrames()
{
    static const bool kOld = []
    {
        const char *e = std::getenv("PS2X_LIBRW_TORCH_SYNC_OLD");
        return e && *e == '1';
    }();
    return !kOld;
}
const DrawFrame &pickedFrame() { return g_pick == 2 ? g_drawPrev2 : g_pick == 1 ? g_drawPrev : g_drawLast; }
void pin11500OnSwap(); // port 11500 (below): the picture being drawn keeps its game frame
std::atomic<uint64_t> g_drawSwaps{0};
bool framePairOn()
{
    static const bool on = []
    {
        const char *e = std::getenv("PS2X_LIBRW_FRAME_PAIR");
        return !(e && *e == '0');
    }();
    return on;
}
// sho patch 0203: the frame's list ends on the game's display flip, not on "4 ms since the last begin": the main
// camera begins more than once in a frame, and a stall between two begins (the game waiting on the graphics thread, a
// frame drop) made the swap happen mid-frame, so the preview drew half a frame's models. Counted in ps2_memory.cpp
// sho patch 0208: declared outside the unnamed namespace (closed and reopened here), so it names ps2_memory.cpp's
// variable; inside it MSVC gave it internal linkage (error C7631) and the build stopped
} // namespace
extern std::atomic<uint64_t> g_ps2xGsDisplayFlips;
extern std::atomic<int> g_ps2xAlphaPass4418; // port 4418 (ps2_runtime.cpp): inside the game's alpha pass 0x1DC6E8
namespace {
uint64_t g_drawFlipsAtSwap = 0;
// sho patch 0143: the main world's lights at the main camera's last begin (under g_drawMutex)
std::vector<Ps2xLibrwPreviewLight> g_lights;
std::vector<Ps2xLibrwPreviewLight> g_lightsPrev2; // port 2149
std::vector<Ps2xLibrwPreviewLight> g_lightsPrev, g_lightsBuild; // sho patch 0295: the frame before's; the frame being drawn's
// sho patch 0144: immediate-mode drawing: the render states the game set (RwRenderStateSet), the vertices of the
// RwIm3DTransform in progress, and the frame's draws (cur / last as with the models, under g_drawMutex)
uint32_t g_rs[32] = {};
// sho patch 0170: the fog state while the main camera draws models (see ps2xLibrwNoteAtomicRender)
bool g_fogSeen = false, g_fogOn = true, g_fogColourSet = false;
uint64_t g_drawSeq4423 = 0; // port 4423: one count for the models and Im3D draws as the game makes them (its thread)
uint32_t g_fogColour = 0u;
int64_t g_fogOnNs = 0; // sho patch 0192: the last model drawn with the fog on
// port 7612 (12-06: outdoors "the fog disappears for a second and so does the background fog"): 0192 kept the fog
// on while a model was drawn with it on in the last half second of PC time. Any half-second stretch with no such model
// from the main camera (a game-thread hold-up, a pickup, a short cut) turned the whole room's fog off -- the level's and,
// through 0258, the fog sprites' -- until the next one. 3 s now. PS2X_7612_OFF=1: half a second as before
int64_t fogWindowNs7612()
{
    static const int64_t kNs = []
    {
        const char *e = std::getenv("PS2X_7612_OFF");
        const bool off = e && *e == '1';
        std::fprintf(stderr, "[librw] port 7612: the room's fog stays on 3 s after the last model drawn with it (PS2X_7612_OFF=1: 0.5 s)%s\n", off ? " - OFF" : "");
        return off ? 500'000'000ll : 3'000'000'000ll;
    }();
    return kNs;
}
// sho patch 0237: per level (RpWorld) the main camera drew: the alpha test reference (RwRenderStateSet 0x1E) as the
// game had set it at that render (0x25EA78), and when; 0xFFFFFFFF = never set since the game started
struct LevelAlphaRef
{
    uint32_t ref = 0xFFFFFFFFu;
    int64_t ns = 0;
    // sho patch 0258: and the fog it drew the level with (FOGENABLE 14: 2 never set, 1 on, 0 off; FOGCOLOR 15)
    uint8_t fogOn = 2;
    bool fogColourSet = false;
    uint32_t fogColour = 0u;
};
std::unordered_map<uint32_t, LevelAlphaRef> g_levelAlphaRef; // (under g_drawMutex)
uint32_t g_rsSet = 0u; // the states the game has set at least once
struct Im3DPending
{
    bool active = false;
    uint32_t caller = 0;
    std::vector<uint8_t> verts; // 36 bytes each: x y z, RGBA, normal, u v
    float m[16] = {};
    bool hasMatrix = false;
};
Im3DPending g_im3d;
std::atomic<uint32_t> g_spritesWrapped{0}; // sho patch 0260: sprite corners moved by the GS's 4096-pixel wrap
std::atomic<uint64_t> g_sprites5521Dropped{0}; // port 5521: sprites left out as RenderWare's VU1 code leaves them out
std::atomic<uint64_t> g_sprites5521Kept{0};
} // namespace (port 5600: the 5521 switch below is read by ps2_runtime.cpp, so it can't be in the unnamed namespace)
// port 5521: on unless PS2X_5521_OFF=1 (read by ps2_runtime.cpp too)
bool ps2xFogClip5521On()
{
    static const bool on = []
    {
        const char *e = std::getenv("PS2X_5521_OFF");
        const bool v = !(e && *e == '1');
        std::fprintf(stderr, "[fog] port 5521: fog / smoke sprites dropped by RenderWare's own VU1 rule before any wrap, drawn in one batch: %s (PS2X_5521_OFF=1: as before)\n",
                     v ? "on" : "off");
        return v;
    }();
    return on;
}
namespace { // port 5600
std::vector<Ps2xLibrwPreviewIm3D> g_im3dCur, g_im3dLast;
std::vector<Ps2xLibrwPreviewIm3D> g_im3dPrev; // sho patch 0295
std::vector<Ps2xLibrwPreviewIm3D> g_im3dPrev2; // port 2149
std::unordered_map<uint32_t, std::string> g_rasterNames; // a guest RwRaster -> its texture's name (from the TXDs)
std::mutex g_rasterMutex;
// port 5608 (under g_rasterMutex): how many of the game's live rasters carry each texture name (from the TXDs read),
// and the names none carries any more (the game destroyed the last one: it can't draw that texture again until a
// dictionary with it is read)
std::unordered_map<std::string, int> g_rasterCount5608;
std::unordered_set<std::string> g_deadNames5608;
bool kept5608On()
{
    static const bool on = [] { const char *e = std::getenv("PS2X_5608_OFF"); return !(e && *e == '1'); }();
    return on;
}
// sho patch 0149: the GS ALPHA register the game set last (0x2312A8, a0 = 2), and what the cameras that draw into a
// raster of their own (RwCamera +0x60, the frame buffer: the ground shadows' buffers...) drew in their last update:
// their models by RpAtomic (all on the EE thread)
uint32_t g_gsAlpha = 0x44u;
// sho patch 0190: RenderWare's copy of the GS ALPHA_1 register (sky driver, gp 0x6BB070 - 0x7B70; 64 bits: A B C D in
// the low byte, FIX in bits 32-39). Its RwRenderStateSet blend table (0x5C0CE8, [dst][src]) has no entry for some
// blends RenderWare asks for -- the fog's ONE / INVSRCALPHA among them: then it stores -1 and doesn't touch the GS, so
// the register keeps the last blend that worked. That's what's kept here: read before each render state set and at
// each immediate-mode draw
constexpr uint32_t kSkyGsAlpha = 0x6B3500u;
uint32_t g_gsFix = 0x80u;
void sampleSkyGsAlpha(const uint8_t *rdram)
{
    int64_t v = 0;
    std::memcpy(&v, rdram + (ps2xRamOff9711(kSkyGsAlpha)), 8);
    if (v < 0)
        return;
    g_gsAlpha = static_cast<uint32_t>(v) & 0xFFu;
    g_gsFix = static_cast<uint32_t>(v >> 32) & 0xFFu;
}
std::unordered_map<uint32_t, std::vector<uint32_t>> g_cameraPass;
// sho patch 0226: what each raster got drawn into it, by raster (not by camera): the PS2's ground shadows share
// cameras between characters, each pass pointing the camera (+0x60) at that character's own raster, so by the time
// the shadow quads are drawn the camera points at the last one, and every other character's shadow found no picture
// (drawn white: a black box under the subtract blend) or the name of a level texture that once had that address
struct RasterPass
{
    uint32_t camera = 0;
    float ltm[16] = {};
    float window[2] = {1.0f, 1.0f};
    bool parallel = false;
    std::vector<uint32_t> atomics;
    int64_t ns = 0;
    uint64_t gen = 0; // the camera's update it was drawn in
};
std::unordered_map<uint32_t, RasterPass> g_rasterPass;
std::unordered_map<uint32_t, uint64_t> g_cameraGen; // camera -> its updates begun (a new one starts its rasters' lists afresh)
float rdF(const uint8_t *rdram, uint32_t addr);
void readWorldLights(const uint8_t *rdram, uint32_t world, std::vector<Ps2xLibrwPreviewLight> &out); // (sho patch 0252)
void noteRasterPassCamera(const uint8_t *rdram, RasterPass &rp, uint32_t camera)
{
    rp.camera = camera;
    const uint32_t frame = rd32(rdram, camera + 4u);
    if (frame != 0u && (ps2xRamOff9711(frame)) + 0x90u <= g_ps2xRamBytes9711)
        for (int k = 0; k < 16; ++k)
            rp.ltm[k] = rdF(rdram, frame + 0x50u + 4u * k);
    rp.window[0] = rdF(rdram, camera + 0x68u);
    rp.window[1] = rdF(rdram, camera + 0x6Cu);
    rp.parallel = rd32(rdram, camera + 0x14u) == 2u;
}
// sho patch 0252: the cameras that draw into the screen itself besides the main one: the inventory's item viewer
// (UI::Utils 0x1B4718; made by 0x1B4548, which gives the camera the main camera's frame buffer and depth rasters,
// +0x60 / +0x64, its own world with a point light at the camera, near 0.1, far 250). Its update: RwCameraClear
// (black; flags 7 for the examine view "itemviewer" 0x1B82D8, 2 = the depth only for the pickup box 0x1B9EC8), begin,
// the item's clump drawn by RpWorldRender (0x25C6F0), end. The atomics went down 0149's path for a camera with a
// raster of its own, were recorded as "offscreen" (0232: a shadow clump's) into the main camera's list and never shown:
// the 11-09 item 13, the item's 3D model missing from the examine view. Now kept per update, with that camera's
// view and its world's lights, for the preview to draw. PS2X_LIBRW_SCREEN_CAMERAS=0: as before
struct ScreenPass
{
    uint32_t camera = 0, world = 0, clearFlags = 0;
    uint64_t flips = 0;  // the display flips counted when it began (a flip since: the update is done)
    int64_t beginNs = 0, ns = 0; // when it began, when its last model was drawn
    Ps2xLibrwPreviewScreenView view;
    DrawFrame frame;
};
ScreenPass g_screenCur, g_screenLast; // (under g_drawMutex)
uint32_t g_screenClearCam = 0u, g_screenClearFlags = 0u; // the game's last RwCameraClear (EE thread)
// port 4439: the inventory's item photos and STATUS picture in LIBRW ALONE (F9 04 of 11-26: both black, also with PS2
// graphics). From the game's code: the photos are six picture views (Slots_1AF560 -> NewImage80x40_1F1158: a 128x64
// 16-bit raster, 0x104, made into a view by CreateLightView_1F0CD0: a camera at +0x74 with the main camera's frame and
// depth rasters, its own world +0x6C and point light +0x70; the views are listed at 0x33E950, next at +4, the raster at
// +0xC; 0x247148(raster, 1) there and (raster, 0) in Destroy33E950 look like holding it in GS memory, not checked).
// PlayInFreeSlot_1BE310 sets a free slot up (0x1F1078(slot, ..., 35.0, 1.5443): the item viewer cameras of the log have
// view window 0.350 x 0.227, the ratio 1.5443). UpdateLights_1F0E88 then draws it once: RwCameraClear(+0x74, black, 7), begin,
// RpClumpRender twice, end, and SetupTextureDraw_1E45A8(+0xC): a GS sprite from the screen (TEX0 = the draw buffer
// 0x6B34C8, uv 0.5,0.5 - 512.5,448.5) into the raster's own GS address as FRAME (the PS2 raster's TEX0 word, raster +
// *0x6B416C + 8), squeezed to 128x64. That is ui2d's "page 0x1ea drawn into as FRAME 0x1ea". So the link from camera to
// GS block is the game's own: at the 0x1E45A8 call, the view whose raster it is (0x33E950 list) names the camera, and
// the raster's TEX0 names the block. (The GS's FRAME seen at the camera's begin is the screen's, so it can't tell the
// slots apart; draw order would break when one slot is redrawn alone.) A 0x1E45A8 copy that isn't a view's (STATUS,
// most likely, its 32-bit raster at *0x339168 + 0x210, CreateBuffer_1B2BA0) is the screen as it was: librw's last
// world picture
constexpr uint32_t kPictureViews4439 = 0x33E950u;
constexpr uint32_t kRasterExtOffset4439 = 0x6B416Cu;
constexpr uint32_t kUiGlobal4439 = 0x339168u;
struct Pic4439
{
    uint32_t raster = 0, camera = 0, tbp0 = 0, psm = 0, w = 0, h = 0;
    bool fromScreen = false;
    bool statusFallback = false; // made for the STATUS raster without a 0x1E45A8 copy seen (ps2xLibrwOffscreenPicture4439)
    uint32_t movedFrom = 0;      // port 7201: the block it was at before refresh4439 saw it move (0: a new copy)
    uint64_t serial = 0;
    int64_t ns = 0, askedNs = 0;
    ScreenPass pass;
};
std::mutex g_pic4439Mutex; // (nothing else is locked while it's held)
std::vector<Pic4439> g_pics4439;
uint64_t g_pic4439Serial = 0;
uint32_t g_status4439Raster = 0u, g_status4439Tbp = 0u, g_status4439Psm = 0u;
std::unordered_map<uint32_t, ScreenPass> g_screenByCam4439; // each screen camera's last update (under g_drawMutex)
bool off4439()
{
    static const bool kOff = []
    {
        const char *e = std::getenv("PS2X_4439_OFF");
        return e && *e == '1';
    }();
    return kOff;
}
void keepScreenPass4439(const ScreenPass &p) // (under g_drawMutex)
{
    if (off4439() || p.camera == 0u || p.frame.recs.empty())
        return;
    if (g_screenByCam4439.size() > 32u && g_screenByCam4439.find(p.camera) == g_screenByCam4439.end())
        g_screenByCam4439.clear();
    g_screenByCam4439[p.camera] = p;
}
// port 4439: a PS2 raster's place in GS memory, as SetupTextureDraw_1E45A8 reads it (GetPairAt6B416C_247788): the
// raster plugin's word raster + *0x6B416C + 8 is TEX0's low half (TBP0 bits 0-13, TBW 14-19, PSM 20-25; the driver's
// SetTextureContext246AF8 reads TEX0 from the same +8 / +0xC)
bool rasterTex0_4439(const uint8_t *rdram, uint32_t raster, uint32_t &tbp0, uint32_t &psm)
{
    const uint32_t off = rd32(rdram, kRasterExtOffset4439);
    if (raster == 0u || off == 0u || off > 0x400u || (ps2xRamOff9711(raster)) + off + 0x10u > g_ps2xRamBytes9711)
        return false;
    const uint32_t lo = rd32(rdram, raster + off + 8u);
    if (lo == 0u)
        return false;
    tbp0 = lo & 0x3FFFu;
    psm = (lo >> 20) & 0x3Fu;
    return true;
}
// port 4439 (EE thread): the STATUS raster and its block, and each kept picture's block read again (a raster the GS
// draws into once and the menu pastes every frame shouldn't move; read again in case it does, or wasn't placed yet)
void refresh4439(const uint8_t *rdram)
{
    if (off4439())
        return;
    static int64_t s_lastNs = 0;
    const int64_t now = nowNs();
    if (now - s_lastNs < 2'000'000ll)
        return;
    s_lastNs = now;
    const uint32_t ui = rd32(rdram, kUiGlobal4439);
    uint32_t status = (ui != 0u && (ps2xRamOff9711(ui)) + 0x220u <= g_ps2xRamBytes9711) ? rd32(rdram, ui + 0x210u) : 0u;
    uint32_t sTbp = 0u, sPsm = 0u;
    if (status == 0u || (ps2xRamOff9711(status)) + 0x40u > g_ps2xRamBytes9711 || rd32(rdram, status + 0xCu) != 128u ||
        rd32(rdram, status + 0x10u) != 64u || !rasterTex0_4439(rdram, status, sTbp, sPsm))
        status = 0u;
    std::lock_guard<std::mutex> lock(g_pic4439Mutex);
    g_status4439Raster = status;
    g_status4439Tbp = sTbp;
    g_status4439Psm = sPsm;
    for (Pic4439 &p : g_pics4439)
    {
        uint32_t t = 0u, s = 0u;
        if (rasterTex0_4439(rdram, p.raster, t, s) && (t != p.tbp0 || s != p.psm))
        {
            // port 7201: INVENTORY PHOTOS LOST OR REPEATED (12-05 playthrough: "too many items ... item images get
            // lost or repeat"). With many items the slot rasters move in GS memory while the menu is up; the picture
            // was then drawn again from the models kept from its copy. Those are looked up by geometry address when
            // drawn, and by then the item's clump has been released (UpdateLights_1F0E88 lets it go two frames after the
            // copy) and the next item read in at the same address: the photo came back as another item (a repeat) or
            // as nothing (lost). Now a move only carries the picture already drawn to the new block; only the game's
            // own copy (0x1E45A8) draws it again. PS2X_7201_OFF=1: drawn again as before
            static const bool off7201 = [] { const char *e = std::getenv("PS2X_7201_OFF"); return e && *e == '1'; }();
            if (!off7201 && p.tbp0 != 0u && p.movedFrom == 0u)
                p.movedFrom = p.tbp0;
            p.tbp0 = t;
            p.psm = s;
            p.serial = ++g_pic4439Serial; // (drawn again, under its new block; 7201: or moved there)
        }
    }
}
bool screenCamerasOn()
{
    static const bool on = []
    {
        const char *e = std::getenv("PS2X_LIBRW_SCREEN_CAMERAS");
        return !(e && e[0] == '0');
    }();
    return on;
}
bool isScreenCamera(const uint8_t *rdram, uint32_t camera)
{
    if (!screenCamerasOn() || camera == 0u || (ps2xRamOff9711(camera)) + 0x90u > g_ps2xRamBytes9711)
        return false;
    const uint32_t mainCam = rd32(rdram, kMainCameraPtr);
    if (mainCam == 0u || (ps2xRamOff9711(mainCam)) == (ps2xRamOff9711(camera)) || (ps2xRamOff9711(mainCam)) + 0x90u > g_ps2xRamBytes9711)
        return false;
    const uint32_t ras = rd32(rdram, camera + 0x60u);
    return ras != 0u && ras == rd32(rdram, mainCam + 0x60u);
}
// (at its first model: the frames are synced by then) RwFrame's LTM at +0x50: right +0x50, up +0x60, at +0x70, pos +0x80
void noteScreenView(const uint8_t *rdram, ScreenPass &p, uint32_t camera)
{
    Ps2xLibrwPreviewScreenView &v = p.view;
    v.camera = camera;
    const uint32_t frame = rd32(rdram, camera + 4u);
    if (frame != 0u && (ps2xRamOff9711(frame)) + 0xC0u <= g_ps2xRamBytes9711)
        for (uint32_t i = 0; i < 3u; ++i)
        {
            v.right[i] = rdF(rdram, frame + 0x50u + 4u * i);
            v.up[i] = rdF(rdram, frame + 0x60u + 4u * i);
            v.at[i] = rdF(rdram, frame + 0x70u + 4u * i);
            v.pos[i] = rdF(rdram, frame + 0x80u + 4u * i);
        }
    v.viewWindow[0] = rdF(rdram, camera + 0x68u);
    v.viewWindow[1] = rdF(rdram, camera + 0x6Cu);
    v.nearPlane = rdF(rdram, camera + 0x80u);
    v.farPlane = rdF(rdram, camera + 0x84u);
    v.parallel = rd32(rdram, camera + 0x14u) == 2u;
    v.clearFlags = p.clearFlags;
    if (p.world != 0u && (ps2xRamOff9711(p.world)) + 0x40u <= g_ps2xRamBytes9711)
        readWorldLights(rdram, p.world, v.lights);
}
// sho patch 0205: textures the game drew models with an unusual GS blend, by name (the last time)
struct TexBlend
{
    uint32_t alpha = 0x44u, fix = 0x80u;
    int64_t ns = 0;
};
std::mutex g_texBlendMutex;
std::unordered_map<std::string, TexBlend> g_texBlend;
std::atomic<uint64_t> g_texBlendGen9601{1u}; // port 9601: moves on when a name is added or its blend changes

float rdF(const uint8_t *rdram, uint32_t addr)
{
    const uint32_t v = rd32(rdram, addr);
    float f;
    std::memcpy(&f, &v, 4);
    return std::isfinite(f) ? f : 0.0f;
}

// RpWorld +0x34: the local lights (point, spot), +0x3C: the directional and ambient ones; each link is RpLight + 0x34.
// RpLight: subType +1, flags +2, its frame +4, radius +0x14, colour +0x18 (r, g, b, a floats), minusCosAngle +0x28
void readWorldLights(const uint8_t *rdram, uint32_t world, std::vector<Ps2xLibrwPreviewLight> &out)
{
    out.clear();
    for (uint32_t listOff : {0x3Cu, 0x34u})
    {
        const uint32_t head = world + listOff;
        int n = 0;
        for (uint32_t link = rd32(rdram, head); link != 0u && link != head && n < 256; link = rd32(rdram, link), ++n)
        {
            const uint32_t light = link - 0x34u;
            if ((ps2xRamOff9711(light)) + 0x40u > g_ps2xRamBytes9711)
                break;
            Ps2xLibrwPreviewLight l;
            l.guest = light;
            l.type = static_cast<int>(rdram[ps2xRamOff9711(light + 1u)]);
            l.flags = rdram[ps2xRamOff9711(light + 2u)];
            l.radius = rdF(rdram, light + 0x14u);
            for (int i = 0; i < 3; ++i)
                l.color[i] = rdF(rdram, light + 0x18u + 4u * i);
            l.minusCosAngle = rdF(rdram, light + 0x28u);
            const uint32_t frame = rd32(rdram, light + 4u);
            if (frame != 0u && (ps2xRamOff9711(frame)) + 0xC0u <= g_ps2xRamBytes9711)
                for (int i = 0; i < 3; ++i)
                {
                    l.at[i] = rdF(rdram, frame + 0x70u + 4u * i);
                    l.pos[i] = rdF(rdram, frame + 0x80u + 4u * i);
                }
            out.push_back(l);
        }
    }
}
} // namespace

// sho patch 0124: where a RwStreamRead on the captured stream returns to (0 = none in progress), for the EE scheduler:
// a read that waited for the disc finishes through the scheduler, and its bytes are taken when it gets back there.
std::atomic<uint32_t> g_ps2xLibrwWaitRet{0u};

// port 6004: the room the main camera is in (CZone +0x98, as 0218 reads it), for 6004's slow-second lines
namespace
{
std::mutex g_zone6004Mutex;
std::string g_zone6004;
uint32_t g_zone6004Ptr = 0u;
/* port 14000: the zone's name read again each time, not only when the zone's address changes (12-25: "rain
   doesn't appear during the otherworld streets"). A new game (Level Select DARK STREETS) put TO_DarkStreet's CZone at
   the address the staff lounge's had (0x384990 in both, laptop log), so the name stayed ho_1_stafflounge: no rain, and
   every other user of this room name (weather, autotest, debugger, slow-second lines) had the old room. Plain C below:
   at most 64 bytes compared a main-camera update; the string is set only when it changes. PS2X_14000_OFF=1: as before */
static int zoneReread14000(void)
{
    static int v = -1;
    if (v < 0)
    {
        const char *e = getenv("PS2X_14000_OFF");
        v = !(e && *e == '1');
        fprintf(stderr, "[librw] port 14000: the room's name read again when a new room reuses the old one's place: %s\n",
                v ? "on (PS2X_14000_OFF=1: as before)" : "off (PS2X_14000_OFF=1)");
    }
    return v;
}
static char g_zoneName14000[65];
void noteZone6004(const uint8_t *rdram, uint32_t zone)
{
    if (zoneReread14000())
    {
        char buf[65];
        uint32_t n = 0u;
        const uint32_t np = zone != 0u && (ps2xRamOff9711(zone)) + 0xA0u <= g_ps2xRamBytes9711 ? rd32(rdram, zone + 0x98u) : 0u;
        for (; np != 0u && n < 64u && (ps2xRamOff9711(np + n)) < g_ps2xRamBytes9711; ++n)
        {
            const char c = (char)rdram[ps2xRamOff9711(np + n)];
            if (c < 0x20 || c > 0x7E)
                break;
            buf[n] = (char)tolower((unsigned char)c);
        }
        buf[n] = '\0';
        if (zone == g_zone6004Ptr && strcmp(buf, g_zoneName14000) == 0)
            return;
        if (zone == g_zone6004Ptr && zone != 0u)
            fprintf(stderr, "[librw] port 14000: a new room at the old one's place 0x%x: %s -> %s\n", (unsigned)zone, g_zoneName14000, buf);
        g_zone6004Ptr = zone;
        memcpy(g_zoneName14000, buf, (size_t)n + 1u);
        std::lock_guard<std::mutex> lock(g_zone6004Mutex);
        g_zone6004 = buf;
        return;
    }
    if (zone == g_zone6004Ptr) // (game thread only: read again only when the zone changes)
        return;
    g_zone6004Ptr = zone;
    std::string name;
    const uint32_t np = zone != 0u && (ps2xRamOff9711(zone)) + 0xA0u <= g_ps2xRamBytes9711 ? rd32(rdram, zone + 0x98u) : 0u;
    for (uint32_t i = 0; np != 0u && i < 64u; ++i)
    {
        const char c = static_cast<char>(rdram[ps2xRamOff9711(np + i)]);
        if (c < 0x20 || c > 0x7E)
            break;
        name.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(c))));
    }
    std::lock_guard<std::mutex> lock(g_zone6004Mutex);
    g_zone6004 = name;
}
} // namespace

std::string ps2xLibrwPreviewZone6004()
{
    std::lock_guard<std::mutex> lock(g_zone6004Mutex);
    return g_zone6004;
}

void ps2xLibrwNoteCameraWorld(const uint8_t *rdram, uint32_t camera)
{
    Ps2xCpuScope9980 cpu9980(PS2X_9980_G_RECORD); // port 9980: the game thread making its draw list
    refresh4439(rdram); // port 4439
    const bool screen = isScreenCamera(rdram, camera); // sho patch 0252
    if (screen)
    {
        const uint32_t off = rd32(rdram, kCameraWorldPluginOffset);
        const uint32_t world = (off != 0u && off <= 0x4000u) ? rd32(rdram, camera + off + 0xCu) : 0u;
        std::lock_guard<std::mutex> lock(g_drawMutex);
        keepScreenPass4439(g_screenCur); // port 4439: kept per camera too
        if (!g_screenCur.frame.recs.empty()) // the last update's models: done
            g_screenLast = std::move(g_screenCur);
        g_screenCur = ScreenPass{};
        g_screenCur.camera = camera;
        g_screenCur.world = world;
        g_screenCur.flips = g_ps2xGsDisplayFlips.load(std::memory_order_relaxed);
        g_screenCur.beginNs = nowNs();
        g_screenCur.clearFlags = g_screenClearCam == camera ? g_screenClearFlags : 0u;
        g_screenClearCam = 0u;
        static std::unordered_map<uint32_t, int> s_seen;
        if (s_seen.size() < 64u && s_seen[camera]++ == 0)
            std::cerr << "[librw] camera 0x" << std::hex << camera << " draws into the screen's frame buffer (raster 0x"
                      << rd32(rdram, camera + 0x60u) << ", world 0x" << world << ", cleared with flags " << g_screenCur.clearFlags
                      << std::dec << "): the item viewer; librw draws its models with its view (sho 0252)" << std::endl;
    }
    // sho patch 0149: a camera other than the main one begins an update: what it draws now goes in its list
    if (!screen && camera != 0u && (ps2xRamOff9711(camera)) + 0x90u <= g_ps2xRamBytes9711 &&
        (ps2xRamOff9711(camera)) != (ps2xRamOff9711(rd32(rdram, kMainCameraPtr))) && rd32(rdram, camera + 0x60u) != 0u)
    {
        if (g_cameraPass.size() > 256u)
            g_cameraPass.clear();
        g_cameraPass[camera].clear();
        { // sho patch 0226
            static uint64_t s_gen = 0;
            if (g_cameraGen.size() > 256u)
                g_cameraGen.clear();
            g_cameraGen[camera] = ++s_gen;
        }
    }
    const uint32_t off = rd32(rdram, kCameraWorldPluginOffset);
    if (camera == 0u || off == 0u || off > 0x4000u)
        return;
    uint32_t world = rd32(rdram, camera + off + 0xCu);
    if (world == 0u || (ps2xRamOff9711(world)) + 0x40u > g_ps2xRamBytes9711)
        return;
    bool fresh = false, mainChanged = false;
    const bool isMain = (ps2xRamOff9711(camera)) == (ps2xRamOff9711(rd32(rdram, kMainCameraPtr)));
    if (isMain) // sho patch 0216: the dark copy of a torch room's level: noted, and the room's normal level stands for it
    {
        const uint32_t mgr = rd32(rdram, kZoneManagerPtr), zone = mgr ? rd32(rdram, mgr + 0xCu) : 0u;
        noteZone6004(rdram, zone); // port 6004
        const uint32_t normal = zone ? rd32(rdram, zone + 0x58u) : 0u;
        if (zone != 0u && normal != 0u && normal != world && rd32(rdram, zone + 0x5Cu) == world)
        {
            std::lock_guard<std::mutex> lock(g_seenMutex);
            static int s_darkLogs = 0;
            if (g_darkWorld != world && s_darkLogs < 40)
            {
                ++s_darkLogs;
                std::cerr << "[librw] torch room: world 0x" << std::hex << world << " is the dark copy of 0x" << normal
                          << " (zone 0x" << zone << ", mode " << std::dec << rd32(rdram, zone + 0xC0u)
                          << "): librw builds its light picture from it (sho 0216)" << std::endl;
            }
            g_darkWorld = world;
            g_darkNormal9202 = normal; // port 9202
            g_darkWorldNs = nowNs();
            { // sho patch 0218: the level's zone name: CZone +0x98 (capture 26: HO_2_ElevatorHallway, whose level is the
              // world at +0x58, 3102 triangles), then +0x4C (there HO_1_Elevator), as "a|b"
                auto str = [&](uint32_t np)
                {
                    std::string name;
                    for (uint32_t i = 0; np != 0u && i < 64u; ++i)
                    {
                        const char c = static_cast<char>(rdram[ps2xRamOff9711(np + i)]);
                        if (c < 0x20 || c > 0x7E || c == '|')
                            break;
                        name.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(c))));
                    }
                    return name;
                };
                g_darkZone = str(rd32(rdram, zone + 0x98u)) + "|" + str(rd32(rdram, zone + 0x4Cu));
            }
            world = normal;
        }
    }
    if (isMain) // sho patch 0141: the main camera's last frame of models is complete
    {
        std::lock_guard<std::mutex> lock(g_drawMutex);
        const int64_t now = nowNs();
        // sho patch 0203: a new frame when the display flipped since the last hand-over; without flips (a single
        // buffer) 200 ms at most, so the list can't grow without end. A second begin in the same frame keeps adding
        const uint64_t flips = g_ps2xGsDisplayFlips.load(std::memory_order_relaxed);
        const bool flipped = flips != g_drawFlipsAtSwap;
        if ((flipped && now - g_drawSwapNs > 1'000'000ll) || now - g_drawSwapNs > 200'000'000ll)
        {
            g_drawFlipsAtSwap = flips;
            // sho patch 0295: the lights as this frame begins; the frame handed over gets the ones read when it began
            std::vector<Ps2xLibrwPreviewLight> lightsNow;
            readWorldLights(rdram, world, lightsNow); // sho patch 0143
            if (framePairOn())
            {
                g_lightsPrev2.swap(g_lightsPrev); // (port 2149)
                g_lightsPrev.swap(g_lights);
                g_lights.swap(g_lightsBuild);
                g_lightsBuild = lightsNow;
            }
            else
                g_lights = lightsNow;
            static std::unordered_map<uint32_t, int> s_seenLights;
            static int s_lightLogs = 0;
            for (const Ps2xLibrwPreviewLight &l : lightsNow)
            {
                int &seen = s_seenLights[l.guest];
                if (seen != l.type + 1 && s_lightLogs < 300) // a light new here (or its address reused)
                {
                    ++s_lightLogs;
                    std::cerr << "[librw] trace light 0x" << std::hex << l.guest << std::dec << ": type " << l.type
                              << " flags " << l.flags << " colour " << l.color[0] << ' ' << l.color[1] << ' ' << l.color[2]
                              << " radius " << l.radius << " at (" << l.pos[0] << ' ' << l.pos[1] << ' ' << l.pos[2]
                              << ") pointing (" << l.at[0] << ' ' << l.at[1] << ' ' << l.at[2] << ") minusCosAngle "
                              << l.minusCosAngle << " -- world 0x" << std::hex << world << std::dec << std::endl;
                }
                seen = l.type + 1;
            }
            if (s_seenLights.size() > 4096u)
                s_seenLights.clear();
            std::swap(g_drawPrev2, g_drawPrev); // port 2149
            std::swap(g_drawPrev, g_drawLast); // sho patch 0295
            std::swap(g_drawLast, g_drawCur);
            g_drawCur.recs.clear();
            g_drawCur.bones.clear();
            g_drawCur.uv.clear(); // sho patch 0172
            g_drawCur.live.clear(); // sho patch 0234
            g_drawCur.morph.clear(); // port 9620
            g_drawCur.matColors.clear();
            g_drawCur.camValid = false; // sho patch 0297
            g_drawCur.torchValid[0] = g_drawCur.torchValid[1] = false;
            std::swap(g_im3dPrev2, g_im3dPrev); // port 2149
            std::swap(g_im3dPrev, g_im3dLast); // sho patch 0295
            std::swap(g_im3dLast, g_im3dCur); // sho patch 0144
            g_im3dCur.clear();
            g_tagPrev2 = g_tagPrev; // port 2149
            g_tagPrev = g_tagLast; // sho patch 0295
            g_tagLast = g_tagCur;
            g_tagCur = 0u;
            g_drawSwaps.fetch_add(1u, std::memory_order_relaxed);
            g_drawSwapNs = now;
            pin11500OnSwap(); // port 11500
        }
    }
    {
        std::lock_guard<std::mutex> lock(g_seenMutex);
        auto it = g_seenWorlds.find(world);
        fresh = it == g_seenWorlds.end();
        g_seenWorlds[world] = nowNs();
        g_seenAny = true;
        if (isMain) // sho patch 0138
        {
            mainChanged = g_mainWorld != world;
            g_mainWorld = world;
            g_mainWorldNs = nowNs();
        }
    }
    static int s_logged = 0, s_mainLogged = 0;
    if (fresh && s_logged < 40)
    {
        ++s_logged;
        std::cerr << "[librw] a camera draws world 0x" << std::hex << world << " (camera 0x" << camera << ")" << std::dec
                  << (isMain ? " -- the main camera" : "") << std::endl;
    }
    if (mainChanged && s_mainLogged < 200)
    {
        ++s_mainLogged;
        std::cerr << "[librw] the main camera now draws world 0x" << std::hex << world << std::dec
                  << " (the preview shows it)" << std::endl;
    }
}

// sho patch 0141: AtomicDefaultRenderCallBack (0x2544B8) is being called for `atomic` (a0)
void ps2xLibrwNoteAtomicRender(const uint8_t *rdram, uint32_t atomic)
{
    Ps2xCpuScope9980 cpu9980(PS2X_9980_G_RECORD); // port 9980: the game thread making its draw list
    static const bool s_on = []
    {
        const char *e = std::getenv("PS2X_LIBRW");
        return !(e && e[0] == '0');
    }();
    if (!s_on || atomic == 0u || (ps2xRamOff9711(atomic)) + 0x80u > g_ps2xRamBytes9711)
        return;
    wait6908(rd32(rdram, atomic + 0x18u)); // port 6908: its model converted before the game draws it
    const uint32_t camera = rd32(rdram, kRwEngineInstance);
    bool offscreen = false; // sho patch 0232
    bool screen = false;    // sho patch 0252: the item viewer's (a camera drawing into the screen itself)
    RasterPass pass6300;    // port 6300: the camera's place in this pass (an offscreen model's)
    bool pass6300Valid = false;
    if (camera != 0u && (ps2xRamOff9711(camera)) != (ps2xRamOff9711(rd32(rdram, kMainCameraPtr))))
    {
        std::lock_guard<std::mutex> lock(g_drawMutex);
        screen = g_screenCur.camera == camera && isScreenCamera(rdram, camera); // (still: its raster the screen's)
    }
    if (!screen && (camera == 0u || (ps2xRamOff9711(camera)) != (ps2xRamOff9711(rd32(rdram, kMainCameraPtr)))))
    {
        // another camera's (the flashlight's, the inventory's, a mirror's, a shadow buffer's...); sho patch 0149: kept
        // by the cameras that draw into a raster
        auto it = g_cameraPass.find(camera);
        if (it != g_cameraPass.end() && it->second.size() < 256u)
            it->second.push_back(atomic);
        // sho patch 0226: by the raster the camera points at now (one camera may serve several characters' rasters)
        const uint32_t ras = camera != 0u && (ps2xRamOff9711(camera)) + 0x90u <= g_ps2xRamBytes9711 ? rd32(rdram, camera + 0x60u) : 0u;
        auto cg = g_cameraGen.find(camera);
        if (ras != 0u && cg != g_cameraGen.end())
        {
            if (g_rasterPass.size() > 512u)
                g_rasterPass.clear();
            RasterPass &rp = g_rasterPass[ras];
            if (rp.camera != camera || rp.gen != cg->second)
            {
                rp.atomics.clear();
                rp.gen = cg->second;
            }
            if (rp.atomics.size() < 256u)
                rp.atomics.push_back(atomic);
            rp.ns = nowNs();
            noteRasterPassCamera(rdram, rp, camera); // (where the camera is for this character, its frame synced by now)
            pass6300.camera = rp.camera; // port 6300: kept with the model itself
            std::memcpy(pass6300.ltm, rp.ltm, sizeof pass6300.ltm);
            pass6300.window[0] = rp.window[0];
            pass6300.window[1] = rp.window[1];
            pass6300.parallel = rp.parallel;
            pass6300Valid = true;
            // sho patch 0232: and the model itself, posed as the game has it now: CGroundShadow's pass (0x1673F0) draws
            // the character's own shadow clump (its 2nd rwID_CLUMP resource, 0x1666F8; a clone skinned by the
            // character's hierarchy, 0x166FE0), not the character, so the preview's main-camera models didn't have it
            // and 0149 drew a round blob instead. PS2X_LIBRW_SHADOW_BLOB=1: that blob again
            static const bool s_blob = []
            {
                const char *e = std::getenv("PS2X_LIBRW_SHADOW_BLOB");
                return e && e[0] == '1';
            }();
            offscreen = !s_blob;
        }
        if (!offscreen)
            return;
    }
    const uint32_t geo = rd32(rdram, atomic + 0x18u), frame = rd32(rdram, atomic + 4u);
    if (geo == 0u || frame == 0u || (ps2xRamOff9711(geo)) + 0x40u > g_ps2xRamBytes9711 || (ps2xRamOff9711(frame)) + 0xC0u > g_ps2xRamBytes9711)
        return;
    DrawRec r;
    float morph9620[32] = {};        // port 9620: gathered here, put in the frame's lists with the record
    uint32_t matColor9620[16] = {};
    r.atomic = atomic;
    r.geo = geo;
    r.numVerts = rd32(rdram, geo + 0x14u); // RpGeometry: numTriangles +0x10, numVertices +0x14
    { // sho patch 0211: the face's morph weights
        const uint32_t gOff = rd32(rdram, kDMorphGeoOffsetPtr), aOff = rd32(rdram, kDMorphAtomicOffsetPtr);
        if (gOff >= 0x10u && gOff < 0x400u && aOff >= 0x10u && aOff < 0x400u && (ps2xRamOff9711(geo)) + gOff + 4u <= g_ps2xRamBytes9711 &&
            (ps2xRamOff9711(atomic)) + aOff + 4u <= g_ps2xRamBytes9711)
        {
            const uint32_t dg = rd32(rdram, geo + gOff), vals = rd32(rdram, atomic + aOff);
            const uint32_t n = (dg != 0u && (ps2xRamOff9711(dg)) + 4u <= g_ps2xRamBytes9711) ? rd32(rdram, dg) : 0u;
            if (vals != 0u && n > 0u && n <= 32u && (ps2xRamOff9711(vals)) + n * 4u <= g_ps2xRamBytes9711)
            {
                r.numMorph = n;
                for (uint32_t i = 0; i < n; ++i)
                {
                    const float w = rdF(rdram, vals + i * 4u);
                    morph9620[i] = (std::isfinite(w) && std::fabs(w) < 4.0f) ? w : 0.0f;
                }
            }
        }
    }
    std::memcpy(r.ltm, rdram + (ps2xRamOff9711(frame + 0x50u)), sizeof r.ltm); // RwFrame: the LTM at +0x50
    // RpSkinAtomicGetHAnimHierarchy (0x282DD0): atomic + the skin plugin's offset; RpHAnimHierarchy: flags +0,
    // numNodes +4, the matrices +8 (64 bytes each: what the game's GetBoneMatrix 0x101AF0 reads)
    const uint32_t skinOff = rd32(rdram, kSkinGlobals + 4u);
    const uint32_t hier = (skinOff > 0u && skinOff < 0x400u) ? rd32(rdram, atomic + skinOff) : 0u;
    std::vector<float> bones;
    if (hier != 0u && (ps2xRamOff9711(hier)) + 0x20u <= g_ps2xRamBytes9711)
    {
        const uint32_t n = rd32(rdram, hier + 4u), mats = rd32(rdram, hier + 8u);
        if (n > 0u && n <= 256u && mats != 0u && (ps2xRamOff9711(mats)) + n * 64u <= g_ps2xRamBytes9711)
        {
            r.hasHier = true;
            r.hierFlags = rd32(rdram, hier);
            r.numBones = n;
            bones.resize(n * 16u);
            std::memcpy(bones.data(), rdram + (ps2xRamOff9711(mats)), n * 64u);
        }
    }
    // sho patch 0234: a geometry the game moved on the CPU since it was last drawn: RpGeometryLock (0x256620) sets
    // lockedSinceLastInst (RpGeometry +0x0C, bit 2 = its vertices), and the pipeline clears it when it re-instances
    // -- after this callback, so here it still says so. The fires are Effects::CDynamicFire (0x1590D0): a spring-mass
    // mesh whose Update (0x159B60) rewrites every vertex each frame between RpGeometryLock(geo, 2) and Unlock; librw
    // drew the file's shape, still. Its vertices as they are now (RpGeometry +0x5C the morph target, +0x14 its
    // vertices) go with the frame, and the model is drawn from them, posed in the world. PS2X_LIBRW_LIVE_VERTS=0: off
    std::vector<float> live;
    {
        static const bool s_live = []
        {
            const char *e = std::getenv("PS2X_LIBRW_LIVE_VERTS");
            return !(e && e[0] == '0');
        }();
        const uint32_t locked = static_cast<uint32_t>(rdram[ps2xRamOff9711(geo + 0x0Cu)]) |
                                (static_cast<uint32_t>(rdram[ps2xRamOff9711(geo + 0x0Du)]) << 8);
        const uint32_t mt = rd32(rdram, geo + 0x5Cu);
        if (s_live && !r.hasHier && (locked & 2u) != 0u && r.numVerts > 0u && r.numVerts <= 4096u && mt != 0u &&
            (ps2xRamOff9711(mt)) + 0x20u <= g_ps2xRamBytes9711)
        {
            const uint32_t vp = rd32(rdram, mt + 0x14u);
            if (vp != 0u && (ps2xRamOff9711(vp)) + r.numVerts * 12u <= g_ps2xRamBytes9711)
            {
                live.resize(static_cast<size_t>(r.numVerts) * 3u);
                std::memcpy(live.data(), rdram + (ps2xRamOff9711(vp)), static_cast<size_t>(r.numVerts) * 12u);
                for (float f : live)
                    if (!std::isfinite(f) || std::fabs(f) > 1e6f)
                    {
                        live.clear();
                        break;
                    }
            }
        }
    }
    // sho patch 0172: the materials (RpGeometry +0x20 the list, +0x24 how many; RpMaterial +0 the texture, +4 its
    // colour), each one's MatFX UV transforms as the game's UV animations left them; the first one's texture name
    // (RwTexture +0x10)
    std::vector<float> uv;
    const uint32_t mats = rd32(rdram, geo + 0x20u), numMats = rd32(rdram, geo + 0x24u);
    if (mats != 0u && numMats > 0u && numMats <= 64u && (ps2xRamOff9711(mats)) + numMats * 4u <= g_ps2xRamBytes9711)
    {
        const uint32_t fxOff = rd32(rdram, kMatFXOffsetPtr);
        constexpr int kStride = Ps2xLibrwPreviewModel::kUvAnimStride;
        bool any = false;
        uv.assign(static_cast<size_t>(numMats) * kStride, 0.0f);
        for (uint32_t i = 0; i < numMats; ++i)
        {
            const uint32_t mat = rd32(rdram, mats + i * 4u);
            if (mat == 0u || (ps2xRamOff9711(mat)) + 0x40u > g_ps2xRamBytes9711)
                continue;
            if (i < 16u) // sho patch 0214: its colour as the game has it now
            {
                for (uint32_t k = r.numMatColors; k < i; ++k)
                    matColor9620[k] = 0xFFFFFFFFu;
                matColor9620[i] = rd32(rdram, mat + 4u);
                r.numMatColors = i + 1u;
            }
            if (i == 0u)
            {
                const uint32_t t = rd32(rdram, mat);
                if (t != 0u && (ps2xRamOff9711(t)) + 0x30u <= g_ps2xRamBytes9711)
                    for (size_t k = 0; k + 1 < sizeof r.tex; ++k)
                    {
                        const char ch = static_cast<char>(rdram[ps2xRamOff9711(t + 0x10u + k)]);
                        if (ch == 0)
                            break;
                        r.tex[k] = (ch >= 32 && ch < 127) ? ch : '?';
                    }
            }
            const uint32_t fx = (fxOff >= 0x10u && fxOff < 0x200u) ? rd32(rdram, mat + fxOff) : 0u;
            if (fx == 0u || (ps2xRamOff9711(fx)) + 0x80u > g_ps2xRamBytes9711)
                continue;
            for (uint32_t e = 0; e < 2u; ++e)
            {
                if (rd32(rdram, fx + e * 0x40u + 0x20u) != 5u)
                    continue;
                float *o = &uv[static_cast<size_t>(i) * kStride];
                for (uint32_t which = 0; which < 2u; ++which)
                {
                    const uint32_t mx = rd32(rdram, fx + e * 0x40u + which * 4u);
                    if (mx == 0u || (ps2xRamOff9711(mx)) + 0x40u > g_ps2xRamBytes9711)
                        continue;
                    // RwMatrix: right +0, up +0x10, pos +0x30: u' = right.x u + up.x v + pos.x, v' = right.y u + up.y v + pos.y
                    const float m[6] = {rdF(rdram, mx), rdF(rdram, mx + 0x10u), rdF(rdram, mx + 0x30u),
                                        rdF(rdram, mx + 4u), rdF(rdram, mx + 0x14u), rdF(rdram, mx + 0x34u)};
                    bool ok = true;
                    for (float f : m)
                        ok = ok && std::isfinite(f) && std::fabs(f) < 1e6f;
                    if (!ok)
                        continue;
                    o[0] = static_cast<float>(static_cast<int>(o[0]) | (which ? 2 : 1));
                    std::memcpy(o + 1 + which * 6, m, sizeof m);
                    any = true;
                }
            }
        }
        if (!any)
            uv.clear();
        else
            r.uvMats = numMats;
    }
    r.lightMask = rdram[ps2xRamOff9711(r.atomic + 0x62u)]; // sho patch 0215: its light groups
    r.renderGroups = rdram[ps2xRamOff9711(r.atomic + 0x63u)]; // sho patch 0235: its render groups
    r.offscreen = offscreen; // sho patch 0232
    r.camera = offscreen ? camera : 0u; // sho patch 0267
    if (offscreen && pass6300Valid) // port 6300
    {
        r.camValid6300 = true;
        std::memcpy(r.camLtm6300, pass6300.ltm, sizeof r.camLtm6300);
        r.camWindow6300[0] = pass6300.window[0];
        r.camWindow6300[1] = pass6300.window[1];
        r.camParallel6300 = pass6300.parallel;
    }
    sampleSkyGsAlpha(rdram); // sho patch 0205: the blend the GS draws this model with
    r.gsAlpha = g_gsAlpha;
    r.gsFix = g_gsFix;
    if (!offscreen && !screen && r.gsAlpha != 0x44u && mats != 0u && numMats > 0u && numMats <= 64u && (ps2xRamOff9711(mats)) + numMats * 4u <= g_ps2xRamBytes9711)
    {
        // sho patch 0205: and its materials' textures by name, for the level's own atomics (drawn by the preview
        // from its converted level, not as models): a texture the game draws with an unusual blend
        std::lock_guard<std::mutex> lock(g_texBlendMutex);
        for (uint32_t i = 0; i < numMats; ++i)
        {
            const uint32_t mat = rd32(rdram, mats + i * 4u);
            const uint32_t t = (mat != 0u && (ps2xRamOff9711(mat)) + 8u <= g_ps2xRamBytes9711) ? rd32(rdram, mat) : 0u;
            if (t == 0u || (ps2xRamOff9711(t)) + 0x30u > g_ps2xRamBytes9711)
                continue;
            std::string name;
            for (uint32_t k = 0; k < 32u; ++k)
            {
                const char ch = static_cast<char>(rdram[ps2xRamOff9711(t + 0x10u + k)]);
                if (!ch)
                    break;
                name.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(ch))));
            }
            if (name.empty())
                continue;
            auto &e = g_texBlend[name];
            if (e.ns == 0 || e.alpha != r.gsAlpha || e.fix != r.gsFix)
                g_texBlendGen9601.fetch_add(1u, std::memory_order_relaxed); // port 9601: (a new name or blend)
            if (e.ns == 0)
                std::cerr << "[librw] texture '" << name << "' drawn with GS blend 0x" << std::hex << r.gsAlpha << " fix 0x"
                          << r.gsFix << std::dec << " (from atomic 0x" << std::hex << atomic << std::dec << ")" << std::endl;
            e = TexBlend{r.gsAlpha, r.gsFix, nowNs()};
        }
    }
    std::lock_guard<std::mutex> lock(g_drawMutex);
    // sho patch 0170: the fog the game draws its main camera's models with (RwRenderStateSet's FOGENABLE 14 and
    // FOGCOLOR 15 as they are while it draws them; set once, they apply to the level too)
    if (!offscreen && !screen) // sho patch 0232: (not a shadow clump's; 0252: nor the item viewer's)
    {
    g_fogSeen = true;
    // sho patch 0192: the fog is on if any model was drawn with it on in the last half second, with that one's colour.
    // 0170 took the last model's state: the game turns the fog off for some it draws last (the effects), and the level
    // came out without its fog (the road at the start: the far hills clear, where the PS2 fades them to grey)
    if ((g_rsSet & (1u << 14)) == 0u || g_rs[14] != 0u) // (never set: RenderWare's PS2 default is left alone)
    {
        g_fogOnNs = nowNs();
        g_fogColourSet = (g_rsSet & (1u << 15)) != 0u;
        g_fogColour = g_rs[15];
    }
    g_fogOn = g_fogOnNs != 0 && nowNs() - g_fogOnNs <= fogWindowNs7612(); // (port 7612)
    // sho patch 0234: and this model's own fog states, for the preview to fog it as the game did (the alpha pass's
    // models -- the fire -- are drawn with the fog off, or black)
    r.fogOn = (g_rsSet & (1u << 14)) == 0u ? 2u : (g_rs[14] != 0u ? 1u : 0u);
    r.fogColourSet = (g_rsSet & (1u << 15)) != 0u;
    r.fogColour = g_rs[15];
    }
    // sho patch 0292: the cull mode the game set for it (its atomic render callback 0x1DC4A4: 1 none for a
    // double-sided atomic, its plugin +0xC; else the global D_0033E640, 2 back, 3 front when mirrored)
    r.cullMode = (g_rsSet & (1u << 20)) != 0u ? static_cast<uint8_t>(g_rs[20] & 0xFFu) : 0u;
    r.alphaPass = g_ps2xAlphaPass4418.load(std::memory_order_relaxed) > 0; // port 4418
    r.seq = ++g_drawSeq4423; // port 4423
    // sho patch 0252: the item viewer's models go in its own update's list (its view taken at the first one)
    if (screen && g_screenCur.camera != camera)
        return;
    if (screen && g_screenCur.frame.recs.empty())
        noteScreenView(rdram, g_screenCur, camera);
    if (screen)
        g_screenCur.ns = nowNs();
    DrawFrame &dst = screen ? g_screenCur.frame : g_drawCur;
    if (dst.recs.size() >= 4096u || dst.bones.size() + bones.size() > (1u << 20))
        return;
    if (!screen)
        g_tagCur = g_ps2xGsDisplayFlips.load(std::memory_order_relaxed); // sho patch 0295
    // sho patch 0297: at every model of the frame (the last one's kept): by then the camera's begin has synced its LTM,
    // and the torch's frame (under Travis's) has been synced by his clump's own render at the latest
    if (!screen && !offscreen && camera != 0u && (ps2xRamOff9711(camera)) + 0x70u <= g_ps2xRamBytes9711)
    {
        const uint32_t cf = rd32(rdram, camera + 4u);
        if (cf != 0u && (ps2xRamOff9711(cf)) + 0x90u <= g_ps2xRamBytes9711)
        {
            std::memcpy(dst.camLtm, rdram + (ps2xRamOff9711(cf + 0x50u)), sizeof dst.camLtm);
            dst.camWindow[0] = rdF(rdram, camera + 0x68u);
            dst.camWindow[1] = rdF(rdram, camera + 0x6Cu);
            dst.camValid = true;
            for (int i = 0; i < 2; ++i)
            {
                const uint32_t tf = g_watchFrame[i].load(std::memory_order_relaxed);
                dst.torchValid[i] = false;
                if (tf == 0u || (ps2xRamOff9711(tf)) + 0x90u > g_ps2xRamBytes9711)
                    continue;
                std::memcpy(dst.torchLtm[i], rdram + (ps2xRamOff9711(tf + 0x50u)), sizeof dst.torchLtm[i]);
                { // port 2147: the LTM as RwFrameGetLTM would give it after a sync: modelling x the parents' (F9 only)
                    uint32_t chain[16];
                    int nChain = 0;
                    for (uint32_t fr = tf; fr != 0u && nChain < 16 && (ps2xRamOff9711(fr)) + 0xA4u <= g_ps2xRamBytes9711; fr = rd32(rdram, fr + 4u))
                        chain[nChain++] = fr;
                    float L[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
                    for (int k = nChain - 1; k >= 0; --k)
                    {
                        float M[16];
                        std::memcpy(M, rdram + (ps2xRamOff9711(chain[k] + 0x10u)), sizeof M);
                        M[3] = M[7] = M[11] = 0.0f;
                        M[15] = 1.0f;
                        float R[16];
                        for (int r = 0; r < 4; ++r)
                            for (int c = 0; c < 4; ++c)
                                R[r * 4 + c] = M[r * 4 + 0] * L[0 * 4 + c] + M[r * 4 + 1] * L[1 * 4 + c] + M[r * 4 + 2] * L[2 * 4 + c] +
                                               M[r * 4 + 3] * L[3 * 4 + c];
                        std::memcpy(L, R, sizeof L);
                    }
                    std::memcpy(dst.torchSynced[i], L, sizeof L);
                    const uint32_t rootFrame = rd32(rdram, tf + 0xA0u);
                    dst.torchRootFlags[i] = rootFrame != 0u ? rdram[ps2xRamOff9711(rootFrame + 3u)] : 0u;
                    if (i == 0 && nChain > 0)
                    {
                        g_torchSyncReads.fetch_add(1u, std::memory_order_relaxed);
                        if ((dst.torchRootFlags[0] & 5u) != 0u)
                            g_torchSyncDirty.fetch_add(1u, std::memory_order_relaxed);
                        const float *m0 = dst.torchLtm[0];
                        const float dx = L[12] - m0[12], dy = L[13] - m0[13], dz = L[14] - m0[14];
                        const float d = std::sqrt(dx * dx + dy * dy + dz * dz);
                        if (std::isfinite(d))
                        {
                            const unsigned mm = static_cast<unsigned>(std::min(d * 1000.0f, 4.0e9f));
                            unsigned prev = g_torchSyncMaxMm.load(std::memory_order_relaxed);
                            while (mm > prev && !g_torchSyncMaxMm.compare_exchange_weak(prev, mm, std::memory_order_relaxed))
                            {
                            }
                        }
                    }
                }
                const float *m = dst.torchLtm[i];
                const float len = std::sqrt(m[8] * m[8] + m[9] * m[9] + m[10] * m[10]);
                dst.torchValid[i] = len > 0.5f && len < 1.5f && std::isfinite(m[12] + m[13] + m[14]) &&
                                    !(m[12] == 0.0f && m[13] == 0.0f && m[14] == 0.0f);
            }
        }
    }
    r.boneAt = static_cast<uint32_t>(dst.bones.size());
    dst.bones.insert(dst.bones.end(), bones.begin(), bones.end());
    if (!uv.empty() && dst.uv.size() + uv.size() <= (1u << 18)) // sho patch 0172
    {
        r.uvAt = static_cast<uint32_t>(dst.uv.size());
        dst.uv.insert(dst.uv.end(), uv.begin(), uv.end());
    }
    else
        r.uvMats = 0u;
    if (!live.empty() && dst.live.size() + live.size() <= (1u << 20)) // sho patch 0234
    {
        r.liveAt = static_cast<uint32_t>(dst.live.size());
        r.liveVerts = r.numVerts;
        dst.live.insert(dst.live.end(), live.begin(), live.end());
    }
    if (r.numMorph != 0u) // port 9620
    {
        r.morphAt = static_cast<uint32_t>(dst.morph.size());
        dst.morph.insert(dst.morph.end(), morph9620, morph9620 + r.numMorph);
    }
    if (r.numMatColors != 0u)
    {
        r.matColorAt = static_cast<uint32_t>(dst.matColors.size());
        dst.matColors.insert(dst.matColors.end(), matColor9620, matColor9620 + r.numMatColors);
    }
    dst.recs.push_back(r);
}

void ps2xUi2DNoteScreenCamera7001(); // port 7001 (ps2x_ui2d_calls.cpp)
// sho patch 0252: RwCameraClear (0x225070: camera, colour, flags) -- the item viewer clears right before its update
void ps2xLibrwNoteCameraClear(const uint8_t *rdram, uint32_t camera, uint32_t flags)
{
    if (!isScreenCamera(rdram, camera))
        return;
    g_screenClearCam = camera;
    g_screenClearFlags = flags & 7u;
    if ((flags & 1u) == 0u) // port 7001: the pickup screen's model (the examine view's clear wipes the picture: not it)
        ps2xUi2DNoteScreenCamera7001();
}

// port 4439: SetupTextureDraw_1E45A8(raster) is called (EE thread): the game copies the screen into that raster. A
// picture view's raster (the 0x33E950 list): its camera's update, just ended, is what librw draws into the picture; any
// other raster: librw's last world picture
void ps2xLibrwNoteTextureDraw4439(const uint8_t *rdram, uint32_t raster)
{
    if (off4439() || raster == 0u || (ps2xRamOff9711(raster)) + 0x40u > g_ps2xRamBytes9711)
        return;
    refresh4439(rdram);
    uint32_t tbp0 = 0u, psm = 0u;
    // (not placed in GS memory yet: 0x1E45A8 binds it first; refresh4439 reads it again later. Block 0 is the screen's)
    if (!rasterTex0_4439(rdram, raster, tbp0, psm))
        tbp0 = psm = 0u;
    const uint32_t w = rd32(rdram, raster + 0xCu), h = rd32(rdram, raster + 0x10u); // RwRaster: width +0xC, height +0x10
    if (w == 0u || h == 0u || w > 1024u || h > 1024u)
        return;
    uint32_t camera = 0u, view = 0u;
    int n = 0;
    for (uint32_t v = rd32(rdram, kPictureViews4439); v != 0u && n < 64 && (ps2xRamOff9711(v)) + 0x90u <= g_ps2xRamBytes9711; v = rd32(rdram, v + 4u), ++n)
        if (rd32(rdram, v + 0xCu) == raster)
        {
            view = v;
            camera = rd32(rdram, v + 0x74u);
            break;
        }
    Pic4439 p;
    p.raster = raster;
    p.camera = camera;
    p.tbp0 = tbp0;
    p.psm = psm;
    p.w = w;
    p.h = h;
    p.fromScreen = camera == 0u;
    p.ns = nowNs();
    if (camera != 0u)
    {
        std::lock_guard<std::mutex> lock(g_drawMutex);
        // the update that just ended: still in g_screenCur, or moved to g_screenLast by the preview meanwhile (the same
        // begin); its camera's earlier update only if neither is this camera's
        const ScreenPass *src = nullptr;
        if (g_screenCur.camera == camera && !g_screenCur.frame.recs.empty())
            src = &g_screenCur;
        else if (g_screenCur.camera == camera && g_screenLast.camera == camera && g_screenLast.beginNs == g_screenCur.beginNs &&
                 !g_screenLast.frame.recs.empty())
            src = &g_screenLast;
        else if (g_screenCur.camera != camera)
        {
            auto it = g_screenByCam4439.find(camera);
            if (it != g_screenByCam4439.end())
                src = &it->second;
        }
        if (src)
            p.pass = *src;
        p.pass.camera = camera; // (none: the camera drew nothing, the picture is its black clear)
    }
    { // RpClumpRender is called twice (UpdateLights_1F0E88): each atomic once
        std::vector<DrawRec> recs;
        for (const DrawRec &r : p.pass.frame.recs)
            if (std::none_of(recs.begin(), recs.end(), [&](const DrawRec &o) { return o.atomic == r.atomic; }))
                recs.push_back(r);
        p.pass.frame.recs.swap(recs);
    }
    const size_t models = p.pass.frame.recs.size();
    {
        std::lock_guard<std::mutex> lock(g_pic4439Mutex);
        auto it = std::find_if(g_pics4439.begin(), g_pics4439.end(), [&](const Pic4439 &o) { return (tbp0 != 0u && o.tbp0 == tbp0) || o.raster == raster; });
        if (it != g_pics4439.end())
        {
            p.askedNs = it->askedNs;
            g_pics4439.erase(it);
        }
        if (g_pics4439.size() >= 16u)
            g_pics4439.erase(std::min_element(g_pics4439.begin(), g_pics4439.end(), [](const Pic4439 &a, const Pic4439 &b) { return a.ns < b.ns; }));
        p.serial = ++g_pic4439Serial;
        g_pics4439.push_back(std::move(p));
    }
    static std::unordered_set<uint64_t> s_said;
    const uint64_t key = (static_cast<uint64_t>(tbp0) << 32) | camera;
    if (s_said.size() < 64u && s_said.insert(key).second)
    {
        if (camera != 0u)
            std::cerr << "[librw] port 4439: inventory picture for block 0x" << std::hex << tbp0 << " (raster 0x" << raster << ", "
                      << std::dec << w << "x" << h << ", psm 0x" << std::hex << psm << ") from camera 0x" << camera << " (view 0x" << view
                      << std::dec << ", " << models << " models): librw draws that camera's update into it (the game copies the screen "
                      << "into it, 0x1E45A8)" << std::endl;
        else
            std::cerr << "[librw] port 4439: inventory picture for block 0x" << std::hex << tbp0 << " (raster 0x" << raster << ", "
                      << std::dec << w << "x" << h << ", psm 0x" << std::hex << psm << std::dec
                      << ") from librw's last world picture (the game copies the screen into it, 0x1E45A8; no picture view of its own)"
                      << std::endl;
    }
}

// port 4439: the menu's sprite-quad draw (CallHook730FF8_4 0x1B3FE0, every frame of the inventory): the kept pictures'
// GS blocks read again (EE thread; at most every 2 ms)
void ps2xLibrwRefresh4439(const uint8_t *rdram) { refresh4439(rdram); }

// port 4439: ps2x_ui2d.cpp, before it leaves out a draw textured from a picture the GS drew: is there a librw picture of
// that GS block (TEX0's TBP0 and PSM)? picW / picH: the raster's size (the picture covers that much of the GS texture,
// from its top left). no3D: the draw's frame has no 3D (a screen copy's picture is only used then: in play, librw's
// own screen effects stand for the game's copies). The STATUS raster without a copy seen gets librw's last world
// picture too, taken again when the menu is opened again (its draws not asked for a second)
bool ps2xLibrwOffscreenPicture4439(uint32_t tbp0, uint32_t psm, uint32_t tw, uint32_t th, bool no3D, uint32_t &picW, uint32_t &picH)
{
    picW = picH = 0u;
    if (off4439() || tw == 0u || th == 0u)
        return false;
    std::lock_guard<std::mutex> lock(g_pic4439Mutex);
    const int64_t now = nowNs();
    auto it = std::find_if(g_pics4439.begin(), g_pics4439.end(), [&](const Pic4439 &o) { return o.tbp0 != 0u && o.tbp0 == tbp0 && o.psm == psm; });
    if (it == g_pics4439.end() && no3D && g_status4439Raster != 0u && tbp0 != 0u && g_status4439Tbp == tbp0 && g_status4439Psm == psm)
    {
        Pic4439 p;
        p.raster = g_status4439Raster;
        p.tbp0 = tbp0;
        p.psm = psm;
        p.w = 128u;
        p.h = 64u;
        p.fromScreen = true;
        p.statusFallback = true;
        p.ns = now;
        p.serial = ++g_pic4439Serial;
        if (g_pics4439.size() >= 16u)
            g_pics4439.erase(g_pics4439.begin());
        g_pics4439.push_back(p);
        it = g_pics4439.end() - 1;
        static int s_said = 0;
        if (s_said++ < 8)
            std::cerr << "[librw] port 4439: inventory picture for block 0x" << std::hex << tbp0 << " (the STATUS raster 0x" << p.raster
                      << ", 128x64, psm 0x" << psm << std::dec << ") from librw's last world picture (no copy into it seen)" << std::endl;
    }
    // port 4850: 11-27 4:10 PM CT (GS off): "the camera capture exists in the inventory but it blinks out of
    // existence". STATUS's picture (librw's world picture as the game copied the screen into the STATUS raster) was only
    // given in frames without 3D, and the inventory's item viewer draws its 3D in some frames: STATUS was left out there
    // (block 0x3dc0, x244 in 5 s). The no-3D rule is for the game's screen copies in play (librw's own effects stand for
    // them); the STATUS raster (the menu's, ui +0x210) is never one of those, so its picture is now given either way.
    // PS2X_4850_OFF=1: as before
    static const bool kOff4850 = [] { const char *e = std::getenv("PS2X_4850_OFF"); return e && *e == '1'; }();
    const bool status4850 = !kOff4850 && it != g_pics4439.end() && g_status4439Raster != 0u && it->raster == g_status4439Raster;
    if (it == g_pics4439.end() || (it->fromScreen && !no3D && !status4850))
        return false;
    if (it->statusFallback && it->askedNs != 0 && now - it->askedNs > 1'000'000'000ll)
        it->serial = ++g_pic4439Serial; // (the menu opened again: the world as it is now)
    it->askedNs = now;
    picW = it->w;
    picH = it->h;
    return true;
}

// ---- sho patch 0144: immediate mode, as the game draws it
bool mainCameraDrawing(const uint8_t *rdram)
{
    const uint32_t camera = rd32(rdram, kRwEngineInstance);
    return camera != 0u && (ps2xRamOff9711(camera)) == (ps2xRamOff9711(rd32(rdram, kMainCameraPtr)));
}

// RwRenderStateSet: the device's (RwEngineInstance +0x20, called through it): a0 = the state, a1 = the value
uint32_t ps2xLibrwRenderStateSetPc(const uint8_t *rdram) { return rd32(rdram, kRwEngineInstance + 0x20u); }
void ps2xLibrwNoteRenderState(const uint8_t *rdram, uint32_t state, uint32_t value)
{
    sampleSkyGsAlpha(rdram); // sho patch 0190: what the last set left in the GS
    if (state < 32u)
    {
        g_rs[state] = value;
        g_rsSet |= 1u << state; // sho patch 0170
    }
}

// sho patch 0149: 0x2312A8(register, value): the game sets a GS register for what's drawn next (a0 = 2: ALPHA_1; the
// ground shadows set 0x42 to subtract, then 0x44 back)
void ps2xLibrwNoteGsRegister(uint32_t reg, uint32_t value)
{
    if (reg == 2u)
    {
        g_gsAlpha = value & 0xFFu;
        g_gsFix = value >> 24; // (sho patch 0190: its top byte goes to FIX, 0x2313E8)
    }
}

// sho patch 0237: 0x25EA78(world, flags): the zone render draws a level (RpWorld render through 0x25E758, and with
// flag 8 the atomics sorted into the render groups). The render states the game set just before it apply to the whole
// level: the torch rooms (0x178FF0) and the outdoor modes (0x1792E8) set ALPHATESTREF (0x1E) 0x80 for it, the plain
// rooms (0x1794D0) set nothing. Kept per world, for the preview's cut of the level's textures
void ps2xLibrwNoteWorldRender(const uint8_t *rdram, uint32_t world, uint32_t flags, uint32_t sourcePc)
{
    Ps2xCpuScope9980 cpu9980(PS2X_9980_G_RECORD); // port 9980: the game thread making its draw list
    (void)flags;
    (void)sourcePc;
    wait6908(world); // port 6908: the level converted before the game draws it
    if (world == 0u || !mainCameraDrawing(rdram))
        return;
    noteWorldShown7606(); // port 7606: the pre-convert waits while a level is shown
    std::lock_guard<std::mutex> lock(g_drawMutex);
    if (g_levelAlphaRef.size() > 64u)
        g_levelAlphaRef.clear();
    LevelAlphaRef &e = g_levelAlphaRef[world];
    e.ref = (g_rsSet & (1u << 30)) != 0u ? g_rs[30] : 0xFFFFFFFFu;
    e.ns = nowNs();
    // sho patch 0258: the fog the level is drawn with is the one set now. 0170/0192 took the level's fog colour from
    // the last model drawn with the fog on, but the game draws its alpha pass (the fire, the smoke, the candles) with
    // FOGCOLOR 0 (0x179558, renderer mode 4), so in the burning house the rooms were fogged to black while the boards,
    // the stair and Alessa (fogged with their own colour, 0234) faded to the fog's grey: they stood out bright
    // against a black-fogged house (the 11-09 list, burning house items 1-3; F9 capture 04: fire models
    // fog=on/000000, the rest 383e44; the PS2's world pass is drawn with FOGCOL 0x443E38)
    e.fogOn = (g_rsSet & (1u << 14)) == 0u ? 2u : (g_rs[14] != 0u ? 1u : 0u);
    e.fogColourSet = (g_rsSet & (1u << 15)) != 0u;
    e.fogColour = g_rs[15];
}

bool ps2xLibrwPreviewLevelFog(uint32_t world, uint8_t &on, uint32_t &colour, bool &colourSet) // sho patch 0258
{
    std::lock_guard<std::mutex> lock(g_drawMutex);
    auto it = g_levelAlphaRef.find(world);
    if (it == g_levelAlphaRef.end() || nowNs() - it->second.ns > 1'000'000'000ll)
        return false;
    on = it->second.fogOn;
    colour = it->second.fogColour;
    colourSet = it->second.fogColourSet;
    return true;
}

// RwIm3DTransform(vertices, count, matrix or 0, flags): the vertices are kept for the primitive(s) drawn with them
void ps2xLibrwNoteIm3DTransform(const uint8_t *rdram, uint32_t verts, uint32_t count, uint32_t ltm, uint32_t sourcePc)
{
    Ps2xCpuScope9980 cpu9980(PS2X_9980_G_RECORD); // port 9980: the game thread making its draw list
    g_im3d.active = false;
    if (!mainCameraDrawing(rdram) || verts == 0u || count == 0u || count > 65536u ||
        (ps2xRamOff9711(verts)) + count * 36u > g_ps2xRamBytes9711)
        return;
    // sho patch 0220: the torch's cone mask (0x1451B0, two RwIm3D draws from 0x1452F8 / 0x145370): the game draws it
    // with FBMSK 0x00FFFFFF (0x247F70), into the frame's alpha only, to mark where the TorchLight texture may land
    // (0x143430). Nothing of it is ever seen; librw drew it as a white cone at vertex alpha 127 (the indoor torch
    // came out as a flat, nearly opaque white beam)
    if (sourcePc >= 0x1451B0u && sourcePc < 0x145410u)
        return;
    g_im3d.active = true;
    g_im3d.caller = sourcePc;
    g_im3d.verts.assign(rdram + (ps2xRamOff9711(verts)), rdram + (ps2xRamOff9711(verts)) + count * 36u);
    g_im3d.hasMatrix = ltm != 0u && (ps2xRamOff9711(ltm)) + 64u <= g_ps2xRamBytes9711;
    if (g_im3d.hasMatrix)
        std::memcpy(g_im3d.m, rdram + (ps2xRamOff9711(ltm)), 64u);
}

// a shadow: a blend that darkens (src ZERO with a colour dest), or mostly black see-through; sho patch 0149: or the
// GS's alpha register set to take colour away ((0 - Cs) * As + Cd: A = 2, B = 0)
bool gsAlphaSubtracts(uint32_t a) { return (a & 3u) == 2u && ((a >> 2) & 3u) == 0u && ((a >> 6) & 3u) == 1u; }
bool im3dIsShadow(int src, int dst, bool vertexAlpha, bool mostlyDark, uint32_t gsAlpha)
{
    const bool multiply = src == 1 && (dst == 3 || dst == 4 || dst == 6);
    return multiply || gsAlphaSubtracts(gsAlpha) || (vertexAlpha && src == 5 && dst == 6 && mostlyDark);
}

// sho patch 0145: what the primitive about to be drawn is, for the game's own toggles: -1 not one the main camera
// draws (or lines / points), 1 an effect, 2 a shadow
int ps2xLibrwIm3DKind(const uint8_t *rdram, uint32_t type)
{
    if (!g_im3d.active || ((type < 3u || type > 5u) && type != 7u) || !mainCameraDrawing(rdram)) // (sho patch 0172: 7)
        return -1;
    const size_t n = g_im3d.verts.size() / 36u;
    size_t dark = 0;
    for (size_t i = 0; i < n; ++i)
    {
        const uint8_t *v = &g_im3d.verts[i * 36u];
        if (int(v[0xC]) + v[0xD] + v[0xE] < 3 * 48)
            ++dark;
    }
    return type != 7u && im3dIsShadow(static_cast<int>(g_rs[10]), static_cast<int>(g_rs[11]), g_rs[12] != 0u, dark * 4u >= n * 3u,
                                      g_gsAlpha) ? 2 : 1;
}

// sho patch 0145: an atomic about to be drawn: -1 not by the main camera, 1 a character (a skin hierarchy of 16 bones
// or more, as the preview tells them apart), 0 an item or a prop
int ps2xLibrwAtomicKind(const uint8_t *rdram, uint32_t atomic)
{
    if (atomic == 0u || (ps2xRamOff9711(atomic)) + 0x80u > g_ps2xRamBytes9711 || !mainCameraDrawing(rdram))
        return -1;
    const uint32_t skinOff = rd32(rdram, kSkinGlobals + 4u);
    const uint32_t hier = (skinOff > 0u && skinOff < 0x400u) ? rd32(rdram, atomic + skinOff) : 0u;
    if (hier == 0u || (ps2xRamOff9711(hier)) + 0x20u > g_ps2xRamBytes9711)
        return 0;
    const uint32_t n = rd32(rdram, hier + 4u);
    return (n >= 16u && n <= 256u) ? 1 : 0;
}

// RwIm3DRenderIndexedPrimitive(type, indices, count) / RwIm3DRenderPrimitive(type: indices 0): the triangles, with
// the render states set now. Types: 3 triangle list, 4 strip, 5 fan (lines and points are left out)
void ps2xLibrwNoteIm3DPrimitive(const uint8_t *rdram, uint32_t type, uint32_t indices, uint32_t count)
{
    Ps2xCpuScope9980 cpu9980(PS2X_9980_G_RECORD); // port 9980: the game thread making its draw list
    if (!g_im3d.active || ((type < 3u || type > 5u) && type != 7u)) // sho patch 0172: 7, PS2 sprites
        return;
    wait6908(g_rs[1]); // port 6908: its texture's dictionary converted before the game draws with it (fog, smoke)
    const uint32_t nv = static_cast<uint32_t>(g_im3d.verts.size() / 36u);
    std::vector<uint32_t> idx;
    if (indices != 0u)
    {
        if (count > 3u * 65536u || (ps2xRamOff9711(indices)) + count * 2u > g_ps2xRamBytes9711)
            return;
        idx.resize(count);
        for (uint32_t i = 0; i < count; ++i)
        {
            uint16_t v;
            std::memcpy(&v, rdram + (ps2xRamOff9711(indices + i * 2u)), 2);
            idx[i] = v;
        }
    }
    else
    {
        idx.resize(nv);
        for (uint32_t i = 0; i < nv; ++i)
            idx[i] = i;
    }
    std::vector<uint32_t> tri;
    if (type == 7u) // sho patch 0172: two vertices a sprite (filled in below)
        tri = idx;
    else if (type == 3u)
        tri.assign(idx.begin(), idx.begin() + idx.size() / 3u * 3u);
    else
        for (size_t i = 2; i < idx.size(); ++i)
        {
            if (type == 4u)
            {
                tri.push_back(idx[i - 2]);
                tri.push_back(idx[(i & 1u) ? i : i - 1]);
                tri.push_back(idx[(i & 1u) ? i - 1 : i]);
            }
            else
            {
                tri.push_back(idx[0]);
                tri.push_back(idx[i - 1]);
                tri.push_back(idx[i]);
            }
        }
    Ps2xLibrwPreviewIm3D d;
    d.caller = g_im3d.caller;
    d.srcBlend = static_cast<int>(g_rs[10]);
    d.dstBlend = static_cast<int>(g_rs[11]);
    d.vertexAlpha = g_rs[12] != 0u;
    d.zWrite = g_rs[8] != 0u;
    d.zTest = g_rs[6] != 0u;
    d.alphaPass4419 = g_ps2xAlphaPass4418.load(std::memory_order_relaxed) > 0; // port 4419
    d.drawSeq4423 = ++g_drawSeq4423; // port 4423
    d.fogOn = (g_rsSet & (1u << 14)) == 0u ? 2u : (g_rs[14] != 0u ? 1u : 0u); // port 4412
    d.fogColourSet = (g_rsSet & (1u << 15)) != 0u;
    d.fogColour = g_rs[15];
    const uint32_t raster = g_rs[1];
    {
        std::lock_guard<std::mutex> lock(g_rasterMutex);
        auto it = g_rasterNames.find(raster);
        if (it != g_rasterNames.end())
            d.texture = it->second;
    }
    sampleSkyGsAlpha(rdram); // sho patch 0190
    d.gsAlpha = g_gsAlpha; // sho patch 0149
    d.gsFix = g_gsFix;
    d.raster = raster;
    if (raster != 0u) // sho patch 0219: the raster's size (a camera's raster: 64x64 with PSP SHADOWS)
    {
        d.rasterW = static_cast<int>(rd32(rdram, raster + 0xCu));
        d.rasterH = static_cast<int>(rd32(rdram, raster + 0x10u));
    }
    // sho patch 0149: a raster a camera draws into (RwCamera +0x60): that camera's last update, and where it is now
    // (RwCamera: its frame +4, projection +0x14, the view window +0x68; the frame's LTM +0x50)
    size_t mainToo = 0;
    // sho patch 0226: first the raster's own record (any camera, a texture name or none: a camera drew into it lately)
    if (raster != 0u)
    {
        auto rp = g_rasterPass.find(raster);
        // port 4883: THE PAUSE SCREEN'S DARK SQUARE BY TRAVIS (11-27 11:15 PM CT, F9 13 / 14 of 11:13 PM: "keeping
        // the pause screen on causes an odd shadow around travis ... sometimes a blob sometimes a square"). A ground
        // shadow's picture counted as the camera's only for 1 s of PC time after its camera last drew into it; the game
        // redraws a shadow picture only when its character moves (4421) and not at all while paused, so after a
        // second the quads were drawn with whatever level texture once had the raster's address (F9: im3d 1 0x1665ec
        // 'truck_03' / 'ps_2_litter_bin', a square) or the round blob. A raster that is still a camera texture
        // (RwRaster +0x20 type 5) keeps its camera's record however long ago it was drawn, as the PS2's raster keeps
        // its picture. PS2X_4883_OFF=1: as before
        static const bool k4883 = [] { const char *e = std::getenv("PS2X_4883_OFF"); return !(e && *e == '1'); }();
        const bool stillCamTex4883 = k4883 && (ps2xRamOff9711(raster)) + 0x24u <= g_ps2xRamBytes9711 && (rdram[(ps2xRamOff9711(raster)) + 0x20u] & 7u) == 5u;
        if (rp != g_rasterPass.end() && !rp->second.atomics.empty() && (stillCamTex4883 || nowNs() - rp->second.ns < 1'000'000'000ll))
        {
            const RasterPass &r = rp->second;
            d.texture.clear();
            d.fromCamera = true;
            d.camera = r.camera;
            d.cameraAtomics = r.atomics;
            std::memcpy(d.cameraLtm, r.ltm, sizeof d.cameraLtm);
            d.cameraWindow[0] = r.window[0];
            d.cameraWindow[1] = r.window[1];
            d.cameraParallel = r.parallel;
            std::lock_guard<std::mutex> lock(g_drawMutex);
            for (uint32_t a : d.cameraAtomics)
                for (const DrawFrame *f : {&g_drawCur, &g_drawLast})
                    if (std::any_of(f->recs.begin(), f->recs.end(), [a](const DrawRec &r2) { return r2.atomic == a && !r2.offscreen; }))
                    {
                        ++mainToo;
                        break;
                    }
        }
    }
    if (!d.fromCamera && d.texture.empty() && raster != 0u)
        for (const auto &cp : g_cameraPass)
        {
            const uint32_t cam = cp.first;
            if (rd32(rdram, cam + 0x60u) != raster)
                continue;
            const uint32_t frame = rd32(rdram, cam + 4u);
            if (frame == 0u || (ps2xRamOff9711(frame)) + 0x90u > g_ps2xRamBytes9711)
                break;
            d.fromCamera = true;
            d.camera = cam;
            d.cameraAtomics = cp.second;
            for (int k = 0; k < 16; ++k)
                d.cameraLtm[k] = rdF(rdram, frame + 0x50u + 4u * k);
            d.cameraWindow[0] = rdF(rdram, cam + 0x68u);
            d.cameraWindow[1] = rdF(rdram, cam + 0x6Cu);
            d.cameraParallel = rd32(rdram, cam + 0x14u) == 2u;
            std::lock_guard<std::mutex> lock(g_drawMutex);
            for (uint32_t a : d.cameraAtomics)
                for (const DrawFrame *f : {&g_drawCur, &g_drawLast})
                    if (std::any_of(f->recs.begin(), f->recs.end(), [a](const DrawRec &r) { return r.atomic == a && !r.offscreen; }))
                    {
                        ++mainToo;
                        break;
                    }
            break;
        }
    const float *m = g_im3d.m;
    unsigned dark = 0;
    // sho patch 0172: a sprite: the GS draws the screen rectangle between its two vertices' places (CFogConfig puts
    // them at centre -/+ (the camera's right + up) x size); the same rectangle as a quad in the world, facing the main
    // camera (its frame's right +0x50 and up +0x60): the corners centre +/- a right +/- b up, a and b the half
    // diagonal's share of each, the texture from the first vertex's u v to the second's, the second's colour
    float camR[3] = {1.0f, 0.0f, 0.0f}, camU[3] = {0.0f, 1.0f, 0.0f};
    float camA[3] = {0.0f, 0.0f, 1.0f}, camP[3] = {0.0f, 0.0f, 0.0f}; // sho patch 0248
    float spriteW = 0.0f, spriteH = 0.0f, spriteVw = 0.0f, spriteVh = 0.0f; // sho patch 0260
    float spriteNear = 0.0f, spriteFar = 0.0f; // port 5521: the main camera's near / far (RwCamera +0x80 / +0x84)
    // sho patch 0248: PS2X_LIBRW_SPRITES_OLD=1: 0172's quads (centre +/- the half diagonal along the camera's right / up)
    static const bool kSpritesOld = []
    {
        const char *e = std::getenv("PS2X_LIBRW_SPRITES_OLD");
        return e && *e == '1';
    }();
    if (type == 7u)
    {
        const uint32_t cam = rd32(rdram, kMainCameraPtr), frame = cam ? rd32(rdram, cam + 4u) : 0u;
        if (frame == 0u || (ps2xRamOff9711(frame)) + 0x90u > g_ps2xRamBytes9711)
            return;
        for (int k = 0; k < 3; ++k)
        {
            camR[k] = rdF(rdram, frame + 0x50u + 4u * k);
            camU[k] = rdF(rdram, frame + 0x60u + 4u * k);
            camA[k] = rdF(rdram, frame + 0x70u + 4u * k);
            camP[k] = rdF(rdram, frame + 0x80u + 4u * k);
        }
        d.sprites = true;
        { // sho patch 0260: the view window and raster the GS's screen places come from
            spriteVw = rdF(rdram, cam + 0x68u);
            spriteVh = rdF(rdram, cam + 0x6Cu);
            const uint32_t ras = rd32(rdram, cam + 0x60u);
            const uint32_t rw = ras ? rd32(rdram, ras + 0x0Cu) : 0u, rh = ras ? rd32(rdram, ras + 0x10u) : 0u;
            if (rw > 0u && rw <= 2048u && rh > 0u && rh <= 2048u && std::isfinite(spriteVw) && std::isfinite(spriteVh))
            {
                spriteW = static_cast<float>(rw);
                spriteNear = rdF(rdram, cam + 0x80u); // port 5521
                spriteFar = rdF(rdram, cam + 0x84u);
                spriteH = static_cast<float>(rh);
            }
        }
        // (sho patch 0248: CFogConfig 0x15FA68 takes the right and up for its sprites from the current camera frame's
        // own matrix (+0x10 / +0x20), not its world one (+0x50 / +0x60); logged once when the two differ, as they would
        // for a camera hung on another frame)
        {
            static float s_lastDot = 2.0f;
            float dot = 0.0f;
            for (int k = 0; k < 3; ++k)
                dot += rdF(rdram, frame + 0x10u + 4u * k) * camR[k];
            if (std::isfinite(dot) && std::fabs(dot - s_lastDot) > 0.02f && dot < 0.999f)
            {
                s_lastDot = dot;
                std::cerr << "[librw] fog sprites (sho 0248): the camera frame's own right is " << std::acos(std::clamp(dot, -1.0f, 1.0f)) * 57.29578f
                          << " degrees off its world right (sprites from 0x" << std::hex << d.caller << std::dec << ")" << std::endl;
            }
        }
    }
    for (size_t si = 0; type == 7u && si + 1u < tri.size(); si += 2u)
    {
        if (tri[si] >= nv || tri[si + 1u] >= nv)
            return;
        const uint8_t *v0 = &g_im3d.verts[tri[si] * 36u], *v1 = &g_im3d.verts[tri[si + 1u] * 36u];
        float p[2][3], uv0[2], uv1[2];
        std::memcpy(p[0], v0, 12);
        std::memcpy(p[1], v1, 12);
        std::memcpy(uv0, v0 + 0x1C, 8);
        std::memcpy(uv1, v1 + 0x1C, 8);
        if (g_im3d.hasMatrix)
            for (auto &q : p)
            {
                const float x = q[0], y = q[1], z = q[2];
                for (int k = 0; k < 3; ++k)
                    q[k] = x * m[k] + y * m[4 + k] + z * m[8 + k] + m[12 + k];
            }
        float c[3], h[3];
        for (int k = 0; k < 3; ++k)
        {
            c[k] = 0.5f * (p[0][k] + p[1][k]);
            h[k] = 0.5f * (p[1][k] - p[0][k]);
        }
        const float a = h[0] * camR[0] + h[1] * camR[1] + h[2] * camR[2];
        const float b = h[0] * camU[0] + h[1] * camU[1] + h[2] * camU[2];
        // sho patch 0248: the GS's own rectangle. The GS draws a sprite as the screen rectangle between its two
        // vertices as the camera projects them, at the second one's depth; 0172 rebuilt it as a square of the half
        // diagonal's right / up shares around the middle, which is the same only when the half diagonal lies in the
        // view plane. Now each corner is put where the GS has it: the two vertices' screen places (camera x / z, y / z),
        // at the second vertex's depth, back into the world along the camera's right, up and at. A sprite with a
        // vertex behind the camera is left out (RenderWare clips it). Town fog after the bench (the 11-08 list,
        // item 7: burst 05 of 11-08 12:3x, GS 130 against librw 65-85 over the upper two thirds)
        float x0 = 0.0f, y0 = 0.0f, x1 = 0.0f, y1 = 0.0f, z1 = 0.0f;
        bool exact = !kSpritesOld;
        if (exact)
        {
            float q0[3], q1[3];
            for (int k = 0; k < 3; ++k)
            {
                q0[k] = p[0][k] - camP[k];
                q1[k] = p[1][k] - camP[k];
            }
            const float z0 = q0[0] * camA[0] + q0[1] * camA[1] + q0[2] * camA[2];
            z1 = q1[0] * camA[0] + q1[1] * camA[1] + q1[2] * camA[2];
            if (!(z0 > 1e-3f) || !(z1 > 1e-3f))
                continue;
            x0 = (q0[0] * camR[0] + q0[1] * camR[1] + q0[2] * camR[2]) / z0;
            y0 = (q0[0] * camU[0] + q0[1] * camU[1] + q0[2] * camU[2]) / z0;
            x1 = (q1[0] * camR[0] + q1[1] * camR[1] + q1[2] * camR[2]) / z1;
            y1 = (q1[0] * camU[0] + q1[1] * camU[1] + q1[2] * camU[2]) / z1;
            exact = std::isfinite(x0) && std::isfinite(y0) && std::isfinite(x1) && std::isfinite(y1) && std::isfinite(z1);
            // port 5521: THE FOG SPRITES RENDERWARE'S VU1 CODE DROPS, DROPPED HERE BEFORE ANY WRAP (11-30 12:26 AM CT:
            // "the fog is like a white streak going left to right across the screen"). RenderWare's PS2 sprite program
            // (the 2-vertex one in the game's microcode, ram 0x5D0F4C: CLIPw of x / 2047.94, y / 2047.94 and
            // z' = a + b w (the near / far test) against w, then FCAND 0xFFF over this vertex and the last) sets ADC on a sprite's second vertex
            // when EITHER vertex is more than 2047.94 GS pixels from the screen's middle across or up, nearer than the
            // camera's near plane or past its far plane (VU1 data 1021 / 1022 in the F9 captures: 2047.94, 1/2047.94,
            // -0.404, far; 2047.94, 1/2047.94, 1.0202, near), and the GS draws nothing for it. 0260 below wraps each
            // corner's screen place as the GS's 16-bit coordinates wrap, and 4884 tested the sprite only after that,
            // so a big sprite near the camera came out wrapped back onto the screen and was kept: a band right across
            // it, coming and going as the fog drifts at the camera. Now each sprite is tested here on its own two
            // vertices, unwrapped, as the VU1 tests them (so a kept sprite never wraps). PS2X_5521_OFF=1: as before
            if (exact && ps2xFogClip5521On() && spriteW > 0.0f && spriteH > 0.0f && spriteVw > 1e-4f && spriteVh > 1e-4f)
            {
                constexpr float kGuard = 2047.9375f; // (the program's guard band, in GS pixels)
                const float hx = 0.5f * spriteW / spriteVw, hy = 0.5f * spriteH / spriteVh;
                auto out = [&](float x, float y, float z)
                {
                    if (spriteNear > 0.0f && z < spriteNear)
                        return true;
                    if (spriteFar > spriteNear && z > spriteFar)
                        return true;
                    return std::fabs(x * hx) > kGuard || std::fabs(y * hy) > kGuard;
                };
                if (out(x0, y0, z0) || out(x1, y1, z1))
                {
                    const uint64_t nd = ++g_sprites5521Dropped;
                    if ((nd & (nd - 1u)) == 0u && nd >= 16u) // (16, 32, 64 ... : rarely)
                        std::fprintf(ps2xDiagLog(), "[fog] port 5521: %llu fog / smoke sprites left out as RenderWare's VU1 leaves them out, %llu kept "
                                             "(camera near %.3f far %.3f, screen %gx%g)\n",
                                     static_cast<unsigned long long>(nd), static_cast<unsigned long long>(g_sprites5521Kept.load()),
                                     spriteNear, spriteFar, spriteW, spriteH);
                    continue;
                }
                ++g_sprites5521Kept;
            }
            // sho patch 0260: the 11-09 list, streets 4: the bench wake-up's first-person part lost the upper fog
            // layer (capture 08: GS 111-130 over the top third, librw 50, its fog adding nothing above the horizon).
            // The fog sprites close to the camera (0.2-3.5 m) project far off the screen, and the GS's vertex places
            // are 16 bits of 1/16 pixel: they wrap every 4096 pixels (capture 08: x from -1792 to 2303, y from -1824
            // to 2271, e.g. -1550..2253 for one sprite), so the GS draws those sprites as rectangles across the whole
            // screen -- about 50 of the 713, 13-24 layers over every pixel of the top. librw drew them where they
            // really project, off the screen. Now each vertex's screen place wraps as the GS's does (the main
            // camera's view window and raster: screen x = w/2 (1 - x / vw), y = h/2 (1 - y / vh), the GS's offset
            // 2048 - w/2). PS2X_LIBRW_SPRITES_WRAP=0: as 0248
            static const bool kWrap = []
            {
                const char *e = std::getenv("PS2X_LIBRW_SPRITES_WRAP");
                return !(e && *e == '0');
            }();
            if (exact && kWrap && spriteW > 0.0f && spriteVw > 1e-4f && spriteVh > 1e-4f)
            {
                auto wrap = [](float &v, float view, float half)
                {
                    const float px = half * (1.0f - v / view);    // the PS2 screen pixel
                    const double gs = (2048.0 - half) + px;       // the GS's place
                    const double raw = std::floor(gs * 16.0 + 0.5); // (FTOI4)
                    if (!(std::fabs(raw) < 2.0e9))
                        return;
                    const int64_t r16 = static_cast<int64_t>(raw) & 0xFFFF;
                    const float back = static_cast<float>(static_cast<double>(r16) / 16.0 - (2048.0 - half));
                    if (std::fabs(back - px) > 1.0f)
                    {
                        v = view * (1.0f - back / half);
                        ++g_spritesWrapped;
                    }
                };
                wrap(x0, spriteVw, 0.5f * spriteW);
                wrap(x1, spriteVw, 0.5f * spriteW);
                wrap(y0, spriteVh, 0.5f * spriteH);
                wrap(y1, spriteVh, 0.5f * spriteH);
                static uint32_t s_told = 0u;
                const uint32_t nw = g_spritesWrapped.load();
                if (nw > 0u && (s_told == 0u || nw >= s_told * 16u) && s_told < 0x10000000u)
                {
                    s_told = nw;
                    std::cerr << "[librw] fog sprites (sho 0260): " << nw << " corners wrapped as the GS wraps them (screen "
                              << spriteW << "x" << spriteH << ", view window " << spriteVw << " " << spriteVh << ")" << std::endl;
                }
            }
        }
        // corners (-a,-b) (+a,-b) (+a,+b) (-a,+b): the texture (u0,v0) (u1,v0) (u1,v1) (u0,v1)
        const float sa[4] = {-1.0f, 1.0f, 1.0f, -1.0f}, sb[4] = {-1.0f, -1.0f, 1.0f, 1.0f};
        static const int order[6] = {0, 1, 2, 0, 2, 3};
        for (int o : order)
        {
            for (int k = 0; k < 3; ++k)
            {
                float q;
                if (exact) // sho patch 0248
                {
                    const float sx = sa[o] < 0.0f ? x0 : x1, sy = sb[o] < 0.0f ? y0 : y1;
                    q = camP[k] + (sx * camR[k] + sy * camU[k] + camA[k]) * z1;
                }
                else
                    q = c[k] + sa[o] * a * camR[k] + sb[o] * b * camU[k];
                d.pos.push_back(std::isfinite(q) ? q : 0.0f);
            }
            d.uv.push_back(sa[o] < 0.0f ? uv0[0] : uv1[0]);
            d.uv.push_back(sb[o] < 0.0f ? uv0[1] : uv1[1]);
            d.rgba.insert(d.rgba.end(), v1 + 0xC, v1 + 0x10);
            if (int(v1[0xC]) + v1[0xD] + v1[0xE] < 3 * 48)
                ++dark;
        }
    }
    for (uint32_t vi : tri)
    {
        if (type == 7u)
            break;
        if (vi >= nv)
            return; // (a bad index: the draw is left out)
        const uint8_t *v = &g_im3d.verts[vi * 36u];
        float p[3], uv[2];
        std::memcpy(p, v, 12);
        std::memcpy(uv, v + 0x1C, 8);
        if (g_im3d.hasMatrix)
        {
            const float x = p[0], y = p[1], z = p[2];
            for (int k = 0; k < 3; ++k)
                p[k] = x * m[k] + y * m[4 + k] + z * m[8 + k] + m[12 + k];
        }
        for (int k = 0; k < 3; ++k)
            d.pos.push_back(std::isfinite(p[k]) ? p[k] : 0.0f);
        d.uv.push_back(uv[0]);
        d.uv.push_back(uv[1]);
        d.rgba.insert(d.rgba.end(), v + 0xC, v + 0x10);
        if (int(v[0xC]) + v[0xD] + v[0xE] < 3 * 48)
            ++dark;
    }
    if (d.pos.empty())
        return;
    // sho patch 0177: the heat haze: its u v are the screen place times (raster width / 256, height / 512), the main
    // camera's raster (0x1EEE4C..); back to 0..1 of the screen
    if (d.caller >= 0x1EEDF0u && d.caller < 0x1EF2D8u)
    {
        const uint32_t cam = rd32(rdram, kMainCameraPtr), ras = cam ? rd32(rdram, cam + 0x60u) : 0u;
        const uint32_t rw = ras ? rd32(rdram, ras + 0x0Cu) : 0u, rh = ras ? rd32(rdram, ras + 0x10u) : 0u;
        if (rw == 0u || rw > 2048u || rh == 0u || rh > 2048u)
            return;
        // port 4433: the game's u is the screen place x raster width / 1024, not / 256 (0x1EEE50: lui 0x3A80 = 1/1024,
        // checked in the generated code; the screen copy it reads, 0x23A890's, is the frame's size rounded up to the
        // next power of two, 1024 x 512). With / 256 the haze read the screen from a quarter of the way across, so
        // the picture bent through it came from the left side. v (/ 512, lui 0x3B00) was right. PS2X_4433_OFF=1: / 256
        static const bool kOld4433 = []
        {
            const char *e = std::getenv("PS2X_4433_OFF");
            return e && *e == '1';
        }();
        const float su = (kOld4433 ? 256.0f : 1024.0f) / static_cast<float>(rw), sv = 512.0f / static_cast<float>(rh);
        for (size_t i = 0; i + 1u < d.uv.size(); i += 2u)
        {
            d.uv[i] = std::clamp(d.uv[i] * su, 0.0f, 1.0f);
            d.uv[i + 1u] = std::clamp(d.uv[i + 1u] * sv, 0.0f, 1.0f);
        }
        d.heatHaze = true;
        d.fromCamera = false;
        d.texture.clear();
    }
    d.shadow = !d.sprites && !d.heatHaze && // (sho patch 0172: fog sprites are an effect, however dark; 0177: haze too)
               im3dIsShadow(d.srcBlend, d.dstBlend, d.vertexAlpha, dark * 4u >= d.pos.size() / 3u * 3u, d.gsAlpha);
    // the trace: each caller once (and every 500th draw after), with what it draws
    static std::unordered_map<uint32_t, int> s_seen;
    static int s_logs = 0;
    int &seen = s_seen[d.caller];
    if ((seen == 0 || seen % 500 == 0) && s_logs < 400)
    {
        ++s_logs;
        std::cerr << "[librw] trace im3d from 0x" << std::hex << d.caller << std::dec << " (" << ps2xGuestNameText(d.caller)
                  << "): " << d.pos.size() / 9u << " triangles" << (d.sprites ? " (from sprites)" : "") << ", type " << type
                  << ", texture '" << d.texture
                  << "' (raster 0x" << std::hex << raster << std::dec << "), blend " << d.srcBlend << '/' << d.dstBlend
                  << (d.vertexAlpha ? " on" : " off") << ", zwrite " << d.zWrite << ", ztest " << d.zTest << ", gs alpha 0x"
                  << std::hex << d.gsAlpha << " fix 0x" << d.gsFix << std::dec // (0190: FIX too)
                  << (gsAlphaSubtracts(d.gsAlpha) ? " (subtracts)" : "") << " -> "
                  << (d.heatHaze ? "heat haze" : d.shadow ? "shadow" : "effect") << " (seen " << seen << ")" << std::endl; // (0177)
        if (d.fromCamera) // sho patch 0149
            std::cerr << "[librw] trace im3d from 0x" << std::hex << d.caller << ": the raster is camera 0x" << d.camera
                      << std::dec << "'s (" << (d.cameraParallel ? "parallel" : "perspective") << ", view window "
                      << d.cameraWindow[0] << " x " << d.cameraWindow[1] << "): " << d.cameraAtomics.size()
                      << " models drawn into it, " << mainToo << " of them drawn by the main camera too" << std::endl;
    }
    ++seen;
    std::lock_guard<std::mutex> lock(g_drawMutex);
    if (g_im3dCur.size() < 8192u)
        g_im3dCur.push_back(std::move(d));
}


// a texture dictionary the game read: its textures' rasters by name (RwTexDictionary +8: the texture list, linked at
// RwTexture +8; RwTexture: raster +0, name +0x10)
void ps2xLibrwNoteGuestTxd(const uint8_t *rdram, uint32_t txd)
{
    if (txd == 0u || (ps2xRamOff9711(txd)) + 0x20u > g_ps2xRamBytes9711)
        return;
    std::lock_guard<std::mutex> lock(g_rasterMutex);
    const uint32_t head = txd + 8u;
    int n = 0;
    for (uint32_t link = rd32(rdram, head); link != 0u && link != head && n < 4096; link = rd32(rdram, link), ++n)
    {
        const uint32_t tex = link - 8u;
        if ((ps2xRamOff9711(tex)) + 0x30u > g_ps2xRamBytes9711)
            break;
        const uint32_t raster = rd32(rdram, tex);
        std::string name;
        for (uint32_t i = 0; i < 32u; ++i)
        {
            const char c = static_cast<char>(rdram[ps2xRamOff9711(tex + 0x10u + i)]);
            if (!c)
                break;
            name.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(c))));
        }
        if (raster)
        {
            std::string &was = g_rasterNames[raster];
            if (was != name || g_rasterCount5608.find(name) == g_rasterCount5608.end()) // port 5608: the counts
            {
                if (!was.empty() && was != name)
                {
                    // (a raster made at the address of one with another name: that one is gone)
                    auto c = g_rasterCount5608.find(was);
                    if (c != g_rasterCount5608.end() && --c->second <= 0)
                    {
                        g_rasterCount5608.erase(c);
                        g_deadNames5608.insert(was);
                    }
                }
                if (was != name)
                    ++g_rasterCount5608[name];
                else
                    g_rasterCount5608[name] = std::max(1, g_rasterCount5608[name]);
                g_deadNames5608.erase(name);
            }
            was = name;
        }
    }
    if (g_rasterNames.size() > 65536u)
    {
        g_rasterNames.clear();
        g_rasterCount5608.clear(); // (port 5608: nothing known any more, so nothing is let go)
        g_deadNames5608.clear();
    }
}

// port 5608: the game destroyed a raster (RwRasterDestroy 0x228388, seen at its call): one fewer live raster with its
// texture's name; at none, the name is dead and the bridge's kept texture of it (0193) can go. Only takes the raster
// lock (called on the EE thread); the letting go happens under the bridge's lock (releaseDead5608). A destroy that is
// missed only keeps a texture longer, as before
void ps2xLibrwRasterDestroyed5608(uint32_t raster)
{
    if (!kept5608On() || raster == 0u)
        return;
    std::lock_guard<std::mutex> lock(g_rasterMutex);
    auto it = g_rasterNames.find(raster);
    if (it == g_rasterNames.end())
        return;
    const std::string name = it->second;
    g_rasterNames.erase(it);
    auto c = g_rasterCount5608.find(name);
    if (c != g_rasterCount5608.end() && --c->second <= 0)
    {
        g_rasterCount5608.erase(c);
        if (!name.empty())
            g_deadNames5608.insert(name);
    }
}

// port 6301 (EE thread): whether a camera drew models into this raster in the last second (its raster record)
bool ps2xLibrwRasterHasModels6301(uint32_t raster)
{
    const auto rp = g_rasterPass.find(raster);
    return rp != g_rasterPass.end() && !rp->second.atomics.empty() && nowNs() - rp->second.ns < 1'000'000'000ll;
}

// port 2134: a guest raster's texture name from the TXDs read so far ("" when not known)
std::string ps2xLibrwRasterName(uint32_t raster)
{
    std::lock_guard<std::mutex> lock(g_rasterMutex);
    auto it = g_rasterNames.find(raster);
    return it != g_rasterNames.end() ? it->second : std::string();
}
// port 12419: the same name copied into a string the caller keeps (no new string each time); false: not known ("")
bool ps2xLibrwRasterNameInto(uint32_t raster, std::string &out)
{
    std::lock_guard<std::mutex> lock(g_rasterMutex);
    auto it = g_rasterNames.find(raster);
    if (it == g_rasterNames.end())
    {
        out.clear();
        return false;
    }
    out.assign(it->second);
    return true;
}

void ps2xLibrwPreviewLights(std::vector<Ps2xLibrwPreviewLight> &out) // sho patch 0143
{
    std::lock_guard<std::mutex> lock(g_drawMutex);
    out = g_pick == 2 ? g_lightsPrev2 : g_pickPrev ? g_lightsPrev : g_lights; // (sho patch 0295; port 2149)
}

// sho patch 0295: which handed-over frame the picture about to be drawn uses: the last one, or the one before when the
// game's newest 2D list is still that one's (the GS thread ends a frame's 2D at its flip, after the game thread has
// already handed over its models at the next frame's begin). Returns that frame's flip tag (0 when pairing is off)
uint64_t ps2xUi2DLatestFlipNo(); // (ps2x_ui2d.cpp)
// port 5407: THE 3D PAIRED WITH THE GAME'S OWN SHOWN FRAME (thread "Rewrite old patches for the new code"). 0295 /
// 2149 / 2171 pick which kept 3D frame a picture draws by the GS list's newest flip (the 2D list it would draw). With the
// 2D from the game's calls and the VU1 off (test_vu1_off.bat, the future default) the GS list holds no 2D or 3D, and its
// newest flip is only when the GS last got anything: the 3D could be a frame ahead of or behind the calls' 2D (4892:
// the newest frame the game showed). Now, with the VU1 off and the 2D from the calls, the flip is the one at which the
// game showed (RwCameraShowRaster) its newest frame with 3D: the picture draws that frame's models (tagged at or before
// it), the same game frame as its 2D. PS2X_5407_OFF=1: the GS list's, as before
uint64_t ps2xUi2DShown3DFlip5407(); // (ps2x_ui2d_calls.cpp)
bool noVu14889(); // (ps2_runtime.cpp: 4889's test, 5502's default with LIBRW ALONE)
bool ps2xLibrwPair5407On()
{
    static const bool allowed = []
    {
        const char *off = std::getenv("PS2X_5407_OFF"), *calls = std::getenv("PS2X_4415_CALLS_ONLY");
        return !(off && off[0] == '1') && !(calls && calls[0] == '0');
    }();
    const bool on = allowed && noVu14889(); // (the VU1 can be turned off once PC SETTINGS is read: asked each time)
    static std::atomic<int> s_logged{-1};
    if (s_logged.exchange(on ? 1 : 0) != (on ? 1 : 0))
        std::fprintf(stderr, "[librw] port 5407: 3D paired with %s\n", on ? "the game's own newest shown frame with 3D" : "the GS list's newest flip (0295 / 2171)");
    return on;
}
static uint64_t pairFlip5407()
{
    if (!ps2xLibrwPair5407On())
        return 0u;
    const uint64_t s = ps2xUi2DShown3DFlip5407();
    return s != 0u ? s + 1u : 0u; // (2171 takes the newest 3D tagged before it: at or before the shown flip)
}
uint64_t ps2xLibrwPreviewPickFrame(bool &usedPrevious)
{
    const uint64_t t5407 = pairFlip5407();
    const uint64_t t2 = t5407 != 0u ? t5407 : ps2xUi2DLatestFlipNo();
    std::lock_guard<std::mutex> lock(g_drawMutex);
    g_pickTag3d2171 = 0u;
    if (!pair2171Off() && framePairOn() && threeFrames() && t2 != 0u && g_tagLast != 0u && t2 <= g_tagLast + 4u)
    { // port 2171: the newest kept 3D frame tagged before the newest 2D list (that list's own game frame)
        int pick = -1;
        uint64_t tag3 = 0u;
        if (g_tagLast < t2)
            pick = 0, tag3 = g_tagLast;
        else if (g_tagPrev != 0u && g_tagPrev < t2 && !g_drawPrev.recs.empty())
            pick = 1, tag3 = g_tagPrev;
        else if (g_tagPrev2 != 0u && g_tagPrev2 < t2 && !g_drawPrev2.recs.empty())
            pick = 2, tag3 = g_tagPrev2;
        if (pick >= 0 && t2 - tag3 < 4u)
        {
            g_pick = pick;
            g_pickPrev = pick != 0;
            usedPrevious = g_pickPrev;
            g_pickTag3d2171 = tag3;
            ++g_pick2171Count[pick];
            return t2; // (the 2D list drawn: the newest, tagged t2)
        }
        ++g_pick2171Fallback; // (every kept 3D frame tagged t2 or later: 0295 / 2149's pick)
    }
    g_pickPrev = framePairOn() && t2 != 0u && g_tagPrev != 0u && g_tagPrev < g_tagLast && t2 <= g_tagPrev &&
                 t2 + 4u > g_tagPrev && !g_drawPrev.recs.empty(); // (a 2D list far behind: not this, the newest frame)
    g_pick = g_pickPrev ? 1 : 0;
    // port 2149: the 2D list still behind the frame before: the one before that, when the list has reached it
    if (g_pickPrev && threeFrames() && t2 < g_tagPrev && g_tagPrev2 != 0u && g_tagPrev2 < g_tagPrev && t2 >= g_tagPrev2 &&
        !g_drawPrev2.recs.empty())
        g_pick = 2;
    usedPrevious = g_pickPrev;
    return framePairOn() ? (g_pick == 2 ? g_tagPrev2 : g_pickPrev ? g_tagPrev : g_tagLast) : 0u;
}

// port 2171 (F9): the picked 3D frame's tag (0: not by 2171), pictures by which frame, and fallbacks
uint64_t ps2xLibrwPreviewPick2171(unsigned long long counts[3], unsigned long long &fallbacks)
{
    std::lock_guard<std::mutex> lock(g_drawMutex);
    for (int i = 0; i < 3; ++i)
        counts[i] = g_pick2171Count[i];
    fallbacks = g_pick2171Fallback;
    return g_pickTag3d2171;
}

int ps2xLibrwPreviewPickedIndex() // port 2149
{
    std::lock_guard<std::mutex> lock(g_drawMutex);
    return g_pick;
}

// port 7662 (12-10: "let's go back to 30 fps but with smoother frames in-between"). The game makes a picture
// every 2 vblanks (30 a second, PS2 pacing); the window draws as often as its FPS LIMIT lets it. Each window picture
// now blends the frame before the picked one into the picked one by how far the window is into the picked frame's
// time: the camera, every model's place (its frame's LTM), characters' bones, face morphs, the torches, and the
// shadow cameras. So the window shows the game's last two frames' motion in between, one game frame later (about
// 33 ms): when a new frame is picked the picture starts from the one it showed last (no jump), and reaches it as the
// next one is due. Not blended: a model only in one of the two frames, or one that moved more than 3 units or turned
// more than ~60 degrees in a frame (a teleport); and nothing at all when the camera itself jumps (a cut: over 4 units
// or ~45 degrees). The 2D (menus, HUD, the game's own screen pictures) and Im3D effects stay at the game's frames.
// PS2X_7662_OFF=1: no blending (each game frame shown as it is).
static bool on7662()
{
    static const bool on = [] {
        const char *e = std::getenv("PS2X_7662_OFF");
        const bool o = !(e && e[0] && e[0] != '0');
        std::fprintf(stderr, "[librw] port 7662: in-between frames: the window blends the game's last two frames (PS2X_7662_OFF=1: off)%s\n",
                     o ? "" : " - OFF");
        return o;
    }();
    return on;
}
bool ps2xLibrwInterpOn7662() { return on7662(); } // (ps2_runtime.cpp: the window's frame cap)
// port 8101: in-between frames in steps (default 8 per game frame, PS2X_8101_STEPS=2..32), so the blended models are
// posed and sent once per step instead of once per window picture (7662 re-posed every model each picture: outdoors,
// with many models, uncapped fps fell from 500-700 to 300-400). PS2X_8101_OFF=1: every picture blended fresh (7662).
static int steps8101()
{
    static const int n = [] {
        const char *e = std::getenv("PS2X_8101_OFF");
        if (e && e[0] && e[0] != '0')
        {
            std::fprintf(stderr, "[librw] port 8101: in-between frames in steps - OFF (PS2X_8101_OFF)\n");
            return 0;
        }
        int k = 8;
        if (const char *v = std::getenv("PS2X_8101_STEPS"))
            k = std::atoi(v);
        k = std::max(2, std::min(32, k));
        std::fprintf(stderr, "[librw] port 8101: in-between frames in %d steps per game frame; blended models kept for a step "
                             "(PS2X_8101_OFF=1: off)\n", k);
        return k;
    }();
    return n;
}
namespace
{
struct Interp7662
{
    bool active = false; // blend `older` into the picked frame by `a`
    float a = 1.0f;
    const DrawFrame *older = nullptr;
};
uint64_t g_tag7662 = 0;
int64_t g_tagNs7662 = 0;
double g_frameS7662 = 2.0 / 59.94; // how long a game frame lasts (seconds), measured from the picked frame's changes
unsigned long long g_blended7662 = 0, g_snapped7662 = 0, g_noOlder7662 = 0, g_cut7662 = 0, g_pictures7662 = 0;
int64_t g_logNs7662 = 0;
inline bool finiteMat7662(const float *m)
{
    for (int i = 0; i < 16; ++i)
        if (i % 4 != 3 && (!std::isfinite(m[i]) || std::fabs(m[i]) > 1.0e5f))
            return false;
    return true;
}
inline float dist3_7662(const float *a, const float *b)
{
    const float x = a[0] - b[0], y = a[1] - b[1], z = a[2] - b[2];
    return std::sqrt(x * x + y * y + z * z);
}
inline float len3_7662(const float *v) { return std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]); }
inline float cosAt7662(const float *o, const float *n) // the angle between the two matrices' "at" columns (cos)
{
    const float lo = len3_7662(o + 8), ln = len3_7662(n + 8);
    if (lo < 1e-6f || ln < 1e-6f)
        return 1.0f;
    return (o[8] * n[8] + o[9] * n[9] + o[10] * n[10]) / (lo * ln);
}
// an RwMatrix (right, up, at, pos; the 4th float of each row is flags / padding, taken from the newer one) between o
// and n. rigid: the three axes made square again (Gram-Schmidt, their lengths blended): for the camera and model
// places. Otherwise (bones) each axis only gets its blended length back.
void blendMat7662(const float *o, const float *n, float a, float *out, bool rigid)
{
    float lenO[3], lenN[3];
    for (int c = 0; c < 3; ++c)
    {
        lenO[c] = len3_7662(o + c * 4);
        lenN[c] = len3_7662(n + c * 4);
    }
    for (int i = 0; i < 16; ++i)
        out[i] = (i % 4 == 3) ? n[i] : o[i] + (n[i] - o[i]) * a;
    float *ax[3] = {out, out + 4, out + 8};
    if (rigid)
    {
        float *r = ax[0], *u = ax[1], *t = ax[2];
        auto norm = [](float *v) { const float l = len3_7662(v); if (l > 1e-8f) { v[0] /= l; v[1] /= l; v[2] /= l; } };
        norm(r);
        float d = u[0] * r[0] + u[1] * r[1] + u[2] * r[2];
        for (int k = 0; k < 3; ++k)
            u[k] -= d * r[k];
        norm(u);
        d = t[0] * r[0] + t[1] * r[1] + t[2] * r[2];
        const float e = t[0] * u[0] + t[1] * u[1] + t[2] * u[2];
        for (int k = 0; k < 3; ++k)
            t[k] -= d * r[k] + e * u[k];
        norm(t);
    }
    for (int c = 0; c < 3; ++c)
    {
        const float want = lenO[c] + (lenN[c] - lenO[c]) * a, have = len3_7662(ax[c]);
        if (have > 1e-8f)
            for (int k = 0; k < 3; ++k)
                ax[c][k] *= want / have;
    }
}
// a model's place: false when it should not be blended (a teleport / spin, or bad numbers)
bool blendPlace7662(const float *o, const float *n, float a, float *out)
{
    if (!finiteMat7662(o) || !finiteMat7662(n) || dist3_7662(o + 12, n + 12) > 3.0f || cosAt7662(o, n) < 0.5f)
        return false;
    blendMat7662(o, n, a, out, true);
    return true;
}
// under g_drawMutex: how far the window is into the picked frame, and the frame before it
// port 10223 (12-19 on 10221, native Vulkan: the chest glow "seems to jiggle a bit when running specifically").
// 10222 took out 10217's one in-between state per picture with the other glow tries, so the torch's 3D pieces (10221)
// again got their in-between amount from their own clock reading, apart from Travis's body and the torch light: a
// little apart each picture, more the faster he moves. This brings that part back on its own: the window takes ONE
// in-between state at the start of each picture (the frames and the amount), and every interpState7662 call in that
// picture gets that same state unless a new game frame was handed over since (then it is taken again). Camera, torch
// light, Travis's body and the torch's 3D pieces are then from the same moment. Plain C style.
// PS2X_10223_OFF=1: each part reads its own, as before
static Interp7662 interpState7662Now();
struct Pic10223
{
    int valid;
    uint64_t swaps;
    int pick;
    Interp7662 ip;
};
static Pic10223 g_pic10223 = {0, 0u, 0, Interp7662{}};
static unsigned long long g_picTaken10223 = 0, g_picUsed10223 = 0, g_picRetaken10223 = 0;
static int on10223()
{
    static int on = -1;
    if (on < 0)
    {
        const char *e = std::getenv("PS2X_10223_OFF");
        on = (e && e[0] == '1') ? 0 : 1;
        std::fprintf(stderr, "[librw] port 10223: one in-between state per picture for the camera, torch, models and glow%s\n",
                     on ? " (PS2X_10223_OFF=1: off)" : " - OFF (PS2X_10223_OFF)");
    }
    return on;
}
// under g_drawMutex: the picture's state (taken at its start), or a fresh one
Interp7662 interpState7662()
{
    if (on10223() && g_pic10223.valid && g_pic10223.swaps == g_drawSwaps.load(std::memory_order_relaxed) &&
        g_pic10223.pick == g_pick)
    {
        ++g_picUsed10223;
        return g_pic10223.ip;
    }
    const Interp7662 ip = interpState7662Now();
    if (on10223() && g_pic10223.valid)
    {
        ++g_picRetaken10223; // (a new game frame came in the middle of the picture)
        g_pic10223.swaps = g_drawSwaps.load(std::memory_order_relaxed);
        g_pic10223.pick = g_pick;
        g_pic10223.ip = ip;
    }
    return ip;
}
static Interp7662 interpState7662Now()
{
    Interp7662 ip;
    if (!on7662())
        return ip;
    const int64_t now = nowNs();
    const uint64_t tag = g_pick == 2 ? g_tagPrev2 : g_pick == 1 ? g_tagPrev : g_tagLast;
    if (tag != g_tag7662)
    {
        if (g_tag7662 != 0u && tag > g_tag7662 && g_tagNs7662 > 0)
        {
            const double s = double(now - g_tagNs7662) / 1e9;
            if (s > 0.008 && s < 0.2) // (a frame came after a stall: not a frame length)
                g_frameS7662 = 0.9 * g_frameS7662 + 0.1 * s;
        }
        g_tag7662 = tag;
        g_tagNs7662 = now;
    }
    ++g_pictures7662;
    const DrawFrame *older = g_pick == 0 ? &g_drawPrev : g_pick == 1 ? &g_drawPrev2 : nullptr;
    const DrawFrame &picked = pickedFrame();
    if (!older || older->recs.empty() || picked.recs.empty())
    {
        ++g_noOlder7662;
        return ip;
    }
    const double a = double(now - g_tagNs7662) / 1e9 / std::max(0.008, g_frameS7662);
    if (a >= 1.0)
        return ip;
    if (older->camValid && picked.camValid &&
        (!finiteMat7662(older->camLtm) || !finiteMat7662(picked.camLtm) || dist3_7662(older->camLtm + 12, picked.camLtm + 12) > 4.0f ||
         cosAt7662(older->camLtm, picked.camLtm) < 0.7f))
    {
        ++g_cut7662;
        return ip;
    }
    ip.active = true;
    ip.a = static_cast<float>(std::max(0.0, a));
    if (const int n8101 = steps8101()) // port 8101: camera, torch and models all on the same step
        ip.a = std::floor(ip.a * float(n8101)) / float(n8101);
    ip.older = older;
    return ip;
}
// the picked frame (a copy) with the older one's places blended in
void blendFrame7662(const DrawFrame &o, DrawFrame &f, float a)
{
    // port 12432: the frame before's records are found by key in a sorted list kept by the window thread (searched by
    // halves; the first record of a key wins, as the map's emplace kept it), not a hash map made with one entry per
    // record every in-between frame (Ally run 140 call chains #2). Same records found. PS2X_12432_OFF=1: the map.
    static const bool s_on12432 = [] {
        const char *e = std::getenv("PS2X_12432_OFF");
        return !(e && e[0] == '1');
    }();
    std::unordered_map<uint64_t, size_t> at;
    static thread_local std::vector<std::pair<uint64_t, size_t>> t_sorted12432;
    auto keyOf = [](const DrawRec &r) {
        return (static_cast<uint64_t>(r.atomic) << 32) ^ static_cast<uint64_t>(r.offscreen ? (r.camera | 1u) : 0u);
    };
    std::vector<std::pair<uint64_t, size_t>> &sorted12432 = t_sorted12432;
    if (s_on12432)
    {
        sorted12432.clear();
        sorted12432.reserve(o.recs.size());
        for (size_t i = 0; i < o.recs.size(); ++i)
            sorted12432.emplace_back(keyOf(o.recs[i]), i);
        std::sort(sorted12432.begin(), sorted12432.end()); // (by key, then record: the first of a key comes first)
    }
    else
    {
        at.reserve(o.recs.size() * 2u);
        for (size_t i = 0; i < o.recs.size(); ++i)
            at.emplace(keyOf(o.recs[i]), i);
    }
    auto recordBefore = [&](uint64_t key) -> size_t { // the frame before's record with that key, or ~0
        if (s_on12432)
        {
            auto lo = std::lower_bound(sorted12432.begin(), sorted12432.end(), std::make_pair(key, size_t(0)));
            return lo != sorted12432.end() && lo->first == key ? lo->second : ~size_t(0);
        }
        auto it = at.find(key);
        return it != at.end() ? it->second : ~size_t(0);
    };
    // port 9973 (the job system): each model's in-between place, bones, face weights and shadow camera depend only
    // on its own record and its record in the frame before, so the records are shared over 9970's worker threads in
    // runs of 32 (the window thread works too); the counts are added up after. Same numbers as one after another.
    // PS2X_9973_OFF=1: on the window thread, as before
    auto blendOne = [&](DrawRec &r, unsigned long long &blended, unsigned long long &snapped)
    {
        float tmp[16];
        do
        {
            const size_t before = recordBefore(keyOf(r)); // port 12432
            if (before == ~size_t(0))
                break;
            const DrawRec &q = o.recs[before];
            if (q.geo != r.geo || q.hasHier != r.hasHier || q.numBones != r.numBones)
                break;
            if (!blendPlace7662(q.ltm, r.ltm, a, tmp))
            {
                ++snapped;
                break;
            }
            std::memcpy(r.ltm, tmp, sizeof tmp);
            ++blended;
            if (r.hasHier && r.numBones > 0u && size_t(q.boneAt) + size_t(q.numBones) * 16u <= o.bones.size() &&
                size_t(r.boneAt) + size_t(r.numBones) * 16u <= f.bones.size())
                for (uint32_t b = 0; b < r.numBones; ++b)
                {
                    const float *ob = o.bones.data() + q.boneAt + b * 16u;
                    float *nb = f.bones.data() + r.boneAt + b * 16u;
                    if (!finiteMat7662(ob) || !finiteMat7662(nb) || dist3_7662(ob + 12, nb + 12) > 3.0f)
                        continue;
                    blendMat7662(ob, nb, a, tmp, false);
                    std::memcpy(nb, tmp, sizeof tmp);
                }
            if (q.numMorph == r.numMorph && size_t(q.morphAt) + q.numMorph <= o.morph.size() &&
                size_t(r.morphAt) + r.numMorph <= f.morph.size()) // (port 9620: in the frames' lists)
                for (uint32_t m = 0; m < r.numMorph && m < 32u; ++m)
                    f.morph[r.morphAt + m] = o.morph[q.morphAt + m] + (f.morph[r.morphAt + m] - o.morph[q.morphAt + m]) * a;
            if (r.offscreen && q.camValid6300 && r.camValid6300 && q.camParallel6300 == r.camParallel6300 &&
                blendPlace7662(q.camLtm6300, r.camLtm6300, a, tmp))
                std::memcpy(r.camLtm6300, tmp, sizeof tmp);
        } while (false);
    };
    static const bool on9973 = []
    {
        const char *e = std::getenv("PS2X_9973_OFF");
        const bool v = !(e && e[0] == '1');
        std::fprintf(stderr, "[librw] port 9973: in-between pictures' models blended on the worker threads (PS2X_9973_OFF=1: on the window thread)%s\n",
                     v ? "" : " - OFF");
        return v;
    }();
    constexpr size_t kRun9973 = 32u;
    if (on9973 && f.recs.size() >= 2u * kRun9973 && ps2xJobsThreads9970() > 1)
    {
        const size_t runs = (f.recs.size() + kRun9973 - 1u) / kRun9973;
        std::vector<unsigned long long> counts(runs * 2u, 0ull);
        struct Ctx9973
        {
            decltype(blendOne) *one;
            DrawRec *recs;
            size_t n;
            unsigned long long *counts;
        } ctx{&blendOne, f.recs.data(), f.recs.size(), counts.data()};
        ps2xJobsRun9970(
            [](void *arg, int index)
            {
                Ctx9973 &c = *static_cast<Ctx9973 *>(arg);
                const size_t b = static_cast<size_t>(index) * kRun9973, e = std::min(c.n, b + kRun9973);
                for (size_t i = b; i < e; ++i)
                    (*c.one)(c.recs[i], c.counts[index * 2], c.counts[index * 2 + 1]);
            },
            &ctx, static_cast<int>(runs));
        for (size_t i = 0; i < runs; ++i)
        {
            g_blended7662 += counts[i * 2];
            g_snapped7662 += counts[i * 2 + 1];
        }
    }
    else
        for (DrawRec &r : f.recs)
            blendOne(r, g_blended7662, g_snapped7662);
    float tmp[16];
    if (o.camValid && f.camValid && finiteMat7662(o.camLtm) && finiteMat7662(f.camLtm))
    {
        blendMat7662(o.camLtm, f.camLtm, a, tmp, true);
        std::memcpy(f.camLtm, tmp, sizeof tmp);
    }
    for (int i = 0; i < 2; ++i)
        if (o.torchValid[i] && f.torchValid[i] && blendPlace7662(o.torchLtm[i], f.torchLtm[i], a, tmp))
            std::memcpy(f.torchLtm[i], tmp, sizeof tmp);
}
void log7662()
{
    const int64_t now = nowNs();
    if (g_logNs7662 == 0)
        g_logNs7662 = now;
    if (now - g_logNs7662 < 30'000'000'000ll)
        return;
    g_logNs7662 = now;
    std::fprintf(stderr, "[librw] port 7662: last 30 s: %llu camera / model reads, game frame %.1f ms; models blended %llu, not (teleport) %llu; "
                         "pictures with no frame before %llu, camera cuts %llu\n",
                 g_pictures7662, g_frameS7662 * 1000.0, g_blended7662, g_snapped7662, g_noOlder7662, g_cut7662);
    g_pictures7662 = g_blended7662 = g_snapped7662 = g_noOlder7662 = g_cut7662 = 0;
}
} // namespace
// port 11500 (12-23, Linux Vulkan play-through: "blinking models during cutscenes", "blinking model during last
// boss fight and during Travis' mother fight"). The 12-20 log: port 10223 "taken again mid-picture (new game frame)"
// 100-240 times every 30 s in the theatre, motel, mother's room and the cult (frame-rate set rooms), with camera cuts
// in the same 30 s. Each window picture picks one handed-over game frame (g_pick: 0 newest, 1 the one before, 2 the
// one before that) and takes the camera from it at its start. When the game handed over a new frame while the picture
// was still being drawn, the three kept frames moved down one place, but g_pick stayed the same number, so the models,
// bones and torch read after that came from the NEWER frame while the camera was the older one: after a camera cut or
// a jump (cutscenes, boss moves) the models stood where the next shot puts them, seen from the last shot's camera, for
// one picture: the blink. Now a hand-over moves the picture's pick with its frame (0 -> 1, 1 -> 2) and keeps 10223's
// in-between state for it, so a whole picture is one game frame. A frame that was already the oldest (2) can't be kept
// (the next newer one is used, as before; counted). Plain C. PS2X_11500_OFF=1: as before
namespace // (port 11500: with its declaration above)
{
static int on11500(void)
{
    static int on = -1;
    if (on < 0)
    {
        const char *e = std::getenv("PS2X_11500_OFF");
        on = (e && e[0] == '1') ? 0 : 1;
        std::fprintf(stderr, "[librw] port 11500: a picture keeps its own game frame when a new one comes in while it is drawn%s\n",
                     on ? " (PS2X_11500_OFF=1: off)" : " - OFF (PS2X_11500_OFF)");
    }
    return on;
}
static unsigned long long g_kept11500 = 0ull, g_lost11500 = 0ull, g_noBlend11500 = 0ull;
static int64_t g_logNs11500 = 0;
// under g_drawMutex, right after a hand-over (the kept frames have just moved down one place)
void pin11500OnSwap()
{
    if (!on11500() || !framePairOn()) // (without frame pairs the picture always draws the newest)
        return;
    if (g_pick < 2)
    {
        ++g_pick;
        g_pickPrev = true;
        ++g_kept11500;
    }
    else
        ++g_lost11500;
    if (on10223() && g_pic10223.valid)
    {
        g_pic10223.swaps = g_drawSwaps.load(std::memory_order_relaxed);
        g_pic10223.pick = g_pick;
        if (g_pic10223.ip.older == &g_drawPrev)
            g_pic10223.ip.older = &g_drawPrev2; // (the frame before it moved down with it)
        else if (g_pic10223.ip.older != nullptr)
        {
            g_pic10223.ip.active = false; // (the frame before the oldest is gone: the models drawn as handed over)
            g_pic10223.ip.older = nullptr;
            ++g_noBlend11500;
        }
    }
    const int64_t now = nowNs();
    if (g_logNs11500 == 0)
        g_logNs11500 = now;
    if (now - g_logNs11500 > 30'000'000'000ll && (g_kept11500 | g_lost11500))
    {
        g_logNs11500 = now;
        std::fprintf(stderr, "[librw] port 11500: last 30 s: %llu pictures kept their game frame through a hand-over, %llu could not (their frame was the oldest), %llu drawn without the in-between blend\n",
                     g_kept11500, g_lost11500, g_noBlend11500);
        g_kept11500 = g_lost11500 = g_noBlend11500 = 0ull;
    }
}
} // namespace (port 11500)
// port 10223: called once at the start of each window picture, before the camera, torch and models are read
void ps2xLibrwPictureBegin10223()
{
    if (!on10223())
        return;
    std::lock_guard<std::mutex> lock(g_drawMutex);
    g_pic10223.valid = 0;
    const Interp7662 ip = interpState7662Now();
    g_pic10223.swaps = g_drawSwaps.load(std::memory_order_relaxed);
    g_pic10223.pick = g_pick;
    g_pic10223.ip = ip;
    g_pic10223.valid = 1;
    ++g_picTaken10223;
    static int64_t s_log = 0;
    const int64_t now = nowNs();
    if (s_log == 0)
        s_log = now;
    if (now - s_log > 30'000'000'000ll)
    {
        s_log = now;
        std::fprintf(stderr, "[librw] port 10223: last 30 s: %llu pictures took one in-between state, read again %llu times in them, "
                             "taken again mid-picture (new game frame) %llu\n",
                     g_picTaken10223, g_picUsed10223, g_picRetaken10223);
        g_picTaken10223 = g_picUsed10223 = g_picRetaken10223 = 0;
    }
}
// port 10221 (12-18 after 10219/10220: "There is like a dot that is attached to the light itself as well"; the
// flare's 2D hidden and the diamond off, that dot stays and still runs ahead). Im3D draws (the game's own 3D sprites
// and quads) are handed out as the picked game frame made them, in the world, with no in-between blending, while the
// torch, Travis and the camera are blended (7662): anything the game draws at the torch is a game frame ahead. Now an
// Im3D draw whose middle is within 0.6 units of the picked frame's torch is moved by the torch's own in-between step
// (the drawn torch minus the picked frame's torch). Log: the first 16 such draws (caller, texture, size) and a count
// every 600 pictures. TEST PS2X_10221_HIDE=1 (glow_dot_hide.bat): those draws left out. PS2X_10221_OFF=1: as before
namespace
{
int on10221()
{
    static int on = -1;
    if (on < 0)
    {
        const char *e = std::getenv("PS2X_10221_OFF");
        on = (e && e[0] == '1') ? 0 : 1;
        const char *h = std::getenv("PS2X_10221_HIDE");
        if (h && h[0] == '1')
            on = 2;
        std::fprintf(stderr, "[librw] port 10221: Im3D draws at the torch moved with the drawn torch%s\n",
                     on == 2 ? " - TEST: left out (PS2X_10221_HIDE=1)" : on ? " (PS2X_10221_OFF=1: off)" : " - OFF (PS2X_10221_OFF)");
    }
    return on;
}
unsigned long long g_pics10221 = 0, g_near10221 = 0, g_moved10221 = 0, g_hidden10221 = 0;
int g_lines10221 = 0;
} // namespace

bool ps2xLibrwPreviewIm3D(std::vector<Ps2xLibrwPreviewIm3D> &out)
{
    std::lock_guard<std::mutex> lock(g_drawMutex);
    out = g_pick == 2 ? g_im3dPrev2 : g_pickPrev ? g_im3dPrev : g_im3dLast; // (sho patch 0295; port 2149)
    const int m10221 = on10221();
    const DrawFrame &f = pickedFrame();
    if (m10221 && f.torchValid[0] && !out.empty())
    {
        const float *T = f.torchLtm[0] + 12;
        float step[3] = {0.0f, 0.0f, 0.0f};
        const Interp7662 ip = interpState7662();
        if (ip.active && ip.older && ip.older->torchValid[0])
        {
            float t[16];
            if (blendPlace7662(ip.older->torchLtm[0], f.torchLtm[0], ip.a, t))
                step[0] = t[12] - T[0], step[1] = t[13] - T[1], step[2] = t[14] - T[2];
        }
        ++g_pics10221;
        std::vector<Ps2xLibrwPreviewIm3D> kept;
        if (m10221 == 2)
            kept.reserve(out.size());
        for (Ps2xLibrwPreviewIm3D &d : out)
        {
            const size_t nv = d.pos.size() / 3u;
            bool near = false;
            if (nv != 0u)
            {
                float c[3] = {0.0f, 0.0f, 0.0f}, r2 = 0.0f;
                for (size_t i = 0; i < nv; ++i)
                    for (int k = 0; k < 3; ++k)
                        c[k] += d.pos[i * 3u + k];
                for (int k = 0; k < 3; ++k)
                    c[k] /= float(nv);
                for (size_t i = 0; i < nv; ++i)
                {
                    const float dx = d.pos[i * 3u] - c[0], dy = d.pos[i * 3u + 1] - c[1], dz = d.pos[i * 3u + 2] - c[2];
                    r2 = std::max(r2, dx * dx + dy * dy + dz * dz);
                }
                const float dx = c[0] - T[0], dy = c[1] - T[1], dz = c[2] - T[2];
                near = dx * dx + dy * dy + dz * dz < 0.6f * 0.6f && r2 < 2.0f * 2.0f; // (not a whole-room sheet)
                if (near)
                {
                    ++g_near10221;
                    if (g_lines10221 < 16)
                    {
                        ++g_lines10221;
                        std::fprintf(stderr, "[librw] port 10221: Im3D at the torch: caller 0x%x texture '%s' %zu corners, %.2f units from the torch, "
                                             "size %.2f, blend %d/%d, z write %d test %d, in-between step %.3f %.3f %.3f\n",
                                     d.caller, d.texture.c_str(), nv, std::sqrt(dx * dx + dy * dy + dz * dz), std::sqrt(r2), d.srcBlend,
                                     d.dstBlend, d.zWrite ? 1 : 0, d.zTest ? 1 : 0, step[0], step[1], step[2]);
                    }
                }
            }
            if (near && m10221 == 2)
            {
                ++g_hidden10221;
                continue;
            }
            if (near && (step[0] != 0.0f || step[1] != 0.0f || step[2] != 0.0f))
            {
                for (size_t i = 0; i < nv; ++i)
                    for (int k = 0; k < 3; ++k)
                        d.pos[i * 3u + k] += step[k];
                ++g_moved10221;
            }
            if (m10221 == 2)
                kept.push_back(std::move(d));
        }
        if (m10221 == 2)
            out.swap(kept);
        if (g_pics10221 % 600u == 0u)
            std::fprintf(stderr, "[librw] port 10221: %llu pictures, Im3D draws at the torch %llu, moved %llu, left out %llu\n",
                         g_pics10221, g_near10221, g_moved10221, g_hidden10221);
    }
    return true;
}

// port 8109: the game frame the window's in-between pictures are on (changes once per game frame), 0 without 7662
uint64_t ps2xLibrwPictureTag8109()
{
    return on7662() ? g_tag7662 : 0u;
}

// port 4407: the display-flip tag of the frame the picture's models come from (0: none)
uint64_t ps2xLibrwPreviewPickedTag()
{
    std::lock_guard<std::mutex> lock(g_drawMutex);
    return g_pick == 2 ? g_tagPrev2 : g_pick == 1 ? g_tagPrev : g_tagLast;
}

// sho patch 0297: the main camera the picked frame's models were drawn with (false: none recorded)
bool ps2xLibrwPreviewFrameCamera(float ltm[16], float window[2])
{
    std::lock_guard<std::mutex> lock(g_drawMutex);
    const DrawFrame &f = pickedFrame(); // (port 2149)
    if (!f.camValid)
        return false;
    std::memcpy(ltm, f.camLtm, sizeof f.camLtm);
    const Interp7662 ip = interpState7662(); // port 7662: the camera between the last two game frames
    if (ip.active && ip.older->camValid && finiteMat7662(ip.older->camLtm) && finiteMat7662(f.camLtm))
        blendMat7662(ip.older->camLtm, f.camLtm, ip.a, ltm, true);
    window[0] = f.camWindow[0];
    window[1] = f.camWindow[1];
    return true;
}

bool ps2xLibrwPreviewFrameTorch(int i, float ltm[16]) // sho patch 0297
{
    if (i < 0 || i > 1)
        return false;
    std::lock_guard<std::mutex> lock(g_drawMutex);
    const DrawFrame &f = pickedFrame(); // (port 2149)
    if (!f.camValid || !f.torchValid[i])
        return false;
    std::memcpy(ltm, f.torchLtm[i], sizeof f.torchLtm[i]);
    const Interp7662 ip = interpState7662(); // port 7662: the torch between the last two game frames
    float t7662[16];
    if (ip.active && ip.older->torchValid[i] && blendPlace7662(ip.older->torchLtm[i], f.torchLtm[i], ip.a, t7662))
        std::memcpy(ltm, t7662, sizeof t7662);
    return true;
}

bool ps2xLibrwPreviewFrameTorchSync(int i, float ltm[16], unsigned &rootFlags, unsigned &reads, unsigned &dirtyReads,
                                    float &maxMove) // port 2147
{
    reads = g_torchSyncReads.load(std::memory_order_relaxed);
    dirtyReads = g_torchSyncDirty.load(std::memory_order_relaxed);
    maxMove = static_cast<float>(g_torchSyncMaxMm.load(std::memory_order_relaxed)) / 1000.0f;
    if (i < 0 || i > 1)
        return false;
    std::lock_guard<std::mutex> lock(g_drawMutex);
    const DrawFrame &f = pickedFrame(); // (port 2149)
    if (!f.camValid || !f.torchValid[i])
        return false;
    std::memcpy(ltm, f.torchSynced[i], sizeof f.torchSynced[i]);
    rootFlags = f.torchRootFlags[i];
    return true;
}

void ps2xLibrwPreviewWatchFrames(uint32_t torch0, uint32_t torch1) // sho patch 0297
{
    g_watchFrame[0].store(torch0, std::memory_order_relaxed);
    g_watchFrame[1].store(torch1, std::memory_order_relaxed);
}

uint64_t ps2xLibrwPreviewSwaps() // sho patch 0295: frames handed over so far
{
    return g_drawSwaps.load(std::memory_order_relaxed);
}

// sho patch 0170: whether the game draws its main camera's scene with fog, and its colour (RwRGBA: r in the low byte;
// colourSet false: the game never set it through RenderWare); false until the main camera has drawn a model
// sho patch 0205: the GS blend the game last drew a model textured `name` with, when it's an unusual one (not 0x44)
// and that was in the last 2 seconds
void ps2xLibrwPreviewTextureBlends(std::vector<Ps2xLibrwPreviewTextureBlendEntry> &out) // sho patch 0224
{
    out.clear();
    const int64_t now = nowNs();
    std::lock_guard<std::mutex> lock(g_texBlendMutex);
    for (const auto &kv : g_texBlend)
        out.push_back({kv.first, kv.second.alpha, kv.second.fix, (now - kv.second.ns) / 1'000'000ll});
    std::sort(out.begin(), out.end(), [](const Ps2xLibrwPreviewTextureBlendEntry &a, const Ps2xLibrwPreviewTextureBlendEntry &b) { return a.name < b.name; });
}
static bool blendSnap9601On() // port 9601 (PS2X_9601_OFF=1: the lock each time, as before)
{
    static const bool on = [] { const char *e = std::getenv("PS2X_9601_OFF"); return !(e && *e == '1'); }();
    return on;
}
bool ps2xLibrwPreviewTextureBlend(const std::string &name, uint32_t &alpha, uint32_t &fix)
{
    // port 9601: the window thread (the only caller: each level mesh, 2108) reads its own copy of the table, taken again
    // when a name or blend changes and every 256 asks (so "in the last 2 seconds" still holds), not the lock each time
    if (blendSnap9601On())
    {
        struct Snap9601
        {
            std::unordered_map<std::string, TexBlend> table;
            uint64_t gen = 0u;
            int64_t ns = 0;
            unsigned asks = 0u;
        };
        thread_local Snap9601 snap;
        const uint64_t gen = g_texBlendGen9601.load(std::memory_order_relaxed);
        if (snap.gen != gen || (++snap.asks & 255u) == 0u)
        {
            std::lock_guard<std::mutex> lock(g_texBlendMutex);
            snap.table = g_texBlend;
            snap.gen = gen;
            snap.ns = nowNs();
        }
        if (snap.table.empty())
            return false;
        auto it = snap.table.find(name);
        if (it == snap.table.end() || snap.ns - it->second.ns > 2'000'000'000ll)
            return false;
        alpha = it->second.alpha;
        fix = it->second.fix;
        return true;
    }
    std::lock_guard<std::mutex> lock(g_texBlendMutex);
    auto it = g_texBlend.find(name);
    if (it == g_texBlend.end() || nowNs() - it->second.ns > 2'000'000'000ll)
        return false;
    alpha = it->second.alpha;
    fix = it->second.fix;
    return true;
}

int64_t sinceNs7612 = -1; // port 7612: (window thread) PC time since the last model drawn with the fog on, at the last ask
int64_t ps2xLibrwFogSince7612() { return sinceNs7612; }
bool ps2xLibrwPreviewFog(bool &on, uint32_t &colour, bool &colourSet)
{
    std::lock_guard<std::mutex> lock(g_drawMutex);
    on = g_fogOn && nowNs() - g_fogOnNs <= fogWindowNs7612(); // (sho patch 0192; port 7612)
    sinceNs7612 = g_fogOnNs != 0 ? nowNs() - g_fogOnNs : -1;
    colour = g_fogColour;
    colourSet = g_fogColourSet;
    return g_fogSeen;
}

bool ps2xLibrwPreviewLevelAlphaRef(uint32_t world, uint32_t &ref) // sho patch 0237
{
    std::lock_guard<std::mutex> lock(g_drawMutex);
    auto it = g_levelAlphaRef.find(world);
    if (it == g_levelAlphaRef.end() || it->second.ref == 0xFFFFFFFFu || nowNs() - it->second.ns > 1'000'000'000ll)
        return false;
    ref = it->second.ref;
    return true;
}

void ps2xLibrwPreviewDrawnWorlds(std::vector<uint32_t> &out, bool &everSeen)
{
    out.clear();
    const int64_t now = nowNs();
    std::lock_guard<std::mutex> lock(g_seenMutex);
    everSeen = g_seenAny;
    // sho patch 0138: the main camera's world only, while it's drawing one (the other cameras' worlds aren't seen
    // from this view); otherwise, as before, every world a camera drew in the last second
    if (g_mainWorld != 0u && now - g_mainWorldNs <= 1'000'000'000ll)
    {
        out.push_back(g_mainWorld);
        return;
    }
    for (auto it = g_seenWorlds.begin(); it != g_seenWorlds.end();)
    {
        if (now - it->second > 10'000'000'000ll)
            it = g_seenWorlds.erase(it); // not drawn for 10 s: forgotten
        else
        {
            if (now - it->second <= 1'000'000'000ll)
                out.push_back(it->first);
            ++it;
        }
    }
    std::sort(out.begin(), out.end());
}

std::string ps2xLibrwPreviewDarkZone() // sho patch 0218
{
    std::lock_guard<std::mutex> lock(g_seenMutex);
    return g_darkZone;
}

uint32_t ps2xLibrwPreviewDarkWorld() // sho patch 0216
{
    std::lock_guard<std::mutex> lock(g_seenMutex);
    return g_darkWorld != 0u && nowNs() - g_darkWorldNs <= 1'000'000'000ll ? g_darkWorld : 0u;
}
uint32_t ps2xLibrwPreviewDarkNormal9202() // port 9202: the normal level of the dark copy above (0: none)
{
    std::lock_guard<std::mutex> lock(g_seenMutex);
    return g_darkWorld != 0u && nowNs() - g_darkWorldNs <= 1'000'000'000ll ? g_darkNormal9202 : 0u;
}

// port 2500: PS2 BUG FIXES: a level's normals that disagree with the level's own shape are smoothed to it. The game's
// own data has walls whose stored normals point every which way: the sanitarium stairway's left wall by the red save
// sign (sa_1_eaststaircase, F9 of 11-22 12:46 / 12:52 AM) is a few big triangles whose corners face the torch so
// differently that the PS2's torch colour, 128 x min(1, 2 x N . -dir) per vertex (GS draw ALPHA 0x58), goes from 0 to
// 107 of 128 across one flat wall: most of the spot vanishes, or fades oddly, depending on where the torch points (on
// a real PS2 too: the tester saw it in the base game at some angles). With the fix, a vertex whose stored normal is more
// than PS2X_LIBRW_SMOOTH_WALLS_DEG (25) off the surface it sits on gets the surface's normal: the area-weighted mean
// of the triangles meeting at that point (welded across meshes at 1 cm) that face within 30 degrees of its own
// triangle, so a flat wall gets one normal and corners and edges stay sharp. Normals that already fit (curved, or bent
// by the artists by less than that) are kept. Levels only (the drawn level and the torch's dark copy, librw's drawing
// and the raylib preview alike: they share this converted world), never models. PS2 BUG FIXES off: the PS2's normals
// as they are. PS2X_LIBRW_SMOOTH_WALLS=1 / 0: on / off whatever the setting. F9: smooth_walls
bool ps2xPs2FixesOn(); // (ps2_runtime.cpp, sho patch 0156)
// port 14700 (PS2 BUG FIXES; 12-26: the rubble yard dark spot is "just like a hole in the geometry"): the town
// level (to_ca / to_ca_r) has a cliff panel and a road shard baked black and an L-shaped crack with no triangles at the
// collapsed pavement corner (and its copy by RubbleCam05), the same on the PS2 and PSP discs. The black corners take
// the lit level's colour next to them and the cracks get their missing triangles (native/ps2x_rubble_14700.c, plain C),
// once per converted level world, so every renderer draws the fixed world. Worlds without these spots are untouched.
// PS2X_14700_OFF=1, or PS2 BUG FIXES off: as the disc has it.
void ps2xLibrwRubbleFix14700(Ps2xLibrwPreviewWorld &w)
{
    static const bool off = []
    {
        const char *e = std::getenv("PS2X_14700_OFF");
        const bool o = e && e[0] == '1';
        std::fprintf(stderr, "[fixes] port 14700: rubble yard holes and black spots filled%s\n", o ? " - OFF" : "");
        return o;
    }();
    if (off || !ps2xPs2FixesOn() || w.meshes.empty())
        return;
    std::vector<Ps2xRubbleMesh14700> v(w.meshes.size());
    for (size_t i = 0; i < w.meshes.size(); ++i)
    {
        Ps2xLibrwPreviewMesh &m = w.meshes[i];
        const size_t n = m.pos.size() / 3u;
        Ps2xRubbleMesh14700 &r = v[i];
        r.texture = m.texture.c_str();
        r.pos = m.pos.data();
        r.uv = m.uv.size() >= n * 2u ? m.uv.data() : nullptr;
        r.rgba = m.rgba.size() >= n * 4u ? m.rgba.data() : nullptr;
        r.n = n;
        r.usable = (!m.seeThrough && m.prelit && r.rgba && n >= 3u) ? 1 : 0;
    }
    const int recoloured = ps2xRubble14700Recolor(v.data(), v.size());
    Ps2xRubbleTri14700 tris[16];
    const int made = ps2xRubble14700Fill(v.data(), v.size(), tris, 16);
    for (int t = 0; t < made; ++t) // (v's pointers aren't used past here: the vectors may grow)
    {
        Ps2xLibrwPreviewMesh &m = w.meshes[static_cast<size_t>(tris[t].mesh)];
        const size_t n = m.pos.size() / 3u;
        const bool hasUv = m.uv.size() >= n * 2u, hasNrm = m.nrm.size() == m.pos.size();
        m.pos.insert(m.pos.end(), tris[t].pos, tris[t].pos + 9);
        m.rgba.insert(m.rgba.end(), tris[t].rgba, tris[t].rgba + 12);
        if (hasUv)
            m.uv.insert(m.uv.end(), tris[t].uv, tris[t].uv + 6);
        if (hasNrm)
            for (int k = 0; k < 3; ++k)
                m.nrm.insert(m.nrm.end(), tris[t].nrm, tris[t].nrm + 3);
        ++w.triangles;
    }
    if (recoloured || made)
        std::fprintf(stderr, "[fixes] port 14700: world 0x%x: %d black corners recoloured, %d crack triangles added\n",
                     static_cast<unsigned>(w.guest), recoloured, made);
}
namespace
{
std::atomic<int> g_smoothWallsOn{-1};
std::atomic<size_t> g_smoothWallsChanged{0}, g_smoothWallsTotal{0};
}
void ps2xLibrwSmoothWallsStats(int &on, size_t &changed, size_t &total) // (F9)
{
    on = g_smoothWallsOn.load();
    changed = g_smoothWallsChanged.load();
    total = g_smoothWallsTotal.load();
}
#include "native/ps2x_smooth_12406.h" // port 12406
#include "native/ps2x_texnames_12416.h" // port 12416
void ps2xLibrwFloating15020(Ps2xLibrwPreviewWorld &w); // port 15020 (ps2_runtime.cpp)
void ps2xLibrwSmoothWalls(Ps2xLibrwPreviewWorld &w)
{
    static const int kEnv = []
    {
        const char *e = std::getenv("PS2X_LIBRW_SMOOTH_WALLS");
        return e && *e ? (*e != '0' ? 1 : 0) : -1;
    }();
    const bool on = kEnv >= 0 ? kEnv != 0 : ps2xPs2FixesOn();
    g_smoothWallsOn = on ? 1 : 0;
    if (!on)
        return;
    static const float kKeepCos = []
    {
        const char *e = std::getenv("PS2X_LIBRW_SMOOTH_WALLS_DEG");
        float deg = e && *e ? static_cast<float>(std::atof(e)) : 25.0f;
        deg = std::min(std::max(deg, 0.0f), 180.0f);
        return std::cos(deg * 3.14159265f / 180.0f);
    }();
    const float kSameFace = 0.866f; // 30 degrees
    if (ps2xSmooth12406On()) // port 12406: the same smoothing with a few big arrays (no small list per point)
    {
        std::vector<ShoSmoothMesh12406> ms(w.meshes.size());
        for (size_t mi = 0; mi < w.meshes.size(); ++mi)
        {
            Ps2xLibrwPreviewMesh &m = w.meshes[mi];
            ms[mi].pos = m.pos.data();
            ms[mi].nrm = m.nrm.size() == m.pos.size() ? m.nrm.data() : nullptr;
            ms[mi].floats = m.pos.size();
        }
        size_t changed = 0, total = 0;
        if (ps2xSmooth12406(ms.data(), ms.size(), kKeepCos, kSameFace, &changed, &total))
        {
            g_smoothWallsChanged = changed;
            g_smoothWallsTotal = total;
            std::fprintf(stderr, "[librw] PS2 BUG FIXES: %zu of %zu normals of level 0x%x smoothed to the wall they sit on (port 2500, 12406)\n",
                         changed, total, w.guest);
            return;
        }
    }
    struct Tri { float n[3]; float area; };
    std::vector<std::vector<Tri>> tris(w.meshes.size());
    // the triangles' winding: levels are drawn with back faces culled (0174), so it's one way all over; which way round
    // is taken from the stored normals, area-weighted over the whole level
    double vote = 0.0;
    for (size_t mi = 0; mi < w.meshes.size(); ++mi)
    {
        const Ps2xLibrwPreviewMesh &m = w.meshes[mi];
        const size_t nt = m.pos.size() / 9u;
        tris[mi].resize(nt);
        for (size_t t = 0; t < nt; ++t)
        {
            const float *p = &m.pos[t * 9u];
            const float a[3] = {p[3] - p[0], p[4] - p[1], p[5] - p[2]}, b[3] = {p[6] - p[0], p[7] - p[1], p[8] - p[2]};
            const float c[3] = {a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]};
            const float len = std::sqrt(c[0] * c[0] + c[1] * c[1] + c[2] * c[2]);
            Tri &tr = tris[mi][t];
            tr.area = 0.5f * len;
            for (int k = 0; k < 3; ++k)
                tr.n[k] = len > 1e-12f ? c[k] / len : 0.0f;
            if (len > 1e-12f && m.nrm.size() == m.pos.size())
            {
                const float *q = &m.nrm[t * 9u];
                vote += static_cast<double>(tr.area) * ((q[0] + q[3] + q[6]) * tr.n[0] + (q[1] + q[4] + q[7]) * tr.n[1] + (q[2] + q[5] + q[8]) * tr.n[2]);
            }
        }
    }
    const float wind = vote < 0.0 ? -1.0f : 1.0f;
    auto keyOf = [](const float *p)
    {
        const uint64_t x = static_cast<uint64_t>(static_cast<uint32_t>(std::lround(p[0] * 100.0f))) & 0x1FFFFFu;
        const uint64_t y = static_cast<uint64_t>(static_cast<uint32_t>(std::lround(p[1] * 100.0f))) & 0x1FFFFFu;
        const uint64_t z = static_cast<uint64_t>(static_cast<uint32_t>(std::lround(p[2] * 100.0f))) & 0x1FFFFFu;
        return x | (y << 21) | (z << 42); // (1 cm, +-10 km)
    };
    std::unordered_map<uint64_t, std::vector<std::pair<uint32_t, uint32_t>>> at; // point -> (mesh, triangle)
    for (size_t mi = 0; mi < w.meshes.size(); ++mi)
        for (size_t t = 0; t < tris[mi].size(); ++t)
            if (tris[mi][t].area > 1e-8f)
                for (size_t v = 0; v < 3; ++v)
                    at[keyOf(&w.meshes[mi].pos[t * 9u + v * 3u])].push_back({static_cast<uint32_t>(mi), static_cast<uint32_t>(t)});
    size_t changed = 0, total = 0;
    for (size_t mi = 0; mi < w.meshes.size(); ++mi)
    {
        Ps2xLibrwPreviewMesh &m = w.meshes[mi];
        if (m.nrm.size() != m.pos.size())
            continue;
        const std::vector<float> stored = m.nrm; // (each vertex judged on the game's own normals)
        for (size_t t = 0; t < tris[mi].size(); ++t)
        {
            const Tri &own = tris[mi][t];
            if (own.area <= 1e-8f)
                continue;
            for (size_t v = 0; v < 3; ++v)
            {
                const size_t vi = t * 9u + v * 3u;
                ++total;
                float s[3] = {0.0f, 0.0f, 0.0f};
                auto f = at.find(keyOf(&m.pos[vi]));
                if (f != at.end())
                    for (const auto &mt : f->second)
                    {
                        const Tri &o = tris[mt.first][mt.second];
                        if (o.n[0] * own.n[0] + o.n[1] * own.n[1] + o.n[2] * own.n[2] < kSameFace)
                            continue;
                        for (int k = 0; k < 3; ++k)
                            s[k] += o.area * o.n[k];
                    }
                const float sl = std::sqrt(s[0] * s[0] + s[1] * s[1] + s[2] * s[2]);
                if (sl <= 1e-12f)
                    continue;
                for (float &c : s)
                    c *= wind / sl;
                const float *q = &stored[vi];
                const float ql = std::sqrt(q[0] * q[0] + q[1] * q[1] + q[2] * q[2]);
                if (ql > 1e-6f && (q[0] * s[0] + q[1] * s[1] + q[2] * s[2]) / ql >= kKeepCos)
                    continue; // the stored normal fits the surface: kept
                for (size_t k = 0; k < 3; ++k)
                    m.nrm[vi + k] = s[k];
                ++changed;
            }
        }
    }
    g_smoothWallsChanged = changed;
    g_smoothWallsTotal = total;
    std::fprintf(stderr, "[librw] PS2 BUG FIXES: %zu of %zu normals of level 0x%x smoothed to the wall they sit on (port 2500)\n",
                 changed, total, w.guest);
}

#if !defined(PS2X_HAS_LIBRW)

namespace { void wait6908(uint32_t) {} } // port 6908 (no helper thread without librw)
namespace { void noteWorldShown7606() {} } // port 7606
bool ps2xLibrwPreconvertWait7606() { return false; } // port 7606 (no librw: nothing to pre-convert)
bool ps2xLibrwOpenOnWindow(void *) { return false; } // (sho-decomp-clean port 2100)
void ps2xLibrwOff6622() {}                            // (port 6622)
bool ps2xLibrwGl3Started() { return false; }           // (port 2101)
bool ps2xLibrwWants(uint32_t, uint32_t) { return false; }
bool ps2xLibrwBeforeCall(uint8_t *, uint32_t, uint32_t, uint32_t, const uint32_t *) { return false; }
void ps2xLibrwResumedAt(uint8_t *, uint32_t, uint32_t, uint32_t) {}
void ps2xLibrwAfterCall(uint8_t *, uint32_t, uint32_t) {}
bool ps2xLibrwPreviewWorlds(std::vector<std::shared_ptr<const Ps2xLibrwPreviewWorld>> &out)
{
    out.clear();
    return false;
}
std::shared_ptr<const Ps2xLibrwPreviewTexture> ps2xLibrwPreviewTexture(const std::string &) { return nullptr; }
void ps2xLibrwRamReport5605(char *out, int size) { if (out && size > 0) *out = 0; } // port 5605
void ps2xLibrwObjectDestroyed5612(const uint8_t *, int, uint32_t) {} // port 5612
bool ps2xLibrwPreviewTextureLive5609(const std::string &, const void *) { return false; } // port 5609
uint64_t ps2xLibrwPreviewSerial() { return 0; }
bool ps2xLibrwPreviewModels(std::vector<Ps2xLibrwPreviewModel> &out, Ps2xLibrwPreviewModelStats &stats)
{
    out.clear();
    stats = Ps2xLibrwPreviewModelStats{};
    return false;
}
bool ps2xLibrwPreviewScreenModels(std::vector<Ps2xLibrwPreviewModel> &out, Ps2xLibrwPreviewScreenView &view) // sho patch 0252
{
    out.clear();
    view = Ps2xLibrwPreviewScreenView{};
    return false;
}
bool ps2xLibrwOffscreenPictures4439(uint64_t, std::vector<Ps2xLibrwOffscreenPicture4439> &out) // port 4439
{
    out.clear();
    return false;
}

#else

using namespace rw;

namespace
{
enum class Kind
{
    Clump,
    World,
    TexDict
};
const char *kindName(Kind k) { return k == Kind::Clump ? "clump" : k == Kind::World ? "world" : "texture dictionary"; }
uint32_t kindChunk(Kind k) { return k == Kind::Clump ? 0x10u : k == Kind::World ? 0x0Bu : 0x16u; }

struct Capture
{
    bool active = false;
    Kind kind = Kind::Clump;
    uint32_t stream = 0;
    bool fromMemory = false;    // the whole chunk was copied at the call (memory stream)
    std::vector<uint8_t> bytes; // the chunk with its header (memory) or what was read during the call (other)
    uint32_t readDest = 0;      // the RwStreamRead in progress on this stream: where and how much
    uint32_t readLen = 0;
    bool inRead = false;
    uint32_t streamType = 0;
    uint32_t streamWords[8] = {};
    int reads = 0, skips = 0, lateReads = 0; // lateReads: reads that waited (picked up at the next stream event)
    uint32_t skipped = 0;
    std::vector<uint8_t> stage, covered; // the read in progress: bytes inflate wrote into it, as written
    uint32_t inflZ = 0, inflOut = 0;     // the inflate in progress (its z_stream and next_out before it)
    uint32_t caught = 0;                 // bytes of waited reads taken from inflate
    uint32_t readRet = 0, readSp = 0;    // sho patch 0124: where the read in progress returns to, and its sp
    int atReturn = 0;                    // sho patch 0124: waited reads taken when they got back to their caller
    uint32_t head12422 = 0;              // port 12422: room kept at the front of bytes for the chunk header (0 or 12)
};

// port 12422: a stream load's read bytes are gathered behind 12 bytes kept for the chunk header, in a list that starts
// at 64 KB, so the finished chunk is handed over as it is (no second copy, no list regrown from nothing for every
// load). PS2X_12422_OFF=1: gathered from empty and copied behind a new header, as before.
static bool ps2xOn12422()
{
    static const bool on = [] {
        const char *e = std::getenv("PS2X_12422_OFF");
        return !(e && e[0] == '1');
    }();
    return on;
}

// what step 2 draws from: the librw objects made for one guest object
struct Converted
{
    Kind kind = Kind::Clump;
    std::vector<Clump *> clumps; // a clump: one; a world: one per native sector
    TexDictionary *txd = nil;
    bool plain = false;   // sho patch 0123: a world with nothing to draw (the collision world)
    uint64_t serial = 0;  // sho patch 0123: when it was stored
    std::vector<int32> streamVerts; // sho patch 0141: a clump's atomics' vertex counts as read (librw's list order)
};
uint64_t g_serial = 0; // sho patch 0123: bumped whenever g_objects changes
size_t g_dropped5612[3] = {0u, 0u, 0u}; // port 5612: models, levels, dictionaries let go once the game destroyed them
size_t g_keptShared5612 = 0u;     // port 5612: models kept because a clone shares their geometry

std::mutex g_mutex;
Capture g_cap;
// port 6906: LOADS CONVERTED BEHIND THE GAME (12-06 after 6904/6905: "the doors and outside is still doing it";
// his idea: loading should happen in the background). The 12-06 laptop log: at every door and as town streams in,
// one window frame of 80-120 ms, the game held up ~90 ms ("[SPU2] port 5206: the sound played on by itself for 92 ms
// ... while the game was held up"), the sound running dry and the picture standing still. Each model, level and
// texture dictionary the game read was turned into librw objects right there, on the game thread, under the bridge's
// lock (a level: 630 KB, 11,673 vertices), and the window waited on the same lock every frame (the serial, the
// frame's models). Now the game thread only keeps the bytes it read (and what of the game's own objects has to be read
// at once: a model's atomics, a dictionary's raster names) and hands them to a helper thread, which converts them in
// the order read, a model the game lets go removed in its turn. The window sees a new serial only once the helper has
// nothing left to do, and the frame's models, while the helper holds the lock, are last frame's. The game's capture
// of the stream has a lock of its own. "[librw] port 6906:" lines say how long the conversions took. PS2X_6906_OFF=1:
// on the game thread as before
bool on6906()
{
    static const bool v = [] { const char *e = std::getenv("PS2X_6906_OFF"); return !(e && *e == '1'); }();
    return v;
}
std::mutex g_capMutex6906;
std::mutex &capMutex6906() { return on6906() ? g_capMutex6906 : g_mutex; }
std::atomic<uint64_t> g_shownSerial6906{0};
// port 6907: EACH LOAD SHOWN AS SOON AS IT IS READY (12-06 after 6906: doors cut at once, "no fading in and then
// back out"; outdoors "the background fog blinks black and also catches up on frames"; town itself smooth now, worst
// window frame 5-7 ms). 6906 showed the window a new serial only once its helper had nothing left to do, and a door's
// or a town part's loads come in a run of 20-50 (12-06 log: 42 loads in 30 s, the level 71-117 ms), so the new room's
// fade-in and the fog played over a level the window didn't have yet, and it came in all at once at the end. Now the
// helper, after each load, makes the level's triangle lists and the dictionary's pictures itself (what the window
// made, under the same lock, the first time it asked), shows the window the new serial at once, and before it starts
// the next load gives the window up to 40 ms to take it (one or two of its frames), so the window doesn't wait on a
// conversion. PS2X_6907_OFF=1: as 6906
bool on6907()
{
    static const bool v = [] { const char *e = std::getenv("PS2X_6907_OFF"); return !(e && *e == '1'); }();
    return v;
}
// port 6908: THE GAME WAITS FOR A LOAD ONLY WHERE IT DRAWS IT (12-06 after 6907: doors still cut at once, the
// outside's fog blinks black and catches up; "the loading is supposed to be like leaving Alchemilla through the back
// door"). On the PS2 a loaded model / level / dictionary is ready to draw the moment its read returns: the disc data is
// already in the GS's form. 6906 converts ours on a helper thread, so for a while after its read the game drew things
// librw didn't have yet: a door's room faded in as nothing (the fade went by over black) and a town piece streamed in
// left a black hole in the fog until it was converted. Now each load's addresses (a level, a model's geometries, a
// dictionary's rasters) are noted as it is queued; when the game draws one of them before the helper has done it
// (AtomicDefaultRenderCallBack, RpWorldRender, Im3D with its raster), the game waits for that one load, at most 300 ms,
// and the helper skips 6907's wait for the window meanwhile. Loads the game hasn't drawn yet stay behind the game
// (the town's pieces are read well before they are seen), so nothing waits that didn't have to.
// PS2X_6908_OFF=1: as 6907
bool on6908()
{
    static const bool v = [] { const char *e = std::getenv("PS2X_6908_OFF"); return !(e && *e == '1'); }();
    return v;
}
std::atomic<uint64_t> g_doneSeq6908{0};  // the last job the helper finished
std::atomic<int> g_pending6908{0};       // entries in g_need6908 (a quick check without the lock)
std::atomic<int> g_gameWaits6908{0};     // the game thread is waiting for the helper
thread_local bool t_helper6907 = false;            // (the helper thread itself)
bool on8116();                                      // port 8116 (below)
void prebuildModels8116(uint32_t clump);
std::atomic<uint64_t> g_windowSerial6907{0};       // the serial the window last took its levels at
std::unordered_map<uint32_t, Converted> g_objects;
// sho patch 0141: a guest RpGeometry -> the converted clump holding it and which of its atomics (librw's list order),
// so an atomic the game draws (or a copy of it: RpClumpClone shares the geometry) finds its model
struct GeoRef
{
    uint32_t clump = 0;
    uint64_t serial = 0;
    int index = -1;
    int32 numVerts = -1; // as read (the guest geometry's numVertices)
};
std::unordered_map<uint32_t, GeoRef> g_geoMap;
bool g_started = false;
bool g_failed = false;
int g_logged[3] = {0, 0, 0};
struct Totals
{
    int loads = 0, failed = 0, atomics = 0, ps2 = 0, unknownLayout = 0, verts = 0, tris = 0, textures = 0;
} g_tot[3];

bool enabled()
{
    static const bool on = []
    {
        const char *e = std::getenv("PS2X_LIBRW");
        return !(e && e[0] == '0');
    }();
    return on && !g_failed;
}

uint32_t U32(const uint8_t *p)
{
    uint32_t v;
    std::memcpy(&v, p, 4);
    return v;
}
float F32(const uint8_t *p)
{
    float v;
    std::memcpy(&v, p, 4);
    return v;
}
void Put32(std::vector<uint8_t> &o, uint32_t v)
{
    uint8_t b[4];
    std::memcpy(b, &v, 4);
    o.insert(o.end(), b, b + 4);
}
void PutF(std::vector<uint8_t> &o, float v)
{
    uint32_t u;
    std::memcpy(&u, &v, 4);
    Put32(o, u);
}
void PutChunk(std::vector<uint8_t> &o, uint32_t id, const std::vector<uint8_t> &body, uint32_t stamp)
{
    Put32(o, id);
    Put32(o, (uint32_t)body.size());
    Put32(o, stamp);
    o.insert(o.end(), body.begin(), body.end());
}
struct Chunk
{
    uint32_t id, size, stamp;
    const uint8_t *body;
};
bool ReadChunk(const uint8_t *p, const uint8_t *end, Chunk &c)
{
    if (p + 12 > end)
        return false;
    c.id = U32(p);
    c.size = U32(p + 4);
    c.stamp = U32(p + 8);
    c.body = p + 12;
    return c.size <= (uint32_t)(end - c.body);
}

// sho patch 0211: RpDMorph's geometry data (plugin 0x122), which librw doesn't know: the faces' delta targets
// (CPlayerBehaviour.Travis's head: 587 vertices, 12 targets Travis_Eyes_Open, _Oat, _Cage, _Wet, _Bump, _Size,
// _Frown, _Smile, _Blink, _RaiseRightEye, _Fave, _RaiseLeftEye). Stream: the target count, then per target its name
// (length + bytes), lock flags (2 positions, 0x10 normals), a word, the RLE's length, the points' count, the RLE
// (a byte per run: bit 7 set = that many vertices have a delta, clear = that many don't), the position deltas, the
// normal deltas and a bounding sphere. Kept per vertex (zeros where none), for the posing below.
struct DMorphData
{
    int32 numVerts = 0;
    bool native = false; // read for a PS2-native geometry: its vertices are in another order once un-instanced
    std::vector<std::vector<float>> dv, dn; // per target: 3 floats per vertex
};
int32 g_dmorphOffset = -1;
DMorphData *&dmorphOf(void *geo) { return *PLUGINOFFSET(DMorphData *, geo, g_dmorphOffset); }
void *createDMorph(void *o, int32, int32)
{
    dmorphOf(o) = nullptr;
    return o;
}
void *destroyDMorph(void *o, int32, int32)
{
    delete dmorphOf(o);
    dmorphOf(o) = nullptr;
    return o;
}
void *copyDMorph(void *dst, void *src, int32, int32)
{
    dmorphOf(dst) = dmorphOf(src) ? new DMorphData(*dmorphOf(src)) : nullptr;
    return dst;
}
Stream *readDMorph(Stream *stream, int32 len, void *object, int32, int32)
{
    if (len <= 0 || len > (64 << 20))
        return stream;
    std::vector<uint8_t> b(static_cast<size_t>(len));
    if (stream->read8(b.data(), static_cast<uint32>(len)) != static_cast<uint32>(len))
        return stream;
    Geometry *g = static_cast<Geometry *>(object);
    const int32 nv = g->numVertices;
    // port 7606: a block model_cache wrote (the targets as kept, per vertex)
    if (b.size() >= 16u && U32(b.data()) == 0x4D443637u)
    {
        const uint32_t n = U32(b.data() + 4), verts = U32(b.data() + 8), native = U32(b.data() + 12);
        const size_t per = size_t(verts) * 12u;
        if (n == 0u || n > 32u || static_cast<int32>(verts) != nv || b.size() != 16u + size_t(n) * 2u * per)
            return stream;
        std::unique_ptr<DMorphData> d(new DMorphData);
        d->numVerts = nv;
        d->native = native != 0u;
        const uint8_t *q = b.data() + 16;
        for (uint32_t t = 0; t < n; ++t)
        {
            std::vector<float> dv(size_t(verts) * 3u), dn(size_t(verts) * 3u);
            std::memcpy(dv.data(), q, per);
            std::memcpy(dn.data(), q + per, per);
            q += 2u * per;
            d->dv.push_back(std::move(dv));
            d->dn.push_back(std::move(dn));
        }
        delete dmorphOf(object);
        dmorphOf(object) = d.release();
        return stream;
    }
    size_t p = 0;
    auto u32 = [&](uint32_t &v) -> bool
    {
        if (p + 4u > b.size())
            return false;
        std::memcpy(&v, &b[p], 4);
        p += 4u;
        return true;
    };
    uint32_t n = 0;
    if (!u32(n) || n == 0u || n > 32u || nv <= 0)
        return stream;
    std::unique_ptr<DMorphData> d(new DMorphData);
    d->numVerts = nv;
    d->native = g->instData != nil || (g->flags & Geometry::NATIVE) != 0;
    for (uint32_t t = 0; t < n; ++t)
    {
        uint32_t nameLen = 0, flags = 0, word = 0, nRle = 0, nPts = 0;
        if (!u32(nameLen) || nameLen > 256u || p + nameLen > b.size())
            return stream;
        p += nameLen;
        if (!u32(flags) || !u32(word) || !u32(nRle) || !u32(nPts) || (flags & ~0x12u) != 0u || p + nRle > b.size())
            return stream; // (another layout: left out)
        const uint8_t *rle = &b[p];
        p += nRle;
        const size_t need = ((flags & 2u) ? 12u * nPts : 0u) + ((flags & 0x10u) ? 12u * nPts : 0u) + 16u;
        if (p + need > b.size())
            return stream;
        const uint8_t *pos = (flags & 2u) ? &b[p] : nullptr;
        const uint8_t *nrm = (flags & 0x10u) ? &b[p + ((flags & 2u) ? 12u * nPts : 0u)] : nullptr;
        p += need;
        std::vector<float> dv(static_cast<size_t>(nv) * 3u, 0.0f), dn(static_cast<size_t>(nv) * 3u, 0.0f);
        int32 vi = 0;
        uint32_t k = 0;
        for (uint32_t r = 0; r < nRle; ++r)
        {
            const int32 run = rle[r] & 0x7F;
            if (!(rle[r] & 0x80u))
            {
                vi += run;
                continue;
            }
            for (int32 q = 0; q < run; ++q, ++vi, ++k)
            {
                if (vi >= nv || k >= nPts)
                    return stream; // (doesn't fit this geometry)
                if (pos)
                    std::memcpy(&dv[static_cast<size_t>(vi) * 3u], pos + k * 12u, 12);
                if (nrm)
                    std::memcpy(&dn[static_cast<size_t>(vi) * 3u], nrm + k * 12u, 12);
            }
        }
        d->dv.push_back(std::move(dv));
        d->dn.push_back(std::move(dn));
    }
    delete dmorphOf(object);
    dmorphOf(object) = d.release();
    return stream;
}
// port 7606: written for model_cache (the game's own form isn't kept): magic, target count, vertex count, native,
// then per target the position and normal deltas of every vertex
int32 sizeDMorph7606(void *object, int32, int32)
{
    const DMorphData *d = dmorphOf(object);
    if (!on7606() || !d || d->dv.empty() || d->dv.size() != d->dn.size())
        return 0;
    return static_cast<int32>(16u + d->dv.size() * 2u * size_t(d->numVerts) * 12u);
}
Stream *writeDMorph7606(Stream *stream, int32, void *object, int32, int32)
{
    const DMorphData *d = dmorphOf(object);
    stream->writeU32(0x4D443637u);
    stream->writeU32(static_cast<uint32>(d->dv.size()));
    stream->writeU32(static_cast<uint32>(d->numVerts));
    stream->writeU32(d->native ? 1u : 0u);
    for (size_t t = 0; t < d->dv.size(); ++t)
    {
        stream->write8(d->dv[t].data(), static_cast<uint32>(size_t(d->numVerts) * 12u));
        stream->write8(d->dn[t].data(), static_cast<uint32>(size_t(d->numVerts) * 12u));
    }
    return stream;
}
void registerDMorphPlugin()
{
    g_dmorphOffset = Geometry::registerPlugin(sizeof(DMorphData *), 0x122, createDMorph, destroyDMorph, copyDMorph);
    Geometry::registerPluginStream(0x122, readDMorph, writeDMorph7606, sizeDMorph7606); // (port 7606: written)
}

// ---- engine
void attachPlugins()
{
    // the set the PC port uses (pc/viewer.cpp ViewerAttachPlugins)
    ps2::registerPDSPlugin(40);
    ps2::registerPluginPDSPipes();
    registerMeshPlugin();
    registerNativeDataPlugin();
    registerAtomicRightsPlugin();
    registerMaterialRightsPlugin();
    xbox::registerVertexFormatPlugin();
    registerSkinPlugin();
    registerDMorphPlugin(); // sho patch 0211
    registerUserDataPlugin();
    registerHAnimPlugin();
    registerMatFXPlugin();
    registerUVAnimPlugin();
    ps2::registerADCPlugin();
}

// a material's texture: just its name for now (no raster -- the null backend can't make one)
Texture *namedTexture(const char *name, const char *mask)
{
    Texture *t = Texture::create(nil);
    if (!t)
        return nil;
    std::strncpy(t->name, name, 32);
    if (mask)
        std::strncpy(t->mask, mask, 32);
    return t;
}

#if defined(PS2X_LIBRW_GL3)
// (sho-decomp-clean port 2100) raylib's state as it set it up (rlglInit), put back after librw's start set its own
void restoreHostGlState()
{
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindBuffer(GL_UNIFORM_BUFFER, 0);
    glUseProgram(0);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, 0);
    glDisable(GL_STENCIL_TEST);
    glDisable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glDepthMask(GL_TRUE);
    glEnable(GL_BLEND);
    glBlendEquation(GL_FUNC_ADD);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glFrontFace(GL_CCW);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
}
#endif

// window: (port 2100, GL3 build) the game's GLFWwindow (port 6601: or SDL_Window), its context current on this thread; the game's threads
// pass nil and only get what the main thread started
bool start(void *window = nullptr)
{
    if (g_started)
        return true;
#if defined(PS2X_LIBRW_GL3)
    static bool tried = false;
    if (!window || tried)
        return false; // started (or not) once, on the main thread
    tried = true;
#endif
    static MemoryFunctions s_mem5910 = {ps2xRwMalloc5910, ps2xRwRealloc5910, ps2xRwFree5910, nullptr, nullptr};
    static const bool s_off5910 = [] { const char *e = std::getenv("PS2X_5910_OFF"); return e && e[0] == '1'; }();
    if (!Engine::init(s_off5910 ? nullptr : &s_mem5910)) // port 5910: librw's own mallocs counted for the where line
        return false;
    attachPlugins();
#if defined(PS2X_LIBRW_GL3)
#if defined(LIBRW_SDL3)
    static SDL_Window *s_window = nullptr; // (librw keeps a pointer to it) port 6601: the game's SDL3 window
    s_window = static_cast<SDL_Window *>(window);
#else
    static GLFWwindow *s_window = nullptr; // (librw keeps a pointer to it)
    s_window = static_cast<GLFWwindow *>(window);
#endif
    gl3::ps2xAdoptWindow = 1;
#if defined(PS2X_GLGPU)
    if (ps2x::glgpu::running()) // port 6625: RENDERER VULKAN: librw's OpenGL answered on SDL_GPU (no OpenGL context)
        gl3::ps2xGetProc = ps2x::glgpu::getProc;
    else if (ps2x::gfxvk::on()) // port 8503: native VULKAN: librw's OpenGL answered by the shared renderer base on Vulkan
        gl3::ps2xGetProc = pxrGlProc;
#endif
    if (pxrGlBaseOn10510()) // port 10510: OPENGL through the shared base too: librw's OpenGL answered by its front end
        gl3::ps2xGetProc = pxrGlProc;
    EngineOpenParams params{};
    params.window = &s_window;
    params.width = 0;
    params.height = 0;
    params.windowtitle = "sho";
    const auto t0 = std::chrono::steady_clock::now();
    const bool ok = Engine::open(&params) && Engine::start();
    const long long ms =
        std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - t0).count();
    if (!ok)
    {
        std::cerr << "[librw] couldn't start librw's OpenGL 3 backend on the window (" << ms << " ms)" << std::endl;
        return false;
    }
    restoreHostGlState();
    const char *ver = reinterpret_cast<const char *>(glGetString(GL_VERSION));
    const char *gpu = reinterpret_cast<const char *>(glGetString(GL_RENDERER));
    std::cerr << "[librw] OpenGL 3 backend started on the game's window in " << ms << " ms (GL " << gl3::gl3Caps.glversion
              << ", " << (ver ? ver : "?") << ", " << (gpu ? gpu : "?") << "): it draws nothing yet (port 2100)"
              << std::endl;
#else
    if (!Engine::open(nil) || !Engine::start())
        return false;
#endif
    // materials name their textures; the dictionaries are separate loads, so a texture is a named placeholder
    // here (step 2 finds it in the dictionaries by name)
    Texture::readCB = namedTexture;
    g_started = true;
    std::cerr << "[librw] started (librw " << std::hex << version << std::dec
#if defined(PS2X_LIBRW_GL3)
              << ", OpenGL 3 backend, nothing drawn by it yet"
#else
              << ", no graphics backend yet"
#endif
              << "): the game's models, worlds and textures are converted as they load"
              << std::endl;
    return true;
}

// ---- PS2 geometry -> plain geometry (pc/viewer.cpp)
// librw's PS2 un-instancer asserts when a mesh's VIF data doesn't have the unpacks its material pipeline expects;
// this walks the data the same way (ps2::MatPipeline::collectData) and says whether it would get through.
uint32 PS2AttribSize(uint32 unpack)
{
    static const uint32 size[] = {32, 16, 8, 16};
    return ((unpack >> 26 & 3) + 1) * size[unpack >> 24 & 3] / 8;
}

bool PS2MeshFits(ps2::MatPipeline *pipe, Geometry *g, Mesh *m, ps2::InstanceData *inst)
{
    const uint32 AT_RW_ = 0x6;
    uint32 broken = 0;
    for (auto *a : pipe->attribs)
        if (a && (a->attrib & AT_RW_))
            broken++;
    uint32 numBatches, batch, last;
    bool strip = g->meshHeader->flags == MeshHeader::TRISTRIP;
    if (strip)
    {
        if (pipe->triStripCount <= 2 || m->numIndices < 2)
            return false;
        numBatches = (m->numIndices - 2) / (pipe->triStripCount - 2);
        batch = pipe->triStripCount;
        last = (m->numIndices - 2) % (pipe->triStripCount - 2);
        if (last)
        {
            numBatches++;
            last += 2;
        }
    }
    else
    {
        if (pipe->triListCount == 0)
            return false;
        numBatches = (m->numIndices + pipe->triListCount - 1) / pipe->triListCount;
        batch = pipe->triListCount;
        last = m->numIndices % pipe->triListCount;
    }
    if (last == 0)
        last = batch;
    uint32 *p = (uint32 *)inst->data;
    uint32 *end = (uint32 *)(inst->data + inst->dataSize);
    if (broken == 0)
        p += 4;
    for (uint32 j = 0; j < numBatches; j++)
    {
        uint32 nverts = j < numBatches - 1 ? batch : last;
        for (auto *a : pipe->attribs)
            if (a && (a->attrib & AT_RW_))
                p += 8;
        if (broken)
            p += 4;
        for (auto *a : pipe->attribs)
        {
            if (!a || (a->attrib & AT_RW_))
                continue;
            p += 4;
            if (p > end || (p[-1] & 0xff004000) != a->attrib)
                return false;
            p += ((PS2AttribSize(a->attrib) * nverts + 15) >> 4) * 4;
            if (p > end)
                return false;
        }
        p += 4;
    }
    return true;
}

ps2::MatPipeline *PS2MeshPipe(Atomic *a, Mesh *m)
{
    ps2::ObjPipeline *op = (ps2::ObjPipeline *)a->pipeline;
    ps2::MatPipeline *mp = op && op->groupPipeline ? op->groupPipeline : (ps2::MatPipeline *)m->material->pipeline;
    return mp ? mp : ps2::defaultMatPipe;
}

// true when every mesh will un-instance; otherwise tries the stock skin / default pipelines and a copy with the
// batch size found in the data, and gives up if none fits
thread_local std::vector<std::pair<Material *, Pipeline *>> t_matRestore9614; // port 9614: materials' pipelines to put back
bool PS2FixPipelines(Atomic *a)
{
    Geometry *g = a->geometry;
    ps2::InstanceDataHeader *h = (ps2::InstanceDataHeader *)g->instData;
    auto allFit = [&]()
    {
        for (uint32 i = 0; i < h->numMeshes; i++)
            if (!PS2MeshFits(PS2MeshPipe(a, &g->meshHeader->getMeshes()[i]), g, &g->meshHeader->getMeshes()[i],
                             &h->instanceMeshes[i]))
                return false;
        return true;
    };
    if (allFit())
        return true;
    ObjPipeline *candidates[] = {skinGlobals.pipelines[PLATFORM_PS2], engine->driver[PLATFORM_PS2]->defaultPipeline,
                                 matFXGlobals.pipelines[PLATFORM_PS2]};
    ObjPipeline *orig = a->pipeline;
    std::vector<Pipeline *> matPipes;
    for (uint32 i = 0; i < h->numMeshes; i++)
        matPipes.push_back(g->meshHeader->getMeshes()[i].material->pipeline);
    for (ObjPipeline *c : candidates)
    {
        if (!c)
            continue;
        a->pipeline = c;
        for (uint32 i = 0; i < h->numMeshes; i++)
            g->meshHeader->getMeshes()[i].material->pipeline = nil;
        if (allFit())
            return true;
    }
    // sho patch 0097: the batch size and the position format from the data: the count of the position unpack (to VU
    // address 0) -- V3-32 (0x68), or V4-32 (0x6C: this game's world sectors and some models carry xyz + a w that
    // librw reads as the ADC flag, with librw's XYZW attribute)
    uint32 observed = 0, posUnpack = 0x68;
    // port 4428: the batch size is the LARGEST first batch of the meshes, not the first mesh's. A mesh shorter than a
    // batch is one short batch, so taking mesh 0's count made the batch too small whenever the sector's first mesh was
    // short, and every longer mesh then failed: the whole sector was left out. PSP ROOMS levels (geo_port, batch 50)
    // hit it: the hospital women's bathroom (ho_1_womensroom) kept 2 of 7 sectors, 237 of ~3,000 triangles, so the
    // room was black. The largest first batch is the real size when any mesh is split, and fits every mesh when none
    // is. PS2X_4428_OFF=1: mesh 0's, as before
    static const bool kOld4428 = []
    {
        const char *e = std::getenv("PS2X_4428_OFF");
        return e && *e == '1';
    }();
    for (uint32 i = 0; i < h->numMeshes && (kOld4428 ? !observed : true); i++)
    {
        uint32 *w = (uint32 *)h->instanceMeshes[i].data;
        uint32 n = h->instanceMeshes[i].dataSize / 4;
        for (uint32 k = 3; k < n && k < 256; k += 4)
        {
            const uint32 op = (w[k] >> 24) & 0x6F;
            if ((w[k] & 0x60000000) == 0x60000000 && (w[k] & 0x3FF) == 0 && (op == 0x68 || op == 0x6C))
            {
                const uint32 got = (w[k] >> 16) & 0xFF;
                if (kOld4428 || got > observed)
                {
                    observed = got;
                    posUnpack = op;
                }
                break;
            }
        }
    }
    if (observed >= 3)
    {
        static std::map<std::pair<void *, uint32>, ObjPipeline *> clones;
        ps2::MatPipeline *bases[] = {((ps2::ObjPipeline *)skinGlobals.pipelines[PLATFORM_PS2])->groupPipeline,
                                     ps2::defaultMatPipe, (ps2::MatPipeline *)ps2::getPDSPipe(0x11001),
                                     (ps2::MatPipeline *)ps2::getPDSPipe(0x1100b)};
        for (ps2::MatPipeline *b : bases)
        {
            if (!b)
                continue;
            ObjPipeline *&op = clones[{(void *)b, observed | (posUnpack << 16)}];
            if (!op)
            {
                ps2::MatPipeline *mp = ps2::MatPipeline::create();
                for (int k = 0; k < 10; k++)
                    mp->attribs[k] = b->attribs[k];
                const bool xyzw = posUnpack == 0x6C && mp->attribs[0] == &ps2::attribXYZ;
                if (xyzw)
                    mp->attribs[0] = &ps2::attribXYZW;
                mp->pluginID = b->pluginID;
                mp->pluginData = b->pluginData;
                mp->inputStride = b->inputStride;
                mp->triStripCount = observed;
                mp->triListCount = observed / 3 * 3;
                mp->vifOffset = mp->inputStride * observed;
                mp->instanceCB = b->instanceCB;
                mp->uninstanceCB = b->uninstanceCB;
                mp->preUninstCB = b->preUninstCB;
                mp->postUninstCB = b->postUninstCB;
                if (xyzw)
                {
                    // librw's generic callbacks read XYZW (and allocate the ADC flags it carries)
                    mp->uninstanceCB = ps2::genericUninstanceCB;
                    if (!mp->preUninstCB)
                        mp->preUninstCB = ps2::genericPreCB;
                }
                ps2::ObjPipeline *o = ps2::ObjPipeline::create();
                o->pluginID = orig ? orig->pluginID : 0;
                o->pluginData = orig ? orig->pluginData : 0;
                o->groupPipeline = mp;
                op = o;
            }
            a->pipeline = op;
            if (allFit())
                return true;
        }
    }
    // port 9614 (12-17 1:28 AM CT: with PSP GEOMETRY on "the staffroom goes black and part of the butcher shop
    // still goes black"). geo_port puts the PSP's extra props into the PS2 room's own world sector, so one sector holds
    // meshes made with different batch sizes / layouts (the PS2's and geo_port's). Every try above gives the whole
    // sector ONE layout, so none fitted every mesh and the sector was left out: ho_1_stafflounge's level 0 of 1
    // sectors ("1 with a vertex layout librw doesn't read", 0 triangles: the room black), to_butchershopback 1 of 4.
    // Now, when that happens, each mesh gets its own layout: its material's pipeline (librw's PS2 un-instance reads
    // the material's when the atomic's has none), from the same bases with the batch size and position format found
    // in THAT mesh's data. The materials' pipelines are put back after the un-instance (t_matRestore9614).
    // PS2X_9614_OFF=1: the sector left out, as before
    static const bool kOn9614 = []
    {
        const char *e = std::getenv("PS2X_9614_OFF");
        const bool on = !(e && *e == '1');
        std::fprintf(stderr, "[librw] port 9614: a level sector whose meshes have different layouts (PSP GEOMETRY) read mesh by mesh (PS2X_9614_OFF=1: left out)%s\n", on ? "" : " - OFF");
        return on;
    }();
    if (kOn9614 && !Skin::get(g))
    {
        static ps2::ObjPipeline *s_byMat9614 = nullptr; // an object pipeline with no group pipeline: each mesh its material's
        static std::map<uint32, ps2::MatPipeline *> s_mats9614[4];
        if (!s_byMat9614)
        {
            s_byMat9614 = ps2::ObjPipeline::create();
            s_byMat9614->groupPipeline = nil;
            s_byMat9614->pluginID = orig ? orig->pluginID : 0;
            s_byMat9614->pluginData = orig ? orig->pluginData : 0;
        }
        ps2::MatPipeline *bases9614[] = {ps2::defaultMatPipe, ((ps2::ObjPipeline *)skinGlobals.pipelines[PLATFORM_PS2])->groupPipeline,
                                         (ps2::MatPipeline *)ps2::getPDSPipe(0x11001), (ps2::MatPipeline *)ps2::getPDSPipe(0x1100b)};
        a->pipeline = s_byMat9614;
        bool all = true;
        // port 9616 (12-17 2:01 AM CT after 9615: "The staff room is fixed the butcher room is not"; the log still
        // had to_butchershopback's "1 with a vertex layout librw doesn't read"): geo_port's PSP props can use the same
        // material (the same texture) as one of the PS2 room's own meshes, and librw's un-instance reads a mesh's layout
        // from its MATERIAL, so the two meshes could not have different ones and the whole sector was left out again.
        // Now a mesh whose material an earlier mesh already set to a layout that doesn't fit it gets its own copy of
        // the material (same texture, colour, plugins; added to the geometry's material list). A mesh that fits nothing
        // is described once in the log. PS2X_9616_OFF=1: as 9614
        static const bool kOn9616 = []
        {
            const char *e = std::getenv("PS2X_9616_OFF");
            const bool on = !(e && *e == '1');
            std::fprintf(stderr, "[librw] port 9616: a level mesh sharing its material with a mesh of another layout gets its own copy (PS2X_9616_OFF=1: as 9614)%s\n", on ? "" : " - OFF");
            return on;
        }();
        std::vector<Material *> set9616; // materials an earlier mesh of this sector already set
        for (uint32 i = 0; i < h->numMeshes && all; i++)
        {
            Mesh *m = &g->meshHeader->getMeshes()[i];
            ps2::InstanceData *inst = &h->instanceMeshes[i];
            if (kOn9616 && std::find(set9616.begin(), set9616.end(), m->material) != set9616.end())
            {
                if (PS2MeshFits((ps2::MatPipeline *)m->material->pipeline, g, m, inst))
                    continue; // (the layout the earlier mesh chose fits this one too)
                // port 9618 (the boot crash 12-17 ~2:43 AM CT, access violation in strlen < rw::copyUserData <
                // rw::Material::clone, here): librw's copyUserData writes the copy into the SOURCE's arrays (dsta =
                // srcext->arrays) and then reads garbage. The material's user data (none of it used by the game's
                // drawing) is hidden from the clone: numArrays 0 while it copies, put back after. PS2X_9616_OFF=1 too
                UserDataExtension *ud9618 = UserDataExtension::get(m->material);
                const int32 udN9618 = ud9618 ? ud9618->numArrays : 0;
                if (ud9618)
                    ud9618->numArrays = 0;
                Material *own = m->material->clone();
                if (ud9618)
                    ud9618->numArrays = udN9618;
                if (own)
                {
                    own->pipeline = matPipes[i];
                    g->matList.appendMaterial(own); // (the list keeps it)
                    own->destroy();
                    m->material = own;
                    t_matRestore9614.push_back({own, matPipes[i]});
                    static int s_said9616 = 0;
                    if (s_said9616++ < 20)
                        std::fprintf(stderr, "[librw] port 9616: level mesh %u of %u shares its material with a mesh of another layout: given its own copy\n",
                                     (unsigned)i, (unsigned)h->numMeshes);
                }
            }
            // this mesh's own batch size and position format (as 0097 / 4428, one mesh)
            uint32 seen = 0, pos = 0x68;
            uint32 *w = (uint32 *)inst->data;
            const uint32 n = inst->dataSize / 4;
            for (uint32 k = 3; k < n && k < 256; k += 4)
            {
                const uint32 op = (w[k] >> 24) & 0x6F;
                if ((w[k] & 0x60000000) == 0x60000000 && (w[k] & 0x3FF) == 0 && (op == 0x68 || op == 0x6C))
                {
                    seen = (w[k] >> 16) & 0xFF;
                    pos = op;
                    break;
                }
            }
            bool fits = false;
            for (int bi = 0; bi < 4 && !fits; bi++)
            {
                ps2::MatPipeline *b = bases9614[bi];
                if (!b)
                    continue;
                m->material->pipeline = b; // the base as it is
                if (PS2MeshFits(b, g, m, inst))
                {
                    fits = true;
                    break;
                }
                if (seen < 3)
                    continue;
                ps2::MatPipeline *&mp = s_mats9614[bi][seen | (pos << 16)];
                if (!mp)
                {
                    mp = ps2::MatPipeline::create();
                    for (int k = 0; k < 10; k++)
                        mp->attribs[k] = b->attribs[k];
                    const bool xyzw = pos == 0x6C && mp->attribs[0] == &ps2::attribXYZ;
                    if (xyzw)
                        mp->attribs[0] = &ps2::attribXYZW;
                    mp->pluginID = b->pluginID;
                    mp->pluginData = b->pluginData;
                    mp->inputStride = b->inputStride;
                    mp->triStripCount = seen;
                    mp->triListCount = seen / 3 * 3;
                    mp->vifOffset = mp->inputStride * seen;
                    mp->instanceCB = b->instanceCB;
                    mp->uninstanceCB = b->uninstanceCB;
                    mp->preUninstCB = b->preUninstCB;
                    mp->postUninstCB = b->postUninstCB;
                    if (xyzw)
                    {
                        mp->uninstanceCB = ps2::genericUninstanceCB;
                        if (!mp->preUninstCB)
                            mp->preUninstCB = ps2::genericPreCB;
                    }
                }
                m->material->pipeline = mp;
                fits = PS2MeshFits(mp, g, m, inst);
            }
            if (kOn9616)
                set9616.push_back(m->material);
            if (!fits) // port 9616: say what didn't fit
            {
                static int s_bad9616 = 0;
                if (s_bad9616++ < 10)
                {
                    uint32 seen = 0, pos = 0, k = 3;
                    const uint32 *w = (const uint32 *)inst->data;
                    const uint32 n = inst->dataSize / 4;
                    for (; k < n && k < 256; k += 4)
                        if ((w[k] & 0x60000000) == 0x60000000 && (((w[k] >> 24) & 0x6F) == 0x68 || ((w[k] >> 24) & 0x6F) == 0x6C))
                        {
                            seen = (w[k] >> 16) & 0xFF;
                            pos = (w[k] >> 24) & 0x6F;
                            break;
                        }
                    std::fprintf(stderr, "[librw] port 9616: level mesh %u of %u fits no layout: %u indices (%s), %u bytes, batch %u, position unpack 0x%02X, texture %s\n",
                                 (unsigned)i, (unsigned)h->numMeshes, (unsigned)m->numIndices,
                                 g->meshHeader->flags == MeshHeader::TRISTRIP ? "strip" : "list", (unsigned)inst->dataSize, (unsigned)seen,
                                 (unsigned)pos, m->material && m->material->texture ? m->material->texture->name : "-");
                }
            }
            all = fits;
        }
        if (all && !allFit()) // (a material two meshes share must fit both)
            all = false;
        if (all)
        {
            for (uint32 i = 0; i < h->numMeshes; i++)
                t_matRestore9614.push_back({g->meshHeader->getMeshes()[i].material, matPipes[i]});
            static int s_said9614 = 0;
            if (s_said9614++ < 20)
                std::fprintf(stderr, "[librw] port 9614: a level piece with %u meshes of different layouts read mesh by mesh\n", (unsigned)h->numMeshes);
            return true;
        }
    }
    a->pipeline = orig;
    for (uint32 i = 0; i < h->numMeshes; i++)
        g->meshHeader->getMeshes()[i].material->pipeline = matPipes[i];
    return false;
}

// port 13500 (12-25 Ally runs 086-090, 9320 check "models were converted again every run"; puzzle_elevator:
// "a clump of 120235 bytes not kept: it didn't read back the same: clump 0 atomic 3: pipeline 0 -> 1"): 7606's
// read-back put each atomic's pipeline back from its geometry alone (fixAtomics7606: skin data -> skin pipeline,
// else none). convertAtomic's early return below leaves an atomic whose geometry is no longer PS2 data (already
// un-instanced through another atomic sharing it, or never PS2 data) with the pipeline it had (none), skin data or
// not, so such a skinned atomic is drawn with no pipeline when converted, but got the skin pipeline when read back:
// the check failed and the model was converted again at every start. Now each atomic's pipeline as converted
// (none / skin) is saved after its clump and put back exactly (an atomic with any other pipeline isn't kept), so the
// cached model is drawn as the converted one; the cache format is 3 -> 4 (one more full pre-convert, ~10 s, into a
// new folder). PS2X_13500_OFF=1: as before (format 3, pipelines guessed from the geometry)
bool on13500()
{
    static const bool v = []
    {
        const char *e = std::getenv("PS2X_13500_OFF");
        const bool on = !(e && *e == '1');
        std::fprintf(stderr, "[librw] port 13500: model_cache keeps each atomic's pipeline as converted %s\n",
                     on ? "(on)" : "(off: PS2X_13500_OFF=1, pipelines guessed from the geometry)");
        return on;
    }();
    return v;
}
thread_local std::vector<Geometry *> t_done13500; // (port 13500, log only) geometries un-instanced on this thread
void convertAtomic(Atomic *a, Totals &t)
{
    t.atomics++;
    Geometry *g = a->geometry;
    if (g && !(g->flags & Geometry::NATIVE) && a->pipeline && a->pipeline->platform == PLATFORM_PS2)
    {
        a->pipeline = Skin::get(g) ? skinGlobals.pipelines[platform] : nil; // already converted (shared geometry)
        return;
    }
    if (!g || !(g->flags & Geometry::NATIVE) || !g->instData || g->instData->platform != PLATFORM_PS2)
    {
        static std::atomic<int> s_seen13500{0}; // port 13500: which case it is (first 10)
        if (g && !(g->flags & Geometry::NATIVE) && Skin::get(g) && a->pipeline != skinGlobals.pipelines[platform] &&
            s_seen13500.fetch_add(1) < 10)
            std::fprintf(stderr, "[librw] port 13500: a skinned atomic left with %s pipeline: its geometry %s\n",
                         a->pipeline ? "another" : "no",
                         std::find(t_done13500.begin(), t_done13500.end(), g) != t_done13500.end()
                             ? "was un-instanced through another atomic sharing it"
                             : "isn't PS2 data");
        return;
    }
    t.ps2++;
    bool skinned = Skin::get(g) != nil;
    if (!a->pipeline || a->pipeline->platform != PLATFORM_PS2)
        a->pipeline = skinned ? skinGlobals.pipelines[PLATFORM_PS2] : engine->driver[PLATFORM_PS2]->defaultPipeline;
    if (!PS2FixPipelines(a))
    {
        t.unknownLayout++;
        a->setFlags(0); // left native and not drawn (the emulation keeps drawing it)
        a->pipeline = nil;
        return;
    }
    a->uninstance();
    if (t_done13500.size() > 4096u) // (port 13500, log only)
        t_done13500.clear();
    t_done13500.push_back(g);
    for (auto &r : t_matRestore9614) // port 9614: the materials' own pipelines back after the un-instance
        r.first->pipeline = r.second;
    t_matRestore9614.clear();
    a->pipeline = skinned ? skinGlobals.pipelines[platform] : nil;
    t.verts += g->numVertices;
    t.tris += g->numTriangles;
}

// ---- worlds (pc/game/level.cpp): each PS2-native atomic sector -> a Geometry chunk -> a one-atomic clump
struct WorldCtx
{
    uint32 format = 0, stamp = 0;
    std::vector<std::pair<const uint8_t *, uint32_t>> materials;
    std::vector<Clump *> *out = nullptr;
    int skipped = 0;
};

std::vector<uint8_t> MatListFrom(const WorldCtx &w, uint32_t base)
{
    std::vector<uint8_t> st, body, out;
    uint32_t n = base < w.materials.size() ? (uint32_t)w.materials.size() - base : 0;
    Put32(st, n);
    for (uint32_t i = 0; i < n; i++)
        Put32(st, 0xFFFFFFFF);
    PutChunk(body, ID_STRUCT, st, w.stamp);
    for (uint32_t i = base; i < w.materials.size(); i++)
        body.insert(body.end(), w.materials[i].first, w.materials[i].first + w.materials[i].second);
    PutChunk(out, ID_MATLIST, body, w.stamp);
    return out;
}

bool SectorLayoutOk(const uint8_t *ext, uint32_t len)
{
    Chunk c;
    for (const uint8_t *p = ext; ReadChunk(p, ext + len, c); p = c.body + c.size)
    {
        if (c.id != ID_NATIVEDATA)
            continue;
        Chunk st;
        if (!ReadChunk(c.body, c.body + c.size, st) || st.size < 4 || U32(st.body) != 4)
            return false;
        const uint8_t *q = st.body + 4, *e = st.body + st.size;
        while (q + 8 <= e)
        {
            uint32_t sz = U32(q);
            const uint8_t *m = q + 8;
            if (sz > (uint32_t)(e - m))
                return false;
            if (sz >= 32)
            {
                uint32_t unpack = U32(m + 16 + 12);
                // V3-32 positions, or V4-32 (read with librw's XYZW attribute; sho patch 0097)
                if ((unpack & 0xFF000000) != 0x68000000 && (unpack & 0xFF000000) != 0x6C000000)
                    return false;
            }
            q = m + sz;
        }
        return true;
    }
    return false;
}

void AtomicSector(WorldCtx &w, const Chunk &sec, Totals &t)
{
    const uint8_t *end = sec.body + sec.size;
    Chunk st;
    if (!ReadChunk(sec.body, end, st) || st.id != ID_STRUCT || st.size < 44)
        return;
    uint32_t base = U32(st.body), numTris = U32(st.body + 4), numVerts = U32(st.body + 8);
    V3d inf = {F32(st.body + 12), F32(st.body + 16), F32(st.body + 20)};
    V3d sup = {F32(st.body + 24), F32(st.body + 28), F32(st.body + 32)};
    const uint8_t *ext = st.body + st.size;
    if (!(w.format & 0x01000000))
        return; // a plain (collision) sector: nothing to draw
    Chunk ex;
    if (!ReadChunk(ext, end, ex) || ex.id != ID_EXTENSION || numTris == 0)
        return;
    if (!SectorLayoutOk(ex.body, ex.size))
    {
        w.skipped++;
        return;
    }
    std::vector<uint8_t> gs, body, geo;
    Put32(gs, (w.format & 0x00FF00FF) | 0x01000000);
    Put32(gs, numTris);
    Put32(gs, numVerts);
    Put32(gs, 1);
    V3d c = scale(add(inf, sup), 0.5f);
    PutF(gs, c.x);
    PutF(gs, c.y);
    PutF(gs, c.z);
    PutF(gs, length(sub(sup, c)));
    Put32(gs, 0);
    Put32(gs, 0);
    PutChunk(body, ID_STRUCT, gs, w.stamp);
    std::vector<uint8_t> ml = MatListFrom(w, base);
    body.insert(body.end(), ml.begin(), ml.end());
    body.insert(body.end(), ext, ext + 12 + ex.size);
    PutChunk(geo, ID_GEOMETRY, body, w.stamp);

    StreamMemory in;
    in.open(geo.data(), (uint32)geo.size());
    Geometry *g = nil;
    if (findChunk(&in, ID_GEOMETRY, nil, nil))
        g = Geometry::streamRead(&in);
    in.close();
    if (!g)
    {
        w.skipped++;
        return;
    }
    Clump *cl = Clump::create();
    Frame *f = Frame::create();
    cl->setFrame(f);
    Atomic *a = Atomic::create();
    a->setFrame(f);
    a->setGeometry(g, 0);
    g->destroy();
    cl->addAtomic(a);
    convertAtomic(a, t);
    w.out->push_back(cl);
}

void Sector(WorldCtx &w, const uint8_t *p, const uint8_t *end, int depth, Totals &t)
{
    Chunk c;
    if (depth > 64 || !ReadChunk(p, end, c))
        return;
    if (c.id == 0x9u)
    {
        AtomicSector(w, c, t);
        return;
    }
    if (c.id != 0xAu)
        return;
    Chunk st;
    if (!ReadChunk(c.body, c.body + c.size, st))
        return;
    const uint8_t *q = st.body + st.size;
    Chunk l;
    if (!ReadChunk(q, c.body + c.size, l))
        return;
    Sector(w, q, c.body + c.size, depth + 1, t);
    Sector(w, l.body + l.size, c.body + c.size, depth + 1, t);
}

bool worldToClumps(const uint8_t *chunk, uint32_t len, std::vector<Clump *> &out, Totals &t, int &skipped, bool &plain)
{
    Chunk wc;
    if (!ReadChunk(chunk, chunk + len, wc) || wc.id != ID_WORLD)
        return false;
    const uint8_t *end = wc.body + wc.size;
    Chunk st, ml;
    if (!ReadChunk(wc.body, end, st) || st.id != ID_STRUCT || st.size < 64)
        return false;
    WorldCtx w;
    w.stamp = wc.stamp;
    w.out = &out;
    w.format = U32(st.body + 36);
    plain = !(w.format & 0x01000000); // not PS2-native: the collision world (nothing drawn)
    const uint8_t *p = st.body + st.size;
    if (!ReadChunk(p, end, ml) || ml.id != ID_MATLIST)
        return false;
    {
        Chunk ms;
        const uint8_t *q = ml.body;
        if (ReadChunk(q, ml.body + ml.size, ms))
        {
            q = ms.body + ms.size;
            Chunk m;
            while (ReadChunk(q, ml.body + ml.size, m))
            {
                if (m.id == ID_MATERIAL)
                    w.materials.push_back({q, 12 + m.size});
                q = m.body + m.size;
            }
        }
    }
    p = ml.body + ml.size;
    Sector(w, p, end, 0, t);
    skipped = w.skipped;
    return true;
}

// sho patch 0193: the textures of dictionaries the game has destroyed, by lower-case name (the newest), each kept
// alive by a reference of ours. The effects' textures are held by no material: fx_fog_alpha / fx_fog2_alpha (the fog
// sprites, 0x15FE48 / 0x1603F0), fx_smoke..., so once a level's dictionary went (soon after the level is read) the
// preview had no texture for them unless it had asked while the dictionary was there. The fog was drawn as plain
// squares: 600-960 a frame stacked into a grey sheet over the road and the burning house, and the added layer around
// the lights into a bright blocky box ("[librw] effect from 0x15FE48 drawn untextured" in the log)
std::unordered_map<std::string, std::pair<uint64_t, Texture *>> g_keptTex;
std::string keptName(const char *n)
{
    std::string s;
    for (int i = 0; i < 32 && n[i]; ++i)
        s.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(n[i]))));
    return s;
}

// port 5608: whether the game has destroyed every raster of this texture name (and read none since)
bool deadName5608(const std::string &name)
{
    if (!kept5608On())
        return false;
    std::lock_guard<std::mutex> lock(g_rasterMutex);
    return g_deadNames5608.count(name) != 0u;
}

void releaseDead5608(); // port 5608 (with the textures' pictures, below)

// ---- one load
void destroyConverted(Converted &c)
{
    for (Clump *cl : c.clumps)
        if (cl)
            cl->destroy();
    c.clumps.clear();
    if (c.txd)
    {
        FORLIST(lnk, c.txd->textures) // sho patch 0193: kept past the dictionary
        {
            Texture *t = Texture::fromDict(lnk);
            if (!t || !t->raster)
                continue;
            const std::string kn = keptName(t->name);
            if (deadName5608(kn)) // port 5608: the game has no raster of that name left: nothing to keep it for
                continue;
            auto &e = g_keptTex[kn];
            if (e.second && e.first > c.serial)
                continue;
            if (e.second)
                e.second->destroy();
            t->refCount++;
            e = {c.serial, t};
        }
        c.txd->destroy();
        c.txd = nil;
    }
}

struct ConvertJob
{
    Kind kind;
    const std::vector<uint8_t> *bytes;
    Converted out;
    Totals t;
    int skipped = 0;
    bool plain = false;
    bool ok = false;
};

void convertBody(void *arg)
{
    ConvertJob &j = *(ConvertJob *)arg;
    const uint8_t *data = j.bytes->data();
    const uint32_t len = (uint32_t)j.bytes->size();
    j.out.kind = j.kind;
    if (j.kind == Kind::World)
    {
        j.ok = worldToClumps(data, len, j.out.clumps, j.t, j.skipped, j.plain);
        return;
    }
    StreamMemory in;
    in.open((uint8 *)data, len);
    if (j.kind == Kind::Clump)
    {
        Clump *c = findChunk(&in, ID_CLUMP, nil, nil) ? Clump::streamRead(&in) : nil;
        if (c)
        {
            std::unordered_map<Geometry *, int32> asRead; // (a geometry two atomics share is converted once)
            FORLIST(lnk, c->atomics)
            {
                Atomic *a = Atomic::fromClump(lnk);
                int32 n = -1; // sho patch 0141
                if (a && a->geometry)
                    n = asRead.emplace(a->geometry, a->geometry->numVertices).first->second;
                j.out.streamVerts.push_back(n);
                convertAtomic(a, j.t);
            }
            j.out.clumps.push_back(c);
            j.ok = true;
        }
    }
    else
    {
        TexDictionary *cur = TexDictionary::getCurrent();
        TexDictionary *d = findChunk(&in, ID_TEXDICTIONARY, nil, nil) ? TexDictionary::streamRead(&in) : nil;
        TexDictionary::setCurrent(cur);
        if (d)
        {
            FORLIST(lnk, d->textures)
            j.t.textures++;
            j.out.txd = d;
            j.ok = true;
        }
    }
    in.close();
}

// a crash inside librw (bad data it didn't expect) turns the bridge off instead of taking the game down
bool runGuarded(void (*fn)(void *), void *arg)
{
#if defined(_MSC_VER)
    __try
    {
        fn(arg);
        return true;
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        return false;
    }
#else
    fn(arg);
    return true;
#endif
}

// port 7606: MODELS AND LEVELS CONVERTED ONCE, KEPT ON DISK (12-06: "I want it to not happen at all during
// gameplay"). Each model (clump) and level (world) the game reads was turned from the PS2's packed form into librw's
// plain one every time it loaded (80-120 ms for a level). Now the result is saved in build\pc\model_cache the first
// time and read back from there afterwards (a few ms), and port 7606's pre-convert goes through the whole disc
// (SH.ARC, IGC.ARC) once, behind the first loading screen, so nothing is converted while playing.
// A saved result is found by the bytes the game read (128-bit hash of the chunk, its size and version; the payloads
// of extension pieces librw doesn't read are left out, since the game skips some of those and librw ignores them).
// Every result is read back and compared with the fresh conversion (geometry, meshes, materials, skin, face morphs,
// frames) before it is saved; one that doesn't come back the same isn't saved (converted every time, as before).
// Texture dictionaries aren't kept (quick to read). PS2X_7606_OFF=1: converted at every load, nothing saved.
std::string ps2xUserDir7606() { return ::ps2xUserDir(); }
bool on7606()
{
    static const bool v = []
    {
        const char *e = std::getenv("PS2X_7606_OFF");
        const bool o = !(e && *e == '1');
        std::fprintf(stderr, "[librw] port 7606: models and levels converted once and kept in model_cache (PS2X_7606_OFF=1: converted at every load)%s\n",
                     o ? "" : " - OFF");
        return o;
    }();
    return v;
}
// port 7615 (12-06 on 7614: doors fixed, "not the outside stuff"; log: to_ca streams 50-70 loads per 30 s,
// the window steady and no game frame missed). The helper thread held the bridge's lock (g_mutex) for a whole load,
// conversion included (up to 47 ms), and while it did the window drew each new game frame with LAST frame's models
// (6906 / 6007's kept list): the camera and level moved on, the characters and props stayed a frame behind. Now a
// load is converted (or read from model_cache) outside the lock, which is taken only to put the result in (a few
// ms at most); and the window, on a new game frame with the lock busy, waits for it up to 8 ms instead of reusing
// the old models (still the old ones after that, counted in the "[librw] port 7615:" line). PS2X_7615_OFF=1: as before
bool on7615()
{
    static const bool v = []
    {
        const char *e = std::getenv("PS2X_7615_OFF");
        const bool o = !(e && *e == '1');
        std::fprintf(stderr, "[librw] port 7615: loads converted outside the bridge's lock; a new game frame waits up to 8 ms for its models (PS2X_7615_OFF=1: as before)%s\n",
                     o ? "" : " - OFF");
        return o;
    }();
    return v;
}
// port 9616: 2 -> 3 (9616 changes how mixed level sectors convert: everything is converted once more)
// port 13500: 3 -> 4 (each atomic's pipeline saved after its clump); PS2X_13500_OFF=1 keeps 3. A function, not a
// constant, so the switch is read (and its line printed) after start-up, not before the log is open
uint32_t format7606() // bump when the saved form or the conversion changes
{
    return on13500() ? 4u : 3u;
}
// port 9615 (12-17 1:49 AM CT after 9614: "the psp geometry still has the black spots ... the butcher shop"): 1 -> 2.
// 9614 changed convertAtomic, but the level was read back from model_cache as converted before it (the folder is named
// by this number, 7617, not by the build), so 9614 never ran. A new number: everything is converted once more at the
// next start (the boot's pre-convert, ~10 s once) into a new folder, and the old one is let go
constexpr uint64_t kMagic7606 = 0x3630373643484F53ull; // "SHOC7606"

struct Key7606
{
    uint64_t a = 0, b = 0;
    uint32_t len = 0;
    uint32_t kind = 0;
};
struct Hash7606
{
    uint64_t a = 0x9E3779B97F4A7C15ull, b = 0xC2B2AE3D27D4EB4Full;
    void word(uint64_t w)
    {
        a ^= w * 0x87C37B91114253D5ull;
        a = (a << 31) | (a >> 33);
        a *= 0x4CF5AD432745937Full;
        b += w ^ (a >> 29);
        b = (b << 27) | (b >> 37);
        b = b * 5u + 0x52DCE729u;
    }
    void bytes(const uint8_t *p, size_t n)
    {
        size_t i = 0;
        for (; i + 8u <= n; i += 8u)
        {
            uint64_t w;
            std::memcpy(&w, p + i, 8);
            word(w);
        }
        uint64_t t = 0;
        for (size_t k = 0; i < n; ++i, ++k)
            t |= static_cast<uint64_t>(p[i]) << (8u * k);
        word(t ^ (static_cast<uint64_t>(n) << 56));
    }
    void f(float v)
    {
        uint32_t u;
        std::memcpy(&u, &v, 4);
        word(u);
    }
    void fs(const float *v, size_t n)
    {
        if (v)
            bytes(reinterpret_cast<const uint8_t *>(v), n * 4u);
        else
            word(0xDEADu);
    }
    uint64_t fin1() const { return a ^ (b * 0x9E3779B97F4A7C15ull); }
    uint64_t fin2() const { return b ^ (a * 0xC2B2AE3D27D4EB4Full); }
};

// the extension pieces librw reads (any object's plugin list with a reader)
const std::unordered_set<uint32_t> &librwReads7606()
{
    static std::unordered_set<uint32_t> s;
    static bool made = false;
    if (made)
        return s;
    made = true;
    PluginList *lists[] = {&Frame::s_plglist, &Geometry::s_plglist, &Atomic::s_plglist, &Clump::s_plglist,
                           &Material::s_plglist, &Texture::s_plglist, &Light::s_plglist, &Camera::s_plglist,
                           &TexDictionary::s_plglist, &Raster::s_plglist};
    for (PluginList *l : lists)
        FORLIST(lnk, l->plugins)
        {
            Plugin *p = LLLinkGetData(lnk, Plugin, inParentList);
            if (p && p->read)
                s.insert(p->id);
        }
    return s;
}
// the chunk's body as the key sees it: extension pieces librw doesn't read zeroed (walked as far as it parses)
void canon7606(uint8_t *p, uint8_t *end, bool insideExt, int depth)
{
    if (depth > 32)
        return;
    // only a body that is a run of whole chunks is walked
    for (uint8_t *q = p; q < end;)
    {
        if (end - q < 12)
            return;
        const uint32_t n = U32(q + 4);
        if (n > static_cast<uint32_t>(end - q - 12))
            return;
        q += 12u + n;
    }
    const auto &reads = librwReads7606();
    for (uint8_t *q = p; q < end;)
    {
        const uint32_t id = U32(q), n = U32(q + 4);
        uint8_t *body = q + 12;
        if (insideExt && !reads.count(id))
            std::memset(body, 0, n);
        else if (id != 0x01u && n >= 12u)
            canon7606(body, body + n, id == 0x03u, depth + 1);
        q = body + n;
    }
}
// bytes: the chunk as the converter gets it (12-byte header + body)
Key7606 key7606(Kind kind, const std::vector<uint8_t> &bytes)
{
    Key7606 k;
    k.kind = static_cast<uint32_t>(kind);
    k.len = static_cast<uint32_t>(bytes.size());
    if (bytes.size() < 12u)
        return k;
    std::vector<uint8_t> c(bytes.begin() + 12, bytes.end());
    canon7606(c.data(), c.data() + c.size(), false, 0);
    Hash7606 h;
    h.word(format7606());
    h.word(k.kind);
    h.word(U32(bytes.data()) | (static_cast<uint64_t>(U32(bytes.data() + 8)) << 32)); // id, version
    h.word(c.size());
    h.bytes(c.data(), c.size());
    k.a = h.fin1();
    k.b = h.fin2();
    return k;
}
// the saved results belong to this build of the converter (this file's build time): a new build converts again into
// a folder of its own, and the folders of older builds are let go
const std::string &dir7606()
{
    static const std::string d = []
    {
        Hash7606 h;
        // port 7617 (12-09 streaming pipeline, step 2: no conversion while playing): the folder was named by this
        // file's build time, so every build that recompiled the bridge let the whole cache go and converted it all
        // again (and the runtime misses kept for next time were lost at the next build). Now it is named by the
        // converter's version: format7606() (BUMP IT when convertBody / convertAtomic / worldToClumps / the saved
        // form change) and librw's own version. PS2X_7617_OFF=1: by build time, as before
        static const bool off7617 = [] { const char *e = std::getenv("PS2X_7617_OFF"); return e && *e == '1'; }();
        char stampBuf[64];
        std::snprintf(stampBuf, sizeof stampBuf, "converter %u, librw %x", format7606(), static_cast<unsigned>(rw::version));
        const char *stamp = off7617 ? __DATE__ " " __TIME__ : stampBuf;
        h.bytes(reinterpret_cast<const uint8_t *>(stamp), std::strlen(stamp));
        h.word(format7606());
        char sub[32];
        std::snprintf(sub, sizeof sub, "%016llx", static_cast<unsigned long long>(h.fin1()));
        const std::string root = ps2xUserDir7606() + "model_cache/";
        std::error_code ec;
        std::filesystem::create_directories(root + sub, ec);
        int gone = 0;
        for (const auto &e : std::filesystem::directory_iterator(root, ec))
            if (e.is_directory(ec) && e.path().filename().string() != sub && e.path().filename().string().size() == 16u)
            {
                std::filesystem::remove_all(e.path(), ec);
                ++gone;
            }
        std::fprintf(stderr, "[librw] port 7606: model_cache\\%s for %s (port 7617)%s\n", sub, stamp,
                     gone ? ", an older build's results let go" : "");
        return root + sub + "/";
    }();
    return d;
}
std::string path7606(const Key7606 &k)
{
    char n[96];
    std::snprintf(n, sizeof n, "%c%016llx%016llx.rwc", k.kind == (uint32_t)Kind::World ? 'w' : 'c',
                  static_cast<unsigned long long>(k.a), static_cast<unsigned long long>(k.b));
    return dir7606() + n;
}

// what a conversion made, as one hash: compared before a saved one is trusted
void fpFrames7606(Hash7606 &h, Frame *f, int depth)
{
    for (; f && depth < 256; f = f->next)
    {
        h.fs(&f->matrix.right.x, 3);
        h.fs(&f->matrix.up.x, 3);
        h.fs(&f->matrix.at.x, 3);
        h.fs(&f->matrix.pos.x, 3);
        if (HAnimData *ha = HAnimData::get(f))
        {
            h.word(static_cast<uint32_t>(ha->id));
            h.word(ha->hierarchy ? static_cast<uint32_t>(ha->hierarchy->numNodes) : 0xFFFFu);
            if (ha->hierarchy)
                for (int32 i = 0; i < ha->hierarchy->numNodes; ++i)
                    h.word(static_cast<uint32_t>(ha->hierarchy->nodeInfo[i].id) |
                           (static_cast<uint64_t>(ha->hierarchy->nodeInfo[i].flags) << 32));
        }
        h.word(0xF00Du);
        fpFrames7606(h, f->child, depth + 1);
        h.word(0xF11Du);
    }
}
DMorphData *&dmorphOf(void *geo);
void fpGeometry7606(Hash7606 &h, Geometry *g)
{
    if (!g)
    {
        h.word(0x6E11u);
        return;
    }
    h.word(g->flags);
    h.word(static_cast<uint32_t>(g->numTriangles) | (static_cast<uint64_t>(g->numVertices) << 32));
    h.word(static_cast<uint32_t>(g->numMorphTargets) | (static_cast<uint64_t>(g->numTexCoordSets) << 32));
    const bool native = (g->flags & Geometry::NATIVE) != 0;
    h.word(native ? 1u : 0u);
    if (!native)
    {
        if (g->triangles)
            h.bytes(reinterpret_cast<const uint8_t *>(g->triangles), sizeof(Triangle) * g->numTriangles);
        if (g->colors)
            h.bytes(reinterpret_cast<const uint8_t *>(g->colors), sizeof(RGBA) * g->numVertices);
        for (int32 i = 0; i < g->numTexCoordSets && i < 8; ++i)
            if (g->texCoords[i])
                h.bytes(reinterpret_cast<const uint8_t *>(g->texCoords[i]), sizeof(TexCoords) * g->numVertices);
        for (int32 m = 0; m < g->numMorphTargets; ++m)
        {
            const MorphTarget &mt = g->morphTargets[m];
            h.fs(&mt.boundingSphere.center.x, 4);
            if (mt.vertices)
                h.bytes(reinterpret_cast<const uint8_t *>(mt.vertices), sizeof(V3d) * g->numVertices);
            if (mt.normals)
                h.bytes(reinterpret_cast<const uint8_t *>(mt.normals), sizeof(V3d) * g->numVertices);
        }
    }
    if (MeshHeader *mh = g->meshHeader)
    {
        h.word(mh->flags | (static_cast<uint64_t>(mh->numMeshes) << 32));
        h.word(mh->totalIndices);
        Mesh *ms = mh->getMeshes();
        for (uint32 i = 0; i < mh->numMeshes; ++i)
        {
            h.word(ms[i].numIndices | (static_cast<uint64_t>(static_cast<uint32_t>(g->matList.findIndex(ms[i].material))) << 32));
            if (ms[i].indices && !native)
                h.bytes(reinterpret_cast<const uint8_t *>(ms[i].indices), 2u * ms[i].numIndices);
        }
    }
    h.word(static_cast<uint32_t>(g->matList.numMaterials));
    for (int32 i = 0; i < g->matList.numMaterials; ++i)
    {
        Material *m = g->matList.materials[i];
        if (!m)
            continue;
        h.word(*reinterpret_cast<const uint32_t *>(&m->color));
        h.fs(&m->surfaceProps.ambient, 3);
        h.word(MatFX::getEffects(m));
        if (m->texture)
        {
            h.bytes(reinterpret_cast<const uint8_t *>(m->texture->name), std::strlen(m->texture->name));
            h.bytes(reinterpret_cast<const uint8_t *>(m->texture->mask), std::strlen(m->texture->mask));
            h.word(m->texture->filterAddressing);
        }
        else
            h.word(0x7E11u);
    }
    if (Skin *s = Skin::get(g))
    {
        h.word(static_cast<uint32_t>(s->numBones) | (static_cast<uint64_t>(s->numWeights) << 32));
        h.word(static_cast<uint32_t>(s->numUsedBones));
        if (s->inverseMatrices)
            h.fs(s->inverseMatrices, 16u * s->numBones);
        if (s->indices)
            h.bytes(s->indices, 4u * g->numVertices);
        if (s->weights)
            h.fs(s->weights, 4u * g->numVertices);
    }
    if (const DMorphData *d = dmorphOf(g))
    {
        h.word(static_cast<uint32_t>(d->numVerts) | (static_cast<uint64_t>(d->native) << 32));
        h.word(d->dv.size());
        for (size_t t = 0; t < d->dv.size(); ++t)
        {
            h.fs(d->dv[t].data(), d->dv[t].size());
            h.fs(d->dn[t].data(), d->dn[t].size());
        }
    }
}
std::pair<uint64_t, uint64_t> fingerprint7606(const Converted &c)
{
    Hash7606 h;
    h.word(c.clumps.size());
    h.word(c.streamVerts.size());
    for (int32 v : c.streamVerts)
        h.word(static_cast<uint32_t>(v));
    for (Clump *cl : c.clumps)
    {
        if (!cl)
        {
            h.word(0xC111u);
            continue;
        }
        fpFrames7606(h, cl->getFrame(), 0);
        FORLIST(lnk, cl->atomics)
        {
            Atomic *a = Atomic::fromClump(lnk);
            h.word(a->getFlags());
            h.word(a->pipeline == nil ? 0u : a->pipeline == skinGlobals.pipelines[platform] ? 1u : 2u);
            Frame *f = a->getFrame();
            if (f)
            {
                h.fs(&f->matrix.right.x, 3);
                h.fs(&f->matrix.pos.x, 3);
            }
            fpGeometry7606(h, a->geometry);
        }
    }
    return {h.fin1(), h.fin2()};
}

// port 7617: where a read-back differs (for the "didn't read back the same" line): the first clump / atomic and part
std::string diff7617(const Converted &x, const Converted &y)
{
    char out[160];
    if (x.clumps.size() != y.clumps.size())
        return "number of clumps";
    for (size_t ci = 0; ci < x.clumps.size(); ++ci)
    {
        Clump *a = x.clumps[ci], *b = y.clumps[ci];
        if (!a || !b)
            return "an empty clump";
        Hash7606 fa, fb;
        fpFrames7606(fa, a->getFrame(), 0);
        fpFrames7606(fb, b->getFrame(), 0);
        if (fa.fin1() != fb.fin1() || fa.fin2() != fb.fin2())
        {
            std::snprintf(out, sizeof out, "clump %zu: its frames", ci);
            return out;
        }
        std::vector<Atomic *> aa, ab;
        FORLIST(lnk, a->atomics) aa.push_back(Atomic::fromClump(lnk));
        FORLIST(lnk, b->atomics) ab.push_back(Atomic::fromClump(lnk));
        if (aa.size() != ab.size())
        {
            std::snprintf(out, sizeof out, "clump %zu: number of atomics %zu -> %zu", ci, aa.size(), ab.size());
            return out;
        }
        for (size_t i = 0; i < aa.size(); ++i)
        {
            auto pipe = [](Atomic *t) { return t->pipeline == nil ? 0u : t->pipeline == skinGlobals.pipelines[platform] ? 1u : 2u; };
            if (aa[i]->getFlags() != ab[i]->getFlags())
                std::snprintf(out, sizeof out, "clump %zu atomic %zu: flags %u -> %u", ci, i, (unsigned)aa[i]->getFlags(), (unsigned)ab[i]->getFlags());
            else if (pipe(aa[i]) != pipe(ab[i]))
                std::snprintf(out, sizeof out, "clump %zu atomic %zu: pipeline %u -> %u", ci, i, pipe(aa[i]), pipe(ab[i]));
            else
            {
                Hash7606 ga, gb;
                fpGeometry7606(ga, aa[i]->geometry);
                fpGeometry7606(gb, ab[i]->geometry);
                if (ga.fin1() == gb.fin1() && ga.fin2() == gb.fin2())
                    continue;
                Geometry *g = aa[i]->geometry, *h = ab[i]->geometry;
                if (g && h)
                    std::snprintf(out, sizeof out, "clump %zu atomic %zu: geometry (flags %x -> %x, tris %d -> %d, verts %d -> %d, meshes %d -> %d)",
                                  ci, i, (unsigned)g->flags, (unsigned)h->flags, (int)g->numTriangles, (int)h->numTriangles,
                                  (int)g->numVertices, (int)h->numVertices, g->meshHeader ? (int)g->meshHeader->numMeshes : -1,
                                  h->meshHeader ? (int)h->meshHeader->numMeshes : -1);
                else
                    std::snprintf(out, sizeof out, "clump %zu atomic %zu: geometry %s", ci, i, g ? "lost" : "gained");
            }
            return out;
        }
    }
    return "the atomics' frames";
}

// the saved form: a header, the counts the log line uses, then each clump as librw writes it
struct Saved7606
{
    std::vector<uint8_t> data;
    void put32(uint32_t v) { data.insert(data.end(), reinterpret_cast<uint8_t *>(&v), reinterpret_cast<uint8_t *>(&v) + 4); }
    void put64(uint64_t v) { data.insert(data.end(), reinterpret_cast<uint8_t *>(&v), reinterpret_cast<uint8_t *>(&v) + 8); }
};
bool writeClump7606(Clump *cl, std::vector<uint8_t> &out)
{
    uint32 cap = cl->streamGetSize() + 4096u;
    for (int tries = 0; tries < 4; ++tries, cap *= 2u)
    {
        std::vector<uint8_t> buf(cap);
        StreamMemory s;
        s.open(buf.data(), 0, cap);
        const bool ok = cl->streamWrite(&s);
        const uint32 len = s.getLength();
        const bool full = s.eof();
        s.close();
        if (ok && !full && len > 0u)
        {
            buf.resize(len);
            out.swap(buf);
            return true;
        }
    }
    return false;
}
// an atomic read back as convertAtomic left it
void fixAtomics7606(Clump *cl)
{
    FORLIST(lnk, cl->atomics)
    {
        Atomic *a = Atomic::fromClump(lnk);
        Geometry *g = a->geometry;
        if (!g || (g->flags & Geometry::NATIVE))
            a->pipeline = nil; // (a layout librw doesn't read: left native and not drawn, as converted)
        else
            a->pipeline = Skin::get(g) ? skinGlobals.pipelines[platform] : nil;
    }
}
// port 9320 (12-20, Vulkan autotest run 008 on the Ally: motel_butcher stops ~1 s at every load, its 380 KB model
// converted again each time; 16 clumps in every room log "didn't read back the same: clump 0: its frames"): librw
// writes a clump's frames parent first with each frame's siblings in their order (makeFrameList), and reads them back
// putting each one in FRONT of its parent's children (Frame::addChild, rw::streamAppendFrames = 0), so any frame with
// two or more children comes back with them in reverse order; 7606's check compares the frame tree in order, so
// every such model failed it and was never kept. The children read back are put back in their written order here
// (the same as librw with streamAppendFrames = 1, without changing that global, which the game's own loads on other
// threads read). PS2X_9320_OFF=1: as before (such models converted at every load)
void childrenInOrder9320(Frame *f, int depth)
{
    for (; f && depth < 256; f = f->next)
    {
        Frame *rev = nullptr;
        for (Frame *c = f->child; c;)
        {
            Frame *next = c->next;
            c->next = rev;
            rev = c;
            c = next;
        }
        f->child = rev;
        childrenInOrder9320(f->child, depth + 1);
    }
}
bool off9320()
{
    static const bool v = []
    {
        const char *e = std::getenv("PS2X_9320_OFF");
        return e && *e == '1';
    }();
    return v;
}
bool readClumps7606(const uint8_t *p, const uint8_t *end, uint32_t n, std::vector<Clump *> &out)
{
    for (uint32_t i = 0; i < n; ++i)
    {
        if (end - p < 4)
            return false;
        const uint32_t len = U32(p);
        p += 4;
        if (len > static_cast<uint32_t>(end - p))
            return false;
        StreamMemory s;
        s.open(const_cast<uint8 *>(p), len);
        Clump *c = findChunk(&s, ID_CLUMP, nil, nil) ? Clump::streamRead(&s) : nil;
        s.close();
        if (!c)
            return false;
        if (!off9320())
            childrenInOrder9320(c->getFrame(), 0); // (port 9320)
        fixAtomics7606(c);
        out.push_back(c);
        p += len;
        if (on13500()) // port 13500: the atomics' pipelines as converted
        {
            if (end - p < 4)
                return false;
            const uint32_t na = U32(p);
            p += 4;
            if (na != static_cast<uint32_t>(c->countAtomics()) || static_cast<size_t>(end - p) < size_t(na) * 4u)
                return false;
            FORLIST(lnk, c->atomics)
            {
                const uint32_t code = U32(p);
                p += 4;
                if (code > 1u)
                    return false;
                Atomic::fromClump(lnk)->pipeline = code ? skinGlobals.pipelines[platform] : nil;
            }
        }
    }
    return true;
}
struct SaveJob7606
{
    ConvertJob *job = nullptr;
    Key7606 key;
    bool saved = false;
    const char *why = "";
};
// (under g_mutex) the job's result written, read back, compared and saved
void saveBody7606(void *arg)
{
    SaveJob7606 &sj = *static_cast<SaveJob7606 *>(arg);
    ConvertJob &j = *sj.job;
    Saved7606 sv;
    sv.put64(kMagic7606);
    sv.put32(format7606());
    sv.put32(sj.key.kind);
    sv.put64(sj.key.a);
    sv.put64(sj.key.b);
    sv.put32(sj.key.len);
    sv.put32((j.ok ? 1u : 0u) | (j.plain ? 2u : 0u));
    sv.put32(static_cast<uint32_t>(j.skipped));
    const int tv[8] = {j.t.loads, j.t.failed, j.t.atomics, j.t.ps2, j.t.unknownLayout, j.t.verts, j.t.tris, j.t.textures};
    for (int v : tv)
        sv.put32(static_cast<uint32_t>(v));
    sv.put32(static_cast<uint32_t>(j.out.streamVerts.size()));
    for (int32 v : j.out.streamVerts)
        sv.put32(static_cast<uint32_t>(v));
    sv.put32(static_cast<uint32_t>(j.out.clumps.size()));
    const size_t clumpsAt = sv.data.size();
    for (Clump *cl : j.out.clumps)
    {
        std::vector<uint8_t> b;
        if (!cl || !writeClump7606(cl, b))
        {
            sj.why = "librw couldn't write it";
            return;
        }
        sv.put32(static_cast<uint32_t>(b.size()));
        sv.data.insert(sv.data.end(), b.begin(), b.end());
        if (on13500()) // port 13500: each atomic's pipeline as converted (none 0 / skin 1)
        {
            sv.put32(static_cast<uint32_t>(cl->countAtomics()));
            FORLIST(lnk, cl->atomics)
            {
                const Atomic *a = Atomic::fromClump(lnk);
                if (a->pipeline != nil && a->pipeline != skinGlobals.pipelines[platform])
                {
                    sj.why = "an atomic has a pipeline the cache can't keep (port 13500)";
                    return;
                }
                sv.put32(a->pipeline ? 1u : 0u);
            }
        }
    }
    // read back and compared
    Converted back;
    back.streamVerts = j.out.streamVerts;
    if (!readClumps7606(sv.data.data() + clumpsAt, sv.data.data() + sv.data.size(),
                        static_cast<uint32_t>(j.out.clumps.size()), back.clumps))
    {
        destroyConverted(back);
        sj.why = "librw couldn't read it back";
        return;
    }
    const bool same = fingerprint7606(back) == fingerprint7606(j.out);
    if (!same)
    {
        static thread_local std::string s_why7617; // port 7617: where it differs
        s_why7617 = "it didn't read back the same: " + diff7617(j.out, back);
        destroyConverted(back);
        sj.why = s_why7617.c_str();
        return;
    }
    destroyConverted(back);
    sv.put64(~kMagic7606);
    const std::string path = path7606(sj.key), tmp = path + ".tmp";
    FILE *f = std::fopen(tmp.c_str(), "wb");
    if (!f)
    {
        sj.why = "model_cache couldn't be written";
        return;
    }
    const bool wrote = std::fwrite(sv.data.data(), 1, sv.data.size(), f) == sv.data.size();
    std::fclose(f);
    std::error_code ec;
    if (wrote)
        std::filesystem::rename(tmp, path, ec);
    if (!wrote || ec)
    {
        std::filesystem::remove(tmp, ec);
        sj.why = "model_cache couldn't be written";
        return;
    }
    sj.saved = true;
}
struct LoadJob7606
{
    ConvertJob *job = nullptr;
    Key7606 key;
    std::vector<uint8_t> file;
    bool ok = false;
};
void loadBody7606(void *arg)
{
    LoadJob7606 &lj = *static_cast<LoadJob7606 *>(arg);
    ConvertJob &j = *lj.job;
    const std::vector<uint8_t> &d = lj.file;
    const uint8_t *p = d.data(), *end = d.data() + d.size();
    auto g32 = [&](uint32_t &v) -> bool
    {
        if (end - p < 4)
            return false;
        v = U32(p);
        p += 4;
        return true;
    };
    auto g64 = [&](uint64_t &v) -> bool
    {
        if (end - p < 8)
            return false;
        std::memcpy(&v, p, 8);
        p += 8;
        return true;
    };
    uint64_t magic = 0, a = 0, b = 0, tail = 0;
    uint32_t fmt = 0, kind = 0, len = 0, flags = 0, skipped = 0, nsv = 0, nc = 0;
    if (d.size() < 16u)
        return;
    std::memcpy(&tail, end - 8, 8);
    end -= 8;
    if (tail != ~kMagic7606 || !g64(magic) || magic != kMagic7606 || !g32(fmt) || fmt != format7606() || !g32(kind) ||
        kind != lj.key.kind || !g64(a) || !g64(b) || a != lj.key.a || b != lj.key.b || !g32(len) || len != lj.key.len ||
        !g32(flags) || !g32(skipped))
        return;
    uint32_t tv[8];
    for (uint32_t &v : tv)
        if (!g32(v))
            return;
    if (!g32(nsv) || nsv > (1u << 20))
        return;
    std::vector<int32> sv(nsv);
    for (int32 &v : sv)
    {
        uint32_t u;
        if (!g32(u))
            return;
        v = static_cast<int32>(u);
    }
    if (!g32(nc) || nc > (1u << 16))
        return;
    std::vector<Clump *> clumps;
    if (!readClumps7606(p, end, nc, clumps))
    {
        for (Clump *c : clumps)
            c->destroy();
        return;
    }
    j.out.kind = j.kind;
    j.out.clumps = std::move(clumps);
    j.out.streamVerts = std::move(sv);
    j.ok = (flags & 1u) != 0;
    j.plain = (flags & 2u) != 0;
    j.skipped = static_cast<int>(skipped);
    j.t.atomics = static_cast<int>(tv[2]);
    j.t.ps2 = static_cast<int>(tv[3]);
    j.t.unknownLayout = static_cast<int>(tv[4]);
    j.t.verts = static_cast<int>(tv[5]);
    j.t.tris = static_cast<int>(tv[6]);
    j.t.textures = static_cast<int>(tv[7]);
    lj.ok = true;
}
bool readFile7606(const std::string &path, std::vector<uint8_t> &out)
{
    FILE *f = std::fopen(path.c_str(), "rb");
    if (!f)
        return false;
    std::fseek(f, 0, SEEK_END);
    const long n = std::ftell(f);
    std::fseek(f, 0, SEEK_SET);
    bool ok = n > 0 && n < (512L << 20);
    if (ok)
    {
        out.resize(static_cast<size_t>(n));
        ok = std::fread(out.data(), 1, out.size(), f) == out.size();
    }
    std::fclose(f);
    return ok;
}
struct Stats7606
{
    uint64_t hits = 0, misses = 0, saved = 0, notSaved = 0;
    double hitMs = 0.0, missMs = 0.0;
} g_stats7606;
// (under g_mutex, on the helper thread) the job converted: from model_cache when it's there, else converted and saved.
// false: librw crashed (as runGuarded)
// port 11780: MODEL ROUNDING (ps2x_round_11780.c): a character's geometry (skinned, one shape, normals, no faces'
// mouth shapes) rounded once as it loads, after the model cache (which keeps the PS2's shapes, so the option can
// change), before anything is drawn from it. librw's own arrays are made again at the new size: the old vertices stay
// first, as they were; the triangles become lists (no strips) and the meshes are built again from them
void round11780Geo(Geometry *g, int level)
{
    Skin *skin = g ? Skin::get(g) : nil;
    if (!g || !skin || (g->flags & Geometry::NATIVE) || !(g->flags & Geometry::NORMALS) || g->numMorphTargets != 1 ||
        !g->morphTargets || !g->morphTargets[0].vertices || !g->morphTargets[0].normals || !g->triangles ||
        g->numTriangles < 1 || g->numVertices < 3 || g->numTexCoordSets > PS2X_ROUND11780_MAX_UV ||
        !skin->indices || !skin->weights || skin->rleSize != 0 || skin->numMeshes != 0 || skin->platformData ||
        (g_dmorphOffset >= 0 && dmorphOf(g) != nullptr))
        return;
    std::vector<uint16_t> tris(static_cast<size_t>(g->numTriangles) * 3u), mats(static_cast<size_t>(g->numTriangles));
    for (int32 t = 0; t < g->numTriangles; ++t)
    {
        for (int k = 0; k < 3; ++k)
            tris[3u * t + k] = g->triangles[t].v[k];
        mats[t] = g->triangles[t].matId;
    }
    Ps2xRound11780In in{};
    in.numVerts = g->numVertices;
    in.numTris = g->numTriangles;
    in.numUv = g->numTexCoordSets;
    in.pos = &g->morphTargets[0].vertices[0].x;
    in.nrm = &g->morphTargets[0].normals[0].x;
    for (int s = 0; s < g->numTexCoordSets; ++s)
        in.uv[s] = &g->texCoords[s][0].u;
    in.rgba = (g->flags & Geometry::PRELIT) && g->colors ? &g->colors[0].red : nullptr;
    in.bones = skin->indices;
    in.weights = skin->weights;
    in.tris = tris.data();
    in.mat = mats.data();
    Ps2xRound11780Out out{};
    if (!ps2xRound11780Build(&in, level, &out))
        return;
    const int32 oldVerts = g->numVertices, oldTris = g->numTriangles;
    // librw's geometry arrays (triangles, colours and uvs are one block; the morph target is resized) at the new size
    rwFree(g->triangles);
    g->triangles = nil;
    g->colors = nil;
    for (int s = 0; s < 8; ++s)
        g->texCoords[s] = nil;
    g->numVertices = out.numVerts;
    g->numTriangles = out.numTris;
    g->allocateData();
    std::memcpy(&g->morphTargets[0].vertices[0].x, out.pos, sizeof(float) * 3u * size_t(out.numVerts));
    std::memcpy(&g->morphTargets[0].normals[0].x, out.nrm, sizeof(float) * 3u * size_t(out.numVerts));
    for (int s = 0; s < g->numTexCoordSets; ++s)
        std::memcpy(&g->texCoords[s][0].u, out.uv[s], sizeof(float) * 2u * size_t(out.numVerts));
    if (out.rgba && g->colors)
        std::memcpy(&g->colors[0].red, out.rgba, 4u * size_t(out.numVerts));
    for (int32 t = 0; t < out.numTris; ++t)
    {
        for (int k = 0; k < 3; ++k)
            g->triangles[t].v[k] = out.tris[3u * t + k];
        g->triangles[t].matId = out.mat[t];
    }
    // the skin's bones and weights at the new size (its bones' matrices and used list kept)
    {
        uint8 *oldData = skin->data;
        std::vector<uint8> used(skin->usedBones ? skin->usedBones : nullptr, skin->usedBones ? skin->usedBones + skin->numUsedBones : nullptr);
        std::vector<float> inv(skin->inverseMatrices ? skin->inverseMatrices : nullptr,
                               skin->inverseMatrices ? skin->inverseMatrices + 16u * size_t(skin->numBones) : nullptr);
        const int32 numWeights = skin->numWeights;
        skin->init(skin->numBones, skin->numUsedBones, out.numVerts);
        if (skin->usedBones && !used.empty())
            std::memcpy(skin->usedBones, used.data(), used.size());
        if (skin->inverseMatrices && !inv.empty())
            std::memcpy(skin->inverseMatrices, inv.data(), inv.size() * sizeof(float));
        std::memcpy(skin->indices, out.bones, 4u * size_t(out.numVerts));
        std::memcpy(skin->weights, out.weights, sizeof(float) * 4u * size_t(out.numVerts));
        skin->numWeights = numWeights;
        skin->findNumWeights(out.numVerts);
        rwFree(oldData);
    }
    ps2xRound11780Free(&out);
    g->flags &= ~Geometry::TRISTRIP;
    g->buildMeshes();
    g->calculateBoundingSphere();
    static std::atomic<unsigned> s_done{0};
    const unsigned n = ++s_done;
    if (n <= 10u || n % 200u == 0u)
        std::fprintf(stderr, "[librw] port 11780: a model rounded (%s): %d vertices -> %d, %d triangles -> %d (%u so far)\n",
                     ps2xRound11780MenuName(level), (int)oldVerts, (int)g->numVertices, (int)oldTris, (int)g->numTriangles, n);
}
void round11780(Converted &c)
{
    const int level = ps2xRound11780Wanted();
    if (level <= 0 || c.kind != Kind::Clump)
        return;
    std::unordered_set<Geometry *> done;
    for (Clump *cl : c.clumps)
    {
        if (!cl)
            continue;
        FORLIST(lnk, cl->atomics)
        {
            Atomic *a = Atomic::fromClump(lnk);
            if (a && a->geometry && done.insert(a->geometry).second)
                round11780Geo(a->geometry, level);
        }
    }
}
bool convertOrLoadInner11780(ConvertJob &job, bool live);
bool convertOrLoad7606(ConvertJob &job, bool live)
{
    const bool r = convertOrLoadInner11780(job, live);
    if (r && live && job.ok) // port 11780: the game's own loads (not the pre-convert's, which only fills the cache)
        round11780(job.out);
    return r;
}
bool convertOrLoadInner11780(ConvertJob &job, bool live)
{
    const auto t0 = std::chrono::steady_clock::now();
    const bool cacheable = on7606() && job.kind != Kind::TexDict && job.bytes && job.bytes->size() >= 24u;
    Key7606 key;
    if (cacheable)
    {
        key = key7606(job.kind, *job.bytes);
        LoadJob7606 lj;
        lj.job = &job;
        lj.key = key;
        if (readFile7606(path7606(key), lj.file) && runGuarded(loadBody7606, &lj) && lj.ok)
        {
            const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
            if (live)
            {
                ++g_stats7606.hits;
                g_stats7606.hitMs += ms;
            }
            return true;
        }
        job.out = Converted{};
        job.ok = job.plain = false;
        job.skipped = 0;
        job.t = Totals{};
    }
    if (!runGuarded(convertBody, &job))
        return false;
    if (!cacheable || !job.ok)
        return true;
    SaveJob7606 sj;
    sj.job = &job;
    sj.key = key;
    if (!runGuarded(saveBody7606, &sj))
        sj.why = "librw crashed writing it";
    const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
    if (sj.saved)
        ++g_stats7606.saved;
    else
    {
        ++g_stats7606.notSaved;
        static int s_said = 0;
        if (++s_said <= 20)
            std::fprintf(stderr, "[librw] port 7606: a %s of %u bytes not kept: %s (converted at each load, as before)\n",
                         kindName(job.kind), key.len, sj.why);
    }
    if (live)
    {
        ++g_stats7606.misses;
        g_stats7606.missMs += ms;
        static int s_miss = 0;
        if (++s_miss <= 30 || s_miss % 100 == 0)
            std::fprintf(stderr, "[librw] port 7606: a %s of %u bytes wasn't pre-converted: converted now in %.1f ms (%s) "
                                 "key %016llx%016llx\n",
                         kindName(job.kind), key.len, ms, sj.saved ? "kept for next time" : "not kept",
                         static_cast<unsigned long long>(key.a), static_cast<unsigned long long>(key.b));
    }
    return true;
}

// ---- the pre-convert: the disc's archives gone through once (helper thread, between loads)
struct ArcMember7606
{
    std::string name;
    uint32_t off = 0, size = 0, raw = 0;
};
bool arcEntries7606(const std::function<bool(uint64_t, void *, size_t)> &read, uint64_t size, std::vector<ArcMember7606> &out)
{
    uint8_t h[20];
    if (size < 20u || !read(0, h, 20))
        return false;
    const uint32_t count = U32(h + 4), namesOff = U32(h + 12), namesSize = U32(h + 16);
    if (std::memcmp(h, "A2.0", 4) != 0 || count == 0u || count > 2000000u || uint64_t(namesOff) + namesSize > size ||
        20u + uint64_t(count) * 16u > size)
        return false;
    std::vector<uint8_t> table(size_t(count) * 16u), names(namesSize + 1u, 0u);
    if (!read(20, table.data(), table.size()) || !read(namesOff, names.data(), namesSize))
        return false;
    for (uint32_t i = 0; i < count; ++i)
    {
        ArcMember7606 m;
        const uint32_t no = U32(&table[16u * i]);
        m.off = U32(&table[16u * i + 4u]);
        m.size = U32(&table[16u * i + 8u]);
        m.raw = U32(&table[16u * i + 12u]);
        if (no < namesSize)
            m.name = reinterpret_cast<const char *>(&names[no]);
        if (uint64_t(m.off) + m.size <= size)
            out.push_back(std::move(m));
    }
    return true;
}
bool inflate7606(const std::vector<uint8_t> &in, uint32_t raw, std::vector<uint8_t> &out)
{
    out.assign(raw ? raw : in.size() * 4u, 0u);
    z_stream z{};
    if (inflateInit(&z) != Z_OK)
        return false;
    z.next_in = const_cast<Bytef *>(in.data());
    z.avail_in = static_cast<uInt>(in.size());
    int r = Z_OK;
    while (r == Z_OK)
    {
        if (z.total_out >= out.size())
            out.resize(out.size() * 2u);
        z.next_out = out.data() + z.total_out;
        z.avail_out = static_cast<uInt>(out.size() - z.total_out);
        r = inflate(&z, Z_NO_FLUSH);
    }
    out.resize(z.total_out);
    inflateEnd(&z);
    return r == Z_STREAM_END;
}
struct Prescan7606
{
    enum class Phase { Wait, Run, Done } phase = Phase::Wait;
    std::vector<std::pair<std::string, std::vector<ArcMember7606>>> arcs; // (with each arc's read)
    struct Source
    {
        std::string arc;
        uint64_t base = 0;                  // on the disc (top-level members)
        std::shared_ptr<std::vector<uint8_t>> parent; // (a member of an .arc inside another)
        ArcMember7606 m;
    };
    std::deque<Source> todo;
    std::deque<std::pair<Kind, std::vector<uint8_t>>> assets; // of the member being gone through
    std::string member;
    uint64_t members = 0, membersDone = 0, found = 0, converted = 0, already = 0, failed = 0;
    std::chrono::steady_clock::time_point t0;
    double convertMs = 0.0;
    std::vector<std::string> doneArcs; // (fingerprints written once the run ends)
    std::string stamp;
} g_pre7606;
std::atomic<bool> g_preDone7606{false};
// port 12700: PSP settings switched while playing lay SH.ARC out again: the pre-convert goes through it once more (the
// models it has done before are only checked), on the helper thread at its next quiet moment, as at the start
std::atomic<bool> g_preAgain12700{false};
std::atomic<int64_t> g_lastWorldMs7606{0};
int64_t nowMs7606()
{
    return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
}
void noteWorldShown7606() { g_lastWorldMs7606.store(nowMs7606(), std::memory_order_relaxed); }
std::atomic<bool> g_hold7606{false}; // the boot waits for the pre-convert (it runs whatever is shown)
bool prescanWanted7606()
{
    if (!on7606() || (g_preDone7606.load(std::memory_order_acquire) && !g_preAgain12700.load(std::memory_order_acquire)))
        return false;
    return g_hold7606.load(std::memory_order_acquire) || nowMs7606() - g_lastWorldMs7606.load(std::memory_order_relaxed) > 1500;
}
bool isoRead7606(uint64_t at, void *dst, size_t n)
{
    size_t got = 0;
    return ps2IsoRead(at, dst, n, &got) && got == n;
}
// the RenderWare assets in a member: top-level models / levels, and those inside RenderWare Studio asset chunks (0x716)
void assetsOf7606(const std::vector<uint8_t> &d, std::deque<std::pair<Kind, std::vector<uint8_t>>> &out)
{
    auto take = [&](const uint8_t *c, const uint8_t *end)
    {
        if (end - c < 24)
            return;
        const uint32_t id = U32(c), n = U32(c + 4);
        if ((id != 0x10u && id != 0x0Bu) || n > static_cast<uint32_t>(end - c - 12) || n < 12u)
            return;
        // as the bridge gets a streamed load: the header put back on with the body's first piece's version
        std::vector<uint8_t> b;
        Put32(b, id);
        Put32(b, n);
        Put32(b, U32(c + 12 + 8));
        b.insert(b.end(), c + 12, c + 12 + n);
        out.push_back({id == 0x10u ? Kind::Clump : Kind::World, std::move(b)});
    };
    const uint8_t *p = d.data(), *end = d.data() + d.size();
    while (end - p >= 12)
    {
        const uint32_t id = U32(p), n = U32(p + 4);
        if (n > static_cast<uint32_t>(end - p - 12))
            break;
        const uint8_t *body = p + 12, *bend = body + n;
        if (id == 0x716u && n >= 8u)
        {
            const uint32_t meta = U32(body);
            if (meta <= n - 8u)
                take(body + 4u + meta + 4u, bend);
        }
        else
            take(p, bend);
        p = bend;
    }
}
std::string doneFile7606() { return dir7606() + "preconvert_7606.txt"; }
// (helper thread, nothing queued) one piece of the pre-convert: a member read, or one asset converted. false: nothing to do
bool prescanStep7606()
{
    Prescan7606 &s = g_pre7606;
    if (g_preAgain12700.exchange(false, std::memory_order_acq_rel)) // port 12700: from the top, with the new layout
    {
        s = Prescan7606{};
        g_preDone7606.store(false, std::memory_order_release);
        std::fprintf(stderr, "[librw] port 12700: PSP settings switched: the pre-convert goes through SH.ARC again\n");
    }
    if (s.phase == Prescan7606::Phase::Done)
        return false;
    if (!on7606() || !g_started || g_failed)
        return false;
    if (s.phase == Prescan7606::Phase::Wait)
    {
        s.phase = Prescan7606::Phase::Run;
        s.t0 = std::chrono::steady_clock::now();
        std::string done;
        {
            std::vector<uint8_t> f;
            if (readFile7606(doneFile7606(), f))
                done.assign(f.begin(), f.end());
        }
        for (const char *arcName : {"SH.ARC", "IGC.ARC"})
        {
            Ps2IsoEntry e;
            if (!ps2IsoFind(arcName, e, true) || e.directory)
                continue;
            const uint64_t base = uint64_t(e.lbn) * 2048u;
            std::vector<ArcMember7606> ms;
            if (!arcEntries7606([&](uint64_t o, void *d, size_t n) { return isoRead7606(base + o, d, n); }, e.size, ms))
                continue;
            Hash7606 h;
            h.word(format7606());
            h.word(e.size);
            for (const ArcMember7606 &m : ms)
            {
                h.bytes(reinterpret_cast<const uint8_t *>(m.name.data()), m.name.size());
                h.word(m.off | (uint64_t(m.size) << 32));
                h.word(m.raw);
            }
            char line[96];
            std::snprintf(line, sizeof line, "%s %016llx%016llx", arcName, static_cast<unsigned long long>(h.fin1()),
                          static_cast<unsigned long long>(h.fin2()));
            s.doneArcs.push_back(line);
            if (done.find(line) != std::string::npos)
                continue; // (gone through before with this disc and these files)
            for (const ArcMember7606 &m : ms)
            {
                Prescan7606::Source src;
                src.arc = arcName;
                src.base = base;
                src.m = m;
                s.todo.push_back(std::move(src));
            }
        }
        s.members = s.todo.size();
        std::fprintf(stderr, "[librw] port 7606: pre-convert: %llu archive members to go through%s\n",
                     static_cast<unsigned long long>(s.members), s.members ? "" : " (all done before)");
    }
    if (!s.assets.empty())
    {
        std::pair<Kind, std::vector<uint8_t>> a = std::move(s.assets.front());
        s.assets.pop_front();
        ++s.found;
        if (FILE *f = std::fopen(path7606(key7606(a.first, a.second)).c_str(), "rb"))
        {
            std::fclose(f);
            ++s.already;
            return true;
        }
        const auto t0 = std::chrono::steady_clock::now();
        ConvertJob job;
        job.kind = a.first;
        job.bytes = &a.second;
        {
            std::unique_lock<std::mutex> lock(g_mutex, std::defer_lock); // port 7615: converted without the lock
            if (!on7615())
                lock.lock();
            const bool conv = convertOrLoad7606(job, false);
            if (!lock.owns_lock())
                lock.lock();
            if (!conv)
            {
                g_failed = true;
                std::fprintf(stderr, "[librw] port 7606: librw crashed converting a %s from %s; the bridge is off\n",
                             kindName(a.first), s.member.c_str());
                return false;
            }
            destroyConverted(job.out);
        }
        s.convertMs += std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
        ++(job.ok ? s.converted : s.failed);
        return true;
    }
    if (!s.todo.empty())
    {
        Prescan7606::Source src = std::move(s.todo.front());
        s.todo.pop_front();
        ++s.membersDone;
        s.member = src.arc + "/" + src.m.name;
        std::vector<uint8_t> packed(src.m.size), d;
        if (src.parent)
            std::memcpy(packed.data(), src.parent->data() + src.m.off, src.m.size);
        else if (!isoRead7606(src.base + src.m.off, packed.data(), packed.size()))
            return true;
        if (src.m.raw != 0u && !packed.empty() && packed[0] == 0x78u)
        {
            if (!inflate7606(packed, src.m.raw, d))
                return true;
        }
        else
            d.swap(packed);
        std::string low = src.m.name;
        for (char &ch : low)
            ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
        if (low.size() > 4u && low.compare(low.size() - 4u, 4u, ".arc") == 0 && !src.parent) // an archive inside
        {
            auto inner = std::make_shared<std::vector<uint8_t>>(std::move(d));
            std::vector<ArcMember7606> ms;
            if (arcEntries7606([&](uint64_t o, void *dst, size_t n)
                               {
                                   if (o + n > inner->size())
                                       return false;
                                   std::memcpy(dst, inner->data() + o, n);
                                   return true;
                               },
                               inner->size(), ms))
                for (const ArcMember7606 &m : ms)
                {
                    Prescan7606::Source in;
                    in.arc = s.member;
                    in.parent = inner;
                    in.m = m;
                    s.todo.push_front(std::move(in));
                    ++s.members;
                }
            return true;
        }
        assetsOf7606(d, s.assets);
        return true;
    }
    // all gone through
    s.phase = Prescan7606::Phase::Done;
    {
        std::string out;
        for (const std::string &l : s.doneArcs)
            out += l + "\n";
        if (FILE *f = std::fopen(doneFile7606().c_str(), "wb"))
        {
            std::fwrite(out.data(), 1, out.size(), f);
            std::fclose(f);
        }
    }
    const double secs = std::chrono::duration<double>(std::chrono::steady_clock::now() - s.t0).count();
    std::fprintf(stderr, "[librw] port 7606: pre-convert done in %.1f s: %llu members, %llu models/levels found, %llu "
                         "converted (%.1f s), %llu kept from before, %llu librw couldn't read\n",
                 secs, static_cast<unsigned long long>(s.membersDone), static_cast<unsigned long long>(s.found),
                 static_cast<unsigned long long>(s.converted), s.convertMs / 1000.0,
                 static_cast<unsigned long long>(s.already), static_cast<unsigned long long>(s.failed));
    g_preDone7606.store(true, std::memory_order_release);
    return false;
}

// For step 2 (finding where RW hands a model to the PS2 pipeline): the guest objects' words, for the first few loads.
// RpClump: atomic list at +0x8 (links point at the atomic's +0x40); RpAtomic: renderCallBack expected at +0x48.
void dumpGuest(const uint8_t *rdram, Kind kind, uint32_t obj)
{
    static int s_dumps[3] = {0, 0, 0};
    if (s_dumps[(int)kind] >= 3 || kind == Kind::TexDict)
        return;
    auto words = [&](const char *what, uint32_t at, uint32_t n)
    {
        std::ostringstream o;
        o << "[librw] guest " << what << " 0x" << std::hex << at << ":";
        for (uint32_t i = 0; i < n; i += 4)
            o << ((i % 32u) ? " " : "\n    ") << std::setw(8) << std::setfill('0') << rd32(rdram, at + i);
        std::cerr << o.str() << std::dec << std::endl;
    };
    if (kind == Kind::World)
    {
        s_dumps[1]++;
        words("world", obj, 0x80);
        return;
    }
    const uint32_t head = obj + 0x8u, first = rd32(rdram, head);
    if (first == head || first == 0)
        return; // no atomics
    s_dumps[0]++;
    words("clump", obj, 0x30);
    words("atomic", first - 0x40u, 0x80);
}

// sho patch 0137: a material's texture, as RenderWare binds it: when a model or world is read, each material takes
// the texture of that name from the dictionaries loaded then and holds it (a reference). The game destroys a level's
// dictionary soon after the level's world and models are read (the next dictionary is made in the same 24-byte
// RwTexDictionary, so the bridge replaced it) and its textures live on in the materials only. The bridge kept only the
// dictionaries, so a level's textures were gone by the time it was drawn: the preview showed the first zone textured
// (drawn before its dictionary went) and later zones, the fire scene among them, without. Now every placeholder
// (a named texture with no raster) is swapped for the real texture as soon as a dictionary that has the name is
// loaded -- the newest such dictionary, at the model's load or any later dictionary load -- and keeps it alive.
std::string bindName(const char *n)
{
    std::string s;
    for (int i = 0; i < 32 && n[i]; ++i)
        s.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(n[i]))));
    return s;
}
int g_bound = 0, g_unbound = 0; // materials given their texture so far / still without one (last count)
// sho patch 0139: `replaced`: the object the new load took the address of, still alive here (its materials' textures
// can be passed on before it goes)
void bindTextures(const Converted *replaced = nullptr)
{
    std::unordered_map<std::string, std::pair<uint64_t, Texture *>> byName;
    // port 12416: one flat name list kept per thread between loads (plain C), instead of the map made anew each time
    static thread_local TexNameTable12416 t_names12416{};
    const bool flat12416 = ps2xTexNames12416On() != 0;
    if (flat12416)
        ps2xTexNamesClear12416(&t_names12416);
    bool flatOk12416 = true;
    auto offer = [&](Texture *tx, uint64_t serial)
    {
        if (!tx || !tx->raster)
            return;
        if (flat12416)
        {
            flatOk12416 = ps2xTexNamesOffer12416(&t_names12416, tx->name, serial, tx) != 0 && flatOk12416;
            return;
        }
        auto &e = byName[bindName(tx->name)];
        if (!e.second || e.first < serial)
            e = {serial, tx};
    };
    for (auto &kv : g_objects)
        if (kv.second.txd)
        {
            FORLIST(lnk, kv.second.txd->textures)
            offer(Texture::fromDict(lnk), kv.second.serial);
        }
    // sho patch 0139: and the textures other models' and worlds' materials already hold. Going from one zone to the
    // next the game reads only a transition dictionary (zone A-zone B.txd) with the textures the new zone doesn't
    // share with the one it leaves (HO_2_Hallway2-HO_2_ElevatorHallway.txd: 25 of the lift lobby's 47); the shared
    // ones it carries over from the zone it leaves, whose own dictionary is long gone. Only the full zone dictionary
    // (the first visit) had them all, so a zone came out untextured in part on later visits.
    auto offerHeld = [&](const Converted &c)
    {
        for (Clump *cl : c.clumps)
        {
            if (!cl)
                continue;
            FORLIST(lnk, cl->atomics)
            {
                Atomic *a = Atomic::fromClump(lnk);
                Geometry *g = a ? a->geometry : nil;
                if (!g)
                    continue;
                for (int32 i = 0; i < g->matList.numMaterials; ++i)
                    if (Material *m = g->matList.materials[i])
                        offer(m->texture, c.serial);
            }
        }
    };
    for (auto &kv : g_objects)
        offerHeld(kv.second);
    if (replaced)
        offerHeld(*replaced);
    if (flat12416)
    {
        if (!flatOk12416) // port 12416: out of memory: nothing bound this time (the next load tries again)
            return;
        ps2xTexNamesFinish12416(&t_names12416);
    }
    int unbound = 0;
    for (auto &kv : g_objects)
        for (Clump *cl : kv.second.clumps)
        {
            if (!cl)
                continue;
            FORLIST(lnk, cl->atomics)
            {
                Atomic *a = Atomic::fromClump(lnk);
                Geometry *g = a ? a->geometry : nil;
                if (!g)
                    continue;
                for (int32 i = 0; i < g->matList.numMaterials; ++i)
                {
                    Material *m = g->matList.materials[i];
                    if (!m || !m->texture || m->texture->raster)
                        continue;
                    Texture *found = nullptr;
                    if (flat12416) // port 12416
                        found = static_cast<Texture *>(ps2xTexNamesFind12416(&t_names12416, m->texture->name));
                    else if (auto f = byName.find(bindName(m->texture->name)); f != byName.end())
                        found = f->second.second;
                    if (!found)
                    {
                        ++unbound;
                        continue;
                    }
                    found->addRef();
                    m->texture->destroy(); // the placeholder
                    m->texture = found;
                    ++g_bound;
                }
            }
        }
    g_unbound = unbound;
}

// sho patch 0141: the guest clump's atomics (RpClump +8: the atomic list's head; each link is atomic + 0x40; RW adds an
// atomic at the head, librw's reader appends, so librw's order is usually the guest's reversed) paired with librw's,
// checked by their vertex counts as read
// port 6906: the game's atomics of a clump read at once (its geometries and their vertex counts), paired later
void snapClumpGeometry6906(const uint8_t *rdram, uint32_t clump, std::vector<uint32_t> &guestGeo, std::vector<int32> &guestVerts)
{
    const uint32_t head = clump + 8u;
    for (uint32_t link = rd32(rdram, head); link != 0u && link != head && guestGeo.size() < 256u; link = rd32(rdram, link))
    {
        const uint32_t atomic = link - 0x40u;
        const uint32_t geo = rd32(rdram, atomic + 0x18u);
        guestGeo.push_back(geo);
        guestVerts.push_back(geo ? static_cast<int32>(rd32(rdram, geo + 0x14u)) : -1);
    }
}
void mapClumpGeometryFrom(uint32_t clump, const std::vector<uint32_t> &guestGeo, const std::vector<int32> &guestVerts,
                          const Converted &c);
void mapClumpGeometry(const uint8_t *rdram, uint32_t clump, const Converted &c)
{
    std::vector<uint32_t> guestGeo;
    std::vector<int32> guestVerts;
    snapClumpGeometry6906(rdram, clump, guestGeo, guestVerts);
    mapClumpGeometryFrom(clump, guestGeo, guestVerts, c);
}
void mapClumpGeometryFrom(uint32_t clump, const std::vector<uint32_t> &guestGeo, const std::vector<int32> &guestVerts,
                          const Converted &c)
{
    static int s_logged = 0;
    const size_t n = guestGeo.size();
    bool ok = n == c.streamVerts.size() && n > 0u;
    bool reversed = true;
    if (ok)
    {
        auto matches = [&](bool rev)
        {
            for (size_t i = 0; i < n; ++i)
                if (guestVerts[i] != c.streamVerts[rev ? n - 1u - i : i])
                    return false;
            return true;
        };
        reversed = matches(true);
        ok = reversed || matches(false);
    }
    if (!ok)
    {
        if (s_logged++ < 20)
            std::cerr << "[librw] models: clump 0x" << std::hex << clump << std::dec << " has " << n
                      << " atomics in the game and " << c.streamVerts.size()
                      << " read by librw that don't pair up; the preview leaves it out" << std::endl;
        return;
    }
    for (size_t i = 0; i < n; ++i)
        if (guestGeo[i])
            g_geoMap[guestGeo[i]] = GeoRef{clump, c.serial, static_cast<int>(reversed ? n - 1u - i : i), guestVerts[i]};
}

// port 6906: what the log line says of a load's reading, kept from the capture
struct LoadLog6906
{
    bool fromMemory = false;
    uint32_t streamType = 0;
    int reads = 0, skips = 0, lateReads = 0, atReturn = 0;
    uint32_t skipped = 0, caught = 0;
};
struct Snap6906 // port 6906: of the game's own objects, what was read at once (snap != nullptr: on the helper thread)
{
    std::vector<uint32_t> geo;
    std::vector<int32> verts;
    std::vector<uint32_t> keys6908; // port 6908: what the game draws it by (world, geometries, rasters)
};
// the rest of a load (under g_mutex): librw reads the bytes, the objects are kept for the guest object, logged
void keepLoaded6906(const uint8_t *rdram, Kind kind, std::vector<uint8_t> &bytes, uint32_t guestObject,
                    const LoadLog6906 &lg, const Snap6906 *snap, ConvertJob *pre7615 = nullptr)
{
    const int ki = (int)kind;
    Totals &tot = g_tot[ki];
    tot.loads++;
    if (!start())
    {
        g_failed = true;
        std::cerr << "[librw] couldn't start librw; the bridge is off" << std::endl;
        return;
    }
    ConvertJob own;
    ConvertJob &job = pre7615 ? *pre7615 : own; // port 7615: converted already, outside the lock
    own.kind = kind;
    own.bytes = &bytes;
    if (!pre7615 && !convertOrLoad7606(job, true)) // port 7606: from model_cache when it was converted before
    {
        g_failed = true;
        std::cerr << "[librw] librw crashed reading a " << kindName(kind) << " (" << bytes.size()
                  << " bytes, guest 0x" << std::hex << guestObject << std::dec
                  << "); the bridge is off for the rest of this run (the game is unaffected)" << std::endl;
        return;
    }
    if (!job.ok)
        tot.failed++;
    tot.atomics += job.t.atomics;
    tot.ps2 += job.t.ps2;
    tot.unknownLayout += job.t.unknownLayout;
    tot.verts += job.t.verts;
    tot.tris += job.t.tris;
    tot.textures += job.t.textures;

    const size_t sectors = job.out.clumps.size(); // (before the objects move into g_objects)
    if (guestObject && job.ok)
    {
        // the guest reused the address: the old object is gone -- sho patch 0139: after the new one has taken the
        // textures it shares with it (a zone's world read again in the same RpWorld often replaces the zone it
        // leaves, and holds the textures the transition dictionary leaves out)
        Converted old;
        bool hadOld = false;
        auto it = g_objects.find(guestObject);
        if (it != g_objects.end())
        {
            old = std::move(it->second);
            it->second = Converted{};
            hadOld = true;
        }
        job.out.plain = job.plain;
        job.out.serial = ++g_serial;
        g_objects[guestObject] = std::move(job.out);
        if (job.kind == Kind::Clump && snap) // port 6906: the atomics read when the game loaded it
            mapClumpGeometryFrom(guestObject, snap->geo, snap->verts, g_objects[guestObject]);
        else if (job.kind == Kind::Clump)
            mapClumpGeometry(rdram, guestObject, g_objects[guestObject]); // sho patch 0141
        if (job.kind == Kind::TexDict && !snap)
            ps2xLibrwNoteGuestTxd(rdram, guestObject); // sho patch 0144: its rasters' names, for immediate mode
        bindTextures(hadOld ? &old : nullptr); // sho patch 0137
        if (hadOld)
            destroyConverted(old);
    }
    else
        destroyConverted(job.out);
    releaseDead5608(); // port 5608

    const bool log = g_logged[ki] < 40 || (tot.loads % 50) == 0;
    if (!log)
        return;
    g_logged[ki]++;
    std::ostringstream o;
    o << "[librw] " << kindName(kind) << " 0x" << std::hex << guestObject << std::dec << ": " << bytes.size()
      << " bytes (" << (lg.fromMemory ? "memory" : "stream type ") ;
    if (!lg.fromMemory)
        o << lg.streamType;
    o << ")";
    if (!lg.fromMemory)
        o << ", " << lg.reads << " reads (" << lg.lateReads << " waited: " << lg.atReturn << " taken on return, "
          << lg.caught << " bytes as inflated), "
          << lg.skips << " skips (" << lg.skipped << " bytes)";
    if (!job.ok || (kind == Kind::World && sectors == 0 && !job.plain))
    {
        o << (job.ok ? " -- no sectors converted" : " -- librw couldn't read it");
        static int s_saved = 0;
        if (s_saved < 6)
        {
            ++s_saved;
            char name[64];
            std::snprintf(name, sizeof name, "librw_unread_%d_%s.bin", s_saved,
                          kind == Kind::Clump ? "clump" : kind == Kind::World ? "world" : "txd");
            if (FILE *f = std::fopen(name, "wb"))
            {
                std::fwrite(bytes.data(), 1, bytes.size(), f);
                std::fclose(f);
                o << " (saved as logs\\" << name << ")";
            }
        }
    }
    else if (kind == Kind::TexDict)
        o << " -> " << job.t.textures << " textures";
    else
    {
        o << " -> ";
        if (kind == Kind::World && job.plain)
            o << "a plain (collision) world: nothing to draw; ";
        else if (kind == Kind::World)
            o << sectors << " sectors, ";
        o << job.t.atomics << " atomics, " << job.t.ps2 << " PS2 models converted (" << job.t.verts << " vertices, "
          << job.t.tris << " triangles)";
        if (job.t.unknownLayout)
            o << ", " << job.t.unknownLayout << " with a vertex layout librw doesn't read";
        if (job.skipped)
            o << ", " << job.skipped << " sectors skipped";
    }
    o << " | totals: " << tot.loads << " loaded, " << tot.failed << " unreadable, " << g_objects.size()
      << " objects kept; " << g_bound << " materials given their textures, " << g_unbound << " still without"; // 0137
    std::cerr << o.str() << std::endl;
}

void queueLoad6906(const uint8_t *rdram, Kind kind, std::vector<uint8_t> &&bytes, uint32_t guestObject, const LoadLog6906 &lg);

void finishLoad(const uint8_t *rdram, uint32_t guestObject)
{
    dumpGuest(rdram, g_cap.kind, guestObject);
    Capture &cap = g_cap;
    static int s_streamDumps = 0;
    if (!cap.fromMemory && s_streamDumps < 3)
    {
        ++s_streamDumps;
        std::ostringstream o;
        o << "[librw] the game's stream 0x" << std::hex << cap.stream << ":";
        for (uint32_t w : cap.streamWords)
            o << ' ' << w;
        std::cerr << o.str() << std::dec << std::endl;
    }
    const int ki = (int)cap.kind;
    std::vector<uint8_t> bytes;
    if (cap.fromMemory)
        bytes.swap(cap.bytes);
    else
    {
        // what was read from the stream during the call is the chunk's body: put the header back on
        const uint32_t head = cap.head12422; // port 12422: 12 when the header's room is already at the front
        const size_t body = cap.bytes.size() - head;
        const uint32_t stamp = body >= 12 ? U32(cap.bytes.data() + head + 8) : 0x1C020037u;
        if (head == 12u)
        {
            const uint32_t words[3] = {kindChunk(cap.kind), (uint32_t)body, stamp};
            std::memcpy(cap.bytes.data(), words, 12u);
            bytes.swap(cap.bytes);
            cap.head12422 = 0u;
        }
        else
        {
            Put32(bytes, kindChunk(cap.kind));
            Put32(bytes, (uint32_t)body);
            Put32(bytes, stamp);
            bytes.insert(bytes.end(), cap.bytes.begin() + head, cap.bytes.end());
        }
        cap.bytes.clear();
    }
    // port 5607: the capture's buffers let go (clear() kept their memory: the biggest chunk and read the game ever
    // loaded, held for the rest of the run, twice over for the read's stage and covered lists)
    static const bool k5607 = [] { const char *e = std::getenv("PS2X_5607_OFF"); return !(e && *e == '1'); }();
    if (k5607)
    {
        std::vector<uint8_t>().swap(cap.bytes);
        if (!cap.inRead)
        {
            std::vector<uint8_t>().swap(cap.stage);
            std::vector<uint8_t>().swap(cap.covered);
        }
    }
    // port 6906: the conversion goes to the helper thread
    LoadLog6906 lg;
    lg.fromMemory = cap.fromMemory;
    lg.streamType = cap.streamType;
    lg.reads = cap.reads;
    lg.skips = cap.skips;
    lg.lateReads = cap.lateReads;
    lg.atReturn = cap.atReturn;
    lg.skipped = cap.skipped;
    lg.caught = cap.caught;
    (void)ki;
    if (on6906())
    {
        queueLoad6906(rdram, cap.kind, std::move(bytes), guestObject, lg);
        return;
    }
    keepLoaded6906(rdram, cap.kind, bytes, guestObject, lg, nullptr);
}

void push6906Load(Kind kind, std::vector<uint8_t> &&bytes, uint32_t guestObject, const LoadLog6906 &lg, bool haveSnap,
                  Snap6906 &&snap);
void queueLoad6906(const uint8_t *rdram, Kind kind, std::vector<uint8_t> &&bytes, uint32_t guestObject, const LoadLog6906 &lg)
{
    Snap6906 snap;
    if (guestObject && kind == Kind::Clump)
        snapClumpGeometry6906(rdram, guestObject, snap.geo, snap.verts);
    if (guestObject && kind == Kind::TexDict)
        ps2xLibrwNoteGuestTxd(rdram, guestObject); // (sho patch 0144: read now, the game's dictionary as it is)
    if (guestObject && on6908()) // port 6908: the addresses the game will draw this load by
    {
        if (kind == Kind::World)
            snap.keys6908.push_back(guestObject);
        else if (kind == Kind::Clump)
        {
            for (uint32_t g : snap.geo)
                if (g)
                    snap.keys6908.push_back(g);
        }
        else if (kind == Kind::TexDict && (ps2xRamOff9711(guestObject)) + 0x20u <= g_ps2xRamBytes9711)
        {
            const uint32_t head = guestObject + 8u;
            int n = 0;
            for (uint32_t link = rd32(rdram, head); link != 0u && link != head && n < 4096; link = rd32(rdram, link), ++n)
            {
                const uint32_t tex = link - 8u;
                if ((ps2xRamOff9711(tex)) + 0x30u > g_ps2xRamBytes9711)
                    break;
                const uint32_t raster = rd32(rdram, tex);
                if (raster)
                    snap.keys6908.push_back(raster);
            }
        }
    }
    push6906Load(kind, std::move(bytes), guestObject, lg, true, std::move(snap));
}
} // namespace

namespace
{
// the RwStreamRead in progress on the captured stream: its bytes are taken when it returns, or -- when it waited for
// the disc and came back through the scheduler -- at the next thing that happens on the stream
void flushRead(const uint8_t *rdram, uint32_t got, bool late, bool atReturn = false)
{
    Capture &c = g_cap;
    if (!c.inRead)
        return;
    c.inRead = false;
    g_ps2xLibrwWaitRet.store(0u, std::memory_order_relaxed);
    c.reads++;
    if (late)
        c.lateReads++;
    if (atReturn)
    {
        // sho patch 0124: back at its caller, the read's buffer holds exactly what it read (the caller hasn't had
        // a chance to reuse it), so it is taken as it is
        c.atReturn++;
        late = false;
    }
    const uint32_t dst = ps2xRamOff9711(c.readDest);
    if (got && got < 64u * 1024u * 1024u && dst + got <= g_ps2xRamBytes9711 &&
        c.bytes.size() - c.head12422 < 128u * 1024u * 1024u) // port 12422: the header's room isn't read bytes
    {
        const size_t at = c.bytes.size();
        c.bytes.insert(c.bytes.end(), rdram + dst, rdram + dst + got);
        if (late)
            for (uint32_t i = 0; i < got && i < c.covered.size(); ++i)
                if (c.covered[i])
                {
                    c.bytes[at + i] = c.stage[i];
                    c.caught++;
                }
    }
    c.stage.clear();
    c.covered.clear();
    c.inflZ = 0;
}

// an inflate into the read in progress: keep what it wrote
void noteInflate(const uint8_t *rdram)
{
    Capture &c = g_cap;
    const uint32_t out = rd32(rdram, c.inflZ + 0x10u), from = c.inflOut;
    c.inflZ = 0;
    if (out <= from || out - from > 16u * 1024u * 1024u || c.stage.empty())
        return;
    const uint32_t lo = std::max(from, c.readDest), hi = std::min(out, c.readDest + (uint32_t)c.stage.size());
    for (uint32_t a = lo; a < hi; ++a)
    {
        c.stage[a - c.readDest] = rdram[ps2xRamOff9711(a)];
        c.covered[a - c.readDest] = 1u;
    }
}

void endCapture(const uint8_t *rdram, uint32_t guestObject)
{
    flushRead(rdram, g_cap.readLen, true);
    if (guestObject) // the game read it: so does librw
        finishLoad(rdram, guestObject);
    g_cap = Capture{};
    g_ps2xLibrwWaitRet.store(0u, std::memory_order_relaxed); // sho patch 0124
}

Kind kindOf(uint32_t pc)
{
    return pc == kRpClumpStreamRead ? Kind::Clump : pc == kRpWorldStreamRead ? Kind::World : Kind::TexDict;
}
} // namespace

// sho-decomp-clean port 2100: librw's OpenGL 3 backend started in the game's window (main thread, after the window
// opened and before the game's threads run; its context current). Without the GL3 build: nothing to do (false).
bool ps2xLibrwOpenOnWindow(void *window)
{
#if defined(PS2X_LIBRW_GL3)
    if (!enabled())
        return false;
    if (!start(window))
    {
        g_failed = true;
        std::cerr << "[librw] couldn't start librw; the bridge is off" << std::endl;
        return false;
    }
    return true;
#else
    (void)window;
    return false;
#endif
}

// sho-decomp-clean port 2101: librw's OpenGL 3 backend runs on the window (ps2x_librw_draw.cpp may draw with it)
// port 6622: RENDERER VULKAN / DIRECTX 12 (no OpenGL context): the bridge off, as when librw couldn't start
void ps2xLibrwOff6622()
{
#if defined(PS2X_LIBRW_GL3)
    g_failed = true;
#endif
}

bool ps2xLibrwGl3Started()
{
#if defined(PS2X_LIBRW_GL3)
    return g_started && !g_failed;
#else
    return false;
#endif
}

bool ps2xLibrwWants(uint32_t pc, uint32_t sourcePc)
{
    return pc == kInflate || pc == kRpClumpStreamRead || pc == kRpWorldStreamRead || pc == kRwTexDictionaryStreamRead ||
           pc == kRwStreamRead || pc == kRwStreamSkip || sourcePc == kAfterClump || sourcePc == kAfterWorld ||
           sourcePc == kAfterTexDict;
}

// Called before a call to one of the addresses above, or from one of the handlers' call sites (gpr = the 32
// registers). Returns true when the call should run right away (not be deferred by the scheduler) so
// ps2xLibrwAfterCall sees it return.
// sho patch 0180: true when PC SETTINGS are loaded and RENDERER isn't GPU + LIBRW (ps2_runtime.cpp)
bool ps2xPcLibrwNotWanted();
namespace
{
    // sho patch 0180: PS2X_LIBRW_ALWAYS=1 -- rooms and models are converted for librw with any renderer (as before 0180)
    bool librwAlways()
    {
        static const bool on = []
        {
            const char *e = std::getenv("PS2X_LIBRW_ALWAYS");
            return e && e[0] == '1';
        }();
        return on;
    }
}

bool ps2xLibrwBeforeCall(uint8_t *rdram, uint32_t pc, uint32_t sourcePc, uint32_t returnPc, const uint32_t *gpr)
{
    if (!enabled())
        return false;
    std::lock_guard<std::mutex> lock(capMutex6906()); // (port 6906: the capture's own lock)
    const uint32_t a0 = gpr[4], a1 = gpr[5], a2 = gpr[6];
    if (sourcePc == kAfterClump || sourcePc == kAfterWorld || sourcePc == kAfterTexDict)
    {
        const Kind k = sourcePc == kAfterClump ? Kind::Clump : sourcePc == kAfterWorld ? Kind::World : Kind::TexDict;
        if (g_cap.active && g_cap.kind == k)
            endCapture(rdram, sourcePc == kAfterClump ? gpr[16] : gpr[17]);
        return false;
    }
    if (pc == kInflate)
    {
        if (!g_cap.active || g_cap.fromMemory || !g_cap.inRead)
            return false;
        g_cap.inflZ = a0;
        g_cap.inflOut = rd32(rdram, a0 + 0x10u);
        return true;
    }
    if (pc == kRwStreamRead || pc == kRwStreamSkip)
    {
        if (!g_cap.active || g_cap.fromMemory || a0 != g_cap.stream)
            return false;
        flushRead(rdram, g_cap.readLen, true); // one that waited
        if (pc == kRwStreamSkip)
        {
            // skipped bytes (a chunk the game doesn't read): kept as zeros so the offsets stay right
            g_cap.skips++;
            g_cap.skipped += a1;
            if (a1 < 64u * 1024u * 1024u && g_cap.bytes.size() - g_cap.head12422 < 128u * 1024u * 1024u) // port 12422
                g_cap.bytes.insert(g_cap.bytes.end(), a1, 0u);
            return false;
        }
        g_cap.readDest = a1;
        g_cap.readLen = a2;
        g_cap.inRead = true;
        g_cap.readRet = returnPc; // sho patch 0124
        g_cap.readSp = gpr[29];
        g_ps2xLibrwWaitRet.store(returnPc, std::memory_order_relaxed);
        if (a2 < 64u * 1024u * 1024u)
        {
            g_cap.stage.assign(a2, 0u);
            g_cap.covered.assign(a2, 0u);
        }
        return true;
    }
    // sho patch 0180: a new load isn't converted for librw unless librw draws (the conversion runs on the game
    // thread and is a load hitch with the PS2 renderer). One already being read is finished. Switching RENDERER to
    // GPU + LIBRW in game shows rooms loaded from then on.
    if (!g_cap.active && !librwAlways() && ps2xPcLibrwNotWanted())
        return false;
    if (g_cap.active)
    {
        // a reader whose end wasn't seen (shouldn't happen): drop it rather than mix two loads
        std::cerr << "[librw] a " << kindName(g_cap.kind) << " load's end wasn't seen; dropped" << std::endl;
        g_cap = Capture{};
        g_ps2xLibrwWaitRet.store(0u, std::memory_order_relaxed); // sho patch 0124
    }
    Capture &c = g_cap;
    c.active = true;
    c.kind = kindOf(pc);
    c.stream = a0;
    c.streamType = rd32(rdram, a0);
    for (uint32_t i = 0; i < 8u; ++i)
        c.streamWords[i] = rd32(rdram, a0 + i * 4u);
    if (c.streamType == 3u) // memory stream: the chunk is right there
    {
        const uint32_t pos = rd32(rdram, a0 + 0xC), size = rd32(rdram, a0 + 0x10), block = rd32(rdram, a0 + 0x14);
        const uint32_t id = kindChunk(c.kind);
        uint32_t at = 0xFFFFFFFFu;
        if (pos >= 12u && rd32(rdram, block + pos - 12u) == id)
            at = pos - 12u; // the caller read the chunk header (RwStreamFindChunk) -- the usual case
        else if (pos + 12u <= size && rd32(rdram, block + pos) == id)
            at = pos;
        if (at != 0xFFFFFFFFu)
        {
            const uint32_t len = rd32(rdram, block + at + 4u);
            if (len <= size - at - 12u && len < 64u * 1024u * 1024u &&
                (ps2xRamOff9711(block + at)) + 12u + len <= g_ps2xRamBytes9711)
            {
                c.bytes.resize(12u + len);
                std::memcpy(c.bytes.data(), rdram + (ps2xRamOff9711(block + at)), 12u + len);
                c.fromMemory = true;
            }
        }
    }
    if (!c.fromMemory && ps2xOn12422()) // port 12422: room for the header up front, and a list that starts big
    {
        c.bytes.reserve(64u * 1024u);
        c.bytes.resize(12u);
        c.head12422 = 12u;
    }
    return true;
}

void ps2xLibrwAfterCall(uint8_t *rdram, uint32_t pc, uint32_t v0)
{
    if (!enabled())
        return;
    std::lock_guard<std::mutex> lock(capMutex6906()); // (port 6906: the capture's own lock)
    if (!g_cap.active)
        return;
    if (pc == kInflate)
    {
        if (g_cap.inRead && g_cap.inflZ)
            noteInflate(rdram);
        return;
    }
    if (pc == kRwStreamRead)
    {
        flushRead(rdram, v0, false);
        return;
    }
    if (pc == kRwStreamSkip || kindOf(pc) != g_cap.kind)
        return;
    endCapture(rdram, v0);
}

// sho patch 0124: the EE scheduler is about to run returnPc (g_ps2xLibrwWaitRet): a RwStreamRead that waited for the
// disc has got back to its caller. Its bytes are taken now, before the caller can reuse the buffer (the GEOMETRY /
// FRAMELIST chunk headers that came out as stack garbage: they were taken at the next stream event instead).
void ps2xLibrwResumedAt(uint8_t *rdram, uint32_t pc, uint32_t sp, uint32_t v0)
{
    if (!enabled())
        return;
    std::lock_guard<std::mutex> lock(capMutex6906()); // (port 6906: the capture's own lock)
    Capture &c = g_cap;
    if (!c.active || !c.inRead || c.fromMemory || pc != c.readRet || sp != c.readSp)
        return;
    flushRead(rdram, v0 <= c.readLen ? v0 : c.readLen, true, true);
}


// ---- sho patch 0123: RENDERER = GPU + LIBRW's preview. The window asks for the converted worlds and textures;
// they're turned into plain triangle lists / RGBA images the first time it asks (under the bridge's lock, on the
// window's thread), and kept until the guest object is replaced.
namespace
{
std::unordered_map<uint32_t, std::shared_ptr<Ps2xLibrwPreviewWorld>> g_pvWorlds;
// sho patch 0124: each image is kept with the dictionary load (its serial) it came from, so a new dictionary only
// redoes the names it changes (0123 redid every texture whenever anything loaded)
std::unordered_map<std::string, std::pair<uint64_t, std::shared_ptr<Ps2xLibrwPreviewTexture>>> g_pvTex;
std::unordered_map<std::string, uint64_t> g_pvTexFrom; // name -> serial of the dictionary g_pvTexIndex took it from
std::unordered_map<std::string, Texture *> g_pvTexIndex;
uint64_t g_pvTexIndexSerial = ~0ull;

// port 5608: KEPT TEXTURES LET GO ONCE THE GAME HAS NONE OF THAT NAME (the RAM audit, 12-02). 0193 kept, for every name
// of every destroyed dictionary, its newest librw texture (PS2 raster) for the whole run, and its picture with it: a
// whole playthrough's worth of rooms. They are kept because the game itself keeps some textures past their dictionary
// (the fog and smoke sprites, held by the effects; a zone's textures held by its materials), and those it can still
// draw. A texture the game no longer has a raster for (every raster of that name destroyed: ps2xLibrwRasterDestroyed5608)
// it can't draw until it reads a dictionary with it again, which brings a new texture; so the kept one goes, with its
// picture. Under g_mutex (each load, and every 5 s with the RAM line). PS2X_5608_OFF=1: kept for the run as before
size_t g_released5608 = 0, g_releasedBytes5608 = 0;
void releaseDead5608()
{
    if (!kept5608On() || g_keptTex.empty())
        return;
    std::vector<std::string> dead;
    {
        std::lock_guard<std::mutex> lock(g_rasterMutex);
        for (const auto &kv : g_keptTex)
            if (g_deadNames5608.count(kv.first))
                dead.push_back(kv.first);
    }
    for (const std::string &name : dead)
    {
        auto k = g_keptTex.find(name);
        if (k == g_keptTex.end())
            continue;
        Texture *t = k->second.second;
        const uint64_t serial = k->second.first;
        auto ix = g_pvTexIndex.find(name);
        if (ix != g_pvTexIndex.end() && ix->second == t) // (its picture, if it was the one the name found)
        {
            g_pvTexIndex.erase(ix);
            auto pv = g_pvTex.find(name);
            if (pv != g_pvTex.end() && pv->second.first == serial)
            {
                if (const Ps2xLibrwPreviewTexture *p = pv->second.second.get())
                    g_releasedBytes5608 += p->rgba.capacity() + p->index5600.capacity() + p->palette5600.capacity();
                g_pvTex.erase(pv);
            }
            g_pvTexFrom.erase(name);
        }
        if (t)
        {
            if (t->raster && t->raster->platform == PLATFORM_PS2 && t->refCount <= 1)
                g_releasedBytes5608 += GETPS2RASTEREXT(t->raster)->dataSize;
            t->destroy(); // (our reference; a material still holding it keeps it)
        }
        g_keptTex.erase(k);
        ++g_released5608;
    }
}

std::string lowerName(const char *n)
{
    std::string s;
    for (int i = 0; i < 32 && n[i]; ++i)
        s.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(n[i]))));
    return s;
}

struct PvWorldJob
{
    const Converted *c;
    Ps2xLibrwPreviewWorld *w;
};
// port 12417: PS2X_12417_OFF=1 = appendAtomic makes each triangle's mesh key again (as before)
static bool ps2xOn12417()
{
    static const bool on = []
    {
        const char *e = std::getenv("PS2X_12417_OFF");
        return !(e && e[0] == '1');
    }();
    return on;
}
// one atomic's triangles into w, one mesh per texture; ltm: where to put them (null: the atomic's own space).
// vidx (sho patch 0141): the geometry's vertex behind each vertex written, per mesh (to pose a character)
void appendAtomic(Atomic *a, const Matrix *ltm, Ps2xLibrwPreviewWorld &w, std::unordered_map<std::string, size_t> &byTex,
                  std::vector<std::vector<uint16_t>> *vidx)
{
    Geometry *g = a ? a->geometry : nil;
    if (!g || (g->flags & Geometry::NATIVE) || !g->morphTargets || !g->morphTargets[0].vertices || !g->triangles)
        return;
    const V3d *v = g->morphTargets[0].vertices;
    const V3d *nv = g->morphTargets[0].normals; // sho patch 0143
    const TexCoords *tc = g->numTexCoordSets > 0 ? g->texCoords[0] : nil;
    const bool prelit = (g->flags & Geometry::PRELIT) && g->colors;
    const bool lit = (g->flags & Geometry::LIGHT) != 0; // sho patch 0205
    const RGBA *col = prelit ? g->colors : nil; // sho patch 0143: (colours without the PRELIT flag aren't a prelight)
    // sho patch 0214: RenderWare multiplies by the material colour only with this flag (the effects carry it)
    const bool modulate = (g->flags & Geometry::MODULATE) != 0;
    // port 12417: a triangle's mesh depends only on its material (and this atomic's flags), so the mesh key -- a text
    // built from several strings -- is made once per material, not once per triangle (each made and dropped a few
    // strings: thousands of small memory requests per model and per level). Same meshes, same order.
    const bool keyOnce12417 = ps2xOn12417();
    static thread_local std::vector<int64_t> t_meshOfMat12417;
    if (keyOnce12417)
        t_meshOfMat12417.assign(static_cast<size_t>(g->matList.numMaterials > 0 ? g->matList.numMaterials : 0), -1);
    for (int32 t = 0; t < g->numTriangles; ++t)
    {
        const Triangle &tri = g->triangles[t];
        Material *m = tri.matId < g->matList.numMaterials ? g->matList.materials[tri.matId] : nil;
        // port 12417: the mesh this material already has, or (first triangle of the material) its key made below; a
        // material number past the list (no material: its key holds the number) is worked out every time, as before
        const bool cached12417 = keyOnce12417 && tri.matId < g->matList.numMaterials;
        const size_t slot12417 = cached12417 ? tri.matId : 0u;
        size_t meshIndex12417 = 0;
        if (cached12417 && t_meshOfMat12417[slot12417] >= 0)
            meshIndex12417 = static_cast<size_t>(t_meshOfMat12417[slot12417]);
        else
        { // (port 12417: the block below is as before, not indented again)
        const std::string tex = (m && m->texture) ? lowerName(m->texture->name) : std::string();
        const int fx = m ? MatFX::getEffects(m) : 0;
        const bool envMask = fx == MatFX::ENVMAP || fx == MatFX::BUMPENVMAP;
        // sho patch 0172: a model's see-through material (its alpha below 255, a UV transform or a dual pass) is its
        // own mesh, numbered by its material
        // sho patch 0192: in a level too (vidx null: the level's own atomics). 0172 kept them to models, so the level's
        // see-through materials -- the truck's headlight beam (FX_light_beam2, alpha 102), the burning house's smoke
        // cards, the town's fog sheets -- were drawn solid, cut out at alpha 1/8: bright boxes and grey sheets
        const bool see = m &&
                         (m->color.alpha < 255 || fx == MatFX::DUAL || fx == MatFX::UVTRANSFORM || fx == MatFX::DUALUVTRANSFORM);
        // sho patch 0143: prelit or not, and an env-mapped one, each its own mesh
        std::string key = tex + (prelit ? '\x02' : '\x01') + (envMask ? '\x04' : '\x03') + (lit ? '\x06' : '\x07'); // (0205: lit)
        // port 4411: the texture's addressing and filter (a clamped one and a repeating one of the same name kept apart)
        const uint8_t addrU = (m && m->texture) ? static_cast<uint8_t>(m->texture->getAddressU()) : 0u;
        const uint8_t addrV = (m && m->texture) ? static_cast<uint8_t>(m->texture->getAddressV()) : 0u;
        const uint8_t filt = (m && m->texture) ? static_cast<uint8_t>(m->texture->getFilter()) : 0u;
        key += '\x09' + std::to_string(addrU * 100 + addrV * 10 + filt);
        // port 4425: whether the game's textures have mip levels and use a mip filter (RenderWare's PS2 driver keeps them
        // in TEX1's MXL / MMIN; librw draws every texture with no mipmaps, as 4411 took the PS2 to). Logged once per
        // texture that has levels or a mip filter, so a play shows if librw needs them. Log only
        if (m && m->texture && m->texture->raster)
        {
            const int levels = m->texture->raster->getNumLevels();
            if (levels > 1 || filt >= static_cast<uint8_t>(Texture::MIPNEAREST))
            {
                static std::unordered_set<std::string> s_told4425;
                if (s_told4425.size() < 300u && s_told4425.insert(tex).second)
                    std::fprintf(stderr, "[fixes] port 4425: texture '%s' has %d mip levels, filter %u (%dx%d)\n", tex.c_str(), levels,
                                 static_cast<unsigned>(filt), m->texture->raster->width, m->texture->raster->height);
            }
        }
        // port 4413: an env-mapped material's shine (MatFX env: texture, coefficient, fbAlpha, its frame)
        std::string envTex;
        float envCoef = 0.0f;
        bool envFba = false, envFrame = false;
        if (envMask)
            if (MatFX *efx = MatFX::get(m))
            {
                const int ei = efx->getEffectIndex(MatFX::ENVMAP);
                if (ei >= 0 && efx->fx[ei].env.tex && efx->fx[ei].env.coefficient > 0.0f)
                {
                    envTex = lowerName(efx->fx[ei].env.tex->name);
                    envCoef = efx->fx[ei].env.coefficient;
                    envFba = efx->fx[ei].env.fbAlpha != 0;
                    envFrame = efx->fx[ei].env.frame != nil;
                    key += '\x0A' + envTex + ':' + std::to_string(static_cast<int>(envCoef * 1000.0f)) + (envFba ? "f" : "");
                }
            }
        if (see)
            key += '\x05' + std::to_string(tri.matId) +
                   (vidx ? std::string() : ':' + std::to_string(reinterpret_cast<uintptr_t>(a))); // (0192: a level's, per atomic)
        else if (vidx && modulate) // sho patch 0214: a model's mesh is one material (drawn with its colour of the frame)
            key += '\x08' + std::to_string(tri.matId);
        auto it = byTex.find(key);
        if (it == byTex.end())
        {
            it = byTex.emplace(key, w.meshes.size()).first;
            w.meshes.emplace_back();
            w.meshes.back().texture = tex;
            w.meshes.back().prelit = prelit;
            w.meshes.back().lit = lit; // sho patch 0205
            w.meshes.back().alphaIsEnvMask = envMask;
            w.meshes.back().addrU = addrU; // port 4411
            w.meshes.back().addrV = addrV;
            w.meshes.back().filter = filt;
            w.meshes.back().envTexture = envTex; // port 4413
            w.meshes.back().envCoef = envCoef;
            w.meshes.back().envFbAlpha = envFba;
            w.meshes.back().envOwnFrame = envFrame;
            if (see) // sho patch 0172
            {
                Ps2xLibrwPreviewMesh &pm = w.meshes.back();
                pm.seeThrough = true;
                pm.matIndex = tri.matId;
                MatFX *mfx = MatFX::get(m);
                const int di = mfx ? mfx->getEffectIndex(MatFX::DUAL) : -1;
                if (di >= 0 && mfx->fx[di].dual.tex)
                {
                    pm.dualTexture = lowerName(mfx->fx[di].dual.tex->name);
                    pm.dualSrc = mfx->fx[di].dual.srcBlend;
                    pm.dualDst = mfx->fx[di].dual.dstBlend;
                }
            }
            if (vidx)
                vidx->emplace_back();
            if (vidx && modulate)
            {
                // sho patch 0214: (the colour applied when drawn, not baked in)
                Ps2xLibrwPreviewMesh &pm = w.meshes.back();
                pm.matIndex = tri.matId;
                pm.liveColor = true;
                if (m)
                    pm.matColor = uint32_t(m->color.red) | uint32_t(m->color.green) << 8 | uint32_t(m->color.blue) << 16 |
                                  uint32_t(m->color.alpha) << 24;
            }
        }
        meshIndex12417 = it->second;
        if (cached12417)
            t_meshOfMat12417[slot12417] = static_cast<int64_t>(meshIndex12417);
        } // port 12417
        Ps2xLibrwPreviewMesh &mesh = w.meshes[meshIndex12417];
        const RGBA mc = (m && !(vidx && modulate)) ? m->color : RGBA{255, 255, 255, 255}; // (sho patch 0214: a model's applied when drawn)
        if (tri.v[0] >= g->numVertices || tri.v[1] >= g->numVertices || tri.v[2] >= g->numVertices)
            continue; // sho patch 0124: a bad index skips the triangle (dropping one vertex shifted the rest)
        // sho patch 0143: the triangle's own normal, for a geometry without normals
        V3d fn = cross(sub(v[tri.v[1]], v[tri.v[0]]), sub(v[tri.v[2]], v[tri.v[0]]));
        {
            const float l = length(fn);
            fn = l > 1e-12f ? scale(fn, 1.0f / l) : V3d{0.0f, 0.0f, 1.0f};
        }
        for (int k = 0; k < 3; ++k)
        {
            const uint16 vi = tri.v[k];
            V3d p = v[vi];
            V3d nn = nv ? nv[vi] : fn;
            if (ltm)
            {
                V3d::transformPoints(&p, &p, 1, ltm);
                V3d::transformVectors(&nn, &nn, 1, ltm);
            }
            mesh.nrm.push_back(nn.x);
            mesh.nrm.push_back(nn.y);
            mesh.nrm.push_back(nn.z);
            mesh.pos.push_back(p.x);
            mesh.pos.push_back(p.y);
            mesh.pos.push_back(p.z);
            mesh.uv.push_back(tc ? tc[vi].u : 0.0f);
            mesh.uv.push_back(tc ? tc[vi].v : 0.0f);
            const RGBA c = col ? col[vi] : RGBA{255, 255, 255, 255};
            mesh.rgba.push_back(static_cast<uint8_t>(c.red * mc.red / 255));
            mesh.rgba.push_back(static_cast<uint8_t>(c.green * mc.green / 255));
            mesh.rgba.push_back(static_cast<uint8_t>(c.blue * mc.blue / 255));
            mesh.rgba.push_back(static_cast<uint8_t>(c.alpha * mc.alpha / 255));
            if (vidx)
                (*vidx)[meshIndex12417].push_back(vi); // (port 12417: was it->second, the same mesh)
        }
        w.triangles++;
    }
}
// port 5607: ONE CPU COPY OF A LEVEL (12-02: "Only release original data when you know nothing else needs it").
// A world's sectors are read by librw (uninstanced from the PS2's VIF data: positions, normals, uvs, colours,
// triangles, mesh indices) only for buildPreviewWorld's triangle lists, made once per world (g_pvWorlds keeps them
// until the world is replaced, and then its librw copy goes with it). After that the bridge reads only the sectors'
// materials (bindTextures, offerHeld, the 0137 texture list) and nothing draws the librw clumps (the triangle lists
// are what ps2x_librw_draw / the window draw), so the vertex and triangle arrays are freed; the geometry, its
// materials and its morph targets' bounding spheres stay. Collision worlds (plain) are never touched; models keep
// theirs (posed every frame). PS2X_5607_OFF=1: kept as before
size_t g_freed5607 = 0;
void dropWorldGeometry5607(Converted &c)
{
    static const bool on = [] { const char *e = std::getenv("PS2X_5607_OFF"); return !(e && *e == '1'); }();
    if (!on || c.kind != Kind::World || c.plain)
        return;
    for (Clump *cl : c.clumps)
    {
        if (!cl)
            continue;
        FORLIST(lnk, cl->atomics)
        {
            Atomic *a = Atomic::fromClump(lnk);
            Geometry *g = a ? a->geometry : nil;
            if (!g || (g->flags & Geometry::NATIVE) || g->refCount > 1 || !g->morphTargets || g->numMorphTargets <= 0)
                continue;
            size_t bytes = static_cast<size_t>(g->numTriangles) * sizeof(Triangle);
            if (g->colors)
                bytes += static_cast<size_t>(g->numVertices) * sizeof(RGBA);
            bytes += static_cast<size_t>(g->numTexCoordSets) * g->numVertices * sizeof(TexCoords);
            bytes += static_cast<size_t>(g->numMorphTargets) * g->numVertices * sizeof(V3d) * ((g->flags & Geometry::NORMALS) ? 2u : 1u);
            if (g->meshHeader)
                bytes += static_cast<size_t>(g->meshHeader->totalIndices) * sizeof(uint16);
            rwFree(g->triangles); // (the colours and uvs are in the same block)
            g->triangles = nil;
            g->colors = nil;
            for (int32 i = 0; i < g->numTexCoordSets; ++i)
                g->texCoords[i] = nil;
            // the morph targets' vertices sit after the targets in one block: shrunk to the targets alone
            g->morphTargets = static_cast<MorphTarget *>(rwResize(g->morphTargets, sizeof(MorphTarget) * g->numMorphTargets,
                                                                   MEMDUR_EVENT | ID_GEOMETRY));
            for (int32 i = 0; i < g->numMorphTargets; ++i)
            {
                g->morphTargets[i].vertices = nil;
                g->morphTargets[i].normals = nil;
            }
            rwFree(g->meshHeader);
            g->meshHeader = nil;
            g->numTriangles = 0;
            g->numVertices = 0;
            g_freed5607 += bytes;
        }
    }
}

// port 8104: SKIP WHAT THE CAMERA CAN'T SEE (12-10: "That should be what we do now anyway"). A level's meshes were
// one per texture over the WHOLE level, so every picture drew all of it (to_ca: 42k triangles, most behind the camera
// or past the fog), and no mesh could be left out. RenderWare on the PS2 draws only the world sectors its camera
// sees. Now a level mesh that spreads over more than one cell of a grid laid over the level (cells 32 units, or the
// level's size / 8 when bigger; on its two longest sides) is cut into one mesh per cell, triangle by triangle (by the
// middle of each triangle), in the same order; ps2x_librw_draw.cpp leaves out each piece outside the camera's view.
// See-through level meshes stay as they are (one per atomic already). PS2X_8104_OFF=1: one mesh per texture as before
bool on8104()
{
    static const bool v = []
    {
        const char *e = std::getenv("PS2X_8104_OFF");
        const bool on = !(e && e[0] && e[0] != '0');
        std::fprintf(stderr, "[librw] port 8104: level meshes cut into pieces by area, so what's off screen can be left out (PS2X_8104_OFF=1: off)%s\n",
                     on ? "" : " - OFF");
        return on;
    }();
    return v;
}
void split8104(Ps2xLibrwPreviewWorld &w)
{
    if (!on8104() || w.meshes.empty())
        return;
    float lo[3] = {1e30f, 1e30f, 1e30f}, hi[3] = {-1e30f, -1e30f, -1e30f};
    for (const Ps2xLibrwPreviewMesh &m : w.meshes)
        for (size_t i = 0; i + 2 < m.pos.size(); i += 3)
            for (int k = 0; k < 3; ++k)
            {
                lo[k] = std::min(lo[k], m.pos[i + k]);
                hi[k] = std::max(hi[k], m.pos[i + k]);
            }
    if (!(hi[0] >= lo[0]))
        return;
    int ax[3] = {0, 1, 2}; // the two longest sides first
    std::sort(ax, ax + 3, [&](int a, int b) { return hi[a] - lo[a] > hi[b] - lo[b]; });
    const float ext = hi[ax[0]] - lo[ax[0]];
    const float cell = std::max(32.0f, ext / 8.0f);
    const int nu = std::max(1, std::min(64, static_cast<int>(std::ceil((hi[ax[0]] - lo[ax[0]]) / cell)))),
              nv = std::max(1, std::min(64, static_cast<int>(std::ceil((hi[ax[1]] - lo[ax[1]]) / cell))));
    if (nu * nv <= 1)
        return;
    std::vector<Ps2xLibrwPreviewMesh> out;
    out.reserve(w.meshes.size() * 2u);
    size_t pieces = 0, cut = 0;
    for (Ps2xLibrwPreviewMesh &m : w.meshes)
    {
        const size_t tris = m.pos.size() / 9u;
        if (m.seeThrough || tris < 2u || m.uv.size() < tris * 6u || m.rgba.size() < tris * 12u || m.nrm.size() < tris * 9u)
        {
            out.push_back(std::move(m));
            continue;
        }
        std::vector<int> cellOf(tris);
        std::map<int, size_t> count; // (cells in order)
        for (size_t t = 0; t < tris; ++t)
        {
            const float *p = &m.pos[t * 9u];
            const float cu = (p[ax[0]] + p[3 + ax[0]] + p[6 + ax[0]]) / 3.0f, cv = (p[ax[1]] + p[3 + ax[1]] + p[6 + ax[1]]) / 3.0f;
            const int iu = std::max(0, std::min(nu - 1, static_cast<int>((cu - lo[ax[0]]) / cell)));
            const int iv = std::max(0, std::min(nv - 1, static_cast<int>((cv - lo[ax[1]]) / cell)));
            cellOf[t] = iv * nu + iu;
            ++count[cellOf[t]];
        }
        if (count.size() <= 1u)
        {
            out.push_back(std::move(m));
            continue;
        }
        ++cut;
        // port 8107 (RAM thread 12-10: level lists 6.3 MB -> 42.8 MB with 8104): "piece = m" copied the whole mesh's
        // arrays into every piece and clear() kept that room, so each piece held a full copy of its parent. Now the
        // arrays are taken out of the mesh first (piece = m copies only the settings) and each piece gets exactly its
        // own triangles; the parent's arrays go when this mesh is done. PS2X_8107_OFF=1: as 8104 had it
        static const bool s_on8107 = []
        {
            const char *e = std::getenv("PS2X_8107_OFF");
            const bool on = !(e && e[0] && e[0] != '0');
            std::fprintf(stderr, "[librw] port 8107: level pieces hold only their own triangles%s\n", on ? "" : " - OFF (PS2X_8107_OFF=1)");
            return on;
        }();
        std::vector<float> pos8107, uv8107, nrm8107;
        std::vector<uint8_t> rgba8107;
        if (s_on8107)
        {
            pos8107.swap(m.pos);
            uv8107.swap(m.uv);
            nrm8107.swap(m.nrm);
            rgba8107.swap(m.rgba);
        }
        const std::vector<float> &mPos = s_on8107 ? pos8107 : m.pos, &mUv = s_on8107 ? uv8107 : m.uv, &mNrm = s_on8107 ? nrm8107 : m.nrm;
        const std::vector<uint8_t> &mRgba = s_on8107 ? rgba8107 : m.rgba;
        for (const auto &kv : count)
        {
            Ps2xLibrwPreviewMesh piece = m; // (every field; the arrays refilled below; port 8107: they're empty here)
            piece.pos.clear();
            piece.uv.clear();
            piece.rgba.clear();
            piece.nrm.clear();
            piece.pos.reserve(kv.second * 9u);
            piece.uv.reserve(kv.second * 6u);
            piece.rgba.reserve(kv.second * 12u);
            piece.nrm.reserve(kv.second * 9u);
            for (size_t t = 0; t < tris; ++t)
                if (cellOf[t] == kv.first)
                {
                    piece.pos.insert(piece.pos.end(), mPos.begin() + t * 9u, mPos.begin() + t * 9u + 9u);
                    piece.nrm.insert(piece.nrm.end(), mNrm.begin() + t * 9u, mNrm.begin() + t * 9u + 9u);
                    piece.uv.insert(piece.uv.end(), mUv.begin() + t * 6u, mUv.begin() + t * 6u + 6u);
                    piece.rgba.insert(piece.rgba.end(), mRgba.begin() + t * 12u, mRgba.begin() + t * 12u + 12u);
                }
            out.push_back(std::move(piece));
            ++pieces;
        }
    }
    static int s_logs = 0;
    if (s_logs < 40)
    {
        ++s_logs;
        std::fprintf(stderr, "[librw] port 8104: world 0x%X: %zu meshes -> %zu (%zu cut into %zu pieces; grid %dx%d of %.0f units)\n", w.guest,
                     w.meshes.size(), out.size(), cut, pieces, nu, nv, cell);
    }
    w.meshes = std::move(out);
}

// port 9617 (12-17 1:3x AM CT: "the door on 206 uses the right texture for it's handle but the door for 205
// doesn't"; it turns very white under the flashlight). In the game's own PS2 level file (ho_2_hallway2, the 2nd floor
// hallway) the room 206 door handle was re-textured for the PS2 with the door's texture (ho_hallwaydoor01_ps2), but the
// room 205 handle kept the old light desk texture (ho_lowdesk1), as both still have on the PSP disc: an original-game
// slip, the same on a real PS2. With PS2 BUG FIXES on (read when the level is converted), each 205 handle triangle takes
// the texture and texture mapping of its twin on the 206 door (the same shape, found where the room signs say the other
// door is: the 206 sign's place minus the 205 sign's). PS2X_9617_OFF=1: as the game has it
// port 9623 (12-17 3:12 AM CT after 9619: "the door handle looks better but ... on the side of the door handle
// plate there is a missing texture on both doors"): the few thin side pieces of each plate kept the desk texture
// (ho_lowdesk1) on BOTH doors in the PS2 level (4 triangles on 205 after 9619, the same on 206), with texture mapping
// that doesn't match the door texture around them. With PS2 BUG FIXES on, those side pieces take the door texture
// (ho_hallwaydoor01_ps2) too, each corner the mapping of the nearest corner of the plate's front (within 5 cm), so the
// sides carry on the plate's own edge colour. PS2X_9623_OFF=1: left with the desk texture (as 9619)
static void plateSides9623(Ps2xLibrwPreviewWorld &w, const float sign[3])
{
    static const bool on = [] { const char *e = std::getenv("PS2X_9623_OFF"); return !(e && *e == '1'); }();
    if (!on)
        return;
    auto nearSign = [sign](const float *p)
    {
        const float dx = p[0] - sign[0], dz = p[2] - sign[2];
        return dx * dx + dz * dz < 0.75f * 0.75f && p[1] < sign[1] && p[1] > sign[1] - 0.7f;
    };
    // the plate's front corners (door texture) near this sign, with their mapping
    size_t door = w.meshes.size();
    std::vector<float> dPos, dUv;
    for (size_t mi = 0; mi < w.meshes.size(); ++mi)
    {
        const Ps2xLibrwPreviewMesh &m = w.meshes[mi];
        if (m.texture != "ho_hallwaydoor01_ps2")
            continue;
        const size_t mt = m.pos.size() / 9u;
        if (m.uv.size() < mt * 6u)
            continue;
        for (size_t t = 0; t < mt; ++t)
        {
            const float *v = &m.pos[t * 9u];
            if (!nearSign(v) || !nearSign(v + 3) || !nearSign(v + 6))
                continue;
            if (door == w.meshes.size())
                door = mi;
            dPos.insert(dPos.end(), v, v + 9);
            dUv.insert(dUv.end(), m.uv.begin() + t * 6u, m.uv.begin() + t * 6u + 6u);
        }
    }
    if (door == w.meshes.size() || dPos.empty())
        return;
    size_t moved = 0;
    for (size_t src = 0; src < w.meshes.size(); ++src)
    {
        if (w.meshes[src].texture != "ho_lowdesk1")
            continue;
        const Ps2xLibrwPreviewMesh &sm = w.meshes[src];
        const size_t ntri = sm.pos.size() / 9u;
        if (sm.uv.size() < ntri * 6u || sm.rgba.size() < ntri * 12u || sm.nrm.size() < ntri * 9u)
            continue;
        Ps2xLibrwPreviewMesh keep = sm;
        keep.pos.clear(); keep.uv.clear(); keep.rgba.clear(); keep.nrm.clear();
        size_t here = 0;
        for (size_t t = 0; t < ntri; ++t)
        {
            const float *v = &sm.pos[t * 9u];
            float uv[6];
            bool take = nearSign(v) && nearSign(v + 3) && nearSign(v + 6);
            for (int a = 0; a < 3 && take; ++a)
            {
                float best = 0.05f * 0.05f;
                int bi = -1;
                for (size_t k = 0; k < dPos.size() / 3u; ++k)
                {
                    const float x = dPos[k * 3u] - v[a * 3], y = dPos[k * 3u + 1u] - v[a * 3 + 1], z = dPos[k * 3u + 2u] - v[a * 3 + 2];
                    const float d2 = x * x + y * y + z * z;
                    if (d2 < best)
                    {
                        best = d2;
                        bi = static_cast<int>(k);
                    }
                }
                if (bi < 0)
                    take = false;
                else
                {
                    uv[a * 2] = dUv[static_cast<size_t>(bi) * 2u];
                    uv[a * 2 + 1] = dUv[static_cast<size_t>(bi) * 2u + 1u];
                }
            }
            Ps2xLibrwPreviewMesh &dst = take ? w.meshes[door] : keep;
            dst.pos.insert(dst.pos.end(), sm.pos.begin() + t * 9u, sm.pos.begin() + t * 9u + 9u);
            if (take)
                dst.uv.insert(dst.uv.end(), uv, uv + 6);
            else
                dst.uv.insert(dst.uv.end(), sm.uv.begin() + t * 6u, sm.uv.begin() + t * 6u + 6u);
            dst.rgba.insert(dst.rgba.end(), sm.rgba.begin() + t * 12u, sm.rgba.begin() + t * 12u + 12u);
            dst.nrm.insert(dst.nrm.end(), sm.nrm.begin() + t * 9u, sm.nrm.begin() + t * 9u + 9u);
            if (take)
                ++here;
        }
        if (here)
        {
            w.meshes[src] = std::move(keep);
            moved += here;
        }
    }
    if (moved)
        std::fprintf(stderr, "[librw] port 9623: %zu side pieces of a door handle plate given the door texture (PS2 BUG FIXES; PS2X_9623_OFF=1: as 9619)\n", moved);
}

void fix205Handle9617(Ps2xLibrwPreviewWorld &w)
{
    static const bool on = [] { const char *e = std::getenv("PS2X_9617_OFF"); return !(e && *e == '1'); }();
    if (!on)
        return;
    auto centre = [&w](const char *tex, float c[3]) -> bool
    {
        for (const Ps2xLibrwPreviewMesh &m : w.meshes)
            if (m.texture == tex && m.pos.size() >= 9u)
            {
                const size_t n = m.pos.size() / 3u;
                c[0] = c[1] = c[2] = 0.0f;
                for (size_t i = 0; i < n; ++i)
                    for (int k = 0; k < 3; ++k)
                        c[k] += m.pos[i * 3u + k];
                for (int k = 0; k < 3; ++k)
                    c[k] /= static_cast<float>(n);
                return true;
            }
        return false;
    };
    float s205[3], s206[3];
    if (!centre("ho_2_sign_205", s205) || !centre("ho_2_sign_206", s206))
        return;
    if (!ps2xPs2FixesOn())
        return;
    const float d[3] = {s206[0] - s205[0], s206[1] - s205[1], s206[2] - s205[2]};
    for (size_t src = 0; src < w.meshes.size(); ++src)
    {
        if (w.meshes[src].texture != "ho_lowdesk1")
            continue;
    // port 9619 (12-17 2:57 AM CT after 9617: "The door handle is also not fixed"; no 9617 line in the log): the
    // two signs are 5.327 m apart but the two handles 5.337 m, so 9617's 1 cm match found no twin. Now 5 mm across
    // the move and 2.5 cm along it (checked against the disc's ho_2_hallway2: 20 of the 24 handle triangles get the
    // door texture, 4 keep the desk one, as on the 206 door)
    float dl = std::sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
    if (dl < 1e-3f)
        return;
    float tolv[3];
    for (int k = 0; k < 3; ++k)
        tolv[k] = 0.005f + 0.02f * std::fabs(d[k]) / dl;
    auto same = [&tolv](const float *a, const float *b) { return std::fabs(a[0] - b[0]) < tolv[0] && std::fabs(a[1] - b[1]) < tolv[1] && std::fabs(a[2] - b[2]) < tolv[2]; };
    auto nearSign = [&s205](const float *p)
    {
        const float dx = p[0] - s205[0], dz = p[2] - s205[2];
        return dx * dx + dz * dz < 0.75f * 0.75f && p[1] < s205[1] && p[1] > s205[1] - 0.7f;
    };
    // (moved triangles are added to their twin's mesh; the source mesh keeps the rest)
    Ps2xLibrwPreviewMesh keep = w.meshes[src];
    keep.pos.clear(); keep.uv.clear(); keep.rgba.clear(); keep.nrm.clear();
    std::vector<std::pair<size_t, std::array<float, 6>>> moves; // (target mesh, uvs) per moved triangle, in source order
    std::vector<size_t> movedTris;
    const Ps2xLibrwPreviewMesh &sm = w.meshes[src];
    const size_t ntri = sm.pos.size() / 9u;
    for (size_t t = 0; t < ntri; ++t)
    {
        const float *v = &sm.pos[t * 9u];
        if (!nearSign(v) || !nearSign(v + 3) || !nearSign(v + 6))
            continue;
        float q[9];
        for (int k = 0; k < 9; ++k)
            q[k] = v[k] + d[k % 3];
        bool found = false;
        for (size_t mi = 0; mi < w.meshes.size() && !found; ++mi)
        {
            const Ps2xLibrwPreviewMesh &m = w.meshes[mi];
            const size_t mt = m.pos.size() / 9u;
            if (m.uv.size() < mt * 6u)
                continue;
            for (size_t u = 0; u < mt && !found; ++u)
            {
                const float *o = &m.pos[u * 9u];
                int map[3] = {-1, -1, -1};
                for (int a = 0; a < 3; ++a)
                    for (int b = 0; b < 3; ++b)
                        if (map[a] < 0 && same(q + a * 3, o + b * 3) && map[0] != b && map[1] != b)
                            map[a] = b;
                if (map[0] < 0 || map[1] < 0 || map[2] < 0)
                    continue;
                found = true;
                if (mi == src)
                    break; // (its twin has the same texture: left as it is)
                std::array<float, 6> uv;
                for (int a = 0; a < 3; ++a)
                {
                    uv[a * 2] = m.uv[u * 6u + map[a] * 2u];
                    uv[a * 2 + 1] = m.uv[u * 6u + map[a] * 2u + 1u];
                }
                moves.push_back({mi, uv});
                movedTris.push_back(t);
            }
        }
    }
    if (moves.empty())
        continue;
    size_t mv = 0;
    for (size_t t = 0; t < ntri; ++t)
    {
        const bool moved = mv < movedTris.size() && movedTris[mv] == t;
        Ps2xLibrwPreviewMesh &dst = moved ? w.meshes[moves[mv].first] : keep;
        dst.pos.insert(dst.pos.end(), sm.pos.begin() + t * 9u, sm.pos.begin() + t * 9u + 9u);
        if (moved)
            dst.uv.insert(dst.uv.end(), moves[mv].second.begin(), moves[mv].second.end());
        else
            dst.uv.insert(dst.uv.end(), sm.uv.begin() + t * 6u, sm.uv.begin() + t * 6u + 6u);
        dst.rgba.insert(dst.rgba.end(), sm.rgba.begin() + t * 12u, sm.rgba.begin() + t * 12u + 12u);
        dst.nrm.insert(dst.nrm.end(), sm.nrm.begin() + t * 9u, sm.nrm.begin() + t * 9u + 9u);
        if (moved)
            ++mv;
    }
    w.meshes[src] = std::move(keep);
    std::fprintf(stderr, "[librw] port 9617: the room 205 door handle given the 206 handle's texture (%zu triangles; PS2 BUG FIXES; PS2X_9617_OFF=1: as the game has it)\n",
                 movedTris.size());
    }
    plateSides9623(w, s205); // port 9623: both doors' plate sides
    plateSides9623(w, s206);
}

void buildPreviewWorld(void *arg)
{
    PvWorldJob &j = *static_cast<PvWorldJob *>(arg);
    std::unordered_map<std::string, size_t> byTex;
    for (Clump *cl : j.c->clumps)
    {
        if (!cl)
            continue;
        FORLIST(lnk, cl->atomics)
        {
            Atomic *a = Atomic::fromClump(lnk);
            Frame *f = a ? a->getFrame() : nil;
            appendAtomic(a, f ? f->getLTM() : nil, *j.w, byTex, nullptr);
        }
    }
    // a vertex left out above (a bad index) would leave a list that isn't whole triangles
    for (Ps2xLibrwPreviewMesh &mesh : j.w->meshes)
    {
        const size_t n = mesh.pos.size() / 9u * 3u;
        mesh.pos.resize(n * 3u);
        mesh.uv.resize(n * 2u);
        mesh.rgba.resize(n * 4u);
        mesh.nrm.resize(n * 3u);
    }
    fix205Handle9617(*j.w); // port 9617
    split8104(*j.w); // port 8104
}

struct PvTexJob
{
    Texture *t;
    Ps2xLibrwPreviewTexture *out;
};
void buildPreviewTexture(void *arg)
{
    PvTexJob &j = *static_cast<PvTexJob *>(arg);
    if (!j.t || !j.t->raster)
        return;
    Image *img = j.t->raster->toImage();
    if (!img)
        return;
    // port 5600: a 4-bit / 8-bit texture keeps its indices and palette too (ps2x_librw_draw.cpp puts those on the GPU
    // instead of the RGBA picture). The palette as the RGBA picture comes out of it: unpalettize makes a palette
    // texture with no see-through texel 24-bit, which convertTo32 then makes alpha 255. PS2X_5600_OFF=1: RGBA alone
    static const bool k5600 = [] { const char *e = std::getenv("PS2X_5600_OFF"); return !(e && *e == '1'); }();
    if (k5600 && (img->depth == 4 || img->depth == 8) && img->palette && img->pixels && img->width > 0 && img->height > 0)
    {
        const int n = 1 << img->depth;
        const bool alpha = img->hasAlpha();
        j.out->palBits5600 = img->depth;
        j.out->palette5600.assign(img->palette, img->palette + n * 4);
        if (!alpha)
            for (int i = 0; i < n; ++i)
                j.out->palette5600[static_cast<size_t>(i) * 4u + 3u] = 0xFF;
        j.out->index5600.resize(static_cast<size_t>(img->width) * img->height);
        for (int32 y = 0; y < img->height; ++y)
            for (int32 x = 0; x < img->width; ++x)
                j.out->index5600[static_cast<size_t>(y) * img->width + x] =
                    static_cast<uint8_t>(img->pixels[static_cast<size_t>(y) * img->stride + x] & (n - 1));
    }
    img->unpalettize();
    img->convertTo32();
    if (img->depth == 32 && img->width > 0 && img->height > 0)
    {
        j.out->width = img->width;
        j.out->height = img->height;
        j.out->rgba.resize(static_cast<size_t>(img->width) * img->height * 4u);
        for (int32 y = 0; y < img->height; ++y)
            std::memcpy(&j.out->rgba[static_cast<size_t>(y) * img->width * 4u], img->pixels + static_cast<size_t>(y) * img->stride,
                        static_cast<size_t>(img->width) * 4u);
    }
    img->destroy();
    // port 5605: a palette texture keeps one CPU copy, its indices + palette (the RGBA picture is 4x / 8x bigger and
    // is made again for a moment only where something needs it: ps2xPvRgba5605). PS2X_5605_OFF=1: both kept
    static const bool k5605 = [] { const char *e = std::getenv("PS2X_5605_OFF"); return !(e && *e == '1'); }();
    if (k5605 && j.out->palBits5600 > 0 && ps2xPvTexels5605(*j.out) > 0u && j.out->index5600.size() == ps2xPvTexels5605(*j.out) &&
        j.out->palette5600.size() >= (static_cast<size_t>(1) << j.out->palBits5600) * 4u)
        std::vector<uint8_t>().swap(j.out->rgba);
}
} // namespace

// port 7602 (12-06: door stills and outdoor blinks, "we fixed this on ps2recomp"): 0179's rule brought over to
// librw: the window never waits for a picture that isn't finished, it shows the last finished one. The 7600 log had
// every window freeze (64-172 ms) "before drawing", while the 6906 helper held g_mutex for a whole load. Models
// already took last frame's when the lock was busy (6906); the levels and the texture lookups still waited. Now they
// too take what the window last had. PS2X_7602_OFF=1: they wait as before.
// port 7616 (12-06: "I would rather it just stutter instead of it showing a bad frame"): the window never
// draws a picture with anything left over from an earlier one. A new game frame waits for the bridge's lock as long
// as it takes (after 7615 the helper holds it only to put a load in), instead of 7615's 8 ms then last frame's
// models; 7602's "levels and textures as last shown" is off (the window waits for them too); and 6908's game wait
// for a load it is about to draw goes from 300 ms to 3 s, so a model is never left out of a frame. A wait shows as a
// short stutter (the last picture stays). PS2X_7616_OFF=1: as 7615
bool on7616()
{
    static const bool v = []
    {
        const char *e = std::getenv("PS2X_7616_OFF");
        const bool o = !(e && *e == '1');
        std::fprintf(stderr, "[librw] port 7616: no mixed pictures: the window waits for each new frame's models, levels and textures (PS2X_7616_OFF=1: as 7615)%s\n",
                     o ? "" : " - OFF");
        return o;
    }();
    return v;
}
bool on7602()
{
    if (on7616()) // port 7616: the window waits instead
        return false;
    static const bool v = [] {
        const char *e = std::getenv("PS2X_7602_OFF");
        const bool o = !(e && *e == '1');
        std::fprintf(stderr, "[librw] port 7602: the window never waits for a load: levels and textures as last shown while one converts (PS2X_7602_OFF=1: waits)%s\n", o ? "" : " - OFF");
        return o;
    }();
    return v;
}
thread_local std::vector<std::shared_ptr<const Ps2xLibrwPreviewWorld>> g_winWorlds7602; // (each thread its own: the window's last)
thread_local std::unordered_map<std::string, std::shared_ptr<const Ps2xLibrwPreviewTexture>> g_winTex7602;
thread_local uint64_t g_winTexSerial7602 = 0;
std::atomic<uint64_t> g_skips7602{0};

bool ps2xLibrwPreviewWorlds(std::vector<std::shared_ptr<const Ps2xLibrwPreviewWorld>> &out)
{
    out.clear();
    if (!enabled())
        return false;
    const bool win7602 = !t_helper6907 && on6906() && on7602();
    std::unique_lock<std::mutex> lock(g_mutex, std::defer_lock);
    if (win7602 && !lock.try_lock())
    {
        out = g_winWorlds7602; // port 7602: the levels the window last drew
        g_skips7602.fetch_add(1u, std::memory_order_relaxed);
        return true;
    }
    if (!lock.owns_lock())
        lock.lock();
    struct Keep7602
    {
        bool on;
        std::vector<std::shared_ptr<const Ps2xLibrwPreviewWorld>> &o;
        ~Keep7602()
        {
            if (on)
                g_winWorlds7602 = o;
        }
    } keep7602{win7602, out};
    if (!t_helper6907) // port 6907: the window has the levels of this serial
        g_windowSerial6907.store(g_serial, std::memory_order_release);
    for (auto it = g_pvWorlds.begin(); it != g_pvWorlds.end();)
    {
        auto o = g_objects.find(it->first);
        if (o == g_objects.end() || o->second.serial != it->second->serial)
            it = g_pvWorlds.erase(it);
        else
            ++it;
    }
    for (auto &kv : g_objects)
    {
        const Converted &c = kv.second;
        if (c.kind != Kind::World || c.plain || c.clumps.empty())
            continue;
        auto &w = g_pvWorlds[kv.first];
        if (!w)
        {
            w = std::make_shared<Ps2xLibrwPreviewWorld>();
            w->guest = kv.first;
            w->serial = c.serial;
            PvWorldJob job{&c, w.get()};
            if (!runGuarded(buildPreviewWorld, &job))
            {
                w->meshes.clear();
                w->triangles = 0;
            }
            else if (w->triangles)
                dropWorldGeometry5607(kv.second); // port 5607: the triangle lists are the world's one copy now
            ps2xLibrwSmoothWalls(*w); // port 2500: PS2 BUG FIXES
            ps2xLibrwFloating15020(*w); // port 15020: BUG FIXES: the level's floating loose pieces drawn onto what's under them (ps2_runtime.cpp)
            std::cerr << "[librw] preview: world 0x" << std::hex << kv.first << std::dec << ", " << w->triangles
                      << " triangles in " << w->meshes.size() << " texture groups" << std::endl;
            // sho patch 0138: PS2X_LIBRW_TRIS=1 lists them (texture: triangles), to see what a world has
            static const bool s_tris = []
            {
                const char *e = std::getenv("PS2X_LIBRW_TRIS");
                return e && e[0] == '1';
            }();
            if (s_tris)
            {
                std::ostringstream o;
                o << "[librw]   world 0x" << std::hex << kv.first << std::dec << " by texture:";
                for (const Ps2xLibrwPreviewMesh &m : w->meshes)
                    o << ' ' << (m.texture.empty() ? std::string("(none)") : m.texture) << ' ' << m.pos.size() / 9u;
                std::cerr << o.str() << std::endl;
            }
            ps2xLibrwRubbleFix14700(*w); // port 14700: PS2 BUG FIXES (after the world is smoothed, 15020's pieces placed and listed)
        }
        if (w->triangles)
            out.push_back(w);
    }
    return true;
}

std::shared_ptr<const Ps2xLibrwPreviewTexture> ps2xLibrwPreviewTexture7602(const std::string &name);
std::shared_ptr<const Ps2xLibrwPreviewTexture> ps2xLibrwPreviewTexture(const std::string &name)
{
    if (!enabled() || name.empty())
        return nullptr;
    if (t_helper6907 || !on6906() || !on7602())
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        return ps2xLibrwPreviewTexture7602(name);
    }
    // port 7602: the window thread: while a load converts, the picture it got last time for this name
    std::unique_lock<std::mutex> probe(g_mutex, std::try_to_lock);
    if (!probe.owns_lock())
    {
        g_skips7602.fetch_add(1u, std::memory_order_relaxed);
        auto it = g_winTex7602.find(name);
        return it != g_winTex7602.end() ? it->second : nullptr;
    }
    const uint64_t serial = g_serial;
    auto t = ps2xLibrwPreviewTexture7602(name); // (with g_mutex held)
    if (g_winTexSerial7602 != serial)
    {
        g_winTex7602.clear(); // (a new load: names can mean other pictures now)
        g_winTexSerial7602 = serial;
    }
    g_winTex7602[name] = t;
    return t;
}

// port 11602: TWO PICTURES OF ONE NAME, IN PSP MODE (12-23: "Do you test to see if the windows texture won over
// the psp one when in PSP mode, when it shouldn't?"). Everything here finds a texture by its name, the dictionary
// loaded last winning (above), so when PSP mode has the PSP's picture of a name in one dictionary and the PS2's in
// another, the two take turns as dictionaries load. Each time the name list is made again (a load), with PSP data in
// use, the loaded dictionaries' textures are compared by picture (size, depth and a sample of the PS2 raster's bytes),
// and each name found with two different pictures is logged once:
//   [tex] port 11602: PSP mode: two pictures named <name>: WxH in dictionary 0x.. (drawn), WxH in 0x.. (not drawn)
// for the autotest's log scan (psp_tool --audit, port 11600, says which copy is the PSP's). Log only; the picture drawn is
// as before. PS2X_11602_OFF=1: not checked.
uint32_t ps2IsoPspContent();
namespace
{
bool on11602()
{
    static const bool v = [] {
        const char *e = std::getenv("PS2X_11602_OFF");
        const bool off = e && *e == '1', psp = ps2IsoPspContent() != 0u;
        std::fprintf(stderr, "[tex] port 11602: same-name picture check %s\n",
                     off ? "off (PS2X_11602_OFF=1)" : psp ? "on (PSP data in use)" : "off (no PSP data in use)");
        return !off && psp;
    }();
    return v;
}
// a picture's identity: its size and depth and up to 4096 bytes spread over the PS2 raster's data (0: not known); kept
// per raster, so each picture is sampled once
uint64_t picture11602(Raster *r)
{
    if (!r || r->platform != PLATFORM_PS2)
        return 0u;
    ps2::Ps2Raster *p = GETPS2RASTEREXT(r);
    if (!p || !p->data || p->dataSize == 0u)
        return 0u;
    struct Key
    {
        const void *r, *d;
        uint32_t n;
        bool operator==(const Key &o) const { return r == o.r && d == o.d && n == o.n; }
    };
    struct KeyHash
    {
        size_t operator()(const Key &k) const { return std::hash<const void *>()(k.r) ^ (std::hash<const void *>()(k.d) << 1) ^ k.n; }
    };
    static std::unordered_map<Key, uint64_t, KeyHash> s_known;
    if (s_known.size() > 50000u)
        s_known.clear();
    const Key key{r, p->data, p->dataSize};
    auto it = s_known.find(key);
    if (it != s_known.end())
        return it->second;
    uint64_t h = 1469598103934665603ull;
    auto mix = [&h](uint64_t x) {
        h ^= x;
        h *= 1099511628211ull;
    };
    mix(static_cast<uint64_t>(r->width) << 32 | static_cast<uint32_t>(r->height));
    mix(static_cast<uint64_t>(r->depth) << 32 | p->dataSize);
    const uint32_t n = p->dataSize, step = n > 4096u ? n / 4096u : 1u;
    for (uint32_t i = 0; i < n; i += step)
        mix(p->data[i]);
    h = h == 0u ? 1u : h;
    s_known.emplace(key, h);
    return h;
}
void check11602()
{
    if (!on11602())
        return;
    struct Seen
    {
        uint64_t pic, serial;
        uint32_t guest;
        int w, h;
    };
    static std::unordered_set<std::string> s_logged;
    static int s_lines = 0;
    std::unordered_map<std::string, std::vector<Seen>> by;
    for (auto &kv : g_objects)
        if (kv.second.txd)
        {
            FORLIST(lnk, kv.second.txd->textures)
            {
                Texture *t = Texture::fromDict(lnk);
                if (!t || !t->raster)
                    continue;
                const uint64_t pic = picture11602(t->raster);
                if (!pic)
                    continue;
                auto &v = by[lowerName(t->name)];
                bool known = false;
                for (Seen &x : v)
                    if (x.pic == pic)
                    {
                        known = true;
                        if (kv.second.serial > x.serial)
                        {
                            x.serial = kv.second.serial;
                            x.guest = kv.first;
                        }
                    }
                if (!known)
                    v.push_back(Seen{pic, kv.second.serial, kv.first, t->raster->width, t->raster->height});
            }
        }
    for (auto &kv : by)
    {
        if (kv.second.size() < 2 || s_lines >= 200 || !s_logged.insert(kv.first).second)
            continue;
        ++s_lines;
        std::sort(kv.second.begin(), kv.second.end(), [](const Seen &a, const Seen &b) { return a.serial > b.serial; });
        std::string line = "[tex] port 11602: PSP mode: two pictures named " + kv.first + ":";
        char buf[96];
        for (size_t i = 0; i < kv.second.size() && i < 4; ++i)
        {
            std::snprintf(buf, sizeof(buf), "%s %dx%d in dictionary 0x%x (%s)", i ? "," : "", kv.second[i].w, kv.second[i].h,
                          kv.second[i].guest, i ? "not drawn" : "drawn");
            line += buf;
        }
        std::fprintf(stderr, "%s\n", line.c_str());
    }
}
} // namespace

std::shared_ptr<const Ps2xLibrwPreviewTexture> ps2xLibrwPreviewTexture7602(const std::string &name) // (g_mutex held)
{
    if (g_pvTexIndexSerial != g_serial)
    {
        // a name in more than one dictionary: the one loaded last (sho patch 0124; 0123 took whichever the map
        // happened to list last)
        g_pvTexIndex.clear();
        std::unordered_map<std::string, uint64_t> &from = g_pvTexFrom;
        from.clear();
        for (auto &kv : g_objects)
            if (kv.second.txd)
            {
                FORLIST(lnk, kv.second.txd->textures)
                {
                    Texture *t = Texture::fromDict(lnk);
                    if (!t || !t->raster)
                        continue;
                    const std::string n = lowerName(t->name);
                    auto f = from.find(n);
                    if (f == from.end() || f->second < kv.second.serial)
                    {
                        from[n] = kv.second.serial;
                        g_pvTexIndex[n] = t;
                    }
                }
            }
        check11602(); // port 11602
        // sho patch 0193: the dictionaries already gone (older than any loaded: taken only where nothing newer has
        // the name)
        for (auto &kv : g_keptTex)
        {
            auto f = from.find(kv.first);
            if (f == from.end() || f->second < kv.second.first)
            {
                from[kv.first] = kv.second.first;
                g_pvTexIndex[kv.first] = kv.second.second;
            }
        }
        // sho patch 0137: and the textures the models' and worlds' materials hold (bindTextures): a level's
        // dictionary is destroyed soon after the level is read, its textures kept only by the materials
        for (auto &kv : g_objects)
            for (Clump *cl : kv.second.clumps)
            {
                if (!cl)
                    continue;
                FORLIST(lnk, cl->atomics)
                {
                    Atomic *a = Atomic::fromClump(lnk);
                    Geometry *g = a ? a->geometry : nil;
                    if (!g)
                        continue;
                    for (int32 i = 0; i < g->matList.numMaterials; ++i)
                    {
                        Material *m = g->matList.materials[i];
                        Texture *t = m ? m->texture : nil;
                        if (!t || !t->raster)
                            continue;
                        const std::string n = lowerName(t->name);
                        auto f = from.find(n);
                        if (f == from.end() || f->second < kv.second.serial)
                        {
                            from[n] = kv.second.serial;
                            g_pvTexIndex[n] = t;
                        }
                    }
                }
            }
        for (auto it = g_pvTex.begin(); it != g_pvTex.end();)
        {
            auto now = from.find(it->first);
            const bool same = now != from.end() ? now->second == it->second.first : it->second.first == 0u;
            it = same ? std::next(it) : g_pvTex.erase(it); // (a dictionary was replaced: that name is redone)
        }
        g_pvTexIndexSerial = g_serial;
    }
    auto have = g_pvTex.find(name);
    if (have != g_pvTex.end())
        return have->second.second;
    auto it = g_pvTexIndex.find(name);
    std::shared_ptr<Ps2xLibrwPreviewTexture> t;
    uint64_t src = 0u;
    if (it != g_pvTexIndex.end())
    {
        src = g_pvTexFrom[name];
        t = std::make_shared<Ps2xLibrwPreviewTexture>();
        PvTexJob job{it->second, t.get()};
        if (!runGuarded(buildPreviewTexture, &job) || !ps2xPvHasPixels5605(*t))
            t.reset();
    }
    g_pvTex[name] = {src, t};
    return t;
}

// port 5605: RAM BY KIND, for the log (12-02: "measure total RAM usage by category"): the bridge's CPU copies of
// textures (RGBA pictures, palette textures' indices + palettes, and what 5605 saves by not keeping their RGBA too),
// librw's PS2 rasters (the textures as read, the source for the pictures), the levels' triangle lists, librw's level
// and model geometry, and what 5607 freed
namespace
{
size_t geometryBytes5605(const Geometry *g)
{
    if (!g)
        return 0u;
    size_t b = 0u;
    if (g->triangles)
    {
        b += static_cast<size_t>(g->numTriangles) * sizeof(Triangle);
        if (g->colors)
            b += static_cast<size_t>(g->numVertices) * sizeof(RGBA);
        b += static_cast<size_t>(g->numTexCoordSets) * g->numVertices * sizeof(TexCoords);
    }
    if (g->morphTargets && g->morphTargets[0].vertices)
        b += static_cast<size_t>(g->numMorphTargets) * g->numVertices * sizeof(V3d) * ((g->flags & Geometry::NORMALS) ? 2u : 1u);
    if (g->meshHeader)
        b += static_cast<size_t>(g->meshHeader->totalIndices) * sizeof(uint16);
    return b;
}
} // namespace

// port 5609: whether the bridge still has this picture for the name (5603 takes a texture off the GPU only once the
// bridge has let it go, so a texture of the level being played never needs uploading again mid-game). Never makes a
// picture. Not sure (the lists not brought up to date yet): yes
bool ps2xLibrwPreviewTextureLive5609(const std::string &name, const void *src)
{
    if (!enabled() || name.empty())
        return false;
    std::unique_lock<std::mutex> lock(g_mutex, std::defer_lock);
    if (!on6906())
        lock.lock();
    else if (!lock.try_lock())
        return true; // port 6906: the helper thread is converting: kept as it is for now
    if (g_pvTexIndexSerial != g_serial)
        return true;
    auto it = g_pvTex.find(name);
    if (it != g_pvTex.end())
        return it->second.second.get() == src;
    return g_pvTexIndex.count(name) != 0u;
}

void ps2xLibrwRamReport5605(char *out, int size)
{
    if (!out || size <= 0)
        return;
    *out = 0;
    if (!enabled())
        return;
    std::unique_lock<std::mutex> lock(g_mutex, std::defer_lock);
    if (!on6906())
        lock.lock();
    else if (!lock.try_lock())
        return; // port 6906: the helper thread is converting: no line this time
    releaseDead5608(); // port 5608
    // port 5609: SPEED FIRST (12-02 10:25 AM CT: "make sure the speed remains fast"). The walk below goes over every
    // object, geometry and raster under the bridge's lock (which the game's thread also takes); it is done again only
    // when something it counts changed (a load, a picture made, a texture let go), else the last line is given back
    static uint64_t s_key[6] = {~0ull, 0, 0, 0, 0, 0};
    static std::string s_last;
    const uint64_t key[6] = {g_serial, g_pvTex.size(), g_pvWorlds.size(), g_released5608, g_keptTex.size(), g_freed5607};
    if (std::equal(key, key + 6, s_key))
    {
        std::snprintf(out, static_cast<size_t>(size), "%s", s_last.c_str());
        return;
    }
    std::copy(key, key + 6, s_key);
    size_t rgba = 0u, pal = 0u, saved = 0u, palOnly = 0u;
    for (const auto &kv : g_pvTex)
    {
        const Ps2xLibrwPreviewTexture *t = kv.second.second.get();
        if (!t)
            continue;
        rgba += t->rgba.capacity();
        pal += t->index5600.capacity() + t->palette5600.capacity();
        if (t->rgba.empty() && t->palBits5600 > 0)
        {
            ++palOnly;
            saved += ps2xPvTexels5605(*t) * 4u;
        }
    }
    std::unordered_map<const Raster *, size_t> rasters;
    auto addRaster = [&](const Texture *t)
    {
        if (t && t->raster && t->raster->platform == PLATFORM_PS2)
            rasters[t->raster] = GETPS2RASTEREXT(t->raster)->dataSize;
    };
    std::unordered_map<const Geometry *, std::pair<size_t, bool>> geos; // bytes, a level's
    for (const auto &kv : g_objects)
    {
        if (kv.second.txd)
        {
            FORLIST(lnk, kv.second.txd->textures)
            addRaster(Texture::fromDict(lnk));
        }
        for (Clump *cl : kv.second.clumps)
        {
            if (!cl)
                continue;
            FORLIST(lnk, cl->atomics)
            {
                Atomic *a = Atomic::fromClump(lnk);
                Geometry *g = a ? a->geometry : nil;
                if (!g)
                    continue;
                geos[g] = {geometryBytes5605(g), kv.second.kind == Kind::World};
                for (int32 i = 0; i < g->matList.numMaterials; ++i)
                    if (Material *m = g->matList.materials[i])
                        addRaster(m->texture);
            }
        }
    }
    for (const auto &kv : g_keptTex)
        addRaster(kv.second.second);
    size_t rasterBytes = 0u, worldGeo = 0u, modelGeo = 0u, lists = 0u;
    for (const auto &kv : rasters)
        rasterBytes += kv.second;
    for (const auto &kv : geos)
        (kv.second.second ? worldGeo : modelGeo) += kv.second.first;
    for (const auto &kv : g_pvWorlds)
        if (kv.second)
            for (const Ps2xLibrwPreviewMesh &m : kv.second->meshes)
                lists += (m.pos.capacity() + m.uv.capacity() + m.nrm.capacity()) * sizeof(float) + m.rgba.capacity();
    // port 5900's counter (when 5900 is in): the bridge's textures (its pictures and librw's PS2 rasters) and geometry (the levels' triangle
    // lists and librw's level and model geometry)
#if defined(PS2X_MEM5900_5605)
    static Ps2xMemTracked5900 s_tex(PS2X_MEM_TEXTURES), s_geo(PS2X_MEM_GEOMETRY);
    s_tex.set(static_cast<int64_t>(rgba + pal + rasterBytes));
    s_geo.set(static_cast<int64_t>(lists + worldGeo + modelGeo));
#endif
    const double mb = 1.0 / 1048576.0;
    std::snprintf(out, static_cast<size_t>(size),
                  "textures: RGBA %.1f MB, palette %.1f MB (%zu kept as palette only, %.1f MB saved, 5605), librw PS2 rasters %.1f MB "
                  "(%zu); levels: triangle lists %.1f MB, librw geometry %.1f MB (%.1f MB freed, 5607); models: librw geometry %.1f MB; "
                  "kept textures %zu (%zu let go, %.1f MB, 5608); objects %zu (let go once the game destroyed them: %zu models, "
                  "%zu levels, %zu dictionaries, 5612)",
                  rgba * mb, pal * mb, palOnly, saved * mb, rasterBytes * mb, rasters.size(), lists * mb, worldGeo * mb,
                  g_freed5607 * mb, modelGeo * mb, g_keptTex.size(), g_released5608, g_releasedBytes5608 * mb, g_objects.size(),
                  g_dropped5612[0], g_dropped5612[1], g_dropped5612[2]);
    s_last = out; // (port 5609)
}

// port 5612: WHAT THE GAME DESTROYED LEAVES THE BRIDGE TOO (the VRAM and RAM growth, 12-02: "Both numbers were
// growing"). Every model, level and texture dictionary the game read stayed in the bridge (g_objects) until another
// was read at the same address: with it its librw copy, its pictures (g_pvTex), its triangle lists and, on the GPU, its
// raylib meshes (the preview's model and level uploads: the GL buffers that climbed to ~2,900) and its textures (5609
// keeps a texture on the GPU while the bridge has it: the small textures that climbed to ~1,600). Now, when the game
// destroys one (RpClumpDestroy 0x2557E0, RpWorldDestroy 0x25C730, RwTexDictionaryDestroy 0x22ABB0, seen at the call on
// the EE thread, where loads finish too), the bridge's copy goes as it does when one is replaced: a dictionary's
// textures still go to 0193's kept list (and 5608 lets those go once the game has no raster of that name). A model
// whose geometry another model still shares (a clone: the geometry's reference count above 1) is kept: the clone is
// drawn from it. PS2X_5612_OFF=1: kept until replaced, as before
bool drop5612On()
{
    static const bool on = [] { const char *e = std::getenv("PS2X_5612_OFF"); return !(e && *e == '1'); }();
    return on;
}
// port 7621: the helper's work for the door timeline (ps2_runtime.cpp keeps them and writes the line)
extern std::atomic<uint64_t> g_ps2xHelperJobs7621, g_ps2xHelperBusyNs7621;
extern std::atomic<int64_t> g_ps2xHelperIdleNs7621;
namespace
{
void queueDestroy6906(Kind want, uint32_t object, bool shared);
// port 6906: a geometry of this clump another clump still holds (5612's check, read when the game destroys it)
bool sharedGeometry6906(const uint8_t *rdram, uint32_t object)
{
    const uint32_t head = object + 8u;
    int n = 0;
    for (uint32_t link = rd32(rdram, head); link != 0u && link != head && n < 256; link = rd32(rdram, link), ++n)
    {
        const uint32_t geo = rd32(rdram, link - 0x40u + 0x18u);
        if (geo == 0u)
            continue;
        int16_t refs = 0;
        std::memcpy(&refs, rdram + (ps2xRamOff9711(geo + 0xEu)), 2);
        if (refs > 1)
            return true;
    }
    return false;
}
// port 6906: 5612's letting go, on the helper thread (under g_mutex)
void destroyNow6906(Kind want, uint32_t object, bool shared)
{
    auto it = g_objects.find(object);
    if (it == g_objects.end() || it->second.kind != want)
        return;
    if (shared)
    {
        ++g_keptShared5612;
        return;
    }
    Converted old = std::move(it->second);
    g_objects.erase(it);
    destroyConverted(old);
    ++g_serial;
}

// port 6906: the helper thread and its queue
struct Task6906
{
    bool destroy = false, shared = false;
    Kind kind = Kind::Clump;
    uint32_t guest = 0;
    std::vector<uint8_t> bytes;
    LoadLog6906 lg;
    bool haveSnap = false;
    Snap6906 snap;
    uint64_t seq6908 = 0; // port 6908: its place in the queue
};
// (made once and never destroyed: the helper thread may still be waiting on them as the program ends)
std::mutex &g_qMutex6906 = *new std::mutex;
std::condition_variable &g_qCv6906 = *new std::condition_variable;
std::deque<Task6906> &g_q6906 = *new std::deque<Task6906>;
// port 6908 (under g_qMutex6906): an address the game draws by -> the job converting it
std::unordered_map<uint32_t, uint64_t> &g_need6908 = *new std::unordered_map<uint32_t, uint64_t>;
std::condition_variable &g_doneCv6908 = *new std::condition_variable;
uint64_t g_pushSeq6908 = 0;
void worker6906()
{
    ps2xCpu9980Name("SHO model helper"); // port 9980: its name in the [cpu] line, Tracy and debuggers
    double sumMs = 0.0, worstMs = 0.0;
    double heldSum7615 = 0.0, heldWorst7615 = 0.0; // port 7615: how long each job held the bridge's lock
    uint64_t jobs = 0, worstBytes = 0;
    auto lastLog = std::chrono::steady_clock::now();
    auto lastShown = lastLog;
    for (;;)
    {
        Task6906 t;
        {
            std::unique_lock<std::mutex> lk(g_qMutex6906);
            // port 7606: with nothing to convert for the game, a piece of the pre-convert (a load from the game
            // always goes first: one piece is one model or level at most)
            while (g_q6906.empty())
            {
                if (prescanWanted7606())
                {
                    lk.unlock();
                    const bool did = prescanStep7606();
                    lk.lock();
                    if (did)
                        continue;
                }
                if ((g_preDone7606.load(std::memory_order_acquire) && !g_preAgain12700.load(std::memory_order_acquire)) || !on7606())
                    g_qCv6906.wait(lk, [] { return !g_q6906.empty() || g_preAgain12700.load(std::memory_order_acquire); }); // (port 12700)
                else
                    g_qCv6906.wait_for(lk, std::chrono::milliseconds(100));
            }
            t = std::move(g_q6906.front());
            g_q6906.pop_front();
        }
        const auto t0 = std::chrono::steady_clock::now();
        uint64_t serial = 0;
        const size_t nbytes = t.bytes.size();
        std::vector<std::string> names6907;
        // port 7615: the conversion (or model_cache read) first, without the bridge's lock
        ConvertJob pre7615;
        bool have7615 = false, crashed7615 = false;
        if (!t.destroy && on7615() && g_started && !g_failed)
        {
            pre7615.kind = t.kind;
            pre7615.bytes = &t.bytes;
            have7615 = true;
            crashed7615 = !convertOrLoad7606(pre7615, true);
        }
        {
            std::lock_guard<std::mutex> lock(g_mutex);
            const auto held7615 = std::chrono::steady_clock::now();
            if (t.destroy)
                destroyNow6906(t.kind, t.guest, t.shared);
            else if (have7615 && crashed7615)
            {
                g_failed = true;
                std::cerr << "[librw] librw crashed reading a " << kindName(t.kind) << " (" << t.bytes.size()
                          << " bytes, guest 0x" << std::hex << t.guest << std::dec
                          << "); the bridge is off for the rest of this run (the game is unaffected)" << std::endl;
            }
            else
                keepLoaded6906(nullptr, t.kind, t.bytes, t.guest, t.lg, t.haveSnap ? &t.snap : nullptr,
                               have7615 ? &pre7615 : nullptr);
            const double heldMs7615 = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - held7615).count();
            heldSum7615 += heldMs7615;
            if (heldMs7615 > heldWorst7615)
                heldWorst7615 = heldMs7615;
            serial = g_serial;
            if (on6907() && !t.destroy && t.kind == Kind::TexDict) // port 6907: the dictionary's names, for its pictures
            {
                auto o = g_objects.find(t.guest);
                if (o != g_objects.end() && o->second.txd)
                    FORLIST(lnk, o->second.txd->textures)
                    {
                        Texture *tx = Texture::fromDict(lnk);
                        if (!tx)
                            continue;
                        std::string nm(tx->name);
                        for (char &ch : nm)
                            ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
                        names6907.push_back(std::move(nm));
                    }
            }
        }
        if (on6907() && !t.destroy) // port 6907: what the window would make the first time it asks, made here
        {
            t_helper6907 = true;
            if (t.kind == Kind::World)
            {
                std::vector<std::shared_ptr<const Ps2xLibrwPreviewWorld>> made;
                ps2xLibrwPreviewWorlds(made);
            }
            if (t.kind == Kind::Clump && on8116()) // port 8116: its models too
            {
                std::lock_guard<std::mutex> lock8116(g_mutex);
                prebuildModels8116(t.guest);
            }
            for (const std::string &nm : names6907)
                (void)ps2xLibrwPreviewTexture(nm);
            std::lock_guard<std::mutex> lock(g_mutex);
            serial = g_serial;
        }
        const auto t1 = std::chrono::steady_clock::now();
        if (!t.destroy)
        {
            const double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
            sumMs += ms;
            ++jobs;
            if (ms > worstMs)
            {
                worstMs = ms;
                worstBytes = nbytes;
            }
        }
        bool empty;
        {
            std::lock_guard<std::mutex> lk(g_qMutex6906);
            empty = g_q6906.empty();
        }
        if (!t.destroy) // port 7621: loads done and their time, and when the queue was last left empty
        {
            g_ps2xHelperJobs7621.fetch_add(1, std::memory_order_relaxed);
            g_ps2xHelperBusyNs7621.fetch_add(static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::nanoseconds>(t1 - t0).count()),
                                             std::memory_order_relaxed);
        }
        if (empty)
            g_ps2xHelperIdleNs7621.store(std::chrono::duration_cast<std::chrono::nanoseconds>(t1.time_since_epoch()).count(),
                                         std::memory_order_release);
        // the window sees the new objects once nothing is left to convert (or every half second of a long run)
        if (on6907() || empty || t1 - lastShown > std::chrono::milliseconds(500) ||
            g_gameWaits6908.load(std::memory_order_acquire) > 0)
        {
            g_shownSerial6906.store(serial, std::memory_order_release);
            lastShown = t1;
        }
        // port 6908: this job done: a game thread waiting for it goes on; its addresses forgotten
        {
            std::lock_guard<std::mutex> lk(g_qMutex6906);
            g_doneSeq6908.store(t.seq6908, std::memory_order_release);
            if (!g_need6908.empty())
            {
                for (auto it = g_need6908.begin(); it != g_need6908.end();)
                    it = it->second <= t.seq6908 ? g_need6908.erase(it) : std::next(it);
                g_pending6908.store(static_cast<int>(g_need6908.size()), std::memory_order_release);
            }
        }
        g_doneCv6908.notify_all();
        // port 6907: a new load shown: the window gets up to 40 ms to take it before the next load holds the lock
        // (port 6908: not while the game waits for a load)
        if (on6907() && !empty && !t.destroy && g_gameWaits6908.load(std::memory_order_acquire) == 0)
        {
            const auto until = t1 + std::chrono::milliseconds(40);
            while (g_windowSerial6907.load(std::memory_order_acquire) < serial && std::chrono::steady_clock::now() < until &&
                   g_gameWaits6908.load(std::memory_order_acquire) == 0)
                std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
        if (jobs && t1 - lastLog > std::chrono::seconds(30))
        {
            std::fprintf(stderr, "[librw] port 6906: %llu loads converted on the helper thread in the last 30 s, %.1f ms in all, "
                                 "longest %.1f ms (%llu bytes); the game thread didn't wait for them\n",
                         static_cast<unsigned long long>(jobs), sumMs, worstMs, static_cast<unsigned long long>(worstBytes));
            if (on7606() && (g_stats7606.hits || g_stats7606.misses)) // port 7606
                std::fprintf(stderr, "[librw] port 7606: last 30 s: %llu loads read from model_cache (%.1f ms in all), %llu converted (%.1f ms)\n",
                             static_cast<unsigned long long>(g_stats7606.hits), g_stats7606.hitMs,
                             static_cast<unsigned long long>(g_stats7606.misses), g_stats7606.missMs);
            g_stats7606 = Stats7606{};
            if (on7615())
                std::fprintf(stderr, "[librw] port 7615: last 30 s: the helper held the bridge's lock %.1f ms in all, at most %.1f ms for one load\n",
                             heldSum7615, heldWorst7615);
            heldSum7615 = heldWorst7615 = 0.0;
            lastLog = t1;
            jobs = 0;
            sumMs = worstMs = 0.0;
            worstBytes = 0;
        }
    }
}
void helper6906() // (port 7606: also started for the pre-convert)
{
    static std::once_flag s_once;
    std::call_once(s_once, []
                   {
                       std::thread(worker6906).detach();
                       std::fprintf(stderr, "[librw] port 6906: models, levels and texture dictionaries converted on a helper thread, not the game's\n");
                   });
}
void push6906(Task6906 &&t)
{
    helper6906();
    {
        std::lock_guard<std::mutex> lk(g_qMutex6906);
        t.seq6908 = ++g_pushSeq6908;
        if (on6908() && !t.destroy)
        {
            for (uint32_t k : t.snap.keys6908)
                g_need6908[k] = t.seq6908;
            if (g_need6908.size() > 65536u) // (never expected: a stuck helper; nothing waits on old ones)
                g_need6908.clear();
            g_pending6908.store(static_cast<int>(g_need6908.size()), std::memory_order_release);
        }
        g_q6906.push_back(std::move(t));
    }
    g_qCv6906.notify_one();
}
// port 6908: the game draws `key`: if a queued load still being converted has it, wait for that load (at most 300 ms)
void wait6908(uint32_t key)
{
    if (key == 0u || g_pending6908.load(std::memory_order_acquire) == 0 || !on6906() || !on6908() || t_helper6907)
        return;
    Ps2xCpuScope9980 cpu9980(PS2X_9980_G_CONVERT); // port 9980: the game thread waiting for a conversion
    static uint64_t s_waits = 0, s_timeouts = 0;
    static double s_sumMs = 0.0, s_worstMs = 0.0;
    static auto s_lastLog = std::chrono::steady_clock::now();
    static int s_firstLogged = 0;
    double ms = 0.0;
    bool ok = true;
    {
        std::unique_lock<std::mutex> lk(g_qMutex6906);
        auto it = g_need6908.find(key);
        if (it == g_need6908.end())
            return;
        const uint64_t seq = it->second;
        if (g_doneSeq6908.load(std::memory_order_acquire) >= seq)
            return;
        g_gameWaits6908.fetch_add(1, std::memory_order_acq_rel);
        const auto t0 = std::chrono::steady_clock::now();
        ok = g_doneCv6908.wait_for(lk, std::chrono::milliseconds(on7616() ? 3000 : 300), // port 7616: 3 s
                                   [seq] { return g_doneSeq6908.load(std::memory_order_acquire) >= seq; });
        g_gameWaits6908.fetch_sub(1, std::memory_order_acq_rel);
        ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
        if (!ok)
            g_need6908.erase(key); // (drawn without it this once; not waited for again)
    }
    ++s_waits;
    s_sumMs += ms;
    s_worstMs = std::max(s_worstMs, ms);
    if (!ok)
        ++s_timeouts;
    const auto now = std::chrono::steady_clock::now();
    if (s_firstLogged < 20)
    {
        ++s_firstLogged;
        std::fprintf(stderr, "[librw] port 6908: the game drew 0x%x before its load was converted: waited %.1f ms%s\n", key, ms,
                     ok ? "" : (on7616() ? " (gave up at 3 s)" : " (gave up at 300 ms)"));
    }
    if (now - s_lastLog > std::chrono::seconds(30))
    {
        std::fprintf(stderr, "[librw] port 6908: last 30 s the game waited for a load it drew %llu times, %.1f ms in all, longest %.1f ms, "
                             "%llu gave up\n",
                     static_cast<unsigned long long>(s_waits), s_sumMs, s_worstMs, static_cast<unsigned long long>(s_timeouts));
        s_lastLog = now;
        s_waits = s_timeouts = 0;
        s_sumMs = s_worstMs = 0.0;
    }
}
void push6906Load(Kind kind, std::vector<uint8_t> &&bytes, uint32_t guestObject, const LoadLog6906 &lg, bool haveSnap,
                  Snap6906 &&snap)
{
    Task6906 t;
    t.kind = kind;
    t.guest = guestObject;
    t.bytes = std::move(bytes);
    t.lg = lg;
    t.haveSnap = haveSnap;
    t.snap = std::move(snap);
    push6906(std::move(t));
}
void queueDestroy6906(Kind want, uint32_t object, bool shared)
{
    Task6906 t;
    t.destroy = true;
    t.kind = want;
    t.guest = object;
    t.shared = shared;
    push6906(std::move(t));
}
} // namespace

// port 12700: the pre-convert again (PSP settings switched while playing); the helper thread runs it when it's quiet
void ps2xLibrwPrescanAgain12700()
{
    if (!on7606())
        return;
    g_preAgain12700.store(true, std::memory_order_release);
    {
        std::lock_guard<std::mutex> lk(g_qMutex6906);
    }
    g_qCv6906.notify_one();
}

// port 7606 (called at the game's first memory card check, behind its first loading screen): the boot waits
// here until the pre-convert has gone through the disc, so no model or level is converted while playing. The first
// time this takes a while (every model and level of the game); after that only a check. true: it waited
bool ps2xLibrwPreconvertWait7606()
{
    if (!on7606() || !on6906() || g_failed || g_preDone7606.load(std::memory_order_acquire))
        return false;
    if (!librwAlways() && ps2xPcLibrwNotWanted()) // (librw doesn't draw: nothing it loads is converted)
        return false;
    g_hold7606.store(true, std::memory_order_release);
    helper6906();
    {
        std::lock_guard<std::mutex> lk(g_qMutex6906);
    }
    g_qCv6906.notify_one();
    const auto t0 = std::chrono::steady_clock::now();
    auto lastSaid = t0;
    std::fprintf(stderr, "[librw] port 7606: the boot waits for the pre-convert (models and levels converted before play)\n");
    while (!g_preDone7606.load(std::memory_order_acquire) && !g_failed)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
        const auto now = std::chrono::steady_clock::now();
        if (!g_started && now - t0 > std::chrono::seconds(20))
        {
            std::fprintf(stderr, "[librw] port 7606: librw never started: the boot goes on without the pre-convert\n");
            break;
        }
        if (now - lastSaid > std::chrono::seconds(5))
        {
            lastSaid = now;
            const Prescan7606 &p = g_pre7606; // (read without its lock: a progress line only)
            std::fprintf(stderr, "[librw] port 7606: pre-convert: %llu of %llu archive members, %llu models/levels converted, %llu kept from before (%.0f s)\n",
                         static_cast<unsigned long long>(p.membersDone), static_cast<unsigned long long>(p.members),
                         static_cast<unsigned long long>(p.converted), static_cast<unsigned long long>(p.already),
                         std::chrono::duration<double>(now - t0).count());
        }
    }
    g_hold7606.store(false, std::memory_order_release);
    std::fprintf(stderr, "[librw] port 7606: the boot waited %.1f s for the pre-convert\n",
                 std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count());
    return true;
}

void ps2xLibrwObjectDestroyed5612(const uint8_t *rdram, int kind, uint32_t object)
{
    if (!drop5612On() || !enabled() || object == 0u || !rdram || kind < 0 || kind > 2)
        return;
    const Kind want = kind == 0 ? Kind::Clump : kind == 1 ? Kind::World : Kind::TexDict;
    if (on6906()) // port 6906: let go in its turn on the helper thread (whether a clone shares it is read now)
    {
        queueDestroy6906(want, object, want == Kind::Clump && sharedGeometry6906(rdram, object));
        return;
    }
    std::lock_guard<std::mutex> lock(g_mutex);
    auto it = g_objects.find(object);
    if (it == g_objects.end() || it->second.kind != want)
        return;
    if (want == Kind::Clump)
    {
        // a geometry another clump still holds (a clone shares its template's geometry: RpGeometry +0xE, a signed
        // halfword, counts the atomics using it): that clone is drawn through this clump's copy (g_geoMap)
        const uint32_t head = object + 8u;
        int n = 0;
        for (uint32_t link = rd32(rdram, head); link != 0u && link != head && n < 256; link = rd32(rdram, link), ++n)
        {
            const uint32_t geo = rd32(rdram, link - 0x40u + 0x18u);
            if (geo == 0u)
                continue;
            int16_t refs = 0;
            std::memcpy(&refs, rdram + (ps2xRamOff9711(geo + 0xEu)), 2);
            if (refs > 1)
            {
                ++g_keptShared5612;
                return;
            }
        }
    }
    Converted old = std::move(it->second);
    g_objects.erase(it);
    destroyConverted(old);
    ++g_serial; // (the pictures' index is made again, and the window's copies look again: what was only here goes)
    ++g_dropped5612[kind];
    releaseDead5608();
    static int s_logged = 0;
    if (s_logged < 20 || (g_dropped5612[0] + g_dropped5612[1] + g_dropped5612[2]) % 200u == 0u)
    {
        ++s_logged;
        std::fprintf(stderr, "[librw] port 5612: the game destroyed %s 0x%x: the bridge's copy let go (%zu models, %zu levels, "
                             "%zu dictionaries so far; %zu models kept for a clone)\n",
                     kind == 0 ? "model" : kind == 1 ? "level" : "texture dictionary", object, g_dropped5612[0],
                     g_dropped5612[1], g_dropped5612[2], g_keptShared5612);
    }
}

// ---- sho patch 0141: the models the main camera drew (ps2xLibrwNoteAtomicRender's records)
namespace
{
struct PvModel
{
    uint64_t serial = 0;
    uint32_t clump = 0;
    Atomic *a = nil; // (valid while the clump at `clump` still has this serial)
    std::shared_ptr<Ps2xLibrwPreviewWorld> mesh;
    std::vector<std::vector<uint16_t>> vidx; // per mesh: the geometry's vertex behind each vertex
    bool skinned = false;
    std::shared_ptr<const std::vector<std::vector<float>>> skin8111; // port 8111: per mesh vertex 4 bones + 4 weights
};
std::unordered_map<uint32_t, PvModel> g_pvModels; // by the game's RpGeometry

void buildPreviewModel(void *arg)
{
    PvModel &m = *static_cast<PvModel *>(arg);
    std::unordered_map<std::string, size_t> byTex;
    appendAtomic(m.a, nil, *m.mesh, byTex, &m.vidx);
    m.skinned = m.a && m.a->geometry && Skin::get(m.a->geometry) != nil;
    // port 8111: each mesh vertex's bones and weights, as posePreviewModel uses them (a weight <= 0 or a bone number
    // past the skin's: left out; no weight at all: the LTM, kept as one more bone after the skin's)
    m.skin8111.reset();
    if (m.skinned)
    {
        Geometry *g = m.a->geometry;
        Skin *skin = Skin::get(g);
        if (skin && skin->indices && skin->weights && skin->numBones > 0)
        {
            auto out = std::make_shared<std::vector<std::vector<float>>>(m.vidx.size());
            for (size_t mi = 0; mi < m.vidx.size(); ++mi)
            {
                std::vector<float> &o = (*out)[mi];
                o.reserve(m.vidx[mi].size() * 8u);
                for (uint16_t vi : m.vidx[mi])
                {
                    float idx[4] = {0, 0, 0, 0}, w[4] = {0, 0, 0, 0}, sum = 0.0f;
                    if (vi < g->numVertices)
                        for (int k = 0; k < 4; ++k)
                        {
                            const float wk = skin->weights[vi * 4 + k];
                            const uint8 bi = skin->indices[vi * 4 + k];
                            if (wk <= 0.0f || bi >= skin->numBones)
                                continue;
                            idx[k] = float(bi);
                            w[k] = wk;
                            sum += wk;
                        }
                    if (sum < 1e-4f)
                    {
                        idx[0] = float(skin->numBones);
                        w[0] = 1.0f;
                        idx[1] = idx[2] = idx[3] = 0.0f;
                        w[1] = w[2] = w[3] = 0.0f;
                    }
                    o.insert(o.end(), idx, idx + 4);
                    o.insert(o.end(), w, w + 4);
                }
            }
            m.skin8111 = out;
        }
    }
}

struct PvPoseJob
{
    const PvModel *m;
    const DrawRec *rec;
    const float *bones;
    std::vector<std::vector<float>> *out;
    std::vector<std::vector<float>> *outNrm; // sho patch 0143
    bool ok = false;
    bool morphed = false; // sho patch 0211
    const float *live = nullptr; // sho patch 0234: the game's vertices of the frame (rec->liveVerts x 3 floats)
    std::vector<float> *bones8111 = nullptr; // port 8111: the bones as rows for the GPU (cleared when it can't)
    const float *morph = nullptr; // port 9620: rec->numMorph weights (the frame's morph list), null: none
};
// RenderWare's skinning (librw's uploadSkinMatrices): bone i's matrix = the skin's inverse bind matrix, then the
// hierarchy's matrix i -- in the world, or (LOCALSPACEMATRICES) in the atomic's space, then its LTM
// port 8111: GPU posing on (ps2x_librw_draw.cpp decides per draw whether it can: OpenGL only). PS2X_8111_OFF=1: off
bool on8111Bridge()
{
    static const bool v = [] { const char *e = std::getenv("PS2X_8111_OFF"); return !(e && e[0] && e[0] != '0'); }();
    return v;
}
// port 9972 (the job system's per-worker memory): posing's scratch lists (the bones' matrices, a face's morphed
// vertices) came from malloc and went back for every model every picture, from several threads at once with 9971.
// Now they come from the posing thread's own arena (9970: each worker has one, so no lock), all let go when the
// model is done. Same values, only where they're kept changes. PS2X_9972_OFF=1: malloc, as before
static ShoArena *arena9972()
{
    static const bool on = []
    {
        const char *e = std::getenv("PS2X_9972_OFF");
        const bool o = !(e && e[0] == '1');
        std::fprintf(stderr, "[librw] port 9972: posing's scratch memory from each thread's own arena (PS2X_9972_OFF=1: malloc)%s\n",
                     o ? "" : " - OFF");
        return o;
    }();
    return on ? ps2xJobsArena9970() : nullptr;
}
template <class T>
using Scratch9972 = std::vector<T, ShoArenaAllocator<T>>;
void posePreviewModel(void *arg)
{
    PvPoseJob &j = *static_cast<PvPoseJob *>(arg);
    Geometry *g = j.m->a ? j.m->a->geometry : nil;
    Skin *skin = g ? Skin::get(g) : nil;
    if (!skin || !skin->indices || !skin->weights || !skin->inverseMatrices || skin->numBones != (int32)j.rec->numBones ||
        !g->morphTargets || !g->morphTargets[0].vertices)
        return;
    const bool local = (j.rec->hierFlags & HAnimHierarchy::LOCALSPACEMATRICES) != 0u;
    Matrix ltm;
    std::memcpy(&ltm, j.rec->ltm, sizeof ltm);
    ltm.flags = 0;
    ShoArena *const ar9972 = arena9972(); // port 9972
    ShoArenaScope scope9972(ar9972);
    Scratch9972<Matrix> bone(static_cast<size_t>(skin->numBones), ShoArenaAllocator<Matrix>(ar9972));
    for (int32 i = 0; i < skin->numBones; ++i)
    {
        Matrix inv, b, t;
        std::memcpy(&inv, skin->inverseMatrices + i * 16, sizeof inv);
        std::memcpy(&b, j.bones + i * 16, sizeof b);
        inv.flags = 0;
        b.flags = 0;
        Matrix::mult(&t, &inv, &b);
        if (local)
            Matrix::mult(&bone[i], &t, &ltm);
        else
            bone[i] = t;
    }
    const V3d *v = g->morphTargets[0].vertices;
    const V3d *nv = (g->flags & Geometry::NORMALS) ? g->morphTargets[0].normals : nil; // sho patch 0143
    // sho patch 0211: the face's delta targets, by the game's weights this frame, before the bones (RenderWare's
    // order: RpDMorph builds the morphed geometry, the skin then poses it)
    Scratch9972<V3d> mv{ShoArenaAllocator<V3d>(ar9972)}, mn{ShoArenaAllocator<V3d>(ar9972)}; // (port 9972)
    if (g_dmorphOffset >= 0 && j.rec->numMorph != 0u && j.morph)
    {
        const DMorphData *d = dmorphOf(g);
        if (d && !d->native && d->numVerts == g->numVertices && d->dv.size() == j.rec->numMorph)
        {
            bool any = false;
            for (uint32_t t = 0; t < j.rec->numMorph; ++t)
                any = any || j.morph[t] != 0.0f;
            if (any)
            {
                mv.assign(v, v + g->numVertices);
                if (nv)
                    mn.assign(nv, nv + g->numVertices);
                for (uint32_t t = 0; t < j.rec->numMorph; ++t)
                {
                    const float w = j.morph[t];
                    if (w == 0.0f)
                        continue;
                    const float *dv = d->dv[t].data(), *dn = d->dn[t].data();
                    for (int32 i = 0; i < g->numVertices; ++i)
                    {
                        mv[i].x += w * dv[i * 3];
                        mv[i].y += w * dv[i * 3 + 1];
                        mv[i].z += w * dv[i * 3 + 2];
                        if (nv)
                        {
                            mn[i].x += w * dn[i * 3];
                            mn[i].y += w * dn[i * 3 + 1];
                            mn[i].z += w * dn[i * 3 + 2];
                        }
                    }
                }
                v = mv.data();
                if (nv)
                    nv = mn.data();
                j.morphed = true;
            }
        }
    }
    if (j.bones8111) // port 8111: the same bones for GPU posing (not with face morphs or without normals)
    {
        j.bones8111->clear();
        if (!j.morphed && nv && skin->numBones + 1 <= 65)
        {
            j.bones8111->reserve(static_cast<size_t>(skin->numBones + 1) * 12u);
            auto rows = [&](const Matrix &b)
            {
                const float r[12] = {b.right.x, b.up.x, b.at.x, b.pos.x, b.right.y, b.up.y, b.at.y, b.pos.y,
                                     b.right.z, b.up.z, b.at.z, b.pos.z};
                j.bones8111->insert(j.bones8111->end(), r, r + 12);
            };
            for (int32 i = 0; i < skin->numBones; ++i)
                rows(bone[i]);
            rows(ltm);
        }
    }
    j.out->assign(j.m->vidx.size(), {});
    j.outNrm->assign(j.m->vidx.size(), {});
    // port 8115: each of the geometry's vertices posed once (the meshes are triangle lists: a vertex is in ~6 corners
    // and was posed for every one), then handed to its corners. The same sums in the same order: the same numbers.
    // PS2X_8115_OFF=1: per corner, as before
    static const bool kOn8115 = [] { const char *e = std::getenv("PS2X_8115_OFF"); return !(e && e[0] && e[0] != '0'); }();
    if (kOn8115 && g->numVertices > 0)
    {
        const int32 nvx = g->numVertices;
        thread_local std::vector<V3d> s_p8115, s_n8115;
        thread_local std::vector<uint8_t> s_done8115;
        s_p8115.resize(static_cast<size_t>(nvx));
        s_n8115.resize(static_cast<size_t>(nvx));
        s_done8115.assign(static_cast<size_t>(nvx), 0u);
        auto poseOne = [&](int32 vi)
        {
            V3d sum = {0.0f, 0.0f, 0.0f}, nsum = {0.0f, 0.0f, 0.0f};
            float wsum = 0.0f;
            for (int k = 0; k < 4; ++k)
            {
                const float w = skin->weights[vi * 4 + k];
                const uint8 bi = skin->indices[vi * 4 + k];
                if (w <= 0.0f || bi >= skin->numBones)
                    continue;
                V3d q;
                V3d::transformPoints(&q, &v[vi], 1, &bone[bi]);
                sum.x += q.x * w;
                sum.y += q.y * w;
                sum.z += q.z * w;
                if (nv)
                {
                    V3d qn;
                    V3d::transformVectors(&qn, &nv[vi], 1, &bone[bi]);
                    nsum = add(nsum, scale(qn, w));
                }
                wsum += w;
            }
            if (wsum < 1e-4f)
            {
                V3d::transformPoints(&sum, &v[vi], 1, &ltm);
                if (nv)
                    V3d::transformVectors(&nsum, &nv[vi], 1, &ltm);
            }
            if (nv)
            {
                const float l = length(nsum);
                if (l > 1e-12f)
                    nsum = scale(nsum, 1.0f / l);
            }
            s_p8115[static_cast<size_t>(vi)] = sum;
            s_n8115[static_cast<size_t>(vi)] = nsum;
            s_done8115[static_cast<size_t>(vi)] = 1u;
        };
        for (size_t mi = 0; mi < j.m->vidx.size(); ++mi)
        {
            std::vector<float> &o = (*j.out)[mi];
            std::vector<float> &on = (*j.outNrm)[mi];
            o.resize(j.m->vidx[mi].size() * 3u);
            if (nv)
                on.resize(o.size());
            size_t at = 0;
            for (uint16_t vi : j.m->vidx[mi])
            {
                V3d sum = {0.0f, 0.0f, 0.0f}, nsum = {0.0f, 0.0f, 0.0f};
                if (vi < nvx)
                {
                    if (!s_done8115[vi])
                        poseOne(vi);
                    sum = s_p8115[vi];
                    nsum = s_n8115[vi];
                }
                else if (nv) // (out of range: zero, and its normal as the old code left it: zero)
                    nsum = V3d{0.0f, 0.0f, 0.0f};
                o[at] = sum.x;
                o[at + 1] = sum.y;
                o[at + 2] = sum.z;
                if (nv)
                {
                    on[at] = nsum.x;
                    on[at + 1] = nsum.y;
                    on[at + 2] = nsum.z;
                }
                at += 3u;
            }
            if (nv)
                continue;
            on.resize(o.size()); // sho patch 0143: without normals in the geometry, each posed triangle's own
            for (size_t t = 0; t + 9u <= o.size(); t += 9u)
            {
                const V3d a{o[t], o[t + 1], o[t + 2]}, b{o[t + 3], o[t + 4], o[t + 5]}, c{o[t + 6], o[t + 7], o[t + 8]};
                V3d n = cross(sub(b, a), sub(c, a));
                const float l = length(n);
                n = l > 1e-12f ? scale(n, 1.0f / l) : V3d{0.0f, 0.0f, 1.0f};
                for (int k = 0; k < 3; ++k)
                {
                    on[t + 3u * k] = n.x;
                    on[t + 3u * k + 1] = n.y;
                    on[t + 3u * k + 2] = n.z;
                }
            }
        }
        j.ok = true;
        return;
    }
    for (size_t mi = 0; mi < j.m->vidx.size(); ++mi)
    {
        std::vector<float> &o = (*j.out)[mi];
        o.reserve(j.m->vidx[mi].size() * 3u);
        for (uint16_t vi : j.m->vidx[mi])
        {
            V3d sum = {0.0f, 0.0f, 0.0f}, nsum = {0.0f, 0.0f, 0.0f};
            float wsum = 0.0f;
            if (vi < g->numVertices)
                for (int k = 0; k < 4; ++k)
                {
                    const float w = skin->weights[vi * 4 + k];
                    const uint8 bi = skin->indices[vi * 4 + k];
                    if (w <= 0.0f || bi >= skin->numBones)
                        continue;
                    V3d q;
                    V3d::transformPoints(&q, &v[vi], 1, &bone[bi]);
                    sum.x += q.x * w;
                    sum.y += q.y * w;
                    sum.z += q.z * w;
                    if (nv) // sho patch 0143: the normal turned by the same bones
                    {
                        V3d qn;
                        V3d::transformVectors(&qn, &nv[vi], 1, &bone[bi]);
                        nsum = add(nsum, scale(qn, w));
                    }
                    wsum += w;
                }
            if (wsum < 1e-4f && vi < g->numVertices) // (no weights: where the atomic is)
            {
                V3d::transformPoints(&sum, &v[vi], 1, &ltm);
                if (nv)
                    V3d::transformVectors(&nsum, &nv[vi], 1, &ltm);
            }
            o.push_back(sum.x);
            o.push_back(sum.y);
            o.push_back(sum.z);
            if (nv)
            {
                const float l = length(nsum);
                if (l > 1e-12f)
                    nsum = scale(nsum, 1.0f / l);
                (*j.outNrm)[mi].push_back(nsum.x);
                (*j.outNrm)[mi].push_back(nsum.y);
                (*j.outNrm)[mi].push_back(nsum.z);
            }
        }
        // sho patch 0143: without normals in the geometry, each posed triangle's own
        std::vector<float> &on = (*j.outNrm)[mi];
        if (nv)
            continue;
        on.resize(o.size());
        for (size_t t = 0; t + 9u <= o.size(); t += 9u)
        {
            const V3d a{o[t], o[t + 1], o[t + 2]}, b{o[t + 3], o[t + 4], o[t + 5]}, c{o[t + 6], o[t + 7], o[t + 8]};
            V3d n = cross(sub(b, a), sub(c, a));
            const float l = length(n);
            n = l > 1e-12f ? scale(n, 1.0f / l) : V3d{0.0f, 0.0f, 1.0f};
            for (int k = 0; k < 3; ++k)
            {
                on[t + 3u * k] = n.x;
                on[t + 3u * k + 1] = n.y;
                on[t + 3u * k + 2] = n.z;
            }
        }
    }
    j.ok = true;
}

// sho patch 0213: a model without a skin that the game morphs (RpDMorph's render callback 0x27E608 moves the
// geometry's own vertices on the CPU each frame, then draws it as usual): Alessa's fire in the Dahlia cutscene is a
// 0.14 m shell that its targets blow up to fill the screen. librw kept the shape from the file, so the fire was a tiny
// speck inside her. Now: the file's vertices + weight x delta per target (as 0211 does for faces), then the atomic's
// matrix, drawn as a posed model (in the world already)
void morphPreviewModel(void *arg)
{
    PvPoseJob &j = *static_cast<PvPoseJob *>(arg);
    Geometry *g = j.m->a ? j.m->a->geometry : nil;
    if (!g || g_dmorphOffset < 0 || j.rec->numMorph == 0u || !j.morph || !g->morphTargets || !g->morphTargets[0].vertices)
        return;
    const DMorphData *d = dmorphOf(g);
    if (!d || d->native || d->numVerts != g->numVertices || d->dv.size() != j.rec->numMorph)
        return;
    bool any = false;
    for (uint32_t t = 0; t < j.rec->numMorph; ++t)
        any = any || j.morph[t] != 0.0f;
    if (!any)
        return;
    const V3d *v0 = g->morphTargets[0].vertices;
    const V3d *n0 = (g->flags & Geometry::NORMALS) ? g->morphTargets[0].normals : nil;
    ShoArena *const ar9972 = arena9972(); // port 9972
    ShoArenaScope scope9972(ar9972);
    Scratch9972<V3d> mv(v0, v0 + g->numVertices, ShoArenaAllocator<V3d>(ar9972)), mn{ShoArenaAllocator<V3d>(ar9972)};
    if (n0)
        mn.assign(n0, n0 + g->numVertices);
    for (uint32_t t = 0; t < j.rec->numMorph; ++t)
    {
        const float w = j.morph[t];
        if (w == 0.0f)
            continue;
        const float *dv = d->dv[t].data(), *dn = d->dn[t].data();
        for (int32 i = 0; i < g->numVertices; ++i)
        {
            mv[i].x += w * dv[i * 3];
            mv[i].y += w * dv[i * 3 + 1];
            mv[i].z += w * dv[i * 3 + 2];
            if (n0)
            {
                mn[i].x += w * dn[i * 3];
                mn[i].y += w * dn[i * 3 + 1];
                mn[i].z += w * dn[i * 3 + 2];
            }
        }
    }
    Matrix ltm;
    std::memcpy(&ltm, j.rec->ltm, sizeof ltm);
    ltm.flags = 0;
    j.out->assign(j.m->vidx.size(), {});
    j.outNrm->assign(j.m->vidx.size(), {});
    for (size_t mi = 0; mi < j.m->vidx.size(); ++mi)
    {
        std::vector<float> &o = (*j.out)[mi];
        std::vector<float> &on = (*j.outNrm)[mi];
        o.reserve(j.m->vidx[mi].size() * 3u);
        for (uint16_t vi : j.m->vidx[mi])
        {
            V3d q{0.0f, 0.0f, 0.0f}, qn{0.0f, 1.0f, 0.0f};
            if (vi < g->numVertices)
            {
                V3d::transformPoints(&q, &mv[vi], 1, &ltm);
                if (n0)
                {
                    V3d::transformVectors(&qn, &mn[vi], 1, &ltm);
                    const float l = length(qn);
                    qn = l > 1e-12f ? scale(qn, 1.0f / l) : V3d{0.0f, 1.0f, 0.0f};
                }
            }
            o.push_back(q.x);
            o.push_back(q.y);
            o.push_back(q.z);
            if (n0)
            {
                on.push_back(qn.x);
                on.push_back(qn.y);
                on.push_back(qn.z);
            }
        }
        if (n0)
            continue;
        on.resize(o.size()); // (no normals in the geometry: each triangle's own)
        for (size_t t = 0; t + 9u <= o.size(); t += 9u)
        {
            const V3d a{o[t], o[t + 1], o[t + 2]}, b{o[t + 3], o[t + 4], o[t + 5]}, c{o[t + 6], o[t + 7], o[t + 8]};
            V3d n = cross(sub(b, a), sub(c, a));
            const float l = length(n);
            n = l > 1e-12f ? scale(n, 1.0f / l) : V3d{0.0f, 0.0f, 1.0f};
            for (int k = 0; k < 3; ++k)
            {
                on[t + 3u * k] = n.x;
                on[t + 3u * k + 1] = n.y;
                on[t + 3u * k + 2] = n.z;
            }
        }
    }
    j.morphed = true;
    j.ok = true;
}

// sho patch 0234: a model whose geometry the game moved on the CPU this frame (the fires: Effects::CDynamicFire's
// spring meshes, every vertex rewritten by Update 0x159B60 between RpGeometryLock and Unlock, then drawn as usual):
// the game's vertices of the frame (copied at its render callback) through the atomic's matrix, drawn as a posed
// model (in the world already). Normals: the file's turned by the matrix, or each triangle's own
void livePreviewModel(void *arg)
{
    PvPoseJob &j = *static_cast<PvPoseJob *>(arg);
    Geometry *g = j.m->a ? j.m->a->geometry : nil;
    if (!g || !j.live || j.rec->liveVerts == 0u || (int32)j.rec->liveVerts != g->numVertices || !g->morphTargets)
        return;
    const V3d *n0 = (g->flags & Geometry::NORMALS) ? g->morphTargets[0].normals : nil;
    const V3d *lv = reinterpret_cast<const V3d *>(j.live);
    Matrix ltm;
    std::memcpy(&ltm, j.rec->ltm, sizeof ltm);
    ltm.flags = 0;
    j.out->assign(j.m->vidx.size(), {});
    j.outNrm->assign(j.m->vidx.size(), {});
    for (size_t mi = 0; mi < j.m->vidx.size(); ++mi)
    {
        std::vector<float> &o = (*j.out)[mi];
        std::vector<float> &on = (*j.outNrm)[mi];
        o.reserve(j.m->vidx[mi].size() * 3u);
        for (uint16_t vi : j.m->vidx[mi])
        {
            V3d q{0.0f, 0.0f, 0.0f}, qn{0.0f, 1.0f, 0.0f};
            if (vi < g->numVertices)
            {
                V3d::transformPoints(&q, &lv[vi], 1, &ltm);
                if (n0)
                {
                    V3d::transformVectors(&qn, &n0[vi], 1, &ltm);
                    const float l = length(qn);
                    qn = l > 1e-12f ? scale(qn, 1.0f / l) : V3d{0.0f, 1.0f, 0.0f};
                }
            }
            o.push_back(q.x);
            o.push_back(q.y);
            o.push_back(q.z);
            if (n0)
            {
                on.push_back(qn.x);
                on.push_back(qn.y);
                on.push_back(qn.z);
            }
        }
        if (n0)
            continue;
        on.resize(o.size()); // (no normals in the geometry: each triangle's own)
        for (size_t t = 0; t + 9u <= o.size(); t += 9u)
        {
            const V3d a{o[t], o[t + 1], o[t + 2]}, b{o[t + 3], o[t + 4], o[t + 5]}, c{o[t + 6], o[t + 7], o[t + 8]};
            V3d n = cross(sub(b, a), sub(c, a));
            const float l = length(n);
            n = l > 1e-12f ? scale(n, 1.0f / l) : V3d{0.0f, 0.0f, 1.0f};
            for (int k = 0; k < 3; ++k)
            {
                on[t + 3u * k] = n.x;
                on[t + 3u * k + 1] = n.y;
                on[t + 3u * k + 2] = n.z;
            }
        }
    }
    j.ok = true;
}
// port 8116 (12-10, "async": nothing made the first time it is drawn during play): a model's triangle lists
// (buildPreviewModel, 8111's bones + weights) were made on the WINDOW thread the first time the game drew it, inside
// that picture. Now the helper thread makes every model of a clump right after it loads it (under the bridge's lock, as
// 6907 does for levels); the window only makes one the helper didn't (counted). PS2X_8116_OFF=1: on first draw as before
bool on8116()
{
    static const bool v = [] { const char *e = std::getenv("PS2X_8116_OFF"); return !(e && e[0] && e[0] != '0'); }();
    return v;
}
std::atomic<uint64_t> g_prebuilt8116{0}, g_windowBuilt8116{0};
// the model for the game's geometry `geo` (made when it has none for this clump / serial); the bridge's lock held
PvModel &pvModel8116(uint32_t geo, const GeoRef &gr, const Converted &obj)
{
    PvModel &pm = g_pvModels[geo];
    if (!pm.mesh || pm.serial != gr.serial || pm.clump != gr.clump)
    {
        pm = PvModel{};
        pm.serial = gr.serial;
        pm.clump = gr.clump;
        int i = 0;
        FORLIST(lnk, obj.clumps[0]->atomics)
        {
            if (i++ == gr.index)
            {
                pm.a = Atomic::fromClump(lnk);
                break;
            }
        }
        pm.mesh = std::make_shared<Ps2xLibrwPreviewWorld>();
        pm.mesh->guest = geo;
        pm.mesh->serial = pm.serial;
        if (!pm.a || !runGuarded(buildPreviewModel, &pm))
        {
            pm.mesh->meshes.clear();
            pm.mesh->triangles = 0;
            pm.vidx.clear();
        }
        (t_helper6907 ? g_prebuilt8116 : g_windowBuilt8116).fetch_add(1u, std::memory_order_relaxed);
    }
    return pm;
}
// the helper thread, after loading clump `clump`: each of its models made now (the bridge's lock held)
void prebuildModels8116(uint32_t clump)
{
    auto obj = g_objects.find(clump);
    if (obj == g_objects.end() || obj->second.clumps.empty() || !obj->second.clumps[0])
        return;
    for (const auto &kv : g_geoMap)
        if (kv.second.clump == clump && kv.second.serial == obj->second.serial)
            (void)pvModel8116(kv.first, kv.second, obj->second);
}
} // namespace

// sho patch 0252: a list of models drawn (the main camera's last frame, or the item viewer's last update) made into
// the preview's models
static bool previewModelsFrom(const DrawFrame &frame, std::vector<Ps2xLibrwPreviewModel> &out, Ps2xLibrwPreviewModelStats &stats,
                              bool mainLog, bool haveLock6906 = false);
// port 6007: THE MODELS OF A HANDED-OVER FRAME WORKED OUT ONCE, NOT ONCE PER PICTURE. The game hands librw a frame
// of models 60 times a second, but the window draws as often as its FPS LIMIT lets it (hundreds of times a second
// with it off, 120 / 144 on a fast screen), and every picture copied the frame and posed every character again by
// its bones on the CPU (posePreviewModel, the morphs, the CPU-moved vertices). The Ally 12-03 (unlimited, room 205):
// "models taken in" 0.55 ms a picture before Alessa, 1.6 ms with her (29 models, 13k triangles: Travis, his
// reflection, Alessa and hers), most of 490 -> 260 fps. Now the result is kept and handed out again while the same
// frame is picked (handed-over frames, which of them, and the converted objects unchanged): the same models, poses
// and numbers as before, worked out from the same frame. PS2X_6007_OFF=1: worked out every picture, as before.
static bool off6007()
{
    static const bool v = [] { const char *e = std::getenv("PS2X_6007_OFF"); return e && e[0] == '1'; }();
    return v;
}

// port 8114 (12-10: GPU posing "should still be done"; each monster still cost fps): every window picture copied
// the whole kept result out (6007 / 8101: every model, every posed character's vertices and normals), hundreds of
// times a second, and ps2_runtime.cpp sorted and copied it again. Each result has a number now; a caller that kept
// the one it is given again (ps2xLibrwPreviewModels8114's `have`) gets nothing copied. PS2X_8114_OFF=1: copied
static bool on8114Bridge()
{
    static const bool v = [] { const char *e = std::getenv("PS2X_8114_OFF"); return !(e && e[0] && e[0] != '0'); }();
    return v;
}
static bool previewModels8114(std::vector<Ps2xLibrwPreviewModel> &out, Ps2xLibrwPreviewModelStats &stats, uint64_t have,
                              uint64_t *id);
bool ps2xLibrwPreviewModels(std::vector<Ps2xLibrwPreviewModel> &out, Ps2xLibrwPreviewModelStats &stats)
{
    return previewModels8114(out, stats, 0u, nullptr);
}
bool ps2xLibrwPreviewModels8114(std::vector<Ps2xLibrwPreviewModel> &out, Ps2xLibrwPreviewModelStats &stats, uint64_t have,
                                uint64_t &id)
{
    return previewModels8114(out, stats, on8114Bridge() ? have : 0u, &id);
}
static bool previewModels8114(std::vector<Ps2xLibrwPreviewModel> &out, Ps2xLibrwPreviewModelStats &stats, uint64_t have,
                              uint64_t *id)
{
    if (id)
        *id = 0u;
    if (!enabled())
    {
        out.clear();
        stats = Ps2xLibrwPreviewModelStats{};
        return false;
    }
    static uint64_t s_next8114 = 0, s_keptId8114 = 0, s_bId8114 = 0; // port 8114: the results' numbers
    static unsigned long long s_copied8114 = 0, s_notCopied8114 = 0;
    static int64_t s_log8114 = 0;
    // port 8114: a kept result handed out (not copied when the caller already holds it)
    auto give8114 = [&](const std::vector<Ps2xLibrwPreviewModel> &src, const Ps2xLibrwPreviewModelStats &st, uint64_t srcId)
    {
        if (id)
            *id = srcId;
        const int64_t now8114 = nowNs();
        if (s_log8114 == 0)
            s_log8114 = now8114;
        else if (id && now8114 - s_log8114 > 30'000'000'000ll)
        {
            s_log8114 = now8114;
            std::fprintf(stderr, "[librw] port 8114: last 30 s: kept models handed out again %llu times without a copy, %llu copied\n",
                         s_notCopied8114, s_copied8114);
            s_notCopied8114 = s_copied8114 = 0;
        }
        if (have != 0u && srcId != 0u && have == srcId)
        {
            ++s_notCopied8114;
            return;
        }
        ++s_copied8114;
        out = src;
        stats = st;
    };
    static std::vector<Ps2xLibrwPreviewModel> s_keptOut; // port 6007
    static Ps2xLibrwPreviewModelStats s_keptStats;
    static uint64_t s_keptKey[5] = {};
    static bool s_kept = false, s_keptRet = false;
    static unsigned long long s_reused = 0, s_worked = 0;
    static unsigned long long s_waited7615 = 0, s_stale7615 = 0; // port 7615
    static double s_waitWorst7615 = 0.0;
    static int64_t s_logNs6007 = 0;
    static int s_logs6007 = 0;
    static std::vector<Ps2xLibrwPreviewModel> s_bOut8101; // port 8101: the last blended step's result
    static Ps2xLibrwPreviewModelStats s_bStats8101;
    static uint64_t s_bKey8101[7] = {};
    static bool s_b8101 = false, s_bRet8101 = false;
    static unsigned long long s_bWorked8101 = 0, s_bReused8101 = 0;
    static int64_t s_bLogNs8101 = 0;
    uint64_t bKey8101[7] = {};
    const bool on = !off6007();
    uint64_t key[5] = {};
    // port 6906: while the helper thread converts a load (it holds the lock), the frame's models are last frame's
    std::unique_lock<std::mutex> hold6906(g_mutex, std::defer_lock);
    if (on6906() && !hold6906.try_lock())
    {
        if (on && s_kept && on7615()) // port 7615: a NEW game frame waits (up to 8 ms) for its own models
        {
            bool same;
            {
                std::lock_guard<std::mutex> dl(g_drawMutex);
                same = g_drawSwaps.load(std::memory_order_relaxed) == s_keptKey[0] &&
                       static_cast<uint64_t>(g_pick) == s_keptKey[1];
            }
            if (!same)
            {
                const int64_t w0 = nowNs();
                if (on7616()) // port 7616: as long as it takes
                    hold6906.lock();
                else
                    while (!hold6906.try_lock() && nowNs() - w0 < 8'000'000ll)
                        std::this_thread::yield();
                const double ms = double(nowNs() - w0) / 1e6;
                if (hold6906.owns_lock())
                {
                    ++s_waited7615;
                    if (ms > s_waitWorst7615)
                        s_waitWorst7615 = ms;
                }
                else
                    ++s_stale7615;
            }
        }
        if (!hold6906.owns_lock())
        {
            if (on && s_kept)
            {
                give8114(s_keptOut, s_keptStats, s_keptId8114); // (port 8114)
                ++s_reused;
                return s_keptRet;
            }
            hold6906.lock();
        }
    }
    if (on)
    {
        std::unique_lock<std::mutex> lock(g_mutex, std::defer_lock);
        if (!hold6906.owns_lock())
            lock.lock();
        key[2] = g_serial;
        key[3] = g_geoMap.size();
        key[4] = g_objects.size();
    }
    // port 9621 (native graphics list, plan step 1): the window no longer copies the picked frame (its models, bones,
    // uvs, morphs ...) while holding the game's draw lock at every picture. Each handed-over frame is copied ONCE into a
    // shared snapshot (with the older frame 7662 blends from), the lock is let go, and a blended picture is made in a
    // kept scratch frame whose lists keep their room (no allocations in a steady room). PS2X_9621_OFF=1: copied under
    // the lock at every picture, as before
    static const bool on9621 = []
    {
        const char *e = std::getenv("PS2X_9621_OFF");
        const bool o = !(e && *e == '1');
        std::fprintf(stderr, "[librw] port 9621: the window takes each game frame's model list once, without copying it under the lock (PS2X_9621_OFF=1: as before)%s\n",
                     o ? "" : " - OFF");
        return o;
    }();
    static std::shared_ptr<const DrawFrame> s_pick9621, s_old9621;
    static uint64_t s_key9621[3] = {~0ull, ~0ull, ~0ull};
    static DrawFrame s_scratch9621;
    static unsigned long long s_snaps9621 = 0, s_pics9621 = 0;
    static int64_t s_logNs9621 = 0;
    bool snap9621 = false;
    float blendA9621 = 0.0f;
    DrawFrame frame;
    bool blended7662 = false; // port 7662
    ps2xCpu9980WindowPicture(); // port 9980
    {
        Ps2xCpuScope9980 cpuTake9980(PS2X_9980_W_TAKE); // port 9980: taking the game frame (this block)
        std::unique_lock<std::mutex> lock(g_drawMutex, std::try_to_lock); // port 9980: a wait for the game timed
        if (!lock.owns_lock())
        {
            Ps2xCpuScope9980 cpuLock9980(PS2X_9980_W_LOCK);
            lock.lock();
        }
        key[0] = g_drawSwaps.load(std::memory_order_relaxed);
        key[1] = static_cast<uint64_t>(g_pick);
        const Interp7662 ip7662 = interpState7662(); // port 7662: blended pictures are never the kept ones
        log7662();
        if (ip7662.active)
        {
            s_kept = false;
            if (on && steps8101()) // port 8101: same game frame, same step: the blended result from before
            {
                std::copy(key, key + 5, bKey8101);
                bKey8101[5] = g_tag7662;
                bKey8101[6] = static_cast<uint64_t>(std::lround(double(ip7662.a) * 64.0)) + 1u;
                const int64_t now8101 = nowNs();
                if (s_bLogNs8101 == 0)
                    s_bLogNs8101 = now8101;
                if (now8101 - s_bLogNs8101 > 30'000'000'000ll)
                {
                    s_bLogNs8101 = now8101;
                    std::fprintf(stderr, "[librw] port 8101: last 30 s: blended models worked out %llu times, handed out again %llu times\n",
                                 s_bWorked8101, s_bReused8101);
                    s_bWorked8101 = s_bReused8101 = 0;
                }
                if (s_b8101 && std::equal(bKey8101, bKey8101 + 7, s_bKey8101))
                {
                    give8114(s_bOut8101, s_bStats8101, s_bId8114); // (port 8114)
                    ++s_bReused8101;
                    return s_bRet8101;
                }
            }
            if (on9621)
            {
                const uint64_t k[3] = {key[0], key[1], reinterpret_cast<uintptr_t>(ip7662.older)};
                if (!s_pick9621 || !std::equal(k, k + 3, s_key9621))
                {
                    s_pick9621 = std::make_shared<const DrawFrame>(pickedFrame());
                    s_old9621 = std::make_shared<const DrawFrame>(*ip7662.older);
                    std::copy(k, k + 3, s_key9621);
                    ++s_snaps9621;
                }
                snap9621 = true;
                blendA9621 = ip7662.a;
            }
            else
            {
                frame = pickedFrame();
                blendFrame7662(*ip7662.older, frame, ip7662.a);
            }
            blended7662 = true;
        }
        if (!blended7662 && on && s_kept && std::equal(key, key + 5, s_keptKey))
        {
            give8114(s_keptOut, s_keptStats, s_keptId8114); // (port 8114)
            ++s_reused;
            return s_keptRet;
        }
        if (!blended7662)
        {
            if (on9621)
            {
                const uint64_t k[3] = {key[0], key[1], 0u};
                if (!s_pick9621 || !std::equal(k, k + 3, s_key9621))
                {
                    s_pick9621 = std::make_shared<const DrawFrame>(pickedFrame());
                    s_old9621.reset();
                    std::copy(k, k + 3, s_key9621);
                    ++s_snaps9621;
                }
                snap9621 = true;
            }
            else
                frame = pickedFrame(); // (sho patch 0295; port 2149)
        }
    }
    const DrawFrame *use9621 = &frame;
    if (snap9621) // port 9621: the lock is let go; the snapshot (or a blend of it in the scratch frame) is used
    {
        ++s_pics9621;
        if (blended7662 && s_old9621)
        {
            s_scratch9621.recs.assign(s_pick9621->recs.begin(), s_pick9621->recs.end());
            s_scratch9621.bones.assign(s_pick9621->bones.begin(), s_pick9621->bones.end());
            s_scratch9621.uv.assign(s_pick9621->uv.begin(), s_pick9621->uv.end());
            s_scratch9621.live.assign(s_pick9621->live.begin(), s_pick9621->live.end());
            s_scratch9621.morph.assign(s_pick9621->morph.begin(), s_pick9621->morph.end());
            s_scratch9621.matColors.assign(s_pick9621->matColors.begin(), s_pick9621->matColors.end());
            s_scratch9621.camValid = s_pick9621->camValid;
            std::memcpy(s_scratch9621.camLtm, s_pick9621->camLtm, sizeof s_scratch9621.camLtm);
            std::memcpy(s_scratch9621.camWindow, s_pick9621->camWindow, sizeof s_scratch9621.camWindow);
            std::memcpy(s_scratch9621.torchValid, s_pick9621->torchValid, sizeof s_scratch9621.torchValid);
            std::memcpy(s_scratch9621.torchLtm, s_pick9621->torchLtm, sizeof s_scratch9621.torchLtm);
            std::memcpy(s_scratch9621.torchSynced, s_pick9621->torchSynced, sizeof s_scratch9621.torchSynced);
            std::memcpy(s_scratch9621.torchRootFlags, s_pick9621->torchRootFlags, sizeof s_scratch9621.torchRootFlags);
            blendFrame7662(*s_old9621, s_scratch9621, blendA9621);
            use9621 = &s_scratch9621;
        }
        else
            use9621 = s_pick9621.get();
        const int64_t now9621 = nowNs();
        if (s_logNs9621 == 0)
            s_logNs9621 = now9621;
        if (now9621 - s_logNs9621 > 30'000'000'000ll)
        {
            s_logNs9621 = now9621;
            std::fprintf(stderr, "[librw] port 9621: last 30 s: %llu game frames taken, %llu pictures made from them without the lock\n",
                         s_snaps9621, s_pics9621);
            s_snaps9621 = s_pics9621 = 0;
        }
    }
    out.clear(); // (port 8114: cleared here, not on the way in)
    stats = Ps2xLibrwPreviewModelStats{};
    const bool ret = previewModelsFrom(*use9621, out, stats, true, hold6906.owns_lock());
    if (hold6906.owns_lock())
        hold6906.unlock();
    const uint64_t fresh8114 = ++s_next8114; // port 8114: this result's number
    if (id)
        *id = fresh8114;
    if (on && blended7662 && steps8101()) // port 8101: kept for the rest of its step
    {
        s_bOut8101 = out;
        s_bStats8101 = stats;
        std::copy(bKey8101, bKey8101 + 7, s_bKey8101);
        s_b8101 = true;
        s_bRet8101 = ret;
        s_bId8114 = fresh8114; // (port 8114)
        ++s_bWorked8101;
    }
    if (on && !blended7662) // (port 7662: a blended picture isn't kept)
    {
        s_keptOut = out;
        s_keptStats = stats;
        std::copy(key, key + 5, s_keptKey);
        s_kept = true;
        s_keptRet = ret;
        s_keptId8114 = fresh8114; // (port 8114)
        ++s_worked;
        const int64_t now = nowNs();
        if (now - s_logNs6007 > 30'000'000'000ll && s_logs6007 < 200)
        {
            s_logNs6007 = now;
            ++s_logs6007;
            std::cerr << "[librw] port 6007: frames' models worked out " << s_worked << " times, kept ones handed out again "
                      << s_reused << " times (PS2X_6007_OFF=1 off)" << std::endl;
            if (on8116()) // port 8116
                std::fprintf(stderr, "[librw] port 8116: last 30 s: %llu models made ahead on the helper thread, %llu made on the window thread at first draw\n",
                             static_cast<unsigned long long>(g_prebuilt8116.exchange(0u)),
                             static_cast<unsigned long long>(g_windowBuilt8116.exchange(0u)));
            if (on7615() && on6906()) // port 7615
            {
                std::fprintf(stderr, "[librw] port 7615: last 30 s: %llu new game frames waited for the bridge (at most %.1f ms), "
                                     "%llu drawn with last frame's models (busy over 8 ms)\n",
                             s_waited7615, s_waitWorst7615, s_stale7615);
                s_waited7615 = s_stale7615 = 0;
                s_waitWorst7615 = 0.0;
            }
        }
    }
    return ret;
}

// sho patch 0252: the item viewer's last update (see ScreenPass): done when the display flipped since it began, or
// 100 ms after its last model; shown for a quarter second after that
bool ps2xLibrwPreviewScreenModels(std::vector<Ps2xLibrwPreviewModel> &out, Ps2xLibrwPreviewScreenView &view)
{
    out.clear();
    view = Ps2xLibrwPreviewScreenView{};
    if (!enabled() || !screenCamerasOn())
        return false;
    const int64_t now = nowNs();
    DrawFrame frame;
    {
        std::lock_guard<std::mutex> lock(g_drawMutex);
        const uint64_t flips = g_ps2xGsDisplayFlips.load(std::memory_order_relaxed);
        if (!g_screenCur.frame.recs.empty() && (flips != g_screenCur.flips || now - g_screenCur.ns > 100'000'000ll))
        {
            g_screenLast = g_screenCur; // (the camera stays: a model drawn later in the same update starts a new list)
            keepScreenPass4439(g_screenCur); // port 4439
            g_screenCur.frame = DrawFrame{};
            g_screenCur.flips = flips;
        }
        if (g_screenLast.frame.recs.empty() || now - g_screenLast.ns > 250'000'000ll)
            return false;
        frame = g_screenLast.frame;
        view = g_screenLast.view;
        view.ageMs = (now - g_screenLast.ns) / 1'000'000ll;
    }
    Ps2xLibrwPreviewModelStats stats;
    previewModelsFrom(frame, out, stats, false);
    static int64_t s_logNs = 0;
    static int s_logs = 0;
    if (now - s_logNs > 5'000'000'000ll && s_logs < 200)
    {
        s_logNs = now;
        ++s_logs;
        std::cerr << "[librw] item viewer (sho 0252): camera 0x" << std::hex << view.camera << std::dec << " drew "
                  << frame.recs.size() << " models, " << out.size() << " librw has (" << stats.unmatched
                  << " it doesn't, " << stats.empty.size() << " without triangles); cleared with flags " << view.clearFlags
                  << ", view window " << view.viewWindow[0] << " x " << view.viewWindow[1] << ", " << view.lights.size()
                  << " lights" << std::endl;
    }
    return true;
}

// port 4439: the inventory pictures made or changed since `have` (their serials), each with its camera's view and
// models as the preview's (librw draws each once into a kept picture, ps2_runtime.cpp librwPreviewDraw4439)
bool ps2xLibrwOffscreenPictures4439(uint64_t have, std::vector<Ps2xLibrwOffscreenPicture4439> &out)
{
    out.clear();
    if (!enabled() || off4439())
        return false;
    std::vector<Pic4439> fresh;
    {
        std::lock_guard<std::mutex> lock(g_pic4439Mutex);
        for (const Pic4439 &p : g_pics4439)
            if (p.serial > have)
                fresh.push_back(p);
    }
    for (const Pic4439 &p : fresh)
    {
        Ps2xLibrwOffscreenPicture4439 o;
        o.tbp0 = p.tbp0;
        o.psm = p.psm;
        o.raster = p.raster;
        o.camera = p.camera;
        o.width = static_cast<int>(p.w);
        o.height = static_cast<int>(p.h);
        o.fromScreen = p.fromScreen;
        o.serial = p.serial;
        o.movedFrom = p.movedFrom; // port 7201
        o.view = p.pass.view;
        o.view.camera = p.camera;
        if (!p.fromScreen && !p.pass.frame.recs.empty())
        {
            Ps2xLibrwPreviewModelStats stats;
            previewModelsFrom(p.pass.frame, o.models, stats, false);
        }
        out.push_back(std::move(o));
    }
    return !out.empty();
}

// port 9971 (12-17, the job system: "build the draw lists on worker threads"): every character posed by its
// bones (0142 / 0211 / 8115), every model drawn from the game's moved vertices (0234) and every morphed model (0213)
// was worked out one after another on the window thread each picture. They don't depend on each other: each reads
// its own model and record and writes only its own result. Now the list of them is shared over 9970's worker threads
// (the window thread works on it too) and the results are taken in the models' own order, so every number, every
// count and every 8110 serial is the same as before. PS2X_9971_OFF=1: all on the window thread, as before
static bool on9971()
{
    static const bool v = []
    {
        const char *e = std::getenv("PS2X_9971_OFF");
        const bool o = !(e && e[0] == '1');
        std::fprintf(stderr, "[librw] port 9971: characters and moving models posed on the worker threads (PS2X_9971_OFF=1: on the window thread)%s\n",
                     o ? "" : " - OFF");
        return o;
    }();
    return v;
}
struct Pose9971
{
    PvPoseJob job{};
    size_t at = 0;         // its model in out
    int kind = 0;          // 0 posed by bones, 1 the game's vertices, 2 morphed
    bool run = false;      // worked out (as the old code's condition before runGuarded)
    bool wants8111 = false;
    bool ok = false;       // runGuarded && job.ok
};
static void pose9971(void *arg, int index)
{
    Pose9971 &p = (*static_cast<std::vector<Pose9971> *>(arg))[static_cast<size_t>(index)];
    if (!p.run)
        return;
    void (*fn)(void *) = p.kind == 0 ? posePreviewModel : (p.kind == 1 ? livePreviewModel : morphPreviewModel);
    try
    {
        p.ok = runGuarded(fn, &p.job) && p.job.ok;
    }
    catch (...) // (out of memory on a worker: not posed this picture)
    {
        p.ok = false;
    }
}

// port 8110: the next posed result's own number (port 9971: one counter for both ways of posing)
static uint64_t nextPose8110()
{
    static std::atomic<uint64_t> s_pose8110{0};
    return s_pose8110.fetch_add(1, std::memory_order_relaxed) + 1u;
}
static bool previewModelsFrom(const DrawFrame &frame, std::vector<Ps2xLibrwPreviewModel> &out, Ps2xLibrwPreviewModelStats &stats,
                              bool mainLog, bool haveLock6906)
{
    std::unique_lock<std::mutex> lock(g_mutex, std::defer_lock); // (port 6906: the caller may hold it already)
    if (!haveLock6906)
        lock.lock();
    // forget what's gone (a clump replaced at its address)
    static int64_t s_pruneNs = 0;
    const int64_t now = nowNs();
    if (now - s_pruneNs > 2'000'000'000ll)
    {
        s_pruneNs = now;
        auto live = [](uint32_t clump, uint64_t serial)
        {
            auto o = g_objects.find(clump);
            return o != g_objects.end() && o->second.serial == serial;
        };
        for (auto it = g_pvModels.begin(); it != g_pvModels.end();)
            it = live(it->second.clump, it->second.serial) ? std::next(it) : g_pvModels.erase(it);
        if (g_geoMap.size() > 20000u)
            for (auto it = g_geoMap.begin(); it != g_geoMap.end();)
                it = live(it->second.clump, it->second.serial) ? std::next(it) : g_geoMap.erase(it);
    }
    int skinnedNoBones = 0, skinnedMismatch = 0;
    int withMorph = 0, morphedFaces = 0; // sho patch 0211
    int morphedModels = 0; // sho patch 0213
    std::map<std::string, int> unmatchedTex; // sho patch 0172
    const bool use9971 = on9971(); // port 9971
    thread_local std::vector<Pose9971> t_poses9971; // (keeps its room from picture to picture)
    std::vector<Pose9971> &poses9971 = t_poses9971;
    poses9971.clear();
    for (const DrawRec &r : frame.recs)
    {
        auto gm = g_geoMap.find(r.geo);
        auto obj = gm != g_geoMap.end() ? g_objects.find(gm->second.clump) : g_objects.end();
        if (gm == g_geoMap.end() || obj == g_objects.end() || obj->second.serial != gm->second.serial ||
            obj->second.clumps.empty() || !obj->second.clumps[0] || (int32)r.numVerts != gm->second.numVerts)
        {
            if (r.offscreen) // sho patch 0232: a shadow clump librw doesn't have (its shadow stays the round blob)
            {
                stats.shadowUnmatched++;
                continue;
            }
            stats.unmatched++;
            if (r.tex[0] && unmatchedTex.size() < 64u) // sho patch 0172
                unmatchedTex[std::string(r.tex)]++;
            continue;
        }
        PvModel &pm = pvModel8116(r.geo, gm->second, obj->second); // (port 8116: made here only if not made ahead)
        if (!pm.mesh->triangles)
        {
            if (stats.empty.size() < 64u) // sho patch 0213: (for F9's list)
                stats.empty.push_back(r.tex[0] ? std::string(r.tex) : std::string("(no texture)"));
            continue;
        }
        Ps2xLibrwPreviewModel m;
        m.atomic = r.atomic;
        m.mesh = pm.mesh;
        std::memcpy(m.m, r.ltm, sizeof m.m);
        m.m[3] = m.m[7] = m.m[11] = 0.0f;
        m.m[15] = 1.0f;
        { // sho patch 0177: before a posed one's matrix is replaced below
            const float *q = m.m;
            m.mirrored = q[0] * (q[5] * q[10] - q[6] * q[9]) - q[1] * (q[4] * q[10] - q[6] * q[8]) +
                         q[2] * (q[4] * q[9] - q[5] * q[8]) < 0.0f;
        }
        m.character = pm.skinned && r.hasHier && r.numBones >= 16u; // sho patch 0142
        m.gsAlpha = r.gsAlpha; // sho patch 0205
        m.gsFix = r.gsFix;
        if (size_t(r.matColorAt) + r.numMatColors <= frame.matColors.size()) // sho patch 0214 (port 9620: the frame's list)
            m.matColors.assign(frame.matColors.begin() + r.matColorAt, frame.matColors.begin() + r.matColorAt + r.numMatColors);
        m.lightMask = r.lightMask;                                    // sho patch 0215
        m.renderGroups = r.renderGroups;                              // sho patch 0235
        m.fogOn = r.fogOn; // sho patch 0234
        m.fogColourSet = r.fogColourSet;
        m.fogColour = r.fogColour;
        m.cullMode = r.cullMode; // sho patch 0292
        m.alphaPass4418 = r.alphaPass; // port 4418
        m.drawSeq4423 = r.seq;         // port 4423
        m.offscreen = r.offscreen;                                    // sho patch 0232
        m.offscreenCamera = r.camera;                                 // sho patch 0267
        m.camValid6300 = r.camValid6300;                              // port 6300
        std::memcpy(m.camLtm6300, r.camLtm6300, sizeof m.camLtm6300);
        m.camWindow6300[0] = r.camWindow6300[0];
        m.camWindow6300[1] = r.camWindow6300[1];
        m.camParallel6300 = r.camParallel6300;
        if (r.uvMats && r.uvAt + r.uvMats * Ps2xLibrwPreviewModel::kUvAnimStride <= frame.uv.size()) // sho patch 0172
            m.uvAnim.assign(frame.uv.begin() + r.uvAt, frame.uv.begin() + r.uvAt + r.uvMats * Ps2xLibrwPreviewModel::kUvAnimStride);
        if (pm.skinned && use9971) // port 9971: worked out below, on the worker threads
        {
            Pose9971 p;
            p.job = PvPoseJob{&pm, &r, frame.bones.data() + r.boneAt, nullptr, nullptr};
            if (r.numMorph != 0u && size_t(r.morphAt) + r.numMorph <= frame.morph.size()) // port 9620
                p.job.morph = frame.morph.data() + r.morphAt;
            p.wants8111 = on8111Bridge() && pm.skin8111 != nullptr; // port 8111
            p.at = out.size();
            p.kind = 0;
            p.run = r.hasHier && r.boneAt + r.numBones * 16u <= frame.bones.size();
            poses9971.push_back(p);
        }
        else if (pm.skinned)
        {
            PvPoseJob job{&pm, &r, frame.bones.data() + r.boneAt, &m.posed, &m.posedNrm};
            if (r.numMorph != 0u && size_t(r.morphAt) + r.numMorph <= frame.morph.size()) // port 9620
                job.morph = frame.morph.data() + r.morphAt;
            if (on8111Bridge() && pm.skin8111) // port 8111
                job.bones8111 = &m.bones8111;
            if (r.hasHier && r.boneAt + r.numBones * 16u <= frame.bones.size() && runGuarded(posePreviewModel, &job) && job.ok)
            {
                if (!m.bones8111.empty()) // port 8111
                    m.skin8111 = pm.skin8111;
                for (int k = 0; k < 16; ++k)
                    m.m[k] = (k % 5 == 0) ? 1.0f : 0.0f; // posed in the world already
                stats.posed++;
                morphedFaces += job.morphed ? 1 : 0; // sho patch 0211
                if (r.numMorph)
                    withMorph++;
            }
            else
            {
                m.posed.clear();
                m.posedNrm.clear();
                m.bones8111.clear(); // port 8111
                m.skin8111.reset();
                stats.unposed++;
                (r.hasHier ? skinnedMismatch : skinnedNoBones)++;
            }
        }
        else if (use9971 && r.liveVerts != 0u && r.liveAt + static_cast<size_t>(r.liveVerts) * 3u <= frame.live.size()) // port 9971
        {
            Pose9971 p;
            p.job = PvPoseJob{&pm, &r, nullptr, nullptr, nullptr};
            if (r.numMorph != 0u && size_t(r.morphAt) + r.numMorph <= frame.morph.size()) // port 9620
                p.job.morph = frame.morph.data() + r.morphAt;
            p.job.live = frame.live.data() + r.liveAt;
            p.at = out.size();
            p.kind = 1;
            p.run = true;
            poses9971.push_back(p);
        }
        else if (use9971 && r.numMorph) // port 9971 (0213)
        {
            withMorph++;
            Pose9971 p;
            p.job = PvPoseJob{&pm, &r, nullptr, nullptr, nullptr};
            if (r.numMorph != 0u && size_t(r.morphAt) + r.numMorph <= frame.morph.size()) // port 9620
                p.job.morph = frame.morph.data() + r.morphAt;
            p.at = out.size();
            p.kind = 2;
            p.run = true;
            poses9971.push_back(p);
        }
        else if (r.liveVerts != 0u && r.liveAt + static_cast<size_t>(r.liveVerts) * 3u <= frame.live.size()) // sho patch 0234
        {
            PvPoseJob job{&pm, &r, nullptr, &m.posed, &m.posedNrm};
            if (r.numMorph != 0u && size_t(r.morphAt) + r.numMorph <= frame.morph.size()) // port 9620
                job.morph = frame.morph.data() + r.morphAt;
            job.live = frame.live.data() + r.liveAt;
            if (runGuarded(livePreviewModel, &job) && job.ok)
            {
                for (int k = 0; k < 16; ++k)
                    m.m[k] = (k % 5 == 0) ? 1.0f : 0.0f; // in the world already
                m.liveVerts = true;
                stats.live++;
            }
            else
            {
                m.posed.clear();
                m.posedNrm.clear();
            }
        }
        else if (r.numMorph) // sho patch 0213: a morphed model without a skin (Alessa's fire)
        {
            withMorph++;
            PvPoseJob job{&pm, &r, nullptr, &m.posed, &m.posedNrm};
            if (r.numMorph != 0u && size_t(r.morphAt) + r.numMorph <= frame.morph.size()) // port 9620
                job.morph = frame.morph.data() + r.morphAt;
            if (runGuarded(morphPreviewModel, &job) && job.ok)
            {
                for (int k = 0; k < 16; ++k)
                    m.m[k] = (k % 5 == 0) ? 1.0f : 0.0f; // in the world already
                morphedModels++;
            }
            else
            {
                m.posed.clear();
                m.posedNrm.clear();
            }
        }
        (r.offscreen ? stats.shadowClumps : stats.drawn)++; // sho patch 0232
        if (!use9971 && !m.posed.empty()) // port 8110: this posed result's own number (port 9971: below, in order)
            m.poseSerial8110 = nextPose8110();
        out.push_back(std::move(m));
    }
    if (use9971) // port 9971: the poses worked out on the worker threads, then taken in the models' order
    {
        for (Pose9971 &p : poses9971) // (out doesn't grow any more: its models stay where they are)
        {
            Ps2xLibrwPreviewModel &m = out[p.at];
            p.job.out = &m.posed;
            p.job.outNrm = &m.posedNrm;
            if (p.wants8111)
                p.job.bones8111 = &m.bones8111;
        }
        ps2xJobsRun9970(pose9971, &poses9971, static_cast<int>(poses9971.size()));
        size_t ti = 0;
        for (size_t i = 0; i < out.size(); ++i)
        {
            Ps2xLibrwPreviewModel &m = out[i];
            if (ti < poses9971.size() && poses9971[ti].at == i)
            {
                Pose9971 &p = poses9971[ti++];
                const DrawRec &r = *p.job.rec;
                if (p.kind == 0) // (as the skinned branch above)
                {
                    if (p.run && p.ok)
                    {
                        if (!m.bones8111.empty()) // port 8111
                            m.skin8111 = p.job.m->skin8111;
                        for (int k = 0; k < 16; ++k)
                            m.m[k] = (k % 5 == 0) ? 1.0f : 0.0f; // posed in the world already
                        stats.posed++;
                        morphedFaces += p.job.morphed ? 1 : 0; // sho patch 0211
                        if (r.numMorph)
                            withMorph++;
                    }
                    else
                    {
                        m.posed.clear();
                        m.posedNrm.clear();
                        m.bones8111.clear(); // port 8111
                        m.skin8111.reset();
                        stats.unposed++;
                        (r.hasHier ? skinnedMismatch : skinnedNoBones)++;
                    }
                }
                else if (p.kind == 1) // (0234)
                {
                    if (p.ok)
                    {
                        for (int k = 0; k < 16; ++k)
                            m.m[k] = (k % 5 == 0) ? 1.0f : 0.0f; // in the world already
                        m.liveVerts = true;
                        stats.live++;
                    }
                    else
                    {
                        m.posed.clear();
                        m.posedNrm.clear();
                    }
                }
                else // (0213)
                {
                    if (p.ok)
                    {
                        for (int k = 0; k < 16; ++k)
                            m.m[k] = (k % 5 == 0) ? 1.0f : 0.0f; // in the world already
                        morphedModels++;
                    }
                    else
                    {
                        m.posed.clear();
                        m.posedNrm.clear();
                    }
                }
            }
            if (!m.posed.empty()) // port 8110 (in the same order as before)
                m.poseSerial8110 = nextPose8110();
        }
        poses9971.clear();
    }
    for (auto it = frame.recs.rbegin(); it != frame.recs.rend(); ++it) // sho patch 0234: the alpha pass's fog (the main
        if (!it->offscreen)                                             // camera's last model's)
        {
            stats.lastFogOn = it->fogOn;
            stats.lastFogColourSet = it->fogColourSet;
            stats.lastFogColour = it->fogColour;
            break;
        }
    if (mainLog) // port 9971: the job system's line (every 30 s)
        ps2xJobsLog9970(static_cast<long long>(now));
    static int64_t s_logNs = 0;
    static int s_logs = 0;
    if (mainLog && now - s_logNs > 5'000'000'000ll && s_logs < 400 && !frame.recs.empty())
    {
        s_logNs = now;
        ++s_logs;
        std::cerr << "[librw] preview models: " << stats.drawn << " drawn (" << stats.posed << " characters posed by their bones, "
                  << stats.unposed << " in bind pose: " << skinnedNoBones << " without bones, " << skinnedMismatch
                  << " bones not matching), " << stats.unmatched << " the game drew that librw doesn't have; faces: "
                  << withMorph << " with morph targets, " << morphedFaces << " moved by them (sho 0211); "
                  << morphedModels << " other models moved by theirs (sho 0213); " << stats.live
                  << " drawn from the game's vertices of the frame (sho 0234)" << std::endl;
        if (!unmatchedTex.empty()) // sho patch 0172: which (by their first material's texture)
        {
            std::cerr << "[librw] preview models librw doesn't have, by texture:";
            for (const auto &u : unmatchedTex)
                std::cerr << " '" << u.first << "' x" << u.second;
            std::cerr << std::endl;
        }
    }
    return true;
}

uint64_t ps2xLibrwPreviewSerial()
{
    if (on6906()) // port 6906: the serial the helper thread has finished (no wait for the lock)
        return g_shownSerial6906.load(std::memory_order_acquire);
    std::lock_guard<std::mutex> lock(g_mutex);
    return g_serial;
}

#endif
