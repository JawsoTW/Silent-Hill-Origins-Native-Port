// sho patch 0123: what the librw bridge (lib/ps2x_librw_bridge.cpp) hands the window for RENDERER = GPU + LIBRW's
// preview: the converted worlds as plain triangle lists (one list per texture), and the textures as RGBA images.
#pragma once
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

struct Ps2xLibrwPreviewMesh
{
    std::vector<float> pos;     // x, y, z per vertex (3 vertices per triangle, not indexed)
    std::vector<float> uv;      // u, v per vertex
    std::vector<uint8_t> rgba;  // the prelit colour per vertex
    std::string texture;        // the material's texture name (lower case), "" for none
    // sho patch 0143: the normal per vertex (x, y, z; the geometry's, or the triangle's when it has none), and
    // whether the colours are prelit (RenderWare adds the lights to them) or only the material's colour (no prelight:
    // the lights are all of it)
    std::vector<float> nrm;
    bool prelit = true;
    // sho patch 0205: whether RenderWare lights it at all (the geometry's LIGHT flag, 0x20): the road's level
    // (introroad: flags 0x5F, prelit, no LIGHT) shows its prelit colours as they are; without it, its colours only
    bool lit = true;
    // sho patch 0143: the texture's alpha is the strength of an environment map (MatFX), not see-through: the nurses'
    // bodies are alpha 0 almost everywhere, and the alpha test dropped them
    bool alphaIsEnvMask = false;
    // sho patch 0172: a see-through material (its colour's alpha below 255, or a MatFX UV transform / dual pass: the
    // fire cards, the smoke): drawn blended, after the solid ones, without writing depth (0170 drew it solid, cut out
    // where the texture's alpha is below 1/8: the fire showed as dark slabs). Models only: each such material its own
    // mesh, with the geometry's material number, so the game's moving UVs (Ps2xLibrwPreviewModel::uvAnim) find it.
    bool seeThrough = false;
    int matIndex = -1;
    // sho patch 0214: a model's mesh is one material (matIndex), drawn with that material's colour as the game has it
    // this frame (Ps2xLibrwPreviewModel::matColors); matColor is the colour in the file (RwRGBA, red in the low byte),
    // used when the frame's isn't known. A level's colours stay baked into rgba (liveColor false)
    uint32_t matColor = 0xFFFFFFFFu;
    bool liveColor = false;
    std::string dualTexture; // MatFX dual: the second texture, drawn over with its own blend (RenderWare's numbers)
    int dualSrc = 5, dualDst = 2;
    // port 4411: the material's texture's own addressing (RenderWare's Texture::Addressing, u and v) and filter mode, as
    // RenderWare sets the GS's CLAMP_1 / TEX1_1 from them; 0: not known
    uint8_t addrU = 0, addrV = 0, filter = 0;
    // port 4413: the material's MatFX environment map (the shine RenderWare's PS2 driver draws over it in a second pass):
    // its texture, coefficient, whether its strength is the texture's alpha (fbAlpha: the frame's alpha, GS ALPHA 0x58)
    // and whether it follows a frame of its own (not the camera); empty texture: none
    std::string envTexture;
    float envCoef = 0.0f;
    bool envFbAlpha = false, envOwnFrame = false;
    // port 9601: the window thread's handle to this mesh's texture (its own record of it: texture, opaque twin, env
    // map), so a draw finds it without looking the name up; valid while gen9601 is the draw code's (ps2x_librw_draw.cpp)
    mutable void *entry9601[3] = {nullptr, nullptr, nullptr};
    mutable uint64_t gen9601[3] = {0u, 0u, 0u};
};

struct Ps2xLibrwPreviewWorld
{
    uint32_t guest = 0;   // the game's RpWorld
    uint64_t serial = 0;  // changes when the converted world is replaced
    std::vector<Ps2xLibrwPreviewMesh> meshes;
    size_t triangles = 0;
};

struct Ps2xLibrwPreviewTexture
{
    int width = 0, height = 0;
    std::vector<uint8_t> rgba; // width * height * 4
    // port 5600: a 4-bit or 8-bit texture's own indices (one a byte, width * height, top row first) and palette
    // ((1 << palBits5600) RGBA entries, as rgba's colours come out); palBits5600 0: not a palette texture
    int palBits5600 = 0;
    std::vector<uint8_t> index5600, palette5600;
};

