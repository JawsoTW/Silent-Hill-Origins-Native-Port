// sho patch 0173: the game's 2D (menus, map, inventory, loading screens, the static between worlds, memory card
// screens, movies, the HUD...) as the GS is given it, for RENDERER = GPU + LIBRW's librw picture to draw itself.
//
// Recording side (the GS backend, lib/gs/gs_gpu_backend.cpp, under its lock): every image upload is copied into a
// CPU copy of GS memory that only uploads write (the GPU renderer keeps GS memory on the GPU), and every flat 2D
// primitive (a sprite, or a triangle with its three corners at one depth: what RenderWare's Im2D and the game's own
// 2D packets make) drawn into a frame buffer the PS2 shows is kept, with its texture decoded from that copy.
// Textures that the GS drew into itself (screen copies, the torch's passes, shadow buffers) are left out: they're the
// 3D's and its effects', which librw draws its own way. When a frame is shown, its list is handed over.
//
// Drawing side (the window, ps2_runtime.cpp): the newest list, drawn over (or under) librw's 3D.
#pragma once
#include <cstdint>
#include <memory>
#include <vector>

struct GSPrimitiveBatch;
struct GSTransferCommand;
struct GSPresentationRequest;

struct Ps2xUi2DTexture
{
    uint64_t key = 0;
    int width = 0, height = 0;
    std::vector<uint8_t> rgba; // as GS memory holds it: alpha 0x80 = opaque, colours 0..255
    bool hdFont = false;       // port 2800: the HD letters' atlas (drawn bilinear with mipmaps)
    bool greyAlpha = false;    // port 2801: rgba holds 2 bytes a texel (grey, alpha), drawn as (grey, grey, grey, alpha)
    bool mips11900 = false;    // port 11900: given smaller copies (mipmaps) and read from them when drawn smaller (the joined map)
};

struct Ps2xUi2DVertex
{
    float x, y;    // PS2 pixels in the shown frame (0..width, 0..height)
    float u, v;    // 0..1 of the texture
    uint8_t rgba[4]; // the GS's vertex colour (0x80 = 1.0)
    float z = 0.0f;  // sho patch 0207: the GS's Z (the depth-tested effects are drawn at their depth in librw)
    float hu = 0.0f, hv = 0.0f; // port 2800: the vertex's uv in the HD letters' atlas (draws with hdKey)
};

