// port 2134: the game's 2D as the game itself asks for it -- every RenderWare Im2D call (the device's line, triangle,
// primitive and indexed primitive: 0x242A38, 0x242C58, 0x243B20, 0x2448A0, put in RwEngineInstance's open device by
// 0x244908) recorded as it is made, on the game's thread, before the call runs: its vertices (0x40 bytes each:
// x y z at +0, u v q at +0x10, the colour as floats 0..255 at +0x20), the raster RwRenderStateSet made current
// (gp - 0x6F38) and RenderWare's copies of the GS registers it draws with (gp - 0x7BA0 TEST_1, - 0x7B70 ALPHA_1,
// - 0x7B80 CLAMP_1, - 0x7B78 TEX1_1, - 0x7BB0 ZBUF_1, - 0x7B60 its flags, - 0x6F34 vertex alpha).
// Menus, the HUD, every glyph of text (FontDrawLine 0x215088: one 4-vertex strip each), button prompts, fades and the
// lens flare go through these. The lists are grouped by the display flip they were made before.
//
// 2134 records only: F9 writes sho_capture_NN_im2d.txt (the calls of the last whole frames, beside the GS copy's 2D
// list) so the two can be checked against each other. Nothing is drawn from it yet.
#pragma once
#include <cstdint>
#include <cstdio>
#include <memory>
#include <vector>

struct Ps2xIm2DVert
{
    float x, y, z;
    float u, v, q;
    float rgba[4]; // 0..255 as the game gives them
};

// port 2140: a texture picked for a call (by a texture-pick hook, on the game thread as the call is made)
struct Ps2xUi2DTexture;
struct Ps2xUi2DPick
{
    std::shared_ptr<const Ps2xUi2DTexture> tex; // the GS's scale: RGBA, alpha 0x80 = opaque (ps2x_ui2d.h)
    std::vector<float> uv; // 2 per vertex of the call's tris, 0..1 of tex, as the GPU samples them (no half-texel step)
    uint8_t kind = 0;      // the option it follows: 0 none (always), 1 HD FONTS, 2 HD BUTTONS, 3 HD MENU BACKGROUNDS
    bool hd = false;       // an HD replacement: drawn in place of the texture while `kind`'s option is on, as 2800's
                           // hdKey / hu / hv (the call's own raster stays the texture otherwise)
    const char *by = "";   // who picked it (a static string, for F9)
};

struct Ps2xIm2DCall
{
    uint32_t entry = 0;   // the device function called (0x242A38 line, 0x242C58 triangle, 0x243B20 primitive, 0x2448A0 indexed)
    uint32_t from = 0;    // the call's return address (who drew it)
    uint32_t prim = 0;    // RwPrimitiveType: 1 line list, 2 polyline, 3 triangle list, 4 strip, 5 fan, 6 points
    uint32_t raster = 0;  // the current texture raster (0: untextured)
    uint32_t vertexAlpha = 0, srcBlend = 0, dstBlend = 0;
    uint64_t flags = 0, test = 0, alpha = 0, clamp = 0, tex1 = 0, zbuf = 0;
    uint64_t flipNo = 0;  // g_ps2xGsDisplayFlips when it was called
    std::vector<Ps2xIm2DVert> tris; // the triangles (3 per), lines as 2 per (prim 1 / 2)
    float box[4] = {0, 0, 0, 0}; // x0 y0 x1 y1
    std::shared_ptr<const Ps2xUi2DPick> pick; // port 2140: what a texture-pick hook gave it (null: none)
    // port 4827: textured from librw's own picture of a frame buffer (fbp + 1; 0: not): u / v are 0..1 of 512 x 512
    // PS2 pixels of that buffer (a game packet drawing the frame back onto itself, as the TV-static wipe does)
    uint32_t pictureOf = 0;
    // port 4831: the call's texture made on the PC from guest memory as the call was made, for rasters with no
    // texture dictionary (the glyph cache's letters), and the call's uvs into it (2 per tris vertex); null: none
    std::shared_ptr<const Ps2xUi2DTexture> ownTex;
    std::vector<float> ownUv;
    // port 4866: how many 3D models the game had drawn in this frame (same flip) when the call was made; 0 = the call
    // came before the frame's 3D (a puzzle's or menu's backdrop under its model)
    uint32_t models3D = 0;
    // port 4876: drawn while the current camera (RwEngineInstance 0x730FC8 +0) had a picture raster (+0x60) smaller
    // than the screen (under 512 x 400): the torch's light picture, a status or item picture made on a camera of its
    // own. On the GS these land in that camera's buffer, never on the screen.
    bool offscreen = false;
    // port 4896: that camera's picture raster and its size (0: none), for the 2D drawn into it on the PC
    uint32_t camRaster = 0, camW = 0, camH = 0;
    // port 6800: one of the map screen's calls (DrawSpriteMenu_1BF938's map branch: the map, its items, arrows and
    // tags), all of one game frame's put into the frame's calls together at the end of the menu's draw
    bool map6800 = false;
    // port 6900: one of the door / area wipe's own calls (4827, from its VBlank handler)
    bool wipe6900 = false;
    // port 7001: how many item-viewer updates that keep the screen's picture (the pickup screen's model: RwCameraClear
    // of a camera on the screen's raster without the picture bit) the game had begun in this frame when the call was
    // made. A call made before one of them was drawn under that model on the PS2
    uint32_t screens7001 = 0;
};
// port 4866: the game drew a 3D model (RpAtomic render, seen in dispatchGuestBranch)
void ps2xUi2DNoteModel4866();
// port 7001: the item viewer is about to draw its model onto the screen's picture (RwCameraClear without the picture bit)
void ps2xUi2DNoteScreenCamera7001();
void ps2xUi2DNoteLevel5526(); // port 5526
// port 4866: the game shows the frame it made (RwCameraShowRaster): the count starts again
void ps2xUi2DFrameShown4866();
uint32_t ps2xUi2DModels4870(); // port 4870: 3D models drawn so far in the frame being made
// port 5402: the frame page (GS FBP, RenderWare's FRAME_1 copy *0x6B34C8 & 0x1FF) the game drew the frame it shows
// at the current display flip into (call before ps2xUi2DFrameShown4866); and the page noted for a flip (false: none)
void ps2xUi2DNotePage5402(uint32_t page);
bool ps2xUi2DFramePage5402(uint64_t flipNo, uint32_t &page);
// port 5403: the game cleared its screen camera's picture (RwCameraClear, flags & 1) in the frame being made
void ps2xUi2DNoteClear5403();
// port 5403: for a shown frame without 3D: whether its page still holds the page's last 3D frame (no clear since, at
// most 45 game frames ago), from the game's own calls; false when not known (keep = the answer)
bool ps2xUi2DFrameKeep5403(uint64_t flipNo, bool &keep);
// port 5407: the display flip at which the game last showed a frame it drew 3D models in (RwCameraShowRaster; 0: none)
uint64_t ps2xUi2DShown3DFlip5407();
// port 5410: the size of the picture the game shows (its camera's raster, noted at RwCameraShowRaster before
// ps2xUi2DFrameShown4866), and, per shown flip, that size and how many screen models the frame drew (false: not known)
void ps2xUi2DNoteSize5410(uint32_t w, uint32_t h);
bool ps2xUi2DFrameSize5410(uint64_t flipNo, uint32_t &w, uint32_t &h, uint32_t &models);
// port 4831: asked on the game thread for every textured call (after the picks), to fill ownTex / ownUv
typedef void (*Ps2xUi2DOwnTex)(const uint8_t *rdram, struct Ps2xIm2DCall &call);
void ps2xUi2DSetOwnTex(Ps2xUi2DOwnTex fn);
// port 4896: asked on the game thread for each finished call drawn into a camera of its own (offscreen), after the
// picks and 4831, so its 2D can be drawn into that camera's picture as the GS did
typedef void (*Ps2xUi2DOffscreen)(const uint8_t *rdram, const struct Ps2xIm2DCall &call);
void ps2xUi2DSetOffscreen4896(Ps2xUi2DOffscreen fn);