// port 5605: a palette texture keeps only its indices + palette (rgba left empty) unless PS2X_5605_OFF=1.
// Readers go through these: the texel count, whether it has pixels, one texel's alpha, and the RGBA bytes
// (rgba itself, or a short-lived expansion into the caller's scratch vector, freed when that goes)
inline size_t ps2xPvTexels5605(const Ps2xLibrwPreviewTexture &t)
{
    return t.width > 0 && t.height > 0 ? static_cast<size_t>(t.width) * static_cast<size_t>(t.height) : 0u;
}
inline bool ps2xPvHasPixels5605(const Ps2xLibrwPreviewTexture &t)
{
    const size_t n = ps2xPvTexels5605(t);
    if (n == 0u)
        return false;
    if (t.rgba.size() >= n * 4u)
        return true;
    return t.palBits5600 > 0 && t.index5600.size() >= n && t.palette5600.size() >= (static_cast<size_t>(1) << t.palBits5600) * 4u;
}
inline uint8_t ps2xPvAlpha5605(const Ps2xLibrwPreviewTexture &t, size_t i)
{
    if (t.rgba.size() >= (i + 1u) * 4u)
        return t.rgba[i * 4u + 3u];
    return i < t.index5600.size() ? t.palette5600[static_cast<size_t>(t.index5600[i]) * 4u + 3u] : 0u;
}
inline const std::vector<uint8_t> &ps2xPvRgba5605(const Ps2xLibrwPreviewTexture &t, std::vector<uint8_t> &scratch)
{
    const size_t n = ps2xPvTexels5605(t);
    if (t.rgba.size() >= n * 4u || !ps2xPvHasPixels5605(t))
        return t.rgba;
    scratch.resize(n * 4u);
    for (size_t i = 0; i < n; ++i)
    {
        const uint8_t *c = &t.palette5600[static_cast<size_t>(t.index5600[i]) * 4u];
        scratch[i * 4u + 0u] = c[0];
        scratch[i * 4u + 1u] = c[1];
        scratch[i * 4u + 2u] = c[2];
        scratch[i * 4u + 3u] = c[3];
    }
    return scratch;
}
inline std::vector<uint8_t> ps2xPvRgbaCopy5605(const Ps2xLibrwPreviewTexture &t)
{
    std::vector<uint8_t> scratch;
    const std::vector<uint8_t> &v = ps2xPvRgba5605(t, scratch);
    return &v == &scratch ? std::move(scratch) : v;
}

// the converted worlds that have something to draw (not the collision worlds); false without librw
bool ps2xLibrwPreviewWorlds(std::vector<std::shared_ptr<const Ps2xLibrwPreviewWorld>> &out);
// a texture of the dictionaries loaded so far, by name (lower case); null if there's none by that name
std::shared_ptr<const Ps2xLibrwPreviewTexture> ps2xLibrwPreviewTexture(const std::string &name);
// port 5605: the bridge's RAM by kind (textures, rasters, level and model geometry), one line for the log
void ps2xLibrwRamReport5605(char *out, int size);
// port 5609: whether the bridge still has picture `src` for the name (never makes one)
bool ps2xLibrwPreviewTextureLive5609(const std::string &name, const void *src);
// changes whenever a world or texture dictionary is converted (the window's cache follows it)
uint64_t ps2xLibrwPreviewSerial();
// sho patch 0124: the worlds a camera of the game began drawing in the last second (RwCameraBeginUpdate: the camera's
// world, as RenderWare's world plugin reads it). everSeen: false until the first one (the hook found nothing yet).
void ps2xLibrwPreviewDrawnWorlds(std::vector<uint32_t> &out, bool &everSeen);
// sho patch 0216: in a torch room (zone mode 2 / 5), the dark copy of its level the main camera drew in the last second
// (the room's dim light in its vertex colours: what the game builds its light picture from); 0 elsewhere
uint32_t ps2xLibrwPreviewDarkWorld();
uint32_t ps2xLibrwPreviewDarkNormal9202(); // port 9202: the torch room's normal level for that dark copy (0: none)
// sho patch 0218: that torch room's zone names, "a|b" (CZone +0x98 then +0x4C, lower case: SH.ARC members, e.g.
// "ho_2_elevatorhallway|ho_1_elevator"); the first that has PSP colours is used
std::string ps2xLibrwPreviewDarkZone();
std::string ps2xLibrwPreviewZone6004(); // port 6004: the main camera's room (CZone +0x98), "" if not known