// a run of triangles with one state
struct Ps2xUi2DDraw
{
    uint32_t first = 0, count = 0; // vertices (3 per triangle) in Ps2xUi2DFrame::verts
    uint64_t texKey = 0;           // 0: untextured
    uint8_t tfx = 0, tcc = 0;      // TEX0's
    bool abe = false;              // blending on
    uint8_t a = 0, b = 1, c = 0, d = 1, fix = 0x80; // ALPHA: (A - B) * C + D (0 Cs, 1 Cd, 2 zero / C: 0 As, 1 Ad, 2 FIX)
    bool ate = false;
    uint8_t atst = 1, aref = 0, afail = 0; // TEST's alpha test
    bool linear = false;           // bilinear
    uint8_t wms = 0, wmt = 0;      // CLAMP: 0 repeat, 1 clamp, 2 region clamp, 3 region repeat
    float clampBox[4] = {0, 0, 1, 1}; // region clamp, 0..1: u0 v0 u1 v1
    bool alphaKept = false;        // sho patch 0195: FBMSK keeps the frame's alpha (only colour written)
    uint8_t ztst = 0xFF;           // TEST's depth test (0 never, 1 always, 2 gequal, 3 greater; 0xFF: not tested)
    // sho patch 0202 (the frame assembly): what it is and where the frame puts it, decided once when the frame is
    // handed over (ps2xUi2DAssignPasses), from its place in the frame's draw order against the 3D
    enum Kind : uint8_t { kPrim = 0, kClear = 1, kPicture = 2 };
    enum Pass : uint8_t { kAlone = 0, kUnder = 1, kOver = 2, kSkipped = 3 };
    enum Why : uint8_t { kNone = 0, kClearAfter3D = 1, kDepthTestedAfter3D = 2 };
    uint8_t kind = kPrim;
    uint8_t pass = kAlone;
    uint8_t why = kNone;
    // port 7001: an over-the-3D draw the game made before the pickup screen's item model (its dark panel): drawn after
    // the frame's 3D but under that model, as on the PS2
    bool underScreen7001 = false;
    bool opaqueFull = false;       // untextured, unblended, most of the screen (a clear-like sprite; for the F9 list)
    // sho patch 0255: drawn as GS sprites (not triangles). A triangle whose three corners have the same Z (and Q) is
    // flat too, so it lands in this list: the game's 3D seen straight on (the x-ray's close-up looks squarely at the
    // wall: every wall triangle has one Z), not 2D
    bool sprite = false;
    // sho patch 0277: textured from a GS->GS copy of a frame buffer (the door's fade: the last frame copied out of the
    // other buffer and pasted back darker): drawn by librw from its own last picture of that buffer (fbp + 1; 0: not).
    // That picture's PS2 pixel for a vertex = (u * picMap[0] + picMap[1], v * picMap[2] + picMap[3])
    // port 4439: bit 31 set: librw's own picture of the GS block in the low 14 bits (an inventory photo, STATUS), and
    // picMap gives the place in that picture as 0..1 (u * picMap[0] + picMap[1], v * picMap[2] + picMap[3])
    uint32_t pictureOf = 0;
    float picMap[4] = {1.0f, 0.0f, 1.0f, 0.0f};
    // port 2800 (HD FONTS): every triangle of this draw is one of FontEUR's letters, which librw draws from this HD
    // atlas texture (in Ps2xUi2DFrame::textures) at the vertices' hu / hv instead; texKey / u / v stay the original's
    uint64_t hdKey = 0;
    uint8_t hdKind = 0; // port 2803: the option hdKey follows: 0 / 1 HD FONTS (letters, main menu words), 2 HD BUTTONS
                        // (port 2804: 3 HD MENU BACKGROUNDS; port 2807: 3 = a menu backdrop, no hdKey: the game's
                        // own is drawn, with the wide screen's sides)
};

struct Ps2xUi2DFrame
{
    uint64_t serial = 0;
    // sho patch 0295: its tag: the game thread's display flip count (g_ps2xGsDisplayFlips) as the GS had it when this
    // frame's buffer was last drawn into -- the librw bridge tags a frame's models with the count at its last model, so
    // the two match whenever the flip itself comes; 0: not known
    uint64_t flipNo = 0;
    uint32_t width = 512, height = 448; // the shown frame (PS2 pixels)
    // sho patch 0202: where the game's 3D sits in the draw order: draws[0..sceneAt) were drawn before it, the rest
    // after; -1: no 3D in this frame (a menu, a movie, a loading screen). Screen-sized 3D only: 3D drawn through a
    // small scissor (the character shadows, into a 128x128 corner of the frame) isn't the scene
    int32_t sceneAt = -1;
    uint32_t scene3D = 0;    // screen-sized 3D primitive batches drawn into this frame
    uint32_t small3D = 0;    // 3D batches drawn through a small scissor (not the scene)
    bool sceneElsewhere = false; // the scene was placed at 0 because 3D was drawn into another buffer this frame
    // sho patch 0203: 3D batches drawn before a full-frame wipe (an opaque clear or clear-like sprite that more 3D
    // followed) aren't the scene: the wipe threw them away (the torch's passes, drawn before the frame's clear). This
    // counts the scene starts passed over that way
    uint32_t sceneRestarts = 0;
    // sho patch 0225: how the list was cut: 0 as the buffer stood when the window asked (no flips seen lately),
    // 1 as the game's display flip onto the buffer left it (the frame finished in it), 2 as it stood after 6 presents
    // without a draw into it
    uint8_t closedBy = 0;
    // sho patch 0262: the frame buffer this list was drawn into; keepBuffer: a frame without 3D whose buffer still
    // holds what was shown in it before (the last 3D, washed over by this frame's 2D), so librw starts it from its
    // own last picture of that buffer, not from black; sameAs: a copy of an earlier list shown again (0241) whose
    // 2D the buffer already has (not drawn over that picture a second time)
    uint32_t fbp = 0;
    bool keepBuffer = false;
    uint64_t sameAs = 0;
    bool had3D() const { return sceneAt >= 0; }
    std::vector<Ps2xUi2DVertex> verts;
    std::vector<Ps2xUi2DDraw> draws;
    std::vector<std::shared_ptr<const Ps2xUi2DTexture>> textures; // every texture the draws use
    // a picture uploaded straight into the frame buffer (a movie, a still): drawn first, full frame; 0: none
    uint64_t backgroundKey = 0;
    // for the log / label
    uint32_t sprites = 0, triangles = 0, skippedDrawnTex = 0, skippedMasked = 0;
    uint32_t under = 0, over = 0, skippedClears = 0, skippedDepth3D = 0; // by pass, counted by ps2xUi2DAssignPasses
};