// port 2140: a texture-pick hook. Called on the game thread for every textured call (call.raster != 0) as it is made,
// before the call runs, so guest memory is as the call sees it (a glyph cache slot can't have been reused yet). The
// hooks are asked in the order they were added; the first to return true wins and `out` is kept with the call (its
// uv sized 2 per call.tris vertex). Return false to leave the call alone. Any thread may add a hook, at any time.
// PS2X_UI2D_RW_TEXTURES=0: no hook is asked.
typedef bool (*Ps2xUi2DTexturePick)(const uint8_t *rdram, const struct Ps2xIm2DCall &call, Ps2xUi2DPick &out, void *user);
void ps2xUi2DAddTexturePick(Ps2xUi2DTexturePick fn, void *user);
bool ps2xUi2DRwTexturesOn(); // port 2140: PS2X_UI2D_RW_TEXTURES (on unless 0)
// port 2140: picks made / calls asked since start (F9)
void ps2xUi2DPickCounts(uint64_t &picked, uint64_t &asked);

struct Ps2xIm2DFrame
{
    uint64_t flipNo = 0;
    std::vector<Ps2xIm2DCall> calls;
    uint32_t dropped = 0; // calls past the cap
};

// the four device functions
bool ps2xUi2DCallsWants(uint32_t pc);
// before a call to one of them (gpr = the 32 registers as the call starts)
void ps2xUi2DCallsOnIm2D(const uint8_t *rdram, uint32_t pc, uint32_t returnPc, const uint32_t *gpr);
// port 4416: a 2D draw the game makes without RwIm2D (its own GS packets), added as a call of the current frame
// (the caller fills entry, from, prim, tris, raster and the GS register copies, and a pick for its texture if any)
void ps2xUi2DCallsAddOwn(Ps2xIm2DCall c);
// port 6800: the map screen's draw (on the game thread): with `on` the calls made are held back; with it off again
// they all go into the frame's calls at once, tagged with the display flip of that moment, in place of an earlier
// map draw held in the same frame. PS2X_6800_OFF=1: never held (ps2_runtime.cpp doesn't call it)
void ps2xUi2DCallsHold6800(bool on);
// port 6900: the door / area wipe (CreateNoiseOverlay .. CloseMovie33E850): Enable once at start (4827 hooked in);
// Up as it starts / ends (the game's own frames and screen 2D hidden while it is up); Hidden in place of
// ps2xUi2DFrameShown4866 for a frame the game shows under it; Run after each wipe run's calls (a frame of its own)
void ps2xUi2DWipe6900Enable(bool on);
void ps2xUi2DWipeUp6900(bool up);
bool ps2xUi2DWipeIsUp6900();
void ps2xUi2DFrameHidden6900();
void ps2xUi2DWipeRun6900();
// port 6901: the calls grouped by the game's own frame (closed at RwCameraShowRaster); false: PS2X_6901_OFF=1
bool ps2xUi2DByFrame6901();
// port 6903: the frame shown at `flip` has no 3D and is one of at most 2 such in a row right after one with 3D
// (shown at with3D)
bool ps2xUi2DShortNo3D6903(uint64_t flip, uint64_t &with3D);
// the newest whole frames (oldest first)
void ps2xUi2DCallsRecent(std::vector<std::shared_ptr<const Ps2xIm2DFrame>> &out);
// F9: the calls of the last whole frames
void ps2xUi2DCallsDump(std::FILE *f);