// sho patch 0141: the models (items, props, characters) the game's main camera drew in its last frame, each with
// where it was drawn. The game's atomic render callback (AtomicDefaultRenderCallBack 0x2544B8) is noted as it's
// called; the model is the clump the bridge converted that holds that geometry.
struct Ps2xLibrwPreviewModel
{
    uint32_t atomic = 0;                               // the game's RpAtomic
    std::shared_ptr<const Ps2xLibrwPreviewWorld> mesh; // in the model's own space (a character: its bind pose)
    float m[16] = {};                                  // RenderWare's matrix: right, up, at, pos (x, y, z, 0 each)
    bool offscreen = false; // sho patch 0232: drawn by the game only into a raster (a ground shadow's clump): not shown
    // sho patch 0267: the camera (RwCamera) that drew it into that raster: a CGroundShadow's, or the torch's (spot +0x11C,
    // 0x142E80: in its silhouette mode the remnants' shadow clumps go white into the torch's own picture)
    uint32_t offscreenCamera = 0;
    // port 6300: where that camera was as it drew this model (its frame's LTM, view window, parallel), read in the
    // same pass as the model's pose, so a ground shadow's picture is drawn from one pass only (camValid6300 false: none)
    bool camValid6300 = false;
    float camLtm6300[16] = {};
    float camWindow6300[2] = {1.0f, 1.0f};
    bool camParallel6300 = false;
    bool mirrored = false; // sho patch 0177: its matrix is a mirror image (determinant below 0: a CPlayerReflector
                           // clone behind a mirror), so its triangles' winding is turned around, posed or not
    // a character posed by its bones: the posed positions, per mesh of `mesh` (x, y, z per vertex, already in the
    // world: m is then the identity); empty for everything else
    std::vector<std::vector<float>> posed;
    std::vector<std::vector<float>> posedNrm; // sho patch 0143: and the posed normals (the triangles')
    // sho patch 0142: a character (skinned, 16 bones or more: Travis, the nurses...); otherwise an item or a prop (a
    // weapon's few bones don't count)
    bool character = false;
    // sho patch 0172: the game's moving textures (RpUVAnim through MatFX's UV transform: the fire cards' flames), as
    // its materials held them when it drew this model -- per material of the geometry, kUvAnimStride floats: set (0 /
    // 1 base / 2 dual / 3 both), then the base and the dual transform, each u' = a u + b v + c, v' = d u + e v + f
    std::vector<float> uvAnim;
    static constexpr int kUvAnimStride = 13;
    // sho patch 0205: the GS blend the game drew it with (RenderWare's copy of ALPHA_1 at its render callback; 0x44 the
    // usual see-through, 0x48 (Cs - 0) x As + Cd: the headlight beams, added) and its FIX
    uint32_t gsAlpha = 0x44u, gsFix = 0x80u;
    // sho patch 0214: its materials' colours when the game drew it (RpMaterial +4, RwRGBA, red in the low byte), by
    // material: the game fades effects in and out by these (the seal's FX_samae_blur alpha 0x5E, the Dahlia fire's 0x80)
    std::vector<uint32_t> matColors;
    // sho patch 0215: its light groups (RpAtomic +0x62, low byte): a light lights it when its flags (RpLight +2) share
    // a bit (func 0x25FCC0). Travis's parts carry 5: the ambient (1) and the burning house's fire-coloured
    // directional light (4, a CPlayerLight-style group light), which RenderWare puts in their VU1 light block
    uint32_t lightMask = 1u;
    // sho patch 0235: its render groups (RpAtomic +0x63, the high byte of the same halfword: 0x25EC90 reads it, 0x25E908
    // links the atomic into the group list 0x7043B0[bit] for every bit set). The zone render draws the groups in a set
    // order (0x25ECA0 with a group mask): in a torch room (0x178FF0) groups 2 and 5 are drawn before the frame is
    // multiplied by the light picture (0x1E7458), groups 0, 1, 3 and 6 after it. 0 = not read (a model without one)
    uint32_t renderGroups = 0u;
    // sho patch 0234: the fog as the game had it when it drew this model (RwRenderStateSet's FOGENABLE 14 / FOGCOLOR
    // 15 at its render callback): 2 = never set, 1 = on, 0 = off, and the colour when one was set. The game draws its
    // see-through models (fire, smoke, faded objects) in a sorted alpha pass after the solid scene
    // (ClimaxT1RenderAlphaPass 0x1DC6E8) with the fog off, or on with a black colour (0x179558 sets FOGCOLOR 0 before
    // it): the fire never takes the room's fog colour
    uint8_t fogOn = 2;
    bool fogColourSet = false;
    uint32_t fogColour = 0u;
    // sho patch 0292: RwRenderStateSet's CULLMODE when the game drew it: 1 none (a double-sided atomic), 2 back, 3 front
    // (the game's mirrored passes), 0 never set. The PS2's VU1 code drops the culled side of see-through models too
    uint8_t cullMode = 0;
    // sho patch 0234: its positions are the game's of this frame (a geometry the game moved on the CPU since it was
    // last drawn: Effects::CDynamicFire's spring meshes, rewritten every frame), posed in the world like a character's
    bool liveVerts = false;
    // port 4418: drawn inside the game's alpha pass (DrawAllEffects_1DC6E8: the see-through atomics it put off, drawn
    // after the solid scene in its own order, farthest first by 0x1DCAB8 when it sorts)
    bool alphaPass4418 = false;
    uint64_t drawSeq4423 = 0; // port 4423: its place among the game's model and Im3D draws (one count for both)
    // port 8110: a number for this posed result (posed / posedNrm), new each time the bridge poses it; the same number
    // when the bridge hands the same result out again (8101 / 6007), so the window can tell "same pose" without
    // comparing the vertices. 0: not posed, or not known
    uint64_t poseSerial8110 = 0;
    // port 8111: GPU posing (OpenGL). A skinned character's bones as the bridge worked them out for `posed` (12
    // floats a bone: 3 rows of x' = r . (x, y, z, 1), skin's inverse bind x hierarchy (x LTM); one more at the end:
    // the LTM, for vertices without weights), and per mesh of `mesh` per vertex its 4 bone numbers and 4 weights (8
    // floats). Empty when the pose needs the CPU (face morphs, no normals). `posed` is filled as before
    std::vector<float> bones8111;
    std::shared_ptr<const std::vector<std::vector<float>>> skin8111;
};
struct Ps2xLibrwPreviewModelStats
{
    int drawn = 0;     // models the game drew that the preview has
    int posed = 0;     // of them, characters posed by their bones
    int unposed = 0;   // characters shown in their bind pose (bones not found / not matching)
    int unmatched = 0; // drawn by the game, but not a model the bridge converted (made in code, or not read)
    int seeThrough = 0; // sho patch 0172: see-through meshes drawn (fire, smoke...)
    int live = 0;       // sho patch 0234: models drawn from the game's vertices of the frame (the fires)
    // sho patch 0234: the fog state of the last model the game drew in the frame (its alpha pass comes last): what
    // the level's own see-through meshes, drawn in that pass too, are fogged with
    uint8_t lastFogOn = 2;
    bool lastFogColourSet = false;
    uint32_t lastFogColour = 0u;
    // sho patch 0213: models the game drew that the bridge has but couldn't turn into triangles (their PS2 data didn't
    // un-instance): by their first material's texture, for F9's list
    std::vector<std::string> empty;
    // sho patch 0232: models drawn only into a raster (ground shadows' clumps): ones the preview has, ones it doesn't
    int shadowClumps = 0, shadowUnmatched = 0;
};
// the last frame's models (false without librw)
bool ps2xLibrwPreviewModels(std::vector<Ps2xLibrwPreviewModel> &out, Ps2xLibrwPreviewModelStats &stats);
// port 8114: the same, with the result's number (id; 0: none). When the result to hand out is the one numbered `have`
// (the caller kept it from last time), out and stats are left as they are: no copy
bool ps2xLibrwPreviewModels8114(std::vector<Ps2xLibrwPreviewModel> &out, Ps2xLibrwPreviewModelStats &stats, uint64_t have,
                                uint64_t &id);