// sho patch 0202: the one place the passes are decided (called when the frame is handed over; here for tools)
void ps2xUi2DAssignPasses(Ps2xUi2DFrame &f);
const char *ps2xUi2DPassName(const Ps2xUi2DDraw &d);

// recording side (GS backend)
bool ps2xUi2DRecording();                                       // RENDERER = GPU + LIBRW
void ps2xUi2DBeginTransfer(const GSTransferCommand &command);   // host -> local only
void ps2xUi2DUpload(const uint8_t *data, uint32_t sizeBytes);
void ps2xUi2DLocalCopy(const GSTransferCommand &command);       // local -> local: the copy's target is no upload now
void ps2xUi2DPrimitive(const GSPrimitiveBatch &batch);
struct GSContext;
void ps2xUi2DClear(const GSContext &context, uint32_t rgba);   // sho patch 0195: a frame-buffer clear (libgraph's, not a sprite)
void ps2xUi2DPresent(const GSPresentationRequest &request);
// sho patch 0225: a DISPFB1 (circuit 0) / DISPFB2 (circuit 1) write, in the GS's order (the privileged register write
// as the GS thread runs it): a circuit shown another frame buffer ends the frame drawn in that buffer. Any thread; the
// flip is queued and taken, in order, at the next draw, clear or present.
// sho patch 0295: flipNo = the game thread's flip count right after that write (0: not known)
void ps2xUi2DDisplayFlip(int circuit, uint32_t fbp, uint64_t flipNo = 0);
// sho patch 0212: how ui2d reads the GS's own memory (the GPU backend: everything queued drawn, then read back; null
// when nothing is drawn, LIBRW ALONE). Used for textures the game drew in 3D into a small raster of its own (the
// inventory's item pictures, the STATUS picture), which no CPU copy has.
void ps2xUi2DSetGsMemoryReader(const uint8_t *(*read)(void *ctx), void *ctx);

// drawing side: the newest frame's list (false: none yet / not recording)
bool ps2xUi2DLatest(std::shared_ptr<const Ps2xUi2DFrame> &out);
// sho patch 0295: the list that goes with the game's 3D of the frame tagged `flipNo` (librw's models and camera of that
// frame): the newest of the last few lists tagged at most that; the newest when none is, it is far ahead, or flipNo = 0
bool ps2xUi2DLatestFor(uint64_t flipNo, std::shared_ptr<const Ps2xUi2DFrame> &out);
// sho patch 0295: the newest list's flip number (0: none / not known)
uint64_t ps2xUi2DLatestFlipNo();

