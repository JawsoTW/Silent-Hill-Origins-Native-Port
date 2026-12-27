// sho-decomp-clean port 2101: librw draws the levels and the models (step 2 of SDL3_LIBRW_PLAN.md).
//
// The librw preview (RENDERER = GPU + LIBRW, LIBRW, LIBRW ALONE) is drawn by raylib. With PS2X_LIBRW_DRAW=1 the
// levels and the models in it (solid, then the see-through ones farthest first) are drawn by librw itself, through
// its OpenGL 3 backend (port 2100) and librw's own shaders, into the same picture and depth. Everything else of the
// preview (the 2D, the torch and its light picture, shadows, effects, fog, post effects) stays raylib's for now.
// librw's own shaders don't do the game's lights, torch or fog yet: the rooms come out at their texture and vertex
// colours (ports 2102-2104 bring those over). Off (the default) nothing changes.
//
// Port 2103: librw draws them with the raylib preview's own fragment shader (the same text, so a fix there is a fix
// in both): the game's lights, the torch (its texture, its shadow map, the second torch behind a mirror, ENHANCED /
// BRIGHT), the fog, the torch rooms' light picture. The values the preview sets for the frame are copied from its
// shader program; what changes per mesh (prelit, the model's lights, the torch holder, light picture, fog, material
// colour, moving UVs, the glass spot) is worked out here by the preview's rules. The torch's shadow map and the light
// picture are still drawn by raylib (port 2104 moves them). PS2X_LIBRW_DRAW_PLAIN=1: 2101's drawing (unlit).
//
// Its own file: librw's headers (its OpenGL loader) and raylib's can't be in one source file.
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <string>
#include <vector>

struct Ps2xLibrwPreviewModel;

struct Ps2xLibrwDrawScene
{
    float proj[16] = {};             // camera space -> clip space, column by column (the view is in it: view = identity)
    // port 11700: AMBIENT OCCLUSION: the picture this scene draws into (its OpenGL target, colour and depth textures,
    // size); 0: none (no occlusion)
    unsigned aoFbo11700 = 0, aoColor11700 = 0, aoDepth11700 = 0;
    int aoW11700 = 0, aoH11700 = 0;
    // port 11710: the scene effects' camera: camera space (x along the camera's right, y its up, z ahead) -> clip
    // space, column by column (proj above has the view in it), and the world's up in that camera space
    float camProj11710[16] = {};
    float up11710[3] = {};
    // port 11790: the fog volume: world -> camera space (3 rows: x y z t), the torch in camera space (on, place,
    // direction, its cone's cos, colour), the fog's colour (0..1), 1 = an outdoor area, seconds since the start
    float view11790[12] = {};
    int torch11790 = 0;
    float torchPos11790[3] = {}, torchDir11790[3] = {0.0f, 0.0f, 1.0f}, torchCos11790 = 0.866f, torchColor11790[3] = {1.0f, 1.0f, 1.0f};
    float fogColour11790[3] = {};
    int outdoor11790 = 0;
    float time11790 = 0.0f;
    int weather11791 = 0; // port 11791: this room's weather (0 none, 1 FALLING ASH, 2 BLOOD RAIN)
    int cutscene11793 = 0; // port 11793: 1 = an in-game cutscene's camera runs
    float camPos[3] = {};            // for the see-through ones' order
    std::vector<uint32_t> worlds;    // the levels to draw (the game's RpWorlds the main camera drew)
    const std::vector<Ps2xLibrwPreviewModel> *models = nullptr; // the frame's models
    bool textures = true, items = true, characters = true, effects = true; // the preview's layers
    bool twoSided = false;           // models drawn from both sides (PS2X_LIBRW_TWO_SIDED)
    bool cullFlip = false;           // which side is the back (the picture's mirroring, F4)