// sho patch 0143: the lights in the world the main camera draws, as the game set them (RpWorldAddLight's lists:
// RpWorld +0x34 the local lights, +0x3C the directional and ambient ones), read when the main camera begins drawing
struct Ps2xLibrwPreviewLight
{
    uint32_t guest = 0;     // the game's RpLight
    int type = 0;           // RenderWare's: 1 directional, 2 ambient, 0x80 point, 0x81 spot, 0x82 soft spot
    uint32_t flags = 0;     // 1: lights models (atomics), 2: lights the world
    float color[3] = {};    // RwRGBAReal (0..1, can be more)
    float pos[3] = {};      // its frame's position
    float at[3] = {};       // its frame's at: where a directional or spot light points
    float radius = 0.0f;    // point / spot reach
    float minusCosAngle = 0.0f; // spot: -cos(the cone's half angle)
};
void ps2xLibrwPreviewLights(std::vector<Ps2xLibrwPreviewLight> &out);
// sho patch 0295: called once before a picture is drawn: which handed-over frame (models, effects, lights) it uses --
// the last one, or the one before while the game's newest 2D list is still that one's. Returns the frame's display
// flip tag, for ps2xUi2DLatestFor (0: pairing off, PS2X_LIBRW_FRAME_PAIR=0)
uint64_t ps2xLibrwPreviewPickFrame(bool &usedPrevious);
// port 2149: which handed-over frame the last pick took: 0 the last, 1 the one before, 2 the one before that
uint64_t ps2xLibrwPreviewPick2171(unsigned long long counts[3], unsigned long long &fallbacks); // port 2171
int ps2xLibrwPreviewPickedIndex();
// sho patch 0295: how many frames the bridge has handed over so far (the camera's snapshot follows them)
uint64_t ps2xLibrwPreviewSwaps();
// sho patch 0297: the main camera (its frame's LTM, 16 floats as RwMatrix, and its view window) that the picked frame's
// models were drawn with; false when none was recorded
bool ps2xLibrwPreviewFrameCamera(float ltm[16], float window[2]);
// sho patch 0297: torch i's frame LTM (0 the player's, 1 a mirror's reflection's) as read with that frame's first model;
// the frames to read are named by the flashlight snapshot (ps2xLibrwPreviewWatchFrames, guest RwFrame addresses)
bool ps2xLibrwPreviewFrameTorch(int i, float ltm[16]);
// port 2147 (F9): torch i's frame LTM worked out from the modelling matrices up its parents (what RwFrameGetLTM gives
// once the hierarchy is synced), its root frame's private flags (1 / 4: LTM to sync), and since the start: reads, reads
// with the root waiting to sync, and the largest distance between the stored LTM's position and the worked-out one (m)
bool ps2xLibrwPreviewFrameTorchSync(int i, float ltm[16], unsigned &rootFlags, unsigned &reads, unsigned &dirtyReads,
                                    float &maxMove);