// sho patch 0223: the GS's blend, (A - B) x C + D (A B D: 0 Cs, 1 Cd, 2 zero; C: 0 As, 1 Ad, 2 FIX), as GL blend factors
// and equation, for every A B D. `c` is the GL factor standing for C (SRC_ALPHA when the shader puts C in its alpha out),
// `c1` the one for 1 - C. The three drawing paths (the game's 2D list, the models, the im3d effects) each had a table of
// their own, each missing blends: the 2D list's lacked Cd x As (A 1 B 2 D 2), the game's fade from black (a black
// quad whose alpha rises 0 -> 0x80 over the frames after a room loads: the picture under it times the alpha), which
// fell to the usual see-through, black x As + Cd x (1 - As): a fade TO black that then jumped to the room.
// `exact` is false for the four blends GL can't make in one pass (Cs x (1 + C), Cd x (1 + C), alone or less the other
// colour x C): the closest is given. GL's names: ZERO 0, ONE 1, SRC_ALPHA 0x302, ONE_MINUS_SRC_ALPHA 0x303, DST_ALPHA 0x304,
// ONE_MINUS_DST_ALPHA 0x305; FUNC_ADD 0x8006, FUNC_SUBTRACT 0x800A (src - dst), FUNC_REVERSE_SUBTRACT 0x800B (dst - src).
struct Ps2xGsBlendGl
{
    int src = 1, dst = 0, eq = 0x8006;
    bool exact = true;
};
inline Ps2xGsBlendGl ps2xGsBlendGl(uint32_t A, uint32_t B, uint32_t D, int c, int c1)
{
    constexpr int kSub = 0x800A, kRevSub = 0x800B; // (the default equation is FUNC_ADD)
    A = A > 2u ? 2u : A; // (3: reserved, the GS takes it as zero)
    B = B > 2u ? 2u : B;
    D = D > 2u ? 2u : D;
    Ps2xGsBlendGl r;
    if (A == B) // C x 0 + D: D alone
    {
        r.src = D == 0u ? 1 : 0;
        r.dst = D == 1u ? 1 : 0;
    }
    else if (A == 0u && B == 1u) // (Cs - Cd) x C + D
    {
        if (D == 0u) { r.src = 1; r.dst = c; r.eq = kSub; r.exact = false; } // Cs x (1 + C) - Cd x C ~ Cs - Cd x C
        else if (D == 1u) { r.src = c; r.dst = c1; }                        // the usual see-through
        else { r.src = c; r.dst = c; r.eq = kSub; }
    }
    else if (A == 0u && B == 2u) // Cs x C + D
    {
        if (D == 0u) { r.src = 1; r.dst = 0; r.exact = false; } // Cs x (1 + C) ~ Cs
        else if (D == 1u) { r.src = c; r.dst = 1; }            // added
        else { r.src = c; r.dst = 0; }
    }
    else if (A == 1u && B == 0u) // (Cd - Cs) x C + D
    {
        if (D == 0u) { r.src = c1; r.dst = c; }                                   // the reverse mix
        else if (D == 1u) { r.src = c; r.dst = 1; r.eq = kRevSub; r.exact = false; } // Cd x (1 + C) - Cs x C ~ Cd - Cs x C
        else { r.src = c; r.dst = c; r.eq = kRevSub; }
    }
    else if (A == 1u && B == 2u) // Cd x C + D
    {
        if (D == 0u) { r.src = 1; r.dst = c; }                     // Cs + Cd x C
        else if (D == 1u) { r.src = 0; r.dst = 1; r.exact = false; } // Cd x (1 + C) ~ Cd
        else { r.src = 0; r.dst = c; }                             // Cd x C: the fade from black
    }
    else if (A == 2u && B == 0u) // D - Cs x C
    {
        if (D == 0u) { r.src = c1; r.dst = 0; }                  // Cs x (1 - C)
        else if (D == 1u) { r.src = c; r.dst = 1; r.eq = kRevSub; } // taken away
        else { r.src = 0; r.dst = 0; }                           // (below zero: black)
    }
    else // A 2, B 1: D - Cd x C
    {
        if (D == 0u) { r.src = 1; r.dst = c; r.eq = kSub; } // Cs - Cd x C
        else if (D == 1u) { r.src = 0; r.dst = c1; }       // Cd x (1 - C)
        else { r.src = 0; r.dst = 0; }
    }
    return r;
}