    // port 2103: the game's lights, torch and fog
    unsigned hostProgram = 0;              // the raylib preview's shader program: its uniforms are copied
    const char *fragmentShader = nullptr;  // its fragment shader's text (kLibrwPreviewFs)
    unsigned torchTex = 0, shadowTex = 0, lightPicTex = 0; // its texture1 (TorchLight), texture2, texture3 (OpenGL ids)
    std::vector<uint32_t> torchHolders;    // the RpAtomics holding a lit torch (not lit by it themselves)
    bool lightPicDrawn = false;            // a torch room: the light picture was drawn this frame
    int torchMode = 0;                     // 0 none, 1 PS2, 2 PSP
    int pspLights4427 = 0;                 // port 4427: light the models the PSP's way (the PSP light values on)
    float sceneFog[4] = {};                // the room's fog (on, far, fog plane) and its colour (RwRGBA)
    uint32_t sceneFogColour = 0;
    uint8_t levelSeeFogOn = 2;             // the fog the game's alpha pass had (the level's see-through meshes)
    bool levelSeeFogColourSet = false;
    uint32_t levelSeeFogColour = 0;
    // port 4419: which part of the scene: 0 all; 1 all but the models the game drew in its alpha pass (0x1DC6E8,
    // Ps2xLibrwPreviewModel::alphaPass4418); 2 only those (no levels), after the game's effects drawn before that pass
    int seePart4419 = 0;
    // port 4423: part 2 only: the alpha-pass models whose draw count (drawSeq4423) is in [seqLo4423, seqHi4423)
    uint64_t seqLo4423 = 0, seqHi4423 = ~0ull;
};

struct Ps2xLibrwDrawStats
{
    int meshes = 0, triangles = 0, seeThrough = 0, models = 0, textures = 0;
    bool lit = false;                // port 2103: drawn with the game's lights, torch and fog
    double ms = 0.0;                 // the CPU time of the call
};

// PS2X_LIBRW_DRAW=1 and librw's OpenGL 3 backend started on the window
bool ps2xLibrwDrawOn();
// draws the scene into the bound framebuffer (the caller's: its viewport, its depth), after the caller flushed its own
// drawing; OpenGL's state is put back as it was
bool ps2xLibrwDrawScene(const Ps2xLibrwDrawScene &scene, Ps2xLibrwDrawStats &stats);

// port 2104: one of the preview's other draws (the torch's shadow map, the torch rooms' light picture) drawn by librw
// instead of raylib's DrawMesh: the same shader (its program's fragment shader text made again on librw, every value
// the preview sets on it followed: ps2xLibrwHostUniform), into whatever raylib has bound (its render texture, its
// viewport, its matrices), with raylib's blend / depth / cull state as librw states. Returns false when librw can't
// (off, the shader didn't build, a blend librw hasn't got): the caller then draws it with raylib as before.
struct Ps2xLibrwHostDraw
{
    unsigned program = 0;            // the raylib shader's program
    const char *fragmentShader = nullptr;
    const float *pos = nullptr, *nrm = nullptr, *uv = nullptr; // per vertex (triangle list); nrm may be null
    const unsigned char *rgba = nullptr;
    int count = 0;
    const char *texture = nullptr;   // texture0: the bridge's texture of that name; null / "" = white
    float proj[16] = {}, view[16] = {}, world[16] = {}; // column by column (raylib's matrices as rlgl has them)
    unsigned tex[3] = {};            // texture1-3 (OpenGL ids)
    // port 2105: the game's effects and 2D
    bool flat = false;               // the shader reads fragTexCoord / fragColor (raylib's default way), not the preview's
    unsigned tex0Gl = 0;             // texture0 as an OpenGL texture of raylib's (the GS's pictures), not by name
    // port 2106: the screen passes (bloom, grain, palettes, ...): flat with the shader's own raylib-style vertex shader
    // (vertexPosition / vertexTexCoord / vertexColor, mvp; null = raylib's default one) and its extra textures as
    // raylib's SetShaderValueTexture gave them (the program's sampler location, the OpenGL texture)
    const char *vertexShader = nullptr;
    int samplerLoc[4] = {-1, -1, -1, -1};
    unsigned samplerTex[4] = {};
    int samplers = 0;
    // port 6000: the arrays are a still mesh's (a level's, a model that isn't posed), the same from frame to frame: kept
    // on the GPU (checked once a frame); false (posed, effects, 2D): uploaded each draw as before
    bool still6000 = false;
    // port 8113: a GPU-posed character's piece (8111's): its bind-pose positions / normals (kept on the GPU like a still
    // mesh's), each vertex's 4 bones + weights (8 floats) and the bones (3 rows each). Used instead of pos / nrm when the
    // program can pose (OpenGL / Vulkan / DirectX 12, see 8111 / 8112); else pos / nrm (the CPU's pose) as before
    const float *bindPos8113 = nullptr, *bindNrm8113 = nullptr;
    const std::vector<float> *skin8113 = nullptr, *bones8113 = nullptr;
};
bool ps2xLibrwHostDrawMesh(const Ps2xLibrwHostDraw &d);
void ps2xLibrwFrame6000(); // port 6000: once a window frame, before librw's first draw of it
void ps2xLibrwDiag6001(bool saved); // port 6001: this window frame is saved (F9, its librw picture, F11)