void ps2xLibrwPreviewWatchFrames(uint32_t torch0, uint32_t torch1);

// sho patch 0252: a camera of the game's other than the main one that draws into the screen's own frame buffer (its
// raster, RwCamera +0x60, is the main camera's): the inventory's item viewer (UI::Utils 0x1B4718, class "itemviewer"
// 0x1B82D8, and the pickup text box 0x1B9EC8). Its own little world holds the item's clump, a point light at the camera
// and nothing else; it clears the screen (RwCameraClear 0x225070: black, flags 7 for the examine view, z only (2) for
// the pickup box) and draws the item there, after the game's own 3D. Its last update's models, as the main camera's,
// and its view (RenderWare's matrix: right, up, at, pos)
struct Ps2xLibrwPreviewScreenView
{
    uint32_t camera = 0;
    float right[3] = {1.0f, 0.0f, 0.0f}, up[3] = {0.0f, 1.0f, 0.0f}, at[3] = {0.0f, 0.0f, 1.0f}, pos[3] = {};
    float viewWindow[2] = {0.5f, 0.5f};
    float nearPlane = 0.1f, farPlane = 250.0f;
    bool parallel = false;
    uint32_t clearFlags = 0;  // the RwCameraClear the game did right before (1 the picture, 2 the depth; 0 none)
    int64_t ageMs = 0;        // since its last model was drawn
    std::vector<Ps2xLibrwPreviewLight> lights; // its world's
};
// false: no such camera drew in the last quarter second
bool ps2xLibrwPreviewScreenModels(std::vector<Ps2xLibrwPreviewModel> &out, Ps2xLibrwPreviewScreenView &view);