// port 5600: palette textures kept as palettes on the GPU (indices GL_R8UI on unit 14, palette RGBA on unit 15, looked
// up in the shader). kPs2xPalGlsl5600: the lookup; ps2xPalShader5600: a fragment shader's text with every
// texture(texture0, ...) through it (uPs2xPalInfo5600 x = 0 leaves texture0 as it is)
extern const char *const kPs2xPalGlsl5600;
std::string ps2xPalShader5600(const char *fs);
bool ps2xPal5600On(); // PS2X_5600_OFF not set and librw draws
struct Ps2xPal2D5600 // a 2D picture as indices and palette (OpenGL ids)
{
    unsigned idx = 0, pal = 0;
    int bits = 0, w = 0, h = 0; // 4 / 8
    size_t bytes = 0;
};
// the picture's exact colours as a palette (16 or fewer: 4-bit, 256 or fewer: 8-bit); false (nothing made) with more
bool ps2xPal5600Make2D(const uint8_t *rgba, int w, int h, Ps2xPal2D5600 &out);
// port 5609: the same in two steps: the colour pass (no OpenGL: any thread) and the upload (the window's thread)
struct Ps2xPalCpu5609
{
    int w = 0, h = 0, bits = 0;
    std::vector<uint8_t> index, palette;
};
bool ps2xPal5600Analyse2D(const uint8_t *rgba, int w, int h, Ps2xPalCpu5609 &cpu);
bool ps2xPal5600Upload2D(Ps2xPalCpu5609 &cpu, Ps2xPal2D5600 &out);
void ps2xPal5600Free2D(Ps2xPal2D5600 &p);
void ps2xPal5600Bind2D(const Ps2xPal2D5600 &p); // on units 14 / 15
void ps2xPal5600Report(char *out, int size);     // the log's line
// what raylib's SetShaderValue / SetShaderValueV (type = raylib's ShaderUniformDataType) / SetShaderValueMatrix
// (type 100) set on a program, for librw's copy of it; nothing when librw has no copy of that program
void ps2xLibrwHostUniform(unsigned program, int loc, const void *value, int type, int count);
// port 2126: texture1-3 as found on their units before host draws (F9's light_picture_units line)
void ps2xLibrwHostUnitReport(char *out, int size);
// port 2128: the torch's values librw's program held at the last light picture draw
void ps2xLibrwLightPicUniformReport(char *out, int size);

// port 5613: the count of room loading screens (port 5908's ps2xRoomLoadCount5908 in ps2x_mem_5900.h, once 5908 is in;
// 0 for good without it, so nothing below changes). The 5600s patches sort before the 5900s, so the header may not have
// it yet: this template fallback loses to 5908's own (plain) function whenever that one is declared
#if __has_include("ps2x_mem_5900.h")
#include "ps2x_mem_5900.h"
#endif
namespace ps2x5613fallback
{
template <class = void> inline uint64_t ps2xRoomLoadCount5908() { return 0u; }
} // namespace ps2x5613fallback
inline uint64_t ps2xRoomLoads5613()
{
    using namespace ps2x5613fallback;
    static const bool off = [] { const char *e = std::getenv("PS2X_5613_OFF"); return e && *e == '1'; }();
    return off ? 0u : ps2xRoomLoadCount5908();
}