// port 4439: the inventory's item photos and STATUS picture, which the GS draws into small rasters of their own (the
// game copies the screen into them with SetupTextureDraw_1E45A8 right after a picture view's camera drew its item):
// librw draws each one itself, from that camera's update, or from its own last world picture when the raster isn't a
// view's (STATUS). By the GS block the raster lives at (TEX0's TBP0) and its PSM; width x height: the raster's
struct Ps2xLibrwOffscreenPicture4439
{
    uint32_t tbp0 = 0, psm = 0, raster = 0, camera = 0;
    int width = 128, height = 64;
    bool fromScreen = false; // librw's last world picture (no camera of its own)
    uint64_t serial = 0;     // a new copy by the game (a picture changes when its slot's item does)
    uint32_t movedFrom = 0;  // port 7201: only moved in GS memory from this block (the picture is kept, not drawn again)
    Ps2xLibrwPreviewScreenView view;
    std::vector<Ps2xLibrwPreviewModel> models;
};
// the pictures made or changed since serial `have` (false: none)
bool ps2xLibrwOffscreenPictures4439(uint64_t have, std::vector<Ps2xLibrwOffscreenPicture4439> &out);
// ps2x_ui2d.cpp: a librw picture of that GS block? (its draw keeps it, Ps2xUi2DDraw::pictureOf with bit 31 set)
bool ps2xLibrwOffscreenPicture4439(uint32_t tbp0, uint32_t psm, uint32_t tw, uint32_t th, bool no3D, uint32_t &picW, uint32_t &picH);

// sho patch 0144: what the game drew in immediate mode (RwIm3DTransform 0x247FA8, then RwIm3DRenderIndexedPrimitive
// 0x2480A8 / RwIm3DRenderPrimitive 0x248250) with the main camera in its last frame: effects (fire trails, sprites...)
// and shadows, as triangles in the world, with the render states the game set for them (RwRenderStateSet)
// sho patch 0172: and RenderWare's PS2 sprites (RwIm3DRenderPrimitive type 7: two vertices a sprite, the GS drawing
// the screen rectangle between them; CFogConfig's fog, 0x15FDF8...), turned into quads facing the camera
struct Ps2xLibrwPreviewIm3D
{
    uint32_t caller = 0;      // where RwIm3DTransform was called from (the game's code)
    std::string texture;      // the raster's texture name (lower case), "" for none / not known
    int srcBlend = 5, dstBlend = 6; // RenderWare's blend functions (1 ZERO, 2 ONE, 3 SRCCOLOR, 4 INVSRCCOLOR,
                                    // 5 SRCALPHA, 6 INVSRCALPHA, 7 DESTALPHA, 8 INVDESTALPHA, 9 DESTCOLOR, 10 INVDESTCOLOR)
    bool vertexAlpha = true;  // blending on
    bool zWrite = true, zTest = true;
    bool alphaPass4419 = false; // port 4419: drawn inside the game's alpha pass (DrawAllEffects_1DC6E8)
    uint64_t drawSeq4423 = 0;   // port 4423: its place among the game's model and Im3D draws (one count for both)
    bool shadow = false;      // darkens what's under it (a multiply / subtract blend, or black see-through)
    // port 4412: the fog states RenderWare had for it (RwRenderStateSet 14 / 15): 0 off, 1 on, 2 never set
    uint8_t fogOn = 2;
    bool fogColourSet = false;
    uint32_t fogColour = 0u;
    std::vector<float> pos;   // x, y, z per vertex (a triangle list), in the world
    std::vector<float> uv;
    std::vector<uint8_t> rgba;
    // sho patch 0149: the GS's ALPHA register as the game set it for this draw (0x2312A8 with a0 = 2): 0x44 the usual
    // (Cs - Cd) * As + Cd; 0x42 (0 - Cs) * As + Cd, which takes colour away (the ground shadows' soft quads)
    uint32_t gsAlpha = 0x44u;
    // sho patch 0190: the register's FIX (bits 32-39; 0x80 = 1.0), the factor when C = 2. gsAlpha is now what the GS
    // really had for the draw: RenderWare's own copy of ALPHA_1 (gp - 0x7B70 = 0x6B3500), kept by its blend states as
    // well as the game's 0x2312A8, and when RenderWare couldn't do the blend asked for (-1 there), the one before
    uint32_t gsFix = 0x80u;
    uint32_t raster = 0;      // the guest RwRaster drawn with (0 none)
    int rasterW = 0, rasterH = 0; // sho patch 0219: its size (RwRaster +0xC / +0x10; 0 not known)
    // sho patch 0149: the raster is a camera's (it drew into it: a character's shadow buffer, 128 x 128, made in
    // CGroundShadow's setup 0x165F..): what that camera drew there, for the preview to draw the same picture itself
    // (it only lives in the PS2's graphics memory). The models by their RpAtomic (as in Ps2xLibrwPreviewModel), the
    // camera's frame (right, up, at, pos), its view window, and whether it's parallel (RenderWare's projection 2)
    bool fromCamera = false;
    uint32_t camera = 0;
    std::vector<uint32_t> cameraAtomics;
    float cameraLtm[16] = {};
    float cameraWindow[2] = {1.0f, 1.0f};
    bool cameraParallel = true;
    bool sprites = false; // sho patch 0172: made from type-7 sprites
    // sho patch 0177: cDistortion::Render's disc (0x1EEDF0: the heat haze / shock ripple): drawn with a copy of the
    // frame as its texture; uv here is where on the screen each vertex reads from (0..1, x right, y down), already
    // pulled towards the disc's middle by the game (that pull is the distortion)
    bool heatHaze = false;
};
bool ps2xLibrwPreviewIm3D(std::vector<Ps2xLibrwPreviewIm3D> &out);

// sho patch 0170: the fog the game draws its main camera's scene with (RwRenderStateSet FOGENABLE / FOGCOLOR, as set
// while it draws its models; RwRGBA, r in the low byte; colourSet: it was set through RenderWare): false until it's
// been seen. The game's rooms are drawn at
// their textures' brightness and darkened by this fog towards its colour (black) by distance (the camera's fog plane
// to its far plane): that is the room lighting.
bool ps2xLibrwPreviewFog(bool &on, uint32_t &colour, bool &colourSet);
// sho patch 0237: the alpha test reference (RwRenderStateSet 0x1E ALPHATESTREF) the game had set when it last drew
// this level (RpWorld, guest address) with its main camera: 0x80 in torch rooms and outdoor modes (0x178FF0, 0x1792E8),
// never set in plain rooms (0x1794D0: RenderWare's default stands). False: not drawn in the last second, or never set
bool ps2xLibrwPreviewLevelAlphaRef(uint32_t world, uint32_t &ref);
// sho patch 0258: the fog (FOGENABLE: 2 never set, 1 on, 0 off; FOGCOLOR) the game drew that level with, in the last second
bool ps2xLibrwPreviewLevelFog(uint32_t world, uint8_t &on, uint32_t &colour, bool &colourSet);
// sho patch 0205: the unusual GS blend (not 0x44) the game drew a model textured `name` with in the last 2 s
bool ps2xLibrwPreviewTextureBlend(const std::string &name, uint32_t &alpha, uint32_t &fix);
// sho patch 0224: the whole of that table, for F9's capture text (every texture seen drawn with an unusual blend, the
// blend, and how long ago it was last seen so: the ones past 2 s no longer apply)
struct Ps2xLibrwPreviewTextureBlendEntry
{
    std::string name;
    uint32_t alpha = 0x44u, fix = 0x80u;
    int64_t ageMs = 0;
};
void ps2xLibrwPreviewTextureBlends(std::vector<Ps2xLibrwPreviewTextureBlendEntry> &out);
