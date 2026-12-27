// sho-decomp-clean port 2101: librw draws the levels and the models (include/runtime/ps2x_librw_draw.h).
//
// The converted levels and models (the bridge's plain triangle lists, ps2x_librw_preview.h) go through librw's
// immediate 3D (rw::im3d, its OpenGL 3 backend's own shaders), in chunks under its 10,000-vertex buffer; their
// textures become librw rasters (C8888; an environment map's mask, whose alpha isn't see-through, with its alpha set to 255). The order
// is the raylib preview's: the levels' solid meshes (cut where the game cuts them: AREF 63/128, or the level pass's
// own), the models' solid meshes (culled as the game had them), then every see-through mesh farthest first, blended,
// not writing depth.
//
// Port 2103: lit as the raylib preview lights them, with its own fragment shader (Ps2xLibrwDrawScene::fragmentShader)
// on librw's immediate 3D (rw::gl3::im3dOverrideShader, cmake/LibrwGl3.cmake) and a vertex shader on librw's header
// (its attributes, u_world / u_view / u_proj). The frame's values come from the preview's program (every active
// uniform of the same name, read once a frame); each mesh's own are set here by the preview's rules (ps2_runtime.cpp,
// the level, model and see-through loops of librwPreviewRender): prelit (0143 / 0205 / 0210), env mask, the model's
// lights (0215), the torch holder (0170), the light picture by render groups (0216 / 0231 / 0235), fog (0234),
// material colour (0214), moving UVs and MatFX dual passes (0172), the glass's torch spot (0239), the cut (0229 /
// 0237). Not yet: the level meshes with an unusual GS blend (0205, drawn solid) and F9's GS-blend queries (0284).
//
// Port 2104: the preview's other passes with these shaders -- the torch's shadow map (its depth shader) and the torch
// rooms' light picture -- draw through here one mesh at a time (ps2xLibrwHostDrawMesh), into raylib's render texture,
// with every value ps2_runtime.cpp sets on those shaders followed (ps2xLibrwHostUniform, its SetShaderValue hook) and
// raylib's blend / depth / cull state as librw's. The ground shadows subtracted in the light picture (raylib's default
// shader, reverse subtract) stay raylib's (port 2105: the im3d effects).
#include "runtime/ps2x_librw_draw.h"
#include "ps2x_debug_tools.h" // port 6405: repeated diagnostic lines only with debug\sho_debug.dll
#include "runtime/ps2x_librw_kept_6000.h" // port 6000
#include "runtime/ps2x_librw_preview.h"
#include "runtime/ps2x_ui2d.h" // (port 2108: ps2xGsBlendGl)
#include "native/ps2x_glstate_9602.h" // port 9602
#include "native/ps2x_seam_12310.h" // port 12310 (log only)
#include "native/ps2x_render.h" // port 9999b (the shared renderer base's VRAM count and budget)

#include <algorithm>
#include <chrono>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque> // (port 8138)
#include <filesystem>   // (port 4438)
#include <iostream>
#include <set> // (port 9607)
#include <map>
#include <memory>
#include <string>
#include <system_error> // (port 4438)
#include <unordered_map>
#include <vector>

bool ps2xLibrwGl3Started(); // (ps2x_librw_bridge.cpp, port 2101)
// port 6601: OpenGL function addresses (4442) and 5301's hidden helper window through ps2x::glw (SDL3, or raylib's GLFW
// with PS2X_SDL3_WINDOW off), no longer GLFW's own functions
#include "platform/ps2x_gl_window.h"
namespace ps2x::glgpu { bool running(); const char *driverName(); } // port 8111/8112: gfx/ps2x_glgpu.h's
// port 10513: DIRECTX 9 as the shared base's own backend counts as DIRECTX 9 everywhere here (port 9952's atlas and
// run numbers on, texture arrays / GPU posing / the OpenGL-only passes off), as DIRECTX 9 on SDL_GPU did
static bool gpuRunning10513() { return ps2x::glgpu::running() || pxrD3d9On10513(); }
static const char *gpuDriver10513() { return pxrD3d9On10513() ? "direct3d9" : ps2x::glgpu::driverName(); }
#include "native/ps2x_clock.h"          // port 8153
#include "native/ps2x_stall_8153.h"    // port 8153
#include "native/ps2x_alphasplit_10102.h" // port 10102 (log only)
#include "native/ps2x_shader_bake_10111.h" // port 10111
#include "native/ps2x_rec_12600.h" // port 12612: the draw check's lines
#include "native/ps2x_ao_11700.h" // port 11700: AMBIENT OCCLUSION (plain C)
#include "native/ps2x_scenefx_11710.h" // port 11710: the scene effects base (plain C)
#include "native/ps2x_aniso_11740.h" // port 11740: TEXTURE FILTERING (plain C)
char *ps2xLitBake10111(const char *fs, int *count); // port 10111 (ps2_runtime.cpp)
std::string ps2xUserDir(); // port 10113 (ps2_runtime.cpp)
// port 10113 (log only, off unless PS2X_10113_ON=1): each drawn level's meshes written once to logs/mirror10113_<key>.bin
// (texture name, flags, corners) so a mirror room's layout can be read off in the cloud (10108 found no glass mesh)
static void dump10113(uint64_t key, const std::vector<Ps2xLibrwPreviewMesh> &meshes, bool (*glass)(const Ps2xLibrwPreviewMesh &))
{
    static const bool on = [] { const char *e = std::getenv("PS2X_10113_ON"); return e && *e == '1'; }();
    if (!on)
        return;
    char name[64];
    std::snprintf(name, sizeof name, "logs/mirror10113_%016llx.bin", static_cast<unsigned long long>(key));
    const std::string path = ps2xUserDir() + name;
    FILE *f = std::fopen(path.c_str(), "wb");
    if (!f)
        return;
    const uint32_t n = static_cast<uint32_t>(meshes.size());
    std::fwrite("M113", 1, 4, f);
    std::fwrite(&n, 4, 1, f);
    for (const Ps2xLibrwPreviewMesh &m : meshes)
    {
        const uint32_t nl = static_cast<uint32_t>(m.texture.size());
        const uint32_t flags = (m.seeThrough ? 1u : 0u) | (glass(m) ? 2u : 0u) | (m.alphaIsEnvMask ? 4u : 0u);
        const uint32_t verts = static_cast<uint32_t>(m.pos.size() / 3u);
        std::fwrite(&nl, 4, 1, f);
        std::fwrite(m.texture.data(), 1, nl, f);
        std::fwrite(&flags, 4, 1, f);
        std::fwrite(&verts, 4, 1, f);
        if (verts)
            std::fwrite(m.pos.data(), sizeof(float), verts * 3u, f);
    }
    std::fclose(f);
    std::fprintf(stderr, "[librw draw] port 10113: level %016llx's %u meshes written to %s\n", static_cast<unsigned long long>(key), n, path.c_str());
}
#include "native/ps2x_stream_10105.h" // port 10105
#include "native/ps2x_joinkeep_10106.h" // port 10106
#include "native/ps2x_mirror_10108.h" // port 10108
#include "native/ps2x_seam_10801.h" // port 10801
#include "native/ps2x_weld_10808.h" // port 10808
#include "native/ps2x_drawsplit_12905.h" // port 12905 (log only)
// port 8153: the window's drawing marked for ps2x_stall_8153 (a stretch stuck past 100 ms pauses the game's time)
struct Draw8153
{
    Draw8153() { ps2x_stall8153_draw_begin(ps2x::clock::rawHostNs()); }
    ~Draw8153() { ps2x_stall8153_draw_end(ps2x::clock::rawHostNs()); }
    Draw8153(const Draw8153 &) = delete;
    Draw8153 &operator=(const Draw8153 &) = delete;
};
#include <atomic>  // (port 5301)
#include <functional> // (port 10110)
#include <thread>  // (port 5301)
#include "ps2x_hd_font.h"      // port 2800: ps2xHdFontRwTexture
#include "runtime/ps2x_ui2d.h"
#include "ps2x_arena_8700.h" // port 8702: the frame arena

// port 5600: the palette lookup every textured shader gets (texture(texture0, ...) -> ps2xTex5600(texture0, ...)).
// uPs2xPalInfo5600: x 0 = a plain texture (texture0 as it is), 4 / 8 = indices on unit 14 (uPs2xIdx5600, GL_R8UI;
// 4-bit: two a byte, low nibble the even x) and the palette on unit 15 (uPs2xPal5600); y, z the size in texels; w
// flags: 1 smoothed (the 4 nearest texels' palette colours blended, as the GS's bilinear), 2 / 4 clamped u / v (else
// repeating), 8 opaque (alpha 1: port 5601's shared environment-map masks)
const char *const kPs2xPalGlsl5600 = R"GLSL(
uniform usampler2D uPs2xIdx5600;
uniform sampler2D uPs2xPal5600;
uniform ivec4 uPs2xPalInfo5600;
int ps2xWrap5600(int a, int n) // (a mod n, a may be negative: GLSL's % isn't defined for that)
{
    return a - n * int(floor(float(a) / float(n)));
}
vec4 ps2xPalAt5600(ivec2 p)
{
    ivec2 sz = max(uPs2xPalInfo5600.yz, ivec2(1));
    int fl = uPs2xPalInfo5600.w;
    p.x = (fl & 2) != 0 ? clamp(p.x, 0, sz.x - 1) : ps2xWrap5600(p.x, sz.x);
    p.y = (fl & 4) != 0 ? clamp(p.y, 0, sz.y - 1) : ps2xWrap5600(p.y, sz.y);
    uint i;
    if (uPs2xPalInfo5600.x == 4)
    {
        uint b = texelFetch(uPs2xIdx5600, ivec2(p.x >> 1, p.y), 0).r;
        i = (p.x & 1) != 0 ? (b >> 4u) & 15u : b & 15u;
    }
    else
        i = texelFetch(uPs2xIdx5600, p, 0).r;
    return texelFetch(uPs2xPal5600, ivec2(int(i), 0), 0);
}
vec4 ps2xTex5600(sampler2D s, vec2 uv)
{
    vec4 c;
    if (uPs2xPalInfo5600.x == 0)
        c = texture(s, uv);
    else
    {
        vec2 sz = vec2(max(uPs2xPalInfo5600.yz, ivec2(1)));
        if ((uPs2xPalInfo5600.w & 1) != 0)
        {
            vec2 p = uv * sz - 0.5;
            vec2 b = floor(p);
            vec2 f = floor((p - b) * 256.0 + 0.5) / 256.0; // (the weights in 1/256 steps, as the GPU's own smoothing has them)
            ivec2 i = ivec2(b);
            c = mix(mix(ps2xPalAt5600(i), ps2xPalAt5600(i + ivec2(1, 0)), f.x),
                    mix(ps2xPalAt5600(i + ivec2(0, 1)), ps2xPalAt5600(i + ivec2(1, 1)), f.x), f.y);
        }
        else
            c = ps2xPalAt5600(ivec2(floor(uv * sz)));
    }
    if ((uPs2xPalInfo5600.w & 8) != 0)
        c.a = 1.0;
    return c;
}
)GLSL";

std::string ps2xPalShader5600(const char *fs)
{
    std::string s = fs ? fs : "";
    if (s.find("ps2xTex5600") != std::string::npos || s.find("texture0") == std::string::npos)
        return s;
    // every texture(texture0, ...) (spaces allowed) through the lookup
    std::string out;
    out.reserve(s.size() + 2048u);
    size_t at = 0, n = 0;
    while (true)
    {
        size_t k = s.find("texture", at);
        if (k == std::string::npos)
            break;
        const bool wordStart = k == 0 || !(std::isalnum(static_cast<unsigned char>(s[k - 1])) || s[k - 1] == '_');
        size_t j = k + 7;
        while (j < s.size() && (s[j] == ' ' || s[j] == '\t'))
            ++j;
        bool hit = wordStart && j < s.size() && s[j] == '(';
        size_t q = j + 1;
        if (hit)
        {
            while (q < s.size() && (s[q] == ' ' || s[q] == '\t'))
                ++q;
            hit = s.compare(q, 8, "texture0") == 0 && q + 8 < s.size() &&
                  !(std::isalnum(static_cast<unsigned char>(s[q + 8])) || s[q + 8] == '_');
        }
        if (!hit)
        {
            out.append(s, at, k + 7 - at);
            at = k + 7;
            continue;
        }
        out.append(s, at, k - at);
        out += "ps2xTex5600";
        at = k + 7;
        ++n;
    }
    out.append(s, at, std::string::npos);
    if (n == 0)
        return s;
    // the lookup after the #version line (and any #extension lines), else first
    size_t ins = 0;
    while (ins < out.size() && out.compare(ins, 1, "#") == 0 &&
           (out.compare(ins, 8, "#version") == 0 || out.compare(ins, 10, "#extension") == 0))
    {
        const size_t e = out.find('\n', ins);
        ins = e == std::string::npos ? out.size() : e + 1;
    }
    out.insert(ins, kPs2xPalGlsl5600);
    return out;
}

#if defined(PS2X_HAS_LIBRW) && defined(PS2X_LIBRW_GL3)
#include <rw.h>

namespace rw { namespace gl3 {
void ps2xForgetGlState(void);         // (port 2101, cmake/LibrwGl3.cmake)
extern Shader *im3dOverrideShader;    // (port 2103)
struct Ps2xBlend { int eq, eqA, srcA, dstA; };
extern Ps2xBlend ps2xBlend;           // (port 2105)
} }

// port 7205: declared here, outside the file's unnamed namespace below (7203 had it inside: a local function never
// defined, so the link failed); the real one is ps2_runtime.cpp's
bool ps2xPs2FixesOn(); // ps2_runtime.cpp (PS2 BUG FIXES)

namespace
{
using namespace rw;

bool envOn()
{
    static const bool on = []
    {
        // port 2117: librw draws its picture by default (11-22 11:03 AM: "let's work on the next thing", item
        // A1: no test_librw_draw.bat needed). PS2X_LIBRW_DRAW=0: raylib draws it, as before
        return true; // port 2120: raylib's drawing of the librw picture is gone, so PS2X_LIBRW_DRAW=0 is no more
    }();
    return on;
}

// ---- textures: one librw raster per name, made again when the bridge's texture of that name is a new one
struct RasterEntry
{
    std::shared_ptr<const Ps2xLibrwPreviewTexture> src; // (kept: the pointer says whether it changed)
    Raster *raster = nullptr;
    Raster *base5601 = nullptr; // port 5601: an opaque twin's raster it shares the GPU texture of
    std::chrono::steady_clock::time_point used5603{}; // port 5603: last asked for
    std::string name9601; // port 9601: its texture's name (without "#opaque"), for a mesh's handle to check
};
std::unordered_map<std::string, RasterEntry> g_rasters; // name, or name + "#opaque"
uint64_t g_serial = ~0ull;
// port 9601 (12-16: the native graphics list, step 1): A DRAW FINDS ITS TEXTURE BY HANDLE, NOT BY NAME. Every
// mesh drawn looked its texture up by name each frame (rasterFor: a string hash, for an opaque twin a new string, a
// clock read), and each level mesh took the bridge's lock for its GS blend (2108). Now each mesh keeps a handle to its
// texture's record (Ps2xLibrwPreviewMesh::entry9601), checked by name and by g_gen9601 (moved on when a record is
// freed, 5603 / 5613), and used while the bridge's serial hasn't moved (a new load: looked up again as before). The
// records, their pictures and every rule on them (5600 palettes, 5601 twins, 5603 / 5609 / 5612 / 5613 freeing) are
// unchanged. PS2X_9601_OFF=1: by name as before
uint64_t g_gen9601 = 1u;
uint64_t g_fast9601 = 0u, g_slow9601 = 0u; // (the log's)
std::chrono::steady_clock::time_point g_now9601{}; // (the scene's start: a handle's draw marks its record used then)
bool on9601()
{
    static const bool on = []
    {
        const char *e = std::getenv("PS2X_9601_OFF");
        const bool v = !(e && *e == '1');
        std::fprintf(stderr, "[librw draw] port 9601: %s\n",
                     v ? "meshes find their textures by handle (PS2X_9601_OFF=1: by name)" : "off: textures by name as before");
        return v;
    }();
    return on;
}

// port 5600: PALETTE TEXTURES KEPT AS PALETTES (12-02 8:50-8:57 AM CT: "Are you reading these as pal4 and pal8
// textures and not RGBA32?" ... "I would like it to be read in pal4 and pal8": OpenGL integer textures, the palette
// looked up in the shader, the palettes as their own textures). The game's 4-bit and 8-bit textures (the bridge keeps
// their indices and palette as librw's image had them, ps2x_librw_preview.h) go to the GPU as they are: the indices
// as a GL_R8UI texture (4-bit: two texels a byte, the low nibble the even x, as the PS2 holds them: 0.5 byte a texel;
// 8-bit: 1 byte a texel), the palette as a 16 x 1 or 256 x 1 RGBA texture of its own; before, every one was 4 bytes a
// texel. The librw raster for such a texture is a stand-in with no picture of its own (Raster::DONTALLOCATE, a shared
// 1 x 1 texture bound in its place); the draw binds the indices on unit 14 and the palette on unit 15, and the
// shader (kPal5600Glsl, put into every program progReady makes: texture(texture0, ...) -> ps2xTex5600) reads the
// index, then its palette colour, smoothing between the 4 nearest texels' colours itself as the GS does (the GPU
// can't smooth indices), and repeating / clamping by the texture's own addressing. A draw with a shader that hasn't
// the lookup (librw's own) gets an RGBA copy made then (counted in the log). PS2X_5600_OFF=1: RGBA32 as before
struct Pal5600Gpu
{
    GLuint idx = 0, pal = 0;
    int bits = 0, w = 0, h = 0;
    size_t bytes = 0;
    ~Pal5600Gpu()
    {
        if (idx)
            glDeleteTextures(1, &idx);
        if (pal)
            glDeleteTextures(1, &pal);
    }
};
struct Pal5600Side // what a stand-in raster stands for
{
    std::shared_ptr<Pal5600Gpu> gpu; // (null: an opaque twin of an RGBA raster, port 5601)
    std::shared_ptr<const Ps2xLibrwPreviewTexture> src;
    bool opaque = false;
    Raster *rgba = nullptr; // the RGBA copy for a shader without the lookup (made when first needed)
    Raster *base = nullptr; // port 5601: an opaque twin's raster (whose GPU texture it binds)
};
std::unordered_map<Raster *, Pal5600Side> g_pal5600;
size_t g_pal5600Bytes = 0, g_rgba5600Bytes = 0; // (the log's: what the textures hold on the GPU)
int g_pal5600Fallbacks = 0;
constexpr int kPalUnitIdx5600 = 14, kPalUnitPal5600 = 15;

bool pal5600On()
{
    // port 8136 (12-11 card: textures converted while loading, drawing them free): every palette texture is
    // expanded to plain RGBA when it's made (as the game loads it; a copy of 16 or 256 colours, microseconds), so no
    // pixel pays 5600's lookup (up to 8 a pixel); pixel-exact, about 3 MB more VRAM in the burning house (3.7 MB all
    // RGBA). 5600 is now off by default: PS2X_5600_ON=1 brings the palette lookup back (PS2X_8136_OFF=1 too, as
    // before). PS2X_5600_OFF=1 still turns it off
    static const bool on = [] {
        const char *e = std::getenv("PS2X_5600_OFF");
        if (e && *e == '1')
            return false;
        const char *e8136 = std::getenv("PS2X_8136_OFF"), *on5600 = std::getenv("PS2X_5600_ON");
        const bool off8136 = (e8136 && e8136[0] && e8136[0] != '0') || (on5600 && *on5600 == '1');
        std::fprintf(stderr, "[librw draw] port 8136: palette textures drawn from plain RGBA copies made as they load %s\n",
                     off8136 ? "(off: PS2X_8136_OFF=1 / PS2X_5600_ON=1, the palette lookup as before)" : "(on)");
        return off8136;
    }();
    return on;
}
// port 5601: SHARED, NOT UPLOADED TWICE (12-02 9:02 AM CT: "Check duplicate texture allocations ... if multiple
// materials reference the same texture, ideally they should share one GPU allocation"). Every texture is one raster by
// name already (all the materials naming it share it); but an environment map's mask (alphaIsEnvMask) got a second
// full copy of its texture, "#opaque", only to have its alpha 255. Now that copy is a stand-in on the same GPU
// texture and the shader sets the alpha to 1 (ps2xTex5600's opaque bit). PS2X_5601_OFF=1: a copy as before
bool share5601On()
{
    static const bool on = [] { const char *e = std::getenv("PS2X_5601_OFF"); return !(e && *e == '1'); }();
    return on;
}

GLuint standIn5600() // the 1 x 1 texture a stand-in raster binds (never sampled by a shader with the lookup)
{
    static GLuint t = 0;
    if (!t)
    {
        const uint8_t white[4] = {255, 255, 255, 255};
        GLint was = 0;
        glGetIntegerv(GL_TEXTURE_BINDING_2D, &was);
        glGenTextures(1, &t);
        glBindTexture(GL_TEXTURE_2D, t);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, white);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glBindTexture(GL_TEXTURE_2D, static_cast<GLuint>(was));
    }
    return t;
}

Raster *standInRaster5600(int w, int h, GLuint texid)
{
    Raster *r = Raster::create(w, h, 32, static_cast<int32>(Raster::C8888) | static_cast<int32>(Raster::TEXTURE) |
                                             static_cast<int32>(Raster::DONTALLOCATE));
    if (!r)
        return nullptr;
    gl3::Gl3Raster *n = PLUGINOFFSET(gl3::Gl3Raster, r, gl3::nativeRasterOffset);
    n->texid = texid;
    n->hasAlpha = 1; // (as a C8888 raster has: librw's alpha test / blend follow it)
    n->numLevels = 1;
    n->autogenMipmap = 0;
    n->filterMode = 0; // (librw sets the filter and addressing at its first bind)
    n->addressU = 0;
    n->addressV = 0;
    return r;
}

void destroyRaster5600(Raster *r) // a raster of g_rasters', stand-in or not
{
    if (!r)
        return;
    auto s = g_pal5600.find(r);
    if (s != g_pal5600.end())
    {
        if (s->second.rgba)
        {
            g_rgba5600Bytes -= static_cast<size_t>(s->second.rgba->width) * s->second.rgba->height * 4u;
            s->second.rgba->destroy();
        }
        if (s->second.gpu && s->second.gpu.use_count() == 1)
            g_pal5600Bytes -= s->second.gpu->bytes;
        g_pal5600.erase(s);
        PLUGINOFFSET(gl3::Gl3Raster, r, gl3::nativeRasterOffset)->texid = 0; // (not ours to delete)
    }
    else
        g_rgba5600Bytes -= static_cast<size_t>(r->width) * r->height * 4u;
    r->destroy();
}

// the indices and palette on the GPU (indices rows bottom first, as makeRaster puts the RGBA picture)
std::shared_ptr<Pal5600Gpu> palUpload5600(const Ps2xLibrwPreviewTexture &t)
{
    const int w = t.width, h = t.height, bits = t.palBits5600;
    if ((bits != 4 && bits != 8) || w <= 0 || h <= 0 || t.index5600.size() < static_cast<size_t>(w) * h ||
        t.palette5600.size() < (static_cast<size_t>(1) << bits) * 4u)
        return nullptr;
    const int rowBytes = bits == 4 ? (w + 1) / 2 : w;
    std::vector<uint8_t> packed(static_cast<size_t>(rowBytes) * h, 0);
    for (int y = 0; y < h; ++y)
    {
        const uint8_t *s = t.index5600.data() + static_cast<size_t>(h - 1 - y) * w;
        uint8_t *d = packed.data() + static_cast<size_t>(y) * rowBytes;
        if (bits == 8)
            std::memcpy(d, s, static_cast<size_t>(w));
        else
            for (int x = 0; x < w; ++x)
                d[x >> 1] |= static_cast<uint8_t>((s[x] & 15u) << ((x & 1) * 4));
    }
    auto g = std::make_shared<Pal5600Gpu>();
    g->bits = bits;
    g->w = w;
    g->h = h;
    GLint was = 0, align = 4;
    glGetIntegerv(GL_TEXTURE_BINDING_2D, &was);
    glGetIntegerv(GL_UNPACK_ALIGNMENT, &align);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    auto make = [](GLuint &id, GLint internal, int tw, int th, GLenum fmt, const void *data)
    {
        glGenTextures(1, &id);
        glBindTexture(GL_TEXTURE_2D, id);
        glTexImage2D(GL_TEXTURE_2D, 0, internal, tw, th, 0, fmt, GL_UNSIGNED_BYTE, data);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST); // (an integer texture must be: read by texelFetch)
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    };
    make(g->idx, GL_R8UI, rowBytes, h, GL_RED_INTEGER, packed.data());
    make(g->pal, GL_RGBA8, 1 << bits, 1, GL_RGBA, t.palette5600.data());
    glPixelStorei(GL_UNPACK_ALIGNMENT, align);
    glBindTexture(GL_TEXTURE_2D, static_cast<GLuint>(was));
    g->bytes = packed.size() + (static_cast<size_t>(1) << bits) * 4u;
    g_pal5600Bytes += g->bytes;
    return g;
}

Raster *makeRaster(const Ps2xLibrwPreviewTexture &t, bool opaque)
{
    if (!ps2xPvHasPixels5605(t))
        return nullptr;
    std::vector<uint8_t> scratch5605; // port 5605: a palette texture's RGBA, made for this upload only
    const std::vector<uint8_t> &rgba5605 = ps2xPvRgba5605(t, scratch5605);
    // port 2102: always 4 bytes a pixel (C8888). 2101 made the environment-map masks C888, which librw's OpenGL 3
    // backend keeps as 3 bytes a pixel: 4 written per pixel ran past the end of its buffer (heap corruption, the
    // crash in the burning house with PS2X_LIBRW_DRAW=1). Opaque now = alpha set to 255 (the drawing is never blended
    // for solid meshes, so the raster's alpha only matters to the cut, which 255 always passes).
    Raster *r = Raster::create(t.width, t.height, 32, static_cast<int32>(Raster::C8888) | static_cast<int32>(Raster::TEXTURE));
    if (!r)
        return nullptr;
    uint8 *px = r->lock(0, Raster::LOCKWRITE | Raster::LOCKNOFETCH);
    if (!px)
    {
        r->destroy();
        return nullptr;
    }
    // librw's shaders sample (u, 1 - v): the picture goes in bottom row first, so v = 0 is its top as in raylib's
    const size_t row = static_cast<size_t>(t.width) * 4u;
    if (r->stride < static_cast<int32>(row)) // (port 2102: never write past a row)
    {
        r->unlock(0);
        r->destroy();
        return nullptr;
    }
    for (int y = 0; y < t.height; ++y)
    {
        uint8 *dst = px + static_cast<size_t>(y) * r->stride;
        const uint8_t *src = rgba5605.data() + static_cast<size_t>(t.height - 1 - y) * row;
        std::memcpy(dst, src, row);
        if (opaque)
            for (int x = 0; x < t.width; ++x)
                dst[x * 4 + 3] = 0xFF;
    }
    r->unlock(0);
    g_rgba5600Bytes += static_cast<size_t>(t.width) * t.height * 4u;
    return r;
}

// port 5600: the raster to draw with: a stand-in when the program in use has the palette lookup, else its RGBA copy
// (made now if it hasn't one)
bool progHasPal5600(GLuint prog);
Raster *drawable5600(Raster *r, bool lookup)
{
    auto s = r ? g_pal5600.find(r) : g_pal5600.end();
    if (s == g_pal5600.end() || lookup)
        return r;
    Pal5600Side &p = s->second;
    if (!p.rgba && p.src)
    {
        p.rgba = makeRaster(*p.src, p.opaque);
        ++g_pal5600Fallbacks;
    }
    return p.rgba;
}

// port 5600: the program in use (current) told what the raster is: the indices and palette bound, or plain texture0
struct PalLocs5600
{
    GLint info = -1;
};
std::unordered_map<GLuint, PalLocs5600> g_palLocs5600;
PalLocs5600 &palLocs5600(GLuint prog)
{
    auto it = g_palLocs5600.find(prog);
    if (it == g_palLocs5600.end())
    {
        PalLocs5600 l;
        l.info = glGetUniformLocation(prog, "uPs2xPalInfo5600");
        it = g_palLocs5600.emplace(prog, l).first;
    }
    return it->second;
}
bool progHasPal5600(GLuint prog) { return prog != 0u && palLocs5600(prog).info >= 0; }
bool overrideHasPal5600()
{
    return gl3::im3dOverrideShader && progHasPal5600(static_cast<GLuint>(gl3::im3dOverrideShader->program));
}
// flags: 1 smoothed, 2 clamped u, 4 clamped v, 8 opaque (alpha 1)
int palFlags5600FromState()
{
    const uint32 f = GetRenderState(TEXTUREFILTER), u = GetRenderState(TEXTUREADDRESSU), v = GetRenderState(TEXTUREADDRESSV);
    return (f != Texture::NEAREST && f != Texture::MIPNEAREST ? 1 : 0) | (u == Texture::CLAMP || u == Texture::BORDER ? 2 : 0) |
           (v == Texture::CLAMP || v == Texture::BORDER ? 4 : 0);
}
void palApply5600(Raster *r)
{
    GLint prog = 0;
    glGetIntegerv(GL_CURRENT_PROGRAM, &prog);
    const PalLocs5600 &l = palLocs5600(static_cast<GLuint>(prog));
    if (l.info < 0)
        return;
    auto s = r ? g_pal5600.find(r) : g_pal5600.end();
    if (s == g_pal5600.end())
    {
        glUniform4i(l.info, 0, 0, 0, 0);
        return;
    }
    const Pal5600Side &p = s->second;
    const int fl = palFlags5600FromState() | (p.opaque ? 8 : 0);
    if (!p.gpu)
    {
        glUniform4i(l.info, 0, 0, 0, fl & 8);
        return;
    }
    GLint active = GL_TEXTURE0;
    glGetIntegerv(GL_ACTIVE_TEXTURE, &active);
    glActiveTexture(GL_TEXTURE0 + kPalUnitIdx5600);
    glBindTexture(GL_TEXTURE_2D, p.gpu->idx);
    glActiveTexture(GL_TEXTURE0 + kPalUnitPal5600);
    glBindTexture(GL_TEXTURE_2D, p.gpu->pal);
    glActiveTexture(static_cast<GLenum>(active));
    glUniform4i(l.info, p.gpu->bits, p.gpu->w, p.gpu->h, fl);
}

// port 5601: a twin and its base are one GPU texture with two of librw's records of its filter and addressing: both
// forgotten before either is bound, so librw sets them again for this draw
void bind5601(Raster *r)
{
    auto s = r ? g_pal5600.find(r) : g_pal5600.end();
    if (s == g_pal5600.end() || s->second.gpu || !s->second.base)
        return;
    for (Raster *x : {r, s->second.base})
    {
        gl3::Gl3Raster *n = PLUGINOFFSET(gl3::Gl3Raster, x, gl3::nativeRasterOffset);
        n->filterMode = 0;
        n->addressU = 0;
        n->addressV = 0;
    }
    SetRenderStatePtr(TEXTURERASTER, nullptr); // (so the next bind isn't skipped as "the same raster")
}

// port 11015 (12-20, autotest run 006 theater_boss: "WINDOW GAP 1017 ms", all "before drawing", right after Caliban was
// first drawn (its depth-only fade pass, GS blend 0x6a), with no build, load or conversion line; log only): the window
// frame's librw work timed in parts, so a slow frame says where its time went: every mesh draw (the longest: its
// texture, whether it was a depth-only fade pass (4408), see-through, lit, and how much of it was the GL draw call
// itself) and every texture made (the longest by name). Logged at the next window frame when one draw or texture took
// 100 ms or more, or both together 250 ms, or the frame took 500 ms (then little here says: elsewhere). PS2X_11015_OFF=1: not timed
bool on11015()
{
    static const bool v = [] { const char *e = std::getenv("PS2X_11015_OFF"); return !(e && *e == '1'); }();
    return v;
}
struct Slow11015
{
    double drawMs = 0.0, drawMax = 0.0, drawMaxGl = 0.0, texMs = 0.0, texMax = 0.0, glNow = 0.0;
    std::string drawMaxTex, texMaxName;
    bool drawMaxDepth = false, drawMaxBlend = false, drawMaxLit = false, depthNow = false;
    size_t drawMaxTris = 0u;
    int draws = 0, texMade = 0, lines = 0;
    std::chrono::steady_clock::time_point frameAt{};
};
Slow11015 g_slow11015;
double msSince11015(std::chrono::steady_clock::time_point t)
{
    return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t).count();
}
struct Draw11015 // (one drawList call)
{
    const std::string &tex;
    bool blend, lit;
    size_t tris;
    std::chrono::steady_clock::time_point t0;
    Draw11015(const std::string &t, bool b, bool l, size_t n) : tex(t), blend(b), lit(l), tris(n), t0(std::chrono::steady_clock::now())
    {
        g_slow11015.glNow = 0.0;
    }
    ~Draw11015()
    {
        if (!on11015())
            return;
        Slow11015 &w = g_slow11015;
        const double ms = msSince11015(t0);
        w.drawMs += ms;
        ++w.draws;
        if (ms > w.drawMax)
        {
            w.drawMax = ms;
            w.drawMaxGl = w.glNow;
            w.drawMaxTex = tex;
            w.drawMaxDepth = w.depthNow;
            w.drawMaxBlend = blend;
            w.drawMaxLit = lit;
            w.drawMaxTris = tris;
        }
    }
};

Raster *rasterFor(const std::string &name, bool opaque, int &made, bool rgbaOnly = false)
{
    if (name.empty())
        return nullptr;
    const std::string key = opaque ? name + "#opaque" : name;
    RasterEntry &e = g_rasters[key];
    e.used5603 = std::chrono::steady_clock::now();
    if (e.name9601.empty())
        e.name9601 = name; // (port 9601)
    std::shared_ptr<const Ps2xLibrwPreviewTexture> now = e.src;
    if (!e.src || g_serial != ps2xLibrwPreviewSerial())
        now = ps2xLibrwPreviewTexture(name);
    if (opaque && share5601On()) // port 5601: a stand-in on the texture without "#opaque"
    {
        Raster *base = rasterFor(name, false, made);
        if (!base)
        {
            if (e.raster)
                destroyRaster5600(e.raster);
            e.raster = nullptr;
            e.src = nullptr;
            e.base5601 = nullptr;
            return nullptr;
        }
        if (e.raster && e.base5601 == base && e.src == now)
            return rgbaOnly ? drawable5600(e.raster, false) : e.raster;
        if (e.raster)
            destroyRaster5600(e.raster);
        auto bs = g_pal5600.find(base);
        const GLuint tid = PLUGINOFFSET(gl3::Gl3Raster, base, gl3::nativeRasterOffset)->texid;
        e.raster = standInRaster5600(base->width, base->height, bs != g_pal5600.end() ? standIn5600() : tid);
        e.base5601 = base;
        e.src = now;
        if (e.raster)
        {
            Pal5600Side side;
            side.gpu = bs != g_pal5600.end() ? bs->second.gpu : nullptr;
            side.src = now;
            side.opaque = true;
            side.base = base;
            g_pal5600[e.raster] = side;
        }
        return rgbaOnly ? drawable5600(e.raster, false) : e.raster;
    }
    if (now != e.src || (!e.raster && now))
    {
        const auto t11015 = std::chrono::steady_clock::now(); // (port 11015)
        if (e.raster)
            destroyRaster5600(e.raster);
        e.raster = nullptr;
        if (now && pal5600On() && now->palBits5600 != 0)
            if (std::shared_ptr<Pal5600Gpu> g = palUpload5600(*now))
            {
                e.raster = standInRaster5600(now->width, now->height, standIn5600());
                if (e.raster)
                {
                    Pal5600Side side;
                    side.gpu = g;
                    side.src = now;
                    side.opaque = opaque;
                    g_pal5600[e.raster] = side;
                }
            }
        if (!e.raster && now)
            e.raster = makeRaster(*now, opaque);
        e.src = now;
        ++made;
        if (on11015()) // (port 11015)
        {
            const double ms = msSince11015(t11015);
            g_slow11015.texMs += ms;
            ++g_slow11015.texMade;
            if (ms > g_slow11015.texMax)
            {
                g_slow11015.texMax = ms;
                g_slow11015.texMaxName = name;
            }
        }
    }
    return rgbaOnly ? drawable5600(e.raster, false) : e.raster;
}

// port 9601: a mesh's texture (slot 0), its opaque twin (1: an env-map mask's) or its env map (2, RGBA), by the mesh's
// handle when it is still good, else by name as before (and the handle kept)
Raster *rasterForMesh9601(const Ps2xLibrwPreviewMesh &m, int slot, int &made)
{
    if (slot == 0 && ps2xSeam12310Watched(m.texture.c_str())) // port 12310: the gates' seams measured, once a mesh (log only)
    {
        std::shared_ptr<const Ps2xLibrwPreviewTexture> t12310 = ps2xLibrwPreviewTexture(m.texture);
        std::vector<uint8_t> scratch12310;
        const bool px12310 = t12310 && ps2xPvHasPixels5605(*t12310);
        const std::vector<uint8_t> *rgba12310 = px12310 ? &ps2xPvRgba5605(*t12310, scratch12310) : nullptr;
        ps2xSeam12310Mesh(&m, m.texture.c_str(), m.pos.data(), m.uv.data(), std::min(m.pos.size() / 3u, m.uv.size() / 2u), m.addrU, m.addrV,
                          m.filter, m.seeThrough ? 2 : m.liveColor ? 1 : 0, rgba12310 ? rgba12310->data() : nullptr,
                          px12310 ? t12310->width : 0, px12310 ? t12310->height : 0);
    }
    const std::string &name = slot == 2 ? m.envTexture : m.texture;
    const bool opaque = slot == 1, rgbaOnly = slot == 2;
    // (an opaque twin shares its base's texture (5601): asking for it marks the base used too, so it isn't cached)
    const bool cache = on9601() && !name.empty() && !(opaque && share5601On());
    if (cache && m.gen9601[slot] == g_gen9601 && g_serial == ps2xLibrwPreviewSerial())
    {
        RasterEntry *e = static_cast<RasterEntry *>(m.entry9601[slot]);
        if (e && e->name9601 == name && e->src)
        {
            e->used5603 = g_now9601;
            ++g_fast9601;
            return rgbaOnly ? drawable5600(e->raster, false) : e->raster;
        }
    }
    Raster *r = rasterFor(name, opaque, made, rgbaOnly);
    if (cache)
    {
        ++g_slow9601;
        auto it = g_rasters.find(opaque ? name + "#opaque" : name);
        m.entry9601[slot] = it != g_rasters.end() ? &it->second : nullptr;
        m.gen9601[slot] = g_gen9601;
    }
    return r;
}

// port 5603: TEXTURES NOT DRAWN FOR A WHILE LEAVE THE GPU (texture streaming, 12-02 9:06 AM CT's list, medium).
// A level's or model's textures stayed on the GPU for the whole run once drawn, every room's, though the game had
// long freed them. Now one not asked for in 60 seconds is taken off the GPU (its picture stays with the bridge, in
// RAM), and put back from there the next time it is drawn (one upload, a fraction of a millisecond). Checked every 10
// seconds. PS2X_5603_OFF=1: kept for the run as before
int trim5603()
{
    static const bool off = [] { const char *e = std::getenv("PS2X_5603_OFF"); return e && *e == '1'; }();
    if (off)
        return 0;
    static auto last = std::chrono::steady_clock::now();
    const auto tnow = std::chrono::steady_clock::now();
    // port 5613: AT A ROOM'S LOADING SCREEN (5908's count moved; 12-02 4:21 PM CT: "free what's not used"): every
    // texture not drawn in the last 5 seconds goes now, the bridge's or not; the new room's are put up as it first
    // draws them (a palette texture is a fraction of a millisecond). PS2X_5613_OFF=1: only the 60 s / 5 min rules
    static uint64_t s_loads = ps2xRoomLoads5613();
    const uint64_t loads = ps2xRoomLoads5613();
    const bool atLoad = loads != s_loads;
    s_loads = loads;
    if (!atLoad && tnow - last < std::chrono::seconds(10))
        return 0;
    last = tnow;
    const auto idle = atLoad ? std::chrono::seconds(5) : std::chrono::seconds(60);
    int freed = 0;
    // twins first (an opaque twin holds its base's texture id)
    for (int pass = 0; pass < 2; ++pass)
        for (auto it = g_rasters.begin(); it != g_rasters.end();)
        {
            const bool twin = it->first.size() > 7u && it->first.compare(it->first.size() - 7u, 7u, "#opaque") == 0;
            if (twin != (pass == 0) || tnow - it->second.used5603 < idle)
            {
                ++it;
                continue;
            }
            // port 5609: and only once the bridge has let its picture go (the game left that level or dropped the
            // texture): one of the level being played stays, so coming back to a room never re-uploads mid-game.
            // PS2X_5609_TRIM_ANY=1: any texture unused for 60 s, as 5603 did
            static const bool anyOld = [] { const char *e = std::getenv("PS2X_5609_TRIM_ANY"); return e && *e == '1'; }();
            // port 5612: one still with the bridge but not drawn for 5 minutes goes too (a room left long ago whose
            // model the game still holds): it comes back from the bridge's picture if it is drawn again.
            // PS2X_5612_OFF=1: kept while the bridge has it, as 5609
            static const bool keepLive5612 = [] { const char *e = std::getenv("PS2X_5612_OFF"); return e && *e == '1'; }();
            if (!anyOld && !atLoad && it->second.src && (keepLive5612 || tnow - it->second.used5603 < std::chrono::minutes(5)) &&
                ps2xLibrwPreviewTextureLive5609(twin ? it->first.substr(0, it->first.size() - 7u) : it->first, it->second.src.get()))
            {
                ++it;
                continue;
            }
            if (it->second.raster)
            {
                destroyRaster5600(it->second.raster);
                ++freed;
            }
            it = g_rasters.erase(it);
            ++g_gen9601; // port 9601: every mesh's handle is looked up again
        }
    // a twin whose base just went: it is made again from the new base when next asked for (rasterFor)
    return freed;
}

// ---- port 2103: the game's lights, torch and fog (the raylib preview's fragment shader)
struct DrawParams // what the preview sets per mesh (its uniforms of the same names)
{
    int prelit = 0, envMask = 0, mask = 1, self = 0, lightPic = 0, seeThrough = 0, glass = 0, matOn = 0, uvOn = 0;
    float alphaRef = -1.0f;
    int cutPart4424 = 0; // port 4424: only the texels with alpha in [cutLo, cutHi), blended
    int spotBoth7209 = 0; // port 7209: spot / point lights reach either face (a prop lit by its lights)
    int gloss11720 = 0; // port 11720: a level surface REFLECTIONS may show in (marked in the picture's alpha)
    float cutLo4424 = 0.0f, cutHi4424 = 1.0f;
    float mat[4] = {1, 1, 1, 1};
    float uvU[3] = {1, 0, 0}, uvV[3] = {0, 1, 0};
    float fog[4] = {};
    float fogColour[3] = {};
};

// the preview's vertex shader (kLibrwPreviewVs) on librw's attributes and matrices. librw's rasters hold the picture
// bottom row first (its own shaders sample (u, 1 - v)): v turned over here after the moving UVs
const char *kLitVs = R"GLSL(
VSIN(ATTRIB_POS) vec3 in_pos;
uniform int uPs2xRawTex; // (port 2105: texture0 is one of raylib's: v as it is)
uniform int uUvOn;
uniform vec3 uUvU;
uniform vec3 uUvV;
uniform int uMatOn;
uniform vec4 uMatColor;
out vec2 uv;
out vec4 col;
out vec3 wpos;
out vec3 wnrm;
out vec3 opos; // (port 2109: as kLibrwPreviewVs)
out vec3 onrm;
out vec3 oinv0;
out vec3 oinv1;
out vec3 oinv2;
out vec3 otrans;
// port 2119: 2114's torch facing per vertex, as kLibrwPreviewVs works it out. 11-22 11:35 AM: "Still not
// working" (librw's flashlight lit nothing once librw drew by default, 2117): this copy of the vertex shader didn't
// have it, so the light picture's torch read a facing of 0 everywhere
uniform vec3 uTorchDir;
uniform vec3 uTorch2Dir;
out vec2 vTorchFace;
// port 4404: the torch map's value per vertex, blended straight across the triangle (as kLibrwPreviewVs)
uniform vec3 uApex;
uniform vec3 uDepthDir;
uniform float uDepthChordScale;
noperspective out float vMapHeld4;
// port 4409: the GS's fog per vertex (RenderWare's VU1 code gives each vertex F = (far - z) / (far - fog plane), clamped
// there, and the GS blends F straight across the triangle on the screen), not per pixel
uniform vec4 uFog;
uniform vec3 uCamPos;
uniform vec3 uCamAt;
noperspective out float vFogF;
// port 4410: RenderWare's lights per vertex, as the PS2's VU1 code lights each corner (clamped there) and the GS blends
// the colours straight across the triangle (Gouraud, no perspective); the fragment shader uses vLitBase
uniform int uLit;
uniform int uPrelit;
uniform int uMask;
uniform int uNumLights;
uniform vec4 uLType[16];
uniform vec3 uLColor[16];
uniform vec3 uLPos[16];
uniform vec3 uLAt[16];
uniform int uObjSpotLight;
uniform int uSpotBoth7209;
noperspective out vec3 vLitBase;
noperspective out vec4 vColAffine;
// port 4420: FLASHLIGHT PSP's two white point lights per vertex: the PSP lights each corner with the GE's own lighting
// (0x42B74's lights: attenuation 1 / (1 + 0.05 d^2), N . L, the sum clamped to 1 there) and blends the colours across
// the triangle; x = the torch, y = the second torch
uniform int uTorchMode;
uniform int uPspLights4427; // port 4427
uniform vec3 uTorchPos;
uniform vec3 uTorch2Pos;
uniform float uTorchScale;
out vec2 vPspTorch4420;
#ifdef PS2X_ARR_8147
#ifndef PS2X_RUNS
#define PS2X_RUNS 16            // port 9952: runs a joined draw holds (DIRECTX 9: 8, its 256 vertex registers)
#endif
uniform int uArr8147;           // port 8147: 1 = this draw's texture is layers of uArrTex8147, one layer per run of corners
uniform ivec2 uRuns8147[PS2X_RUNS]; // (first corner of the run in this draw, its layer)
uniform int uRunCount8147;
#ifdef PS2X_RUN_ATTR_9952
out float vLayer8147;           // port 9952: (shader model 3 has no flat values: a whole number, the same at every corner)
#else
flat out int vLayer8147;
#endif
uniform int uVals8149;          // port 8149: 1 = each run of corners has its own moving UVs and material colour
uniform ivec2 uRunOn8149[PS2X_RUNS]; // (that run's uvOn, matOn)
uniform vec3 uRunUvU8149[PS2X_RUNS];
uniform vec3 uRunUvV8149[PS2X_RUNS];
uniform vec4 uRunMat8149[PS2X_RUNS];
uniform int uWorlds8150;        // port 8150: 1 = each run of corners has its own model matrix (3 rows each)
uniform vec4 uRunW8150[PS2X_RUNS * 3];
#endif
#ifdef PS2X_SKIN_8111
uniform int uSkin8111;          // port 8111: 1 = pose this draw by uBones8111 (bind-pose vertices + in_weights / in_indices)
uniform vec4 uBones8111[195];   // 65 bones (the last: the LTM), 3 rows each
#endif
void main()
{
#ifdef PS2X_ARR_8147
    vLayer8147 = 0; // port 8147: this corner's layer
    int run8149 = 0; // port 8149: this corner's run (its own mesh in a joined draw)
#ifdef PS2X_RUN_ATTR_9952
    if (uArr8147 != 0 || uVals8149 != 0 || uWorlds8150 != 0) // port 9952: DIRECTX 9 has no vertex number: each corner's run is given with it
        run8149 = clamp(int(in_weights.x + 0.5), 0, PS2X_RUNS - 1);
#else
    if (uArr8147 != 0 || uVals8149 != 0 || uWorlds8150 != 0)
        for (int i = 0; i < PS2X_RUNS; ++i)
            if (i < uRunCount8147 && gl_VertexID >= uRuns8147[i].x)
                run8149 = i;
#endif
    if (uArr8147 != 0)
        vLayer8147 = uRuns8147[run8149].y;
    mat4 W8150 = u_world; // port 8150: this corner's own mesh's matrix (the same numbers u_world had for it alone)
    if (uWorlds8150 != 0)
        W8150 = transpose(mat4(uRunW8150[run8149 * 3], uRunW8150[run8149 * 3 + 1], uRunW8150[run8149 * 3 + 2], vec4(0.0, 0.0, 0.0, 1.0)));
#else
    mat4 W8150 = u_world;
#endif
    vec3 P8111 = in_pos; // port 8111: the vertex as drawn (posed here on the GPU for a skinned character)
    vec3 N8111 = in_normal;
#ifdef PS2X_SKIN_8111
    if (uSkin8111 != 0)
    {
        vec3 sp = vec3(0.0), sn = vec3(0.0);
        vec4 p4 = vec4(in_pos, 1.0);
        for (int i = 0; i < 4; ++i)
        {
            float wt = in_weights[i];
            if (wt <= 0.0)
                continue;
            int b = int(in_indices[i] + 0.5) * 3;
            vec4 r0 = uBones8111[b], r1 = uBones8111[b + 1], r2 = uBones8111[b + 2];
            sp += vec3(dot(r0, p4), dot(r1, p4), dot(r2, p4)) * wt;
            sn += vec3(dot(r0.xyz, in_normal), dot(r1.xyz, in_normal), dot(r2.xyz, in_normal)) * wt;
        }
        P8111 = sp;
        float ln = length(sn);
        N8111 = ln > 1e-12 ? sn / ln : sn;
    }
#endif
    {
        vec3 wp = (W8150 * vec4(P8111, 1.0)).xyz;
        vFogF = clamp((uFog.y - dot(wp - uCamPos, uCamAt)) / max(uFog.y - uFog.z, 1e-3), 0.0, 1.0); // (port 4409)
        float zc = uDepthChordScale > 0.0 ? max(dot(wp - uApex, uDepthDir), 0.0) / uDepthChordScale : 0.0;
        vMapHeld4 = 256.0 * zc / (zc + 1.0);
    }
    {
        vec3 wn = mat3(W8150) * N8111;
        float ln = length(wn);
        vec3 nn = ln > 1e-6 ? wn / ln : vec3(0.0, 0.0, 1.0);
        float l1 = length(uTorchDir), l2 = length(uTorch2Dir);
        vTorchFace = vec2(l1 > 1e-6 ? clamp(2.0 * dot(nn, -uTorchDir / l1), 0.0, 1.0) : 0.0,
                          l2 > 1e-6 ? clamp(2.0 * dot(nn, -uTorch2Dir / l2), 0.0, 1.0) : 0.0);
    }
    vec2 t = uUvOn != 0 ? vec2(dot(uUvU, vec3(in_tex0, 1.0)), dot(uUvV, vec3(in_tex0, 1.0))) : in_tex0;
#ifdef PS2X_ARR_8147
    if (uVals8149 != 0) // port 8149: this corner's own mesh's moving UVs (the same sum as above with its values)
        t = uRunOn8149[run8149].x != 0 ? vec2(dot(uRunUvU8149[run8149], vec3(in_tex0, 1.0)), dot(uRunUvV8149[run8149], vec3(in_tex0, 1.0))) : in_tex0;
#endif
    uv = uPs2xRawTex != 0 ? t : vec2(t.x, 1.0 - t.y);
    col = uMatOn != 0 ? in_color * uMatColor : in_color;
#ifdef PS2X_ARR_8147
    if (uVals8149 != 0) // port 8149: and its own material colour (the fade)
        col = uRunOn8149[run8149].y != 0 ? in_color * uRunMat8149[run8149] : in_color;
#endif
    vec4 w = W8150 * vec4(P8111, 1.0);
    wpos = w.xyz;
    wnrm = mat3(W8150) * N8111;
    opos = P8111;
    onrm = N8111;
    mat3 inv = inverse(mat3(W8150));
    oinv0 = inv[0];
    oinv1 = inv[1];
    oinv2 = inv[2];
    otrans = W8150[3].xyz;
    { // port 4410: the lights at this corner (the fragment shader's old per-pixel loop, run here)
        vec3 n = length(wnrm) > 1e-6 ? normalize(wnrm) : vec3(0.0, 0.0, 1.0);
        vec3 L = vec3(0.0);
        for (int i = 0; i < uNumLights; ++i)
        {
            int ty = int(uLType[i].x);
            int fl = int(uLType[i].y);
            if ((fl & uMask) == 0)
                continue;
            if (ty == 2)
                L += uLColor[i];
            else if (ty == 1)
                L += uLColor[i] * max(0.0, dot(n, -uLAt[i]));
            else
            {
#ifndef PS2X_4426_OFF
                if (uTorchMode == 2 && ty == 130 && abs(uLType[i].z - 200.0) < 1.0) // port 4426: the PSP's GE spot
                {
                    vec3 d4 = uLPos[i] - wpos;
                    float dl4 = length(d4);
                    if (dl4 < 1e-4)
                        continue;
                    vec3 dn4 = d4 / dl4;
                    float c4 = dot(-dn4, uLAt[i]);
                    if (c4 <= -uLType[i].w)
                        continue;
                    L += uLColor[i] * max(0.0, dot(n, dn4)) * pow(max(c4, 0.0), 4.0) / (1.0 + 0.002 * dl4 * dl4);
                    continue;
                }
#endif
#ifndef PS2X_4427_OFF
                if (uPspLights4427 != 0 && (ty == 128 || ty == 129 || (ty == 130 && abs(uLType[i].z - 200.0) >= 1.0))) // port 4427: the PSP's GE light
                {
                    vec3 d7 = uLPos[i] - wpos;
                    float dl7 = length(d7);
                    float r7 = max(uLType[i].z, 1e-3);
                    if (dl7 < 1e-4)
                        continue;
                    vec3 dn7 = d7 / dl7;
                    float s7 = 1.0;
                    if (ty != 128)
                    {
                        float c7 = dot(-dn7, uLAt[i]);
                        if (c7 <= -uLType[i].w)
                            continue;
                        if (ty == 130)
                            s7 = pow(max(c7, 0.0), 5.0);
                    }
                    L += uLColor[i] * max(0.0, dot(n, dn7)) * s7 / (1.0 + 5.0 * dl7 * dl7 / (r7 * r7));
                    continue;
                }
#endif
                vec3 d = uLPos[i] - wpos;
                float dist = length(d);
                float r = uLType[i].z;
                if (dist >= r || dist < 1e-4)
                    continue;
                vec3 dn = d / dist;
                float a = max(0.0, dot(n, dn)) * (1.0 - dist / r);
                if (uSpotBoth7209 != 0) // port 7209: either face; no normal = faces the light
                    a = (length(wnrm) > 1e-6 ? abs(dot(n, dn)) : 1.0) * (1.0 - dist / r);
                vec3 spotAt = uLAt[i];
                if (uObjSpotLight != 0 && (ty == 129 || ty == 130))
                {
                    mat3 inv = mat3(oinv0, oinv1, oinv2);
                    vec3 od = inv * (uLPos[i] - otrans) - opos;
                    float odl = length(od);
                    if (odl < 1e-6)
                        continue;
                    dn = od / odl;
                    vec3 on = length(onrm) > 1e-6 ? normalize(onrm) : vec3(0.0, 0.0, 1.0);
                    a = max(0.0, dot(on, dn)) * (1.0 - dist / r);
                    if (uSpotBoth7209 != 0) // port 7215: 7209's either-face rule for the torch too (was undone here)
                        a = (length(onrm) > 1e-6 ? abs(dot(on, dn)) : 1.0) * (1.0 - dist / r);
                    spotAt = inv * uLAt[i];
                }
                if (ty == 129 || ty == 130)
                {
                    float c = dot(-dn, spotAt);
                    float cosA = -uLType[i].w;
                    if (c < cosA)
                        continue;
                    if (ty == 130)
                        a *= (c - cosA) / max(1e-4, 1.0 - cosA);
                }
                L += uLColor[i] * a;
            }
        }
        vLitBase = uPrelit == 2 ? col.rgb : uPrelit != 0 ? min(col.rgb + L, vec3(1.0)) : min(L, vec3(1.0)) * col.rgb;
        vColAffine = col;
    }
    { // port 4420
        vec2 psp = vec2(0.0);
        if (uTorchMode == 2)
        {
            vec3 n = length(wnrm) > 1e-6 ? normalize(wnrm) : vec3(0.0, 0.0, 1.0);
            for (int t = 0; t < 2; ++t)
            {
                vec3 P = t == 0 ? uTorchPos : uTorch2Pos;
                vec3 Dt = t == 0 ? uTorchDir : uTorch2Dir;
                vec3 D = length(Dt) > 1e-6 ? normalize(Dt) : vec3(0.0, 0.0, 1.0);
                float vl = 0.0;
                for (int k = 0; k < 2; ++k)
                {
                    vec3 toL = (k == 0 ? P : P - D * 1.5) - wpos;
                    float dl = length(toL);
                    if (dl < 1e-4)
                        continue;
                    vl += max(dot(n, toL / dl), 0.0) / (1.0 + 0.05 * dl * dl);
                }
#if defined(PS2X_SM3) && !defined(PS2X_10524_OFF)
                // port 10524: DIRECTX 9 can't write a vector's part by a loop counter (FXC X3550 unrolls the loop and
                // the indoor torch shadow shaders failed on the laptop): each part written by name instead
                if (t == 0)
                    psp.x = min(vl * uTorchScale, 1.0);
                else
                    psp.y = min(vl * uTorchScale, 1.0);
#else
                psp[t] = min(vl * uTorchScale, 1.0);
#endif
            }
        }
        vPspTorch4420 = psp;
    }
    gl_Position = u_proj * u_view * w;
}
)GLSL";

// port 2105: raylib's default vertex shader on librw's attributes (the effects', the 2D's)
const char *kFlatVs = R"GLSL(
VSIN(ATTRIB_POS) vec3 in_pos;
uniform int uPs2xRawTex;
out vec2 fragTexCoord;
out vec4 fragColor;
void main()
{
    fragTexCoord = uPs2xRawTex != 0 ? in_tex0 : vec2(in_tex0.x, 1.0 - in_tex0.y);
    fragColor = in_color;
    gl_Position = u_proj * u_view * u_world * vec4(in_pos, 1.0);
}
)GLSL";

struct LitShader
{
    gl3::Shader *shader = nullptr;
    bool failed = false;
    bool mapped = false;
    struct Copy
    {
        GLint host, mine;
        GLenum type;
    };
    std::vector<Copy> copies; // the uniforms both programs have (not the samplers)
    GLint uPrelit = -1, uEnvMask = -1, uMask = -1, uSelf = -1, uLightPic = -1, uSeeThrough = -1, uGlass = -1, uMatOn = -1,
          uMatColor = -1, uUvOn = -1, uUvU = -1, uUvV = -1, uAlphaRef = -1, uFog = -1, uFogColor = -1;
    GLint uCutPart4424 = -1, uCutRange4424 = -1; // port 4424
    GLint uGloss11720 = -1; // port 11720
    GLint uPspLights4427 = -1; // port 4427
    GLint uSpotBoth7209 = -1; // port 7209
    GLint uSkin8111 = -1, uBones8111 = -1; // port 8111 (OpenGL only)
    GLint uArr8147 = -1, uRuns8147 = -1, uRunCount8147 = -1; // port 8147 (OpenGL only)
    GLint uVals8149 = -1, uRunOn8149 = -1, uRunUvU8149 = -1, uRunUvV8149 = -1, uRunMat8149 = -1; // port 8149 (OpenGL only)
    GLint uWorlds8150 = -1, uRunW8150 = -1; // port 8150 (OpenGL only)
    GLint uAtlasTile9952 = -1, uAtlasTex9952 = -1, uAtlasWrap9952 = -1; // port 9952 (DIRECTX 9's atlas)
    GLint uFx8148 = -1; // port 8148 (test only)
    GLint uDepth8158 = -1; // port 8158 (OpenGL only)
    // port 2104: the values the preview sets on its program (SetShaderValue in ps2_runtime.cpp), kept for ours
    struct Slot
    {
        GLint mine = -1;
        int type = 0, count = 0; // (raylib's ShaderUniformDataType; 100 = a matrix)
        std::vector<uint8_t> data;
        bool dirty = false;
    };
    std::unordered_map<GLint, GLint> hostToMine;
    std::unordered_map<GLint, Slot> slots;
    bool fullCopy = true; // ours differs from the preview's in ways the slots don't know (a copy of every value next)
    GLint uRawTex = -1;   // (port 2105)
    GLint uMvp = -1;      // (port 2106: a raylib-style vertex shader's own matrix)
    std::string vsText;   // (port 2106: that vertex shader, on librw's attributes)
    std::unordered_map<GLint, GLint> samplerHostToMine; // (port 2106)
    GLint uEnvCoef = -1, uEnvRight = -1, uEnvUp = -1, uEnvFba = -1; // (port 4413: the env pass's)
    int copiedAt = -1; // (port 4413: the frame its values were last copied)
};
std::unordered_map<GLuint, LitShader> g_progs; // by the preview's program: its shaders made again on librw
std::unordered_map<GLuint, LitShader> g_progs4413; // port 4413: the same with PS2X_ENV_PASS_4413 (the shine pass)
std::unordered_map<GLuint, LitShader> g_progs8151; // port 8151: the same with the depth test before the shading
LitShader *g_cur = nullptr;                    // the levels' and models' (port 2103)

// port 2106: a raylib-style vertex shader (the screen passes') on librw's attributes: its #version line and its own
// vertexPosition / vertexTexCoord / vertexColor / vertexNormal inputs left out, those names made librw's
std::string adaptRaylibVs(const char *src)
{
    std::string out = "VSIN(ATTRIB_POS) vec3 in_pos;\n#define vertexPosition in_pos\n#define vertexTexCoord in_tex0\n"
                      "#define vertexColor in_color\n#define vertexNormal in_normal\n";
    const std::string text = src;
    size_t at = 0;
    while (at < text.size())
    {
        size_t end = text.find('\n', at);
        if (end == std::string::npos)
            end = text.size();
        const std::string line = text.substr(at, end - at);
        at = end + 1;
        const size_t b = line.find_first_not_of(" \t");
        const std::string t = b == std::string::npos ? std::string() : line.substr(b);
        if (t.compare(0, 8, "#version") == 0)
            continue;
        if (t.compare(0, 3, "in ") == 0 &&
            (t.find("vertexPosition") != std::string::npos || t.find("vertexTexCoord") != std::string::npos ||
             t.find("vertexColor") != std::string::npos || t.find("vertexNormal") != std::string::npos))
            continue;
        out += line;
        out += '\n';
    }
    return out;
}

bool plainOnly()
{
    static const bool on = []
    {
        const char *e = std::getenv("PS2X_LIBRW_DRAW_PLAIN");
        return e && *e == '1';
    }();
    return on;
}

// port 4438: librw's lit programs (the preview's program 59 and its 4413 shine variant) took 5.9 s and 2.1 s to build
// on the first lit 3D frame (log of 11-26: "program 59 built again on librw in 5882 ms" right after the intro movie was
// skipped, the window frozen while the game ran on: about 6 s of the first cutscene unseen). They are now built at
// boot (ps2xLibrwDrawWarmUp4438, from librwPreviewSync) and kept on disk as the driver's program binary
// (gs_shaders/librw_<key>.bin, the key: the shaders' text, GL_RENDERER and GL_VERSION, as sho patch 2051's GS
// programs), so a later boot loads them in milliseconds. A saved binary the driver refuses is built from the text
// again. The program is set up exactly as librw's own Shader::create does (attribute slots, uniform blocks, uniform
// locations, the tex0-3 samplers). PS2X_4438_OFF=1: librw's Shader::create on first use, as before
bool off4438()
{
    static const bool off = [] { const char *e = std::getenv("PS2X_4438_OFF"); return e && *e == '1'; }();
    return off;
}

gl3::Shader *wrapProgram4438(GLuint program)
{
    const uint32 hint = static_cast<uint32>(MEMDUR_EVENT) | static_cast<uint32>(ID_DRIVER); // (as librw's)
    gl3::Shader *sh = rwNewT(gl3::Shader, 1, hint);
    for (int i = 0; i < gl3::uniformRegistry.numBlocks; i++)
    {
        const GLuint idx = glGetUniformBlockIndex(program, gl3::uniformRegistry.blockNames[i]);
        if (idx != GL_INVALID_INDEX)
            glUniformBlockBinding(program, idx, static_cast<GLuint>(i));
    }
    sh->program = program;
    sh->numUniforms = gl3::uniformRegistry.numUniforms;
    sh->uniformLocations = rwNewT(GLint, gl3::uniformRegistry.numUniforms, hint);
    sh->serialNums = rwNewT(uint32, gl3::uniformRegistry.numUniforms, hint);
    for (int i = 0; i < gl3::uniformRegistry.numUniforms; i++)
    {
        sh->uniformLocations[i] = glGetUniformLocation(program, gl3::uniformRegistry.uniforms[i].name);
        sh->serialNums[i] = ~0u;
    }
    glUseProgram(program);
    for (int i = 0; i < 4; i++)
    {
        char name[16];
        std::snprintf(name, sizeof name, "tex%d", i);
        glUniform1i(glGetUniformLocation(program, name), i);
    }
    if (gl3::currentShader)
        glUseProgram(gl3::currentShader->program);
    return sh;
}

GLuint linkProgram4438(const char **vs, const char **fs); // (port 5301: the part that makes the GL program, any thread)
bool binary4442(); // (port 5301: 4442's check on its own, so the helper thread never finds them unloaded)
// port 9321 (12-20, Vulkan autotest run 008: "program 17 built again on librw in 71-91 ms" in 7 rooms though the list
// had it, no 9311 line): LOG ONLY. 2174's line now also says where the time went: the list's kept program (or a new
// build) and the wrap for librw (uniform look-ups, block bindings), so the next run shows which part is slow
thread_local bool g_kept9321 = false;
thread_local double g_linkMs9321 = -1.0, g_wrapMs9321 = -1.0;
gl3::Shader *createShader4438(const char **vs, const char **fs)
{
    const bool kBinary4442 = binary4442();
    g_kept9321 = false;
    g_linkMs9321 = g_wrapMs9321 = -1.0;
    if (off4438() || !kBinary4442)
        return gl3::Shader::create(vs, fs);
    const auto t9321 = std::chrono::steady_clock::now();
    const GLuint p = linkProgram4438(vs, fs);
    const auto t9321b = std::chrono::steady_clock::now();
    gl3::Shader *const sh = p ? wrapProgram4438(p) : gl3::Shader::create(vs, fs); // (0: librw's own, which logs the compiler's message)
    g_linkMs9321 = std::chrono::duration<double, std::milli>(t9321b - t9321).count();
    g_wrapMs9321 = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t9321b).count();
    return sh;
}
bool binary4442()
{
    // port 4442: librw's glad loads glProgramBinary / glGetProgramBinary / glProgramParameteri only for GLES 3 (its
    // desktop GL 3.3 context leaves them null): 4438 called glProgramParameteri = 0x0 at boot (crash log of 11-26
    // 4:09 PM: access violation executing 0x0, rdx = 0x8257 GL_PROGRAM_BINARY_RETRIEVABLE_HINT). They are asked from
    // GLFW now; without all three, no disk cache (built as librw does, at boot as 4438 does)
    static const bool kBinary4442 = []
    {
        if (!rwglad_glProgramParameteri)
            rwglad_glProgramParameteri = reinterpret_cast<PFNGLPROGRAMPARAMETERIPROC>(ps2x::glw::proc("glProgramParameteri"));
        if (!rwglad_glProgramBinary)
            rwglad_glProgramBinary = reinterpret_cast<PFNGLPROGRAMBINARYPROC>(ps2x::glw::proc("glProgramBinary"));
        if (!rwglad_glGetProgramBinary)
            rwglad_glGetProgramBinary = reinterpret_cast<PFNGLGETPROGRAMBINARYPROC>(ps2x::glw::proc("glGetProgramBinary"));
        const bool ok = rwglad_glProgramParameteri && rwglad_glProgramBinary && rwglad_glGetProgramBinary;
        std::fprintf(stderr, "[librw draw] port 4442: program binaries %s\n", ok ? "available (disk cache on)" : "not available (no disk cache)");
        return ok;
    }();
    return kBinary4442;
}

// port 7608: a program built at boot from gs_shaders/warm_7608.bin (ps2x_gfx_ogl.cpp) is taken first; one built here
// is put on that list for the next boot
} // namespace
unsigned ps2xWarmTake7608(int kind, const char *const *vs, int nvs, const char *const *fs, int nfs);
void ps2xWarmSetBuilder7608(int kind, unsigned (*build)(const char *const *, int, const char *const *, int), bool (*ready)());
namespace
{
GLuint build4438(const char **vs, const char **fs);
unsigned build7608(const char *const *vs, int nvs, const char *const *fs, int nfs)
{
    std::vector<const char *> v(vs, vs + nvs), f(fs, fs + nfs);
    v.push_back(nullptr);
    f.push_back(nullptr);
    return build4438(v.data(), f.data());
}
bool ready7608() { return !off4438() && ps2xLibrwDrawOn() && binary4442(); }
GLuint linkProgram4438(const char **vs, const char **fs)
{
    static const bool kSet7608 = []
    {
        ps2xWarmSetBuilder7608(1, build7608, ready7608);
        return true;
    }();
    (void)kSet7608;
    int nvs = 0, nfs = 0;
    while (vs[nvs])
        ++nvs;
    while (fs[nfs])
        ++nfs;
    if (const unsigned kept = ps2xWarmTake7608(1, vs, nvs, fs, nfs))
    {
        g_kept9321 = true; // (port 9321)
        return kept;
    }
    return build4438(vs, fs);
}

// port 4438's program from the disk cache or built from the text, as a GL program (0: let librw's Shader::create try,
// for its error message). Only GL calls on objects of its own, so port 5301 runs it on its helper context too.
GLuint build4438(const char **vs, const char **fs)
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
    for (const char **s = vs; *s; ++s)
        mix(*s);
    mix("|");
    for (const char **s = fs; *s; ++s)
        mix(*s);
    mix(reinterpret_cast<const char *>(glGetString(GL_RENDERER)));
    // port 10510: OPENGL through the shared base says its own version ("3.3 ps2x shared base"): the key keeps the
    // driver's, so the programs already on disk still load (no build of every program at the first start)
    mix(pxr() && pxr()->driverString && pxr()->driverString(GL_VERSION) ? pxr()->driverString(GL_VERSION)
                                                                        : reinterpret_cast<const char *>(glGetString(GL_VERSION)));
    char path[64];
    std::snprintf(path, sizeof path, "gs_shaders/librw_%016llx.bin", static_cast<unsigned long long>(h));
    if (std::FILE *f = std::fopen(path, "rb"))
    {
        uint32_t format = 0;
        std::vector<uint8_t> blob;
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
            const GLuint p = glCreateProgram();
            glProgramBinary(p, format, blob.data(), static_cast<GLsizei>(blob.size()));
            GLint ok = 0;
            glGetProgramiv(p, GL_LINK_STATUS, &ok);
            if (ok)
                return p;
            glDeleteProgram(p); // a driver change the key missed: built from the text below
            std::fprintf(stderr, "[librw draw] port 4438: %s didn't load (driver changed?): built again\n", path);
        }
    }
    auto compile = [](GLenum type, const char **src) -> GLuint
    {
        GLsizei n = 0;
        while (src[n])
            ++n;
        const GLuint s = glCreateShader(type);
        glShaderSource(s, n, src, nullptr);
        glCompileShader(s);
        GLint ok = 0;
        glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
        if (!ok)
        {
            glDeleteShader(s);
            return 0;
        }
        return s;
    };
    const GLuint v = compile(GL_VERTEX_SHADER, vs);
    const GLuint fr = v ? compile(GL_FRAGMENT_SHADER, fs) : 0;
    if (!v || !fr)
    {
        if (v)
            glDeleteShader(v);
        return 0; // (librw's own, which logs the compiler's message)
    }
    const GLuint p = glCreateProgram();
    // the attribute slots librw's linkprogram binds
    glBindAttribLocation(p, gl3::ATTRIB_POS, "in_pos");
    glBindAttribLocation(p, gl3::ATTRIB_NORMAL, "in_normal");
    glBindAttribLocation(p, gl3::ATTRIB_COLOR, "in_color");
    glBindAttribLocation(p, gl3::ATTRIB_WEIGHTS, "in_weights");
    glBindAttribLocation(p, gl3::ATTRIB_INDICES, "in_indices");
    glBindAttribLocation(p, gl3::ATTRIB_TEXCOORDS0, "in_tex0");
    glBindAttribLocation(p, gl3::ATTRIB_TEXCOORDS1, "in_tex1");
    glBindAttribLocation(p, gl3::ATTRIB_TEXCOORDS2, "in_tex2");
    glBindAttribLocation(p, gl3::ATTRIB_TEXCOORDS3, "in_tex3");
    glBindAttribLocation(p, gl3::ATTRIB_TEXCOORDS4, "in_tex4");
    glBindAttribLocation(p, gl3::ATTRIB_TEXCOORDS5, "in_tex5");
    glBindAttribLocation(p, gl3::ATTRIB_TEXCOORDS6, "in_tex6");
    glBindAttribLocation(p, gl3::ATTRIB_TEXCOORDS7, "in_tex7");
    glProgramParameteri(p, GL_PROGRAM_BINARY_RETRIEVABLE_HINT, GL_TRUE);
    glAttachShader(p, v);
    glAttachShader(p, fr);
    glLinkProgram(p);
    glDeleteShader(v);
    glDeleteShader(fr);
    GLint ok = 0;
    glGetProgramiv(p, GL_LINK_STATUS, &ok);
    if (!ok)
    {
        glDeleteProgram(p);
        return 0;
    }
    GLint length = 0;
    glGetProgramiv(p, GL_PROGRAM_BINARY_LENGTH, &length);
    if (length > 0)
    {
        std::vector<uint8_t> blob(static_cast<size_t>(length));
        GLsizei got = 0;
        GLenum format = 0;
        glGetProgramBinary(p, length, &got, &format, blob.data());
        std::error_code ec;
        std::filesystem::create_directories("gs_shaders", ec);
        if (got > 0)
            if (std::FILE *f = std::fopen(path, "wb"))
            {
                const uint32_t fmt = format;
                std::fwrite(&fmt, 4, 1, f);
                std::fwrite(blob.data(), 1, static_cast<size_t>(got), f);
                std::fclose(f);
            }
    }
    return p;
}

// port 5301: librw's lit programs (port 4438's boot warm-up) built on a helper thread with a hidden context that shares
// the window's objects, so the window keeps going while the driver works. On the ROG Ally X's AMD driver they took
// 4.1 s + 1.6 s at boot even from the disk cache (log 11-28: "program 59 built again on librw in 4143 ms ... ready at boot
// in 5728 ms", the window frozen meanwhile): that driver loads a program binary in full, on the calling thread. The
// window's thread only wraps the finished program for librw (milliseconds). A draw that needs one before it is ready
// waits for it (as before, only shorter). PS2X_5301_OFF=1: built on the window's thread at boot, as 4438 does.
bool off5301()
{
    static const bool off = [] { const char *e = std::getenv("PS2X_5301_OFF"); return e && *e == '1'; }();
    return off;
}
struct Build5301
{
    std::vector<std::string> vs, fs; // the texts (kept here: the thread reads them)
    GLuint prog = 0;
    double ms = 0.0;
};
struct Builds5301
{
    std::map<std::pair<GLuint, int>, Build5301> jobs; // (host program, kind: 0 lit, 1 the 4413 shine, 2 port 8152: 8151's early one)
    std::thread thread;
    std::atomic<bool> done{false};
    bool started = false, joined = false;
    ps2x::glw::Context helper = nullptr; // (port 6601: was a GLFWwindow)
    ~Builds5301()
    {
        if (thread.joinable()) // (the game closed while it worked: the process is ending)
            thread.detach();
    }
};
Builds5301 &builds5301()
{
    static Builds5301 b;
    return b;
}
// the helper thread's result for (host, env4413), waited for if it's still running; nullptr: none (build it here)
gl3::Shader *take5301(GLuint host, int kind)
{
    Builds5301 &b = builds5301();
    if (!b.started)
        return nullptr;
    const auto it = b.jobs.find({host, kind});
    if (it == b.jobs.end())
        return nullptr;
    if (!b.joined)
    {
        const auto t0 = std::chrono::steady_clock::now();
        const bool wasDone = b.done.load();
        b.thread.join();
        b.joined = true;
        if (!wasDone)
            std::fprintf(stderr, "[librw draw] port 5301: a draw needed librw's lit programs before the helper had them: waited %.0f ms\n",
                         std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count());
    }
    const GLuint p = it->second.prog;
    std::fprintf(stderr, "[librw draw] port 5301: program %u%s from the helper thread (%s there in %.0f ms)\n", host, kind == 1 ? " (4413 shine)" : kind == 2 ? " (8151 early)" : "",
                 p ? "made" : "FAILED", it->second.ms);
    b.jobs.erase(it);
    return p ? wrapProgram4438(p) : nullptr;
}

// port 8111 (12-10: "Everything that should go on the GPU should ... starting with OpenGL"; each monster cost
// 50-100 fps): A SKINNED CHARACTER POSED ON THE GPU. The bridge posed every character on the CPU (for each in-between
// step too, 7662/8101) and each new pose was filled into its kept buffer again (6009: ~70,000 fills / 30 s with three
// monsters out). Now, on OpenGL, its solid meshes are drawn from their bind-pose vertices, kept on the GPU once (6000),
// with each vertex's 4 bones and weights in a buffer of their own (attributes 3 and 4, librw's in_weights /
// in_indices), and the lit vertex shader poses them from the bones (uBones8111: 3 rows a bone, as RenderWare's
// skinning: inverse bind x hierarchy (x LTM); the LTM for vertices without weights). Same sums as the CPU's, so the
// same picture. Left to the CPU: faces with morphs, models without normals, over 64 bones, see-through or shine
// (4413) meshes, fades (4408), and everything on Vulkan / DirectX (glgpu; DX9's registers are too few) or when the
// driver has under 512 vertex uniform vectors. The bridge still poses on the CPU for the torch map, light picture and
// shadows. Log "[librw draw] port 8111" every 30 s. PS2X_8111_OFF=1: as before
bool on8111Draw()
{
    static const bool v = []
    {
        const char *e = std::getenv("PS2X_8111_OFF");
        const bool on = !(e && e[0] && e[0] != '0');
        if (!on)
            std::fprintf(stderr, "[librw draw] port 8111: GPU posing off (PS2X_8111_OFF=1)\n");
        return on;
    }();
    return v;
}
const char *skinDefine8111()
{
    static int s_ok = -1; // (asked once, on the window thread, the first time a program is made)
    if (s_ok < 0)
    {
        s_ok = 0;
        if (on8111Draw() && !gpuRunning10513())
        {
            GLint n = 0;
            glGetIntegerv(GL_MAX_VERTEX_UNIFORM_VECTORS, &n);
            s_ok = n >= 512 ? 1 : 0;
            std::fprintf(stderr, "[librw draw] port 8111: GPU posing %s (OpenGL, %d vertex uniform vectors)\n",
                         s_ok ? "on" : "off: too few uniforms", static_cast<int>(n));
        }
        // port 8112 (12-10: GPU work on all four renderers): VULKAN and DIRECTX 12 too. glgpu (OpenGL on SDL_GPU)
        // takes the same shader text (SPIR-V; HLSL for DX12), keeps a turned-off attribute array as a constant value
        // and writes uniform arrays (uBones8111: 3 kB in the cbuffer). Not DIRECTX 9 ("direct3d9": SM3 has 256
        // vertex registers, the lit shader already uses ~90). PS2X_8112_OFF=1: OpenGL only, as 8111
        else if (on8111Draw())
        {
            const char *drv = gpuDriver10513();
            const char *e8112 = std::getenv("PS2X_8112_OFF");
            const bool off8112 = e8112 && e8112[0] && e8112[0] != '0';
            const bool sdlGpu = drv && (std::strcmp(drv, "vulkan") == 0 || std::strcmp(drv, "direct3d12") == 0);
            s_ok = sdlGpu && !off8112 ? 1 : 0;
            std::fprintf(stderr, "[librw draw] port 8112: GPU posing %s on %s\n",
                         s_ok ? "on" : off8112 ? "off (PS2X_8112_OFF=1)" : "off (not on this renderer)", drv ? drv : "?");
        }
    }
    return s_ok == 1 ? "#define PS2X_SKIN_8111\n" : "";
}

// port 9951 (12-17: joining on every renderer): VULKAN (OpenGL on SDL_GPU) now has texture arrays, uniform
// arrays read by gl_VertexIndex and GPU posing (8112), so 8147 / 8149 / 8150 / 8166 / 9950's joined draws run there
// too. Not DIRECTX 9 (shader model 3 has neither texture arrays nor a vertex number; it draws one mesh a draw as
// before). PS2X_9951_OFF=1: OpenGL only, as before
} // namespace (port 9999l: out of it for one line)
namespace ps2x::gfxvk { bool on(); } // port 9999l: gfx/ps2x_gfx_vk.h's (native VULKAN)
namespace
{
bool joinRenderer9951()
{
    static const int ok = [] {
        // port 9999l (12-18, first native VULKAN run with the 3D showing: Travis's textures wrong): native VULKAN
        // (vulkan_native=1) has no SDL_GPU either, so it was taken for OpenGL here and got the joined draws, texture
        // arrays and joined posed pieces that 9953 turned off on VULKAN (the same wrong textures there). Off on native
        // VULKAN too, until they are fixed on Vulkan. PS2X_9999L_OFF=1: as before (joined draws on native VULKAN)
        if (!gpuRunning10513() && ps2x::gfxvk::on())
        {
            const char *e9999l = std::getenv("PS2X_9999L_OFF");
            // port 10541 (12-24: "start on the rest as well" -- the speed work; native VULKAN goes on with joined
            // draws): 9999l turned them off after the first native VULKAN run on the Ally (AMD), which showed Travis's
            // textures wrong. That run came before 10503 (AMD read each vertex input's buffer in whole records, so the last
            // corners of a draw got zeros: wrong texture places), and the shared base draws a joined draw the same way on
            // Vulkan as on OpenGL now: the cloud test T10541 (a texture array filled by copies, three runs in one draw, each
            // its own layer and matrix by gl_VertexID) gives the same pixels on OpenGL and native VULKAN. Joined draws and
            // texture arrays are on on native VULKAN by default again. PS2X_10541_OFF=1: off there, as 9999l
            // port 10545 (Ally run 061, AMD, the elevator check 12-24: with 10541 the hospital elevator showed one flat
            // olive-green picture, no room, no Travis; run 062 with PS2X_10541_OFF=1 normal): 10541 undone until the cause
            // is proven and fixed. Joined draws on native VULKAN only with PS2X_10545_TRY=1 (for tests)
            const char *e10545 = std::getenv("PS2X_10545_TRY");
            const bool off10541 = !(e10545 && e10545[0] == '1');
            if (!off10541)
            {
                std::fprintf(stderr, "[librw draw] port 10541: joined draws and texture arrays on on native VULKAN (PS2X_10545_TRY=1, a test)\n");
                return 1;
            }
            const bool off9999l = e9999l && e9999l[0] && e9999l[0] != '0';
            std::fprintf(stderr, "[librw draw] port 9951: joined draws and texture arrays %s on native VULKAN\n",
                         off9999l ? "on (PS2X_9999L_OFF=1)" : "off (port 9999l: PS2X_9999L_OFF=1 to try them)");
            return off9999l ? 1 : 0;
        }
        if (!gpuRunning10513())
        {
            // port 10807 (12-19: OpenGL to do "the same matches of joins that the vulkan one does. So that they are
            // at the same place"): OPENGL's joined draws with their own values per run (8147 / 8149 / 8150: fire with
            // other textures; 8166 / 9950 / 10109 / 10110: solid props, level pieces, posed pieces) are OFF too, as on
            // VULKAN (9999l). What VULKAN joins stays: alike see-through neighbours (8138, 10106), effects (8164), 2D
            // (8161). PS2X_10807_OFF=1: OPENGL's joins as before. DIRECTX 9's (9952) unchanged
            const char *e10807 = std::getenv("PS2X_10807_OFF");
            const bool off10807 = e10807 && e10807[0] && e10807[0] != '0';
            std::fprintf(stderr, "[librw draw] port 10807: OPENGL joins %s\n",
                         off10807 ? "as before, more than VULKAN (PS2X_10807_OFF=1)" : "only what VULKAN joins (on; PS2X_10807_OFF=1 for the rest)");
            return off10807 ? 1 : 0;
        }
        const char *drv = gpuDriver10513();
        const char *e = std::getenv("PS2X_9951_OFF");
        const bool off = e && e[0] && e[0] != '0';
        const bool vk = drv && std::strcmp(drv, "vulkan") == 0;
        // port 9953 (12-17, first VULKAN run with 9951: Travis drawn as his head only, a T-pose with wrong textures
        // in the middle of the room): VULKAN (OpenGL on SDL_GPU) draws one mesh a draw again, as before 9951, until the
        // joined draws are fixed there. OpenGL keeps them. PS2X_9953_OFF=1: 9951 as built (joined draws on VULKAN)
        const char *e9953 = std::getenv("PS2X_9953_OFF");
        const bool off9953 = !(e9953 && e9953[0] && e9953[0] != '0');
        std::fprintf(stderr, "[librw draw] port 9951: joined draws and texture arrays %s on %s\n",
                     vk && !off && !off9953 ? "on" : off ? "off (PS2X_9951_OFF=1)" : vk ? "off (port 9953: PS2X_9953_OFF=1 to try them)" : "off (not on this renderer)",
                     drv ? drv : "?");
        return vk && !off && !off9953 ? 1 : 0;
    }();
    return ok == 1;
}
// port 9952 (12-17: "a custom texture array for DX9"): DIRECTX 9 (shader model 3) has no texture arrays and no
// vertex number, so 9950 / 9951's joined draws were off there. Now: (1) each corner of a joined draw carries its run
// number as vertex data (in_weights.x, free there: no GPU posing on DIRECTX 9), and a joined draw holds 8 runs (the
// 256 vertex registers); (2) textures of one size are copied into tiles of one atlas texture, and the lit shader reads
// a tile itself: the texel(s) found by the draw's own repeat / clamp / mirror and nearest / smooth, smoothing done by
// hand from the 4 nearest texels (the atlas is read unsmoothed, so a tile never bleeds into the next). The same
// texels; a smoothed pixel can differ by 1/255 from the GPU's own smoothing (its weights are rounded to 8 bits).
// Turns 8149 / 8150 / 8166 / 9950 on for DIRECTX 9. PS2X_9952_OFF=1: one mesh a draw on DIRECTX 9, as before
bool dx9Join9952()
{
    static const int ok = [] {
        const char *drv = gpuDriver10513();
        if (!gpuRunning10513() || !drv || std::strcmp(drv, "direct3d9") != 0)
            return 0;
        const char *e = std::getenv("PS2X_9952_OFF");
        const bool off = e && e[0] && e[0] != '0';
        std::fprintf(stderr, "[librw draw] port 9952: DIRECTX 9 joined draws (run numbers as vertex data, texture atlas) %s\n",
                     off ? "off (PS2X_9952_OFF=1)" : "on");
        return off ? 0 : 1;
    }();
    return ok == 1;
}
int runCap9952() { return dx9Join9952() ? 8 : 16; } // (runs a joined draw holds: PS2X_RUNS in the vertex shader)
// port 9952 (12-17: the 3DS can't spend 64 MB of VRAM on this): the most video memory the joined draws' texture
// arrays / atlases may take, per platform: PS2X_JOIN_VRAM_MB_DEFAULT at build time (PC 64; a small machine sets a few
// MB, or 0), sho_pc.ini-free override PS2X_JOIN_VRAM_MB=<MB>. 0 = none: joins only neighbours with the same texture
// (8166 as it was), no copies at all. The 3DS path later: 0, or a small atlas of only the room's small prop textures
#ifndef PS2X_JOIN_VRAM_MB_DEFAULT
#define PS2X_JOIN_VRAM_MB_DEFAULT 64
#endif
size_t joinVramCap9952()
{
    static const size_t cap = [] {
        long mb = PS2X_JOIN_VRAM_MB_DEFAULT;
        if (const char *e = std::getenv("PS2X_JOIN_VRAM_MB"); e && *e)
            mb = std::strtol(e, nullptr, 10);
        mb = std::max(0L, std::min(mb, 1024L));
        std::fprintf(stderr, "[librw draw] port 9952: joined draws may use up to %ld MB of video memory for texture arrays / atlases%s\n", mb,
                     mb == 0 ? " (none: only neighbours with the same texture join)" : "");
        return static_cast<size_t>(mb) << 20;
    }();
    return cap;
}
std::string atlasFs9952(std::string fs)
{
    const std::string from = "texture(texture0,", to = "ps2xTex9952(texture0,";
    for (size_t at = fs.find(from); at != std::string::npos; at = fs.find(from, at + to.size()))
        fs.replace(at, from.size(), to);
    return "uniform int uArr8147;\n"
           "uniform sampler2D uAtlas9952;\n"
           "uniform vec4 uAtlasTile9952;\n" // tile width / atlas width, tile height / atlas height, tiles a row, 0
           "uniform vec4 uAtlasTex9952;\n"  // texture width, height, 1 = smoothed, 0
           "uniform vec4 uAtlasWrap9952;\n" // u, v: 0 repeat, 1 clamp, 2 mirror
           "in float vLayer8147;\n"
           "float ps2xWrap9952(float i, float n, float m)\n"
           "{\n"
           "    if (m > 1.5) { float r = i - 2.0 * n * floor(i / (2.0 * n)); return r < n ? r : 2.0 * n - 1.0 - r; }\n"
           "    if (m > 0.5) return clamp(i, 0.0, n - 1.0);\n"
           "    return i - n * floor(i / n);\n"
           "}\n"
           "vec4 ps2xTexel9952(vec2 i, vec2 o)\n"
           "{\n"
           "    vec2 w = vec2(ps2xWrap9952(i.x, uAtlasTex9952.x, uAtlasWrap9952.x), ps2xWrap9952(i.y, uAtlasTex9952.y, uAtlasWrap9952.y));\n"
           "    return textureLod(uAtlas9952, o + (w + 0.5) / uAtlasTex9952.xy * uAtlasTile9952.xy, 0.0);\n"
           "}\n"
           "vec4 ps2xTex9952(sampler2D t, vec2 p)\n"
           "{\n"
           "    if (uArr8147 == 0)\n"
           "        return texture(t, p);\n"
           "    float L = floor(vLayer8147 + 0.5);\n"
           "    float row = floor((L + 0.5) / uAtlasTile9952.z);\n"
           "    vec2 o = vec2(L - row * uAtlasTile9952.z, row) * uAtlasTile9952.xy;\n"
           "    if (uAtlasTex9952.z < 0.5)\n"
           "        return ps2xTexel9952(floor(p * uAtlasTex9952.xy), o);\n"
           "    vec2 q = p * uAtlasTex9952.xy - 0.5;\n"
           "    vec2 i = floor(q);\n"
           "    vec2 f = q - i;\n"
           "    return mix(mix(ps2xTexel9952(i, o), ps2xTexel9952(i + vec2(1.0, 0.0), o), f.x),\n"
           "               mix(ps2xTexel9952(i + vec2(0.0, 1.0), o), ps2xTexel9952(i + vec2(1.0, 1.0), o), f.x), f.y);\n"
           "}\n" +
           fs;
}
// port 8147: fire texture atlas (below, by drawList); the lit programs read texture0 through ps2xTex8147
bool arrShader8147();
bool runShader8149();
// port 8148 (TEST ONLY, 12-11: "it shouldn't be as bad as it is"; 6004: the burning house's cutscene spends ~0.9 ms
// of GPU a frame on 95 models / 9,000 triangles): PS2X_8148_FX_PLAIN=1 (play_8148_fxplain.bat) draws every fire / smoke /
// spark mesh (fx_*) as its texture x its colour only -- no lights, torch, fog or light picture -- so one run shows how
// much of that time is the lit shader's work on those pixels and how much is the pixels themselves. The fire looks
// wrong in that test (flat, no fog); never on by default
bool test8148()
{
    static const bool on = [] {
        const char *e = std::getenv("PS2X_8148_FX_PLAIN");
        const bool v = e && e[0] == '1';
        if (v)
            std::fprintf(stderr, "[librw draw] port 8148: TEST: fire / smoke / spark meshes drawn as texture x colour only (PS2X_8148_FX_PLAIN=1)\n");
        return v;
    }();
    return on;
}
constexpr int kArrUnit8147 = 13; // (units 0-3: the preview's; 14 / 15: 5600's)
std::string arrFs8147(std::string fs)
{
    const std::string from = "texture(texture0,", to = "ps2xTex8147(texture0,";
    for (size_t at = fs.find(from); at != std::string::npos; at = fs.find(from, at + to.size()))
        fs.replace(at, from.size(), to);
    return "uniform int uArr8147;\n"
           "uniform sampler2DArray uArrTex8147;\n"
           "flat in int vLayer8147;\n"
           "vec4 ps2xTex8147(sampler2D t, vec2 p) { return uArr8147 != 0 ? texture(uArrTex8147, vec3(p * vec2(1.0 / float(1 << ((vLayer8147 >> 12) & 15)), 1.0 / float(1 << ((vLayer8147 >> 16) & 15))), float(vLayer8147 & 4095))) : texture(t, p); }\n" + // (port 10109: a tiled layer's UV scale)
           fs;
}

// one of the preview's programs on librw: its fragment shader (the text without its #version line: librw's
// declaration comes first) over the vertex shader above; made once
Build5301 *g_capture5301 = nullptr; // port 5301: set while the warm-up asks progReady for a program's texts only
// port 8158 (12-12: "how do we fix the shading? that's definitely on our side"): a draw with cut-out pixels
// (grass, leaves, branches, fences: its texture's alpha can fall under the cut) can't use 8151's depth-first program
// (a thrown-away pixel would have written depth), so the GPU lights every layer of grass in full and then drops the
// hidden ones. Such a solid lit draw is now drawn twice from the same vertices: first into depth only by the scene's
// own program with uDepth8158 = 1 (main() starts with only the cut: texture alpha x corner alpha against the same
// cut as below, nothing else), then by 8151's twin (depth test first) with depth writes off and LEQUAL, so only the
// pixel that wins is lit: the same pixels, the same colours. Only when depth test and writes are on, the depth test
// is LEQUAL, the draw isn't blended and the twin is already built (8152: at boot). OpenGL only (as 8151).
// "[librw draw] port 8158:" every 30 s. PS2X_8158_OFF=1: as before
bool on8158()
{
    static const bool on = []
    {
        // port 8160 (12-12 run on 8158: burning-house cutscene no faster, IGC3 models GPU 1.10-1.16 ms vs 1.02
        // before -- the extra depth pass cost more than it saved): 8158 OFF by default; PS2X_8158_ON=1 for tests
        const char *on8160 = std::getenv("PS2X_8158_ON");
        const char *e = std::getenv("PS2X_8158_OFF");
        const bool off = !(on8160 && on8160[0] == '1') || (e && e[0] && e[0] != '0');
        const bool v = !off && !gpuRunning10513() && !(std::getenv("PS2X_8151_OFF") && std::getenv("PS2X_8151_OFF")[0] &&
                                                         std::getenv("PS2X_8151_OFF")[0] != '0');
        std::fprintf(stderr, "[librw draw] port 8158: cut-out draws (grass, leaves) given depth first, then lit once %s\n",
                     v ? "(on)" : off ? "(off: PS2X_8158_OFF=1)" : "(off: 8151 is off or not this renderer)");
        return v;
    }();
    return on;
}
uint64_t g_pre8158 = 0, g_cand8158 = 0, g_notLequal8158 = 0;
int64_t g_at8158 = 0;
void fs8158(std::string &fs) // (port 8158: the depth-only start of main(), for the scene's lit program only)
{
    const char *need[] = {"uEnvMask", "uSeeThrough", "uAlphaRef", "uCutPart4424", "uCutRange4424", "vColAffine", "in vec4 col;", "in vec2 uv;"};
    for (const char *n : need)
        if (fs.find(n) == std::string::npos)
            return;
    const size_t at = fs.find("void main()\n{\n");
    if (at == std::string::npos || fs.find("void main()\n{\n", at + 1) != std::string::npos)
        return;
    fs.insert(at + std::strlen("void main()\n{\n"),
              "    if (uDepth8158 != 0) // port 8158: depth only, the same cut as below\n"
              "    {\n"
              "#ifndef PS2X_4410_OFF\n"
              "        float a8158 = (uEnvMask != 0 ? 1.0 : texture(texture0, uv).a) * vColAffine.a;\n"
              "#else\n"
              "        float a8158 = (uEnvMask != 0 ? 1.0 : texture(texture0, uv).a) * col.a;\n"
              "#endif\n"
              "#ifndef PS2X_4424_OFF\n"
              "        if (uCutPart4424 != 0) { if (a8158 < uCutRange4424.x || a8158 >= uCutRange4424.y) discard; } else\n"
              "#endif\n"
              "        if (a8158 < (uSeeThrough != 0 ? 1.0 / 255.0 : uAlphaRef >= 0.0 ? uAlphaRef : 0.125)) discard;\n"
              "        finalColor = vec4(0.0);\n"
              "        return;\n"
              "    }\n");
    fs.insert(at, "uniform int uDepth8158;\n");
}

LitShader *progReady(GLuint host, const char *fsText, bool flat = false, const char *vsRaylib = nullptr, bool env4413 = false,
                     bool early8151 = false)
{
    if (plainOnly() || !fsText || !host)
        return nullptr;
    LitShader &L = early8151 ? g_progs8151[host] : env4413 ? g_progs4413[host] : g_progs[host];
    if (!L.shader && !L.failed)
    {
        std::string fs = fsText;
        if (fs.compare(0, 8, "#version") == 0)
            fs.erase(0, fs.find('\n') == std::string::npos ? fs.size() : fs.find('\n') + 1);
        if (char *b10111 = ps2xLitBake10111(fs.c_str(), nullptr)) // port 10111: the start-up switches as constants
        {
            fs = b10111;
            std::free(b10111);
        }
        if (!flat && !env4413 && on8158()) // port 8158 (before 5600's / 8147's texture0 rewrites, so its read is the same)
            fs8158(fs);
        if (pal5600On()) // port 5600: the palette lookup in its texture0 reads
            fs = ps2xPalShader5600(fs.c_str());
        const bool arr8147 = !flat && arrShader8147(); // port 8147: the lit vertex shader's programs (kLitVs)
        if (arr8147)
            fs = arrFs8147(fs);
        const bool run8149 = !flat && runShader8149(); // port 8149: (the vertex shader's runs, without the array too)
        const bool dx9 = !flat && run8149 && dx9Join9952(); // port 9952: DIRECTX 9's atlas reads and run numbers
        if (dx9 && !arr8147)
            fs = atlasFs9952(fs);
        // port 11760: TEXTURE QUALITY SHARP: 8147's texture array reads get it in their helper (the layer's own size); 5600's
        // palette reads and 9952's atlas read texture0 their own way, so the lit shader's outer one is taken out
        { // port 11770: SURFACE DETAIL reads texture0 and its size itself: only where that is the mesh's own texture
            // (8147's arrays, 9952's atlas and 5600's palettes read theirs another way: no surface detail there)
            const std::string call11770 = " ps2xDetailSetup11770(); // port 11770";
            const size_t at11770 = fs.find(call11770);
            if (at11770 != std::string::npos && (arr8147 || dx9 || pal5600On()))
                fs.replace(at11770, call11770.size(), " {} // port 11770 (not for this mesh's reads)");
        }
        if (fs.find("vec2 ps2xSharpUv11760(vec2 sz, vec2 uv)") != std::string::npos)
        {
            const std::string outer11760 = "ps2xSharpUv11760(vec2(textureSize(texture0, 0)), uv)";
            if (arr8147 || dx9 || pal5600On())
                for (size_t at = fs.find(outer11760); at != std::string::npos; at = fs.find(outer11760, at + 2))
                    fs.replace(at, outer11760.size(), "uv");
            if (arr8147)
            {
                const std::string a = "texture(uArrTex8147, vec3(p * vec2(1.0 / float(1 << ((vLayer8147 >> 12) & 15)), 1.0 / float(1 << ((vLayer8147 >> 16) & 15))), float(vLayer8147 & 4095)))";
                const std::string b = "texture(uArrTex8147, vec3(ps2xSharpUv11760(vec2(textureSize(uArrTex8147, 0).xy), p * vec2(1.0 / float(1 << ((vLayer8147 >> 12) & 15)), 1.0 / float(1 << ((vLayer8147 >> 16) & 15)))), float(vLayer8147 & 4095)))";
                const std::string c = ": texture(t, p); }", d = ": texture(t, ps2xSharpUv11760(vec2(textureSize(t, 0)), p)); }";
                const size_t ia = fs.find(a), ic = fs.find(c);
                if (ia != std::string::npos && ic != std::string::npos)
                {
                    fs.replace(fs.find(c), c.size(), d);
                    fs.replace(fs.find(a), a.size(), b);
                    fs.insert(0, "vec2 ps2xSharpUv11760(vec2 sz, vec2 uv);\n");
                }
            }
        }
        if (!flat && test8148()) // port 8148 (test only): fire / smoke / sparks drawn as texture x colour, nothing else
            if (const size_t at8148 = fs.find("void main()\n{\n"); at8148 != std::string::npos)
            {
                fs.insert(at8148 + std::strlen("void main()\n{\n"),
                          "    if (uFx8148 != 0) { vec4 t8148 = texture(texture0, uv) * col; if (t8148.a < 1.0 / 255.0) discard; finalColor = t8148; return; }\n");
                fs.insert(at8148, "uniform int uFx8148;\n");
            }
        if (const char *off4409 = std::getenv("PS2X_4409_OFF"); off4409 && *off4409 == '1' && !flat) // (port 4409)
            fs.insert(0, "#define PS2X_4409_OFF\n");
        if (const char *off9324 = std::getenv("PS2X_9324_OFF"); off9324 && *off9324 == '1' && !flat) // (port 9324)
            fs.insert(0, "#define PS2X_9324_OFF\n");
        if (const char *off9325 = std::getenv("PS2X_9325_OFF"); off9325 && *off9325 == '1' && !flat) // (port 9325)
            fs.insert(0, "#define PS2X_9325_OFF\n");
        if (const char *off4410 = std::getenv("PS2X_4410_OFF"); off4410 && *off4410 == '1' && !flat) // (port 4410)
            fs.insert(0, "#define PS2X_4410_OFF\n");
        if (const char *off4420 = std::getenv("PS2X_4420_OFF"); off4420 && *off4420 == '1' && !flat) // (port 4420)
            fs.insert(0, "#define PS2X_4420_OFF\n");
        if (const char *off4424 = std::getenv("PS2X_4424_OFF"); off4424 && *off4424 == '1' && !flat) // (port 4424)
            fs.insert(0, "#define PS2X_4424_OFF\n");
        if (const char *off4426 = std::getenv("PS2X_4426_OFF"); off4426 && *off4426 == '1') // (port 4426: both shaders)
            fs.insert(0, "#define PS2X_4426_OFF\n");
        if (const char *off4427 = std::getenv("PS2X_4427_OFF"); off4427 && *off4427 == '1') // (port 4427)
            fs.insert(0, "#define PS2X_4427_OFF\n");
        if (const char *off8139 = std::getenv("PS2X_8139_OFF"); off8139 && *off8139 == '1') // (port 8139)
            fs.insert(0, "#define PS2X_8139_OFF\n");
        if (!(std::getenv("PS2X_10103_ON") && *std::getenv("PS2X_10103_ON") == '1') ||
            (std::getenv("PS2X_10103_OFF") && *std::getenv("PS2X_10103_OFF") == '1')) // (port 10103; port 10104: off unless PS2X_10103_ON=1)
            fs.insert(0, "#define PS2X_10103_OFF\n");
        if (const char *off10107 = std::getenv("PS2X_10107_OFF"); off10107 && *off10107 == '1') // (port 10107)
            fs.insert(0, "#define PS2X_10107_OFF\n");
        if (env4413 && !flat) // (port 4413)
            fs.insert(0, "#define PS2X_ENV_PASS_4413\n");
        if (early8151 && !flat) // (port 8151: only used for draws none of whose pixels can be thrown away)
            fs.insert(0, "#extension GL_ARB_shader_image_load_store : enable\n#ifdef GL_ARB_shader_image_load_store\nlayout(early_fragment_tests) in;\n#endif\n");
        if (flat && vsRaylib) // (port 2106)
            L.vsText = adaptRaylibVs(vsRaylib);
        const char *e4426 = std::getenv("PS2X_4426_OFF"); // (port 4426: in the vertex shader too)
        const char *e4427 = std::getenv("PS2X_4427_OFF"); // (port 4427)
        const char *vs[] = {gl3::shaderDecl, (e4426 && *e4426 == '1') ? "#define PS2X_4426_OFF\n" : "",
                            (e4427 && *e4427 == '1') ? "#define PS2X_4427_OFF\n" : "", skinDefine8111(), // (port 8111)
                            (arr8147 || run8149) ? "#define PS2X_ARR_8147\n" : "", // (port 8147, 8149)
                            dx9 ? "#define PS2X_RUNS 8\n#define PS2X_RUN_ATTR_9952\n" : "", // (port 9952)
                            gl3::header_vert_src,
                            !flat && on8158() ? "invariant gl_Position; // port 8158: both passes put each corner at the same depth\n" : "",
                            !L.vsText.empty() ? L.vsText.c_str() : flat ? kFlatVs : kLitVs, nullptr};
        const char *fsv[] = {gl3::shaderDecl, fs.c_str(), nullptr};
        if (g_capture5301) // port 5301: the warm-up only wants the texts, for the helper thread
        {
            for (const char **q = vs; *q; ++q)
                g_capture5301->vs.push_back(*q);
            for (const char **q = fsv; *q; ++q)
                g_capture5301->fs.push_back(*q);
            return nullptr;
        }
        const auto t2174 = std::chrono::steady_clock::now(); // port 2174: how long each one takes to build
        g_kept9321 = false; // (port 9321)
        g_linkMs9321 = g_wrapMs9321 = -1.0;
        L.shader = take5301(host, early8151 ? 2 : env4413 ? 1 : 0); // (port 5301: made on the helper thread at boot; 8152: 8151's too)
        if (!L.shader)
            L.shader = createShader4438(vs, fsv); // (port 4438: from the disk cache when it can)
        L.failed = L.shader == nullptr;
        std::fprintf(stderr, "[librw draw] port 2174: the preview's program %u built again on librw in %.0f ms (port 9321: %s %.1f ms, wrap %.1f ms)\n", host,
                     std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t2174).count(),
                     g_kept9321 ? "kept program from the list" : "built (disk binary or text)", g_linkMs9321, g_wrapMs9321);
        if (L.failed)
        {
            std::fprintf(stderr, "[librw draw] a shader of the preview's (program %u) didn't build on librw: raylib's drawing kept for it\n", host);
            return nullptr;
        }
        const GLuint p = L.shader->program;
        L.shader->use();
        const char *samplers[4] = {"texture0", "texture1", "texture2", "texture3"};
        for (int i = 0; i < 4; ++i)
            glUniform1i(glGetUniformLocation(p, samplers[i]), i);
        if (const GLint l = glGetUniformLocation(p, "uPs2xIdx5600"); l >= 0) // port 5600: the indices' and palette's units
            glUniform1i(l, kPalUnitIdx5600);
        if (const GLint l = glGetUniformLocation(p, "uPs2xPal5600"); l >= 0)
            glUniform1i(l, kPalUnitPal5600);
        auto loc = [&](const char *n) { return glGetUniformLocation(p, n); };
        L.uPrelit = loc("uPrelit");
        L.uEnvMask = loc("uEnvMask");
        L.uMask = loc("uMask");
        L.uSkin8111 = loc("uSkin8111"); // port 8111
        L.uArr8147 = loc("uArr8147"); // port 8147
        L.uFx8148 = loc("uFx8148"); // port 8148 (test only)
        L.uDepth8158 = loc("uDepth8158"); // port 8158
        L.uRuns8147 = loc("uRuns8147[0]");
        L.uRunCount8147 = loc("uRunCount8147");
        L.uVals8149 = loc("uVals8149"); // port 8149
        L.uRunOn8149 = loc("uRunOn8149[0]");
        L.uRunUvU8149 = loc("uRunUvU8149[0]");
        L.uRunUvV8149 = loc("uRunUvV8149[0]");
        L.uRunMat8149 = loc("uRunMat8149[0]");
        L.uWorlds8150 = loc("uWorlds8150"); // port 8150
        L.uRunW8150 = loc("uRunW8150[0]");
        if (const GLint l = loc("uArrTex8147"); l >= 0)
            glUniform1i(l, kArrUnit8147);
        if (const GLint l = loc("uAtlas9952"); l >= 0) // port 9952: the atlas on 8147's unit (DIRECTX 9 has no arrays)
            glUniform1i(l, kArrUnit8147);
        L.uAtlasTile9952 = loc("uAtlasTile9952");
        L.uAtlasTex9952 = loc("uAtlasTex9952");
        L.uAtlasWrap9952 = loc("uAtlasWrap9952");
        L.uBones8111 = loc("uBones8111");
        L.uSelf = loc("uTorchSelf");
        L.uLightPic = loc("uLightPic");
        L.uSpotBoth7209 = loc("uSpotBoth7209"); // port 7209
        L.uSeeThrough = loc("uSeeThrough");
        L.uGlass = loc("uGlassTorch");
        L.uMatOn = loc("uMatOn");
        L.uMatColor = loc("uMatColor");
        L.uUvOn = loc("uUvOn");
        L.uUvU = loc("uUvU");
        L.uUvV = loc("uUvV");
        L.uAlphaRef = loc("uAlphaRef");
        L.uCutPart4424 = loc("uCutPart4424"); // port 4424
        L.uGloss11720 = loc("uGloss11720"); // port 11720
        L.uPspLights4427 = loc("uPspLights4427"); // port 4427
        L.uCutRange4424 = loc("uCutRange4424");
        L.uFog = loc("uFog");
        L.uFogColor = loc("uFogColor");
        L.uRawTex = loc("uPs2xRawTex");
        L.uMvp = !L.vsText.empty() ? loc("mvp") : -1;
        L.uEnvCoef = loc("uEnvCoef4413"); // (port 4413)
        L.uEnvRight = loc("uEnvRight4413");
        L.uEnvUp = loc("uEnvUp4413");
        L.uEnvFba = loc("uEnvFba4413");
    }
    if (!L.shader)
        return nullptr;
    if (!L.mapped) // which uniforms to copy, by name
    {
        L.mapped = true;
        GLint n = 0;
        glGetProgramiv(host, GL_ACTIVE_UNIFORMS, &n);
        for (GLint i = 0; i < n; ++i)
        {
            char name[128];
            GLint size = 0;
            GLenum type = 0;
            glGetActiveUniform(host, static_cast<GLuint>(i), sizeof name, nullptr, &size, &type, name);
            if (type == GL_SAMPLER_2D) // (port 2106: where each of raylib's samplers is in ours)
            {
                const GLint h = glGetUniformLocation(host, name), m = glGetUniformLocation(L.shader->program, name);
                if (h >= 0 && m >= 0)
                    L.samplerHostToMine[h] = m;
                continue;
            }
            if (std::strstr(name, "5600") != nullptr) // port 5600: set per draw (palApply5600), not copied
                continue;
            std::string base = name;
            if (base.size() > 3 && base.compare(base.size() - 3, 3, "[0]") == 0)
                base.erase(base.size() - 3);
            for (GLint k = 0; k < size; ++k)
            {
                const std::string nm = size > 1 ? base + "[" + std::to_string(k) + "]" : base;
                const GLint h = glGetUniformLocation(host, nm.c_str());
                const GLint m = glGetUniformLocation(L.shader->program, nm.c_str());
                if (h >= 0 && m >= 0)
                {
                    L.copies.push_back({h, m, type});
                    L.hostToMine[h] = m;
                }
            }
        }
        std::fprintf(stderr, "[librw draw] the preview's program %u on librw: %zu uniform values follow it\n", host, L.copies.size());
    }
    return &L;
}

GLuint g_host8151 = 0; // port 8151: this scene's preview program and its fragment shader's text
const char *g_fs8151 = nullptr;
uint64_t g_scene8151 = 0;
LitShader *g_litProg8154 = nullptr; // port 8154: this scene's own lit program (the only one 8151 may stand in for)
bool litReady(const Ps2xLibrwDrawScene &scene)
{
    static bool said = false;
    g_host8151 = scene.hostProgram;
    g_fs8151 = scene.fragmentShader;
    ++g_scene8151;
    g_cur = progReady(scene.hostProgram, scene.fragmentShader);
    g_litProg8154 = g_cur; // port 8154
    if (g_cur && !said)
    {
        said = true;
        std::fprintf(stderr, "[librw draw] port 2103: the levels and models lit by the game's lights, torch and fog\n");
    }
    return g_cur != nullptr;
}

// port 10544 (12-23/24, DIRECTX 9: Travis invisible in the boss fights and torch rooms, the mother see-through
// or gone; 10540 / 10543, Ally runs 057 / 058: his draws' u_world all zero on DIRECTX 9, the identity on OpenGL): our
// copies of values into a lit program (copyAll from the preview's program, 8151's early twin, 8162's light picture
// twin, and the matrices of 2104's slots) also copy u_world, behind librw's back. librw sends u_world only when its
// own value changed since it last sent it into that program (gl3::Shader::serialNums), so a copied-in u_world stays
// until the world changes. The preview's program holds the identity on OpenGL (no harm there), all zero on DIRECTX 9
// (nothing there sets it), so every mesh with the same world as before the copy (posed characters: the identity) went
// out with a zero matrix: no pixels. Now after each such copy librw's record for u_world in that program is marked
// unsent, so the next draw sends librw's own (right) u_world again; every renderer the same. PS2X_10544_OFF=1: as before
void forgetWorld10544(gl3::Shader *sh)
{
    static const bool off = [] {
        const char *e = std::getenv("PS2X_10544_OFF");
        const bool v = e && e[0] == '1';
        std::fprintf(stderr, "[librw draw] port 10544: copied values never leave a lit program's world matrix behind %s\n", v ? "(off: PS2X_10544_OFF=1)" : "(on)");
        return v;
    }();
    static const int uw = gl3::findUniform("u_world");
    if (!off && sh && uw >= 0 && uw < sh->numUniforms)
        sh->serialNums[uw] = ~0u;
    // port 11608 (12-25: the whole screen "white static" in the PSP elevator; 12612, Ally runs 131 / 132: with
    // PSP TRAVIS MODEL on, every lit draw of the lift ride had u_view ALL ZERO in program 46, the identity with it
    // off): the copies above copy u_view and u_proj too, and librw resends those only when its camera's own value
    // changes. The lift ride's camera stands still, so a zero u_view copied in once stayed: every corner of the room
    // and of Travis went to one point and only the full-screen passes (the grain over the clear) were left. Rooms whose
    // camera moves had it put right at the next frame. Now u_view and u_proj are marked unsent after a copy too, so
    // librw's own (right) ones go out with the next draw; every renderer the same. PS2X_11608_OFF=1: only u_world (10544)
    static const bool off11608 = [] {
        const char *e = std::getenv("PS2X_11608_OFF");
        const bool v = e && e[0] == '1';
        std::fprintf(stderr, "[librw draw] port 11608: copied values never leave a lit program's camera matrices behind %s\n", v ? "(off: PS2X_11608_OFF=1)" : "(on)");
        return v;
    }();
    static const int uv11608 = gl3::findUniform("u_view"), up11608 = gl3::findUniform("u_proj");
    if (!off11608 && sh)
        for (int u : {uv11608, up11608})
            if (u >= 0 && u < sh->numUniforms)
                sh->serialNums[u] = ~0u;
}

// every value as the preview's program holds it now (ours is made current)
void copyAll(LitShader &L, GLuint host)
{
    L.shader->use();
    for (const LitShader::Copy &c : L.copies)
    {
        float f[16];
        GLint iv[4];
        switch (c.type)
        {
        case GL_FLOAT: glGetUniformfv(host, c.host, f); glUniform1fv(c.mine, 1, f); break;
        case GL_FLOAT_VEC2: glGetUniformfv(host, c.host, f); glUniform2fv(c.mine, 1, f); break;
        case GL_FLOAT_VEC3: glGetUniformfv(host, c.host, f); glUniform3fv(c.mine, 1, f); break;
        case GL_FLOAT_VEC4: glGetUniformfv(host, c.host, f); glUniform4fv(c.mine, 1, f); break;
        case GL_FLOAT_MAT4: glGetUniformfv(host, c.host, f); glUniformMatrix4fv(c.mine, 1, GL_FALSE, f); break;
        case GL_INT: case GL_BOOL: glGetUniformiv(host, c.host, iv); glUniform1iv(c.mine, 1, iv); break;
        case GL_INT_VEC2: glGetUniformiv(host, c.host, iv); glUniform2iv(c.mine, 1, iv); break;
        case GL_INT_VEC3: glGetUniformiv(host, c.host, iv); glUniform3iv(c.mine, 1, iv); break;
        case GL_INT_VEC4: glGetUniformiv(host, c.host, iv); glUniform4iv(c.mine, 1, iv); break;
        default: break;
        }
    }
    forgetWorld10544(L.shader); // port 10544
    for (auto &s : L.slots)
        s.second.dirty = false;
    L.fullCopy = false;
}
void litCopyFrame(GLuint host) { copyAll(*g_cur, host); }

// port 2104: the values set since (ours is current)
void applySlots(LitShader &L)
{
    for (auto &kv : L.slots)
    {
        LitShader::Slot &s = kv.second;
        if (!s.dirty)
            continue;
        s.dirty = false;
        const float *f = reinterpret_cast<const float *>(s.data.data());
        const GLint *iv = reinterpret_cast<const GLint *>(s.data.data());
        switch (s.type)
        {
        case 0: glUniform1fv(s.mine, s.count, f); break;
        case 1: glUniform2fv(s.mine, s.count, f); break;
        case 2: glUniform3fv(s.mine, s.count, f); break;
        case 3: glUniform4fv(s.mine, s.count, f); break;
        case 4: glUniform1iv(s.mine, s.count, iv); break;
        case 5: glUniform2iv(s.mine, s.count, iv); break;
        case 6: glUniform3iv(s.mine, s.count, iv); break;
        case 7: glUniform4iv(s.mine, s.count, iv); break;
        case 100: glUniformMatrix4fv(s.mine, s.count, GL_FALSE, f); break;
        default: break;
        }
        if (s.type == 100)
            forgetWorld10544(L.shader); // port 10544
    }
}

int g_pspLights4427 = 0; // port 4427: the scene's (set as each scene is drawn)
void litSet(const DrawParams &d) // (our program is current: im3d::Transform made it so)
{
    glUniform1i(g_cur->uPrelit, d.prelit);
    glUniform1i(g_cur->uEnvMask, d.envMask);
    glUniform1i(g_cur->uMask, d.mask);
    glUniform1i(g_cur->uSelf, d.self);
    glUniform1i(g_cur->uLightPic, d.lightPic);
    if (g_cur->uSpotBoth7209 >= 0)
        glUniform1i(g_cur->uSpotBoth7209, d.spotBoth7209); // port 7209
    glUniform1i(g_cur->uSeeThrough, d.seeThrough);
    glUniform1i(g_cur->uGlass, d.glass);
    glUniform1i(g_cur->uMatOn, d.matOn);
    glUniform4fv(g_cur->uMatColor, 1, d.mat);
    glUniform1i(g_cur->uUvOn, d.uvOn);
    glUniform3fv(g_cur->uUvU, 1, d.uvU);
    glUniform3fv(g_cur->uUvV, 1, d.uvV);
    glUniform1f(g_cur->uAlphaRef, d.alphaRef);
    if (g_cur->uPspLights4427 >= 0) // port 4427
        glUniform1i(g_cur->uPspLights4427, g_pspLights4427);
    if (g_cur->uCutPart4424 >= 0) // port 4424
        glUniform1i(g_cur->uCutPart4424, d.cutPart4424);
    if (g_cur->uGloss11720 >= 0) // port 11720
        glUniform1i(g_cur->uGloss11720, d.gloss11720);
    if (g_cur->uCutRange4424 >= 0)
        glUniform2f(g_cur->uCutRange4424, d.cutLo4424, d.cutHi4424);
    glUniform4fv(g_cur->uFog, 1, d.fog);
    glUniform3fv(g_cur->uFogColor, 1, d.fogColour);
}
// port 12905 (log only, in its measured moments): how many of litSet's calls send the same value as that program's last
// draw did (calls a values cache would leave out). Counts only; sends nothing
void values12905(const DrawParams &d)
{
    static std::unordered_map<const void *, DrawParams> s_last;
    auto it = s_last.find(g_cur);
    const DrawParams *p = it != s_last.end() ? &it->second : nullptr;
    int total = 0, same = 0;
    auto f = [&](bool eq) { ++total; same += eq ? 1 : 0; };
    auto fv = [&](const float *a, const float *b, size_t k) { f(p && std::memcmp(a, b, k * sizeof(float)) == 0); };
    f(p && p->prelit == d.prelit);
    f(p && p->envMask == d.envMask);
    f(p && p->mask == d.mask);
    f(p && p->self == d.self);
    f(p && p->lightPic == d.lightPic);
    if (g_cur->uSpotBoth7209 >= 0)
        f(p && p->spotBoth7209 == d.spotBoth7209);
    f(p && p->seeThrough == d.seeThrough);
    f(p && p->glass == d.glass);
    f(p && p->matOn == d.matOn);
    fv(d.mat, p ? p->mat : d.mat, 4u);
    f(p && p->uvOn == d.uvOn);
    fv(d.uvU, p ? p->uvU : d.uvU, 3u);
    fv(d.uvV, p ? p->uvV : d.uvV, 3u);
    f(p && p->alphaRef == d.alphaRef);
    if (g_cur->uPspLights4427 >= 0)
        f(p != nullptr); // (the same global every draw)
    if (g_cur->uCutPart4424 >= 0)
        f(p && p->cutPart4424 == d.cutPart4424);
    if (g_cur->uGloss11720 >= 0)
        f(p && p->gloss11720 == d.gloss11720);
    if (g_cur->uCutRange4424 >= 0)
        f(p && p->cutLo4424 == d.cutLo4424 && p->cutHi4424 == d.cutHi4424);
    fv(d.fog, p ? p->fog : d.fog, 4u);
    fv(d.fogColour, p ? p->fogColour : d.fogColour, 3u);
    s_last[g_cur] = d;
    ps2xSplit12905Values(total, same);
}

// ---- drawing one triangle list
std::vector<gl3::Im3DVertex> g_verts;

// port 12612 (the PSP elevator's olive screen, 12-25; test step only): 12609 showed every lit draw of the checked
// frame landing nowhere, without the depth test too, with the right camera. So in a draw check frame the first lit draws
// write, after drawing, the matrices the program really held for them (u_proj, u_view, u_world as the program has
// them now) and what we meant to send (the world given, null: librw's own), into the check file. PS2X_12612_OFF=1: not
void note12612(const char *where, const std::string &tex, size_t count, const Matrix *world)
{
    static const bool off = [] {
        const char *e = std::getenv("PS2X_12612_OFF");
        return e && e[0] == '1';
    }();
    static bool was = false;
    static int n = 0;
    const bool now = !off && ps2xRecChecking12609() != 0;
    if (now && !was)
        n = 0;
    was = now;
    if (!now || n >= 8)
        return;
    ++n;
    GLint prog = 0;
    glGetIntegerv(GL_CURRENT_PROGRAM, &prog);
    char line[1400];
    int k = std::snprintf(line, sizeof line, "  12612 %s draw %d: tex %s, %zu corners, program %d", where, n, tex.empty() ? "(none)" : tex.c_str(), count, prog);
    for (const char *name : {"u_proj", "u_view", "u_world"})
    {
        const GLint loc = prog ? glGetUniformLocation(static_cast<GLuint>(prog), name) : -1;
        float f[16] = {};
        if (loc >= 0)
            glGetUniformfv(static_cast<GLuint>(prog), loc, f);
        if (k > 0 && k < static_cast<int>(sizeof line))
            k += std::snprintf(line + k, sizeof line - static_cast<size_t>(k), loc < 0 ? "; %s none" : "; %s", name);
        if (loc >= 0)
            for (int i = 0; i < 16 && k > 0 && k < static_cast<int>(sizeof line); ++i)
                k += std::snprintf(line + k, sizeof line - static_cast<size_t>(k), " %.3g", f[i]);
    }
    if (world && k > 0 && k < static_cast<int>(sizeof line))
        std::snprintf(line + k, sizeof line - static_cast<size_t>(k), "; world given: right %.3g %.3g %.3g up %.3g %.3g %.3g at %.3g %.3g %.3g pos %.3g %.3g %.3g",
                      world->right.x, world->right.y, world->right.z, world->up.x, world->up.y, world->up.z, world->at.x, world->at.y, world->at.z,
                      world->pos.x, world->pos.y, world->pos.z);
    else if (k > 0 && k < static_cast<int>(sizeof line))
        std::snprintf(line + k, sizeof line - static_cast<size_t>(k), "; world given: none (librw's own)");
    ps2xRecCheckNote12609(line);
}
// port 8111: the skinned mesh drawList draws now (null: none): its per-vertex bones + weights, and the bones
const std::vector<float> *g_skinAttr8111 = nullptr;
const std::vector<float> *g_skinBones8111 = nullptr;
struct SkinVbo8111
{
    GLuint vbo = 0;
    size_t bytes = 0;
    int64_t usedMs = 0;
};
std::unordered_map<const void *, SkinVbo8111> g_skinVbo8111;
uint64_t g_skinDraws8111 = 0, g_skinVboMade8111 = 0;
int64_t nowMs8111()
{
    return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
}
// the bones and this chunk's bones + weights (the program is current); false: not posed here
// (port 8113: L = the program drawn with; null: g_cur, drawList's)
bool skinChunk8111(size_t start, size_t count, LitShader *L = nullptr)
{
    LitShader *const cur = L ? L : g_cur;
    if (!g_skinAttr8111 || !g_skinBones8111 || !cur || cur->uSkin8111 < 0 || cur->uBones8111 < 0 ||
        g_skinAttr8111->size() < (start + count) * 8u)
        return false;
    const int64_t now = nowMs8111();
    SkinVbo8111 &s = g_skinVbo8111[g_skinAttr8111];
    GLint before = 0;
    glGetIntegerv(GL_ARRAY_BUFFER_BINDING, &before);
    if (!s.vbo)
    {
        glGenBuffers(1, &s.vbo);
        if (!s.vbo)
            return false;
        glBindBuffer(GL_ARRAY_BUFFER, s.vbo);
        s.bytes = g_skinAttr8111->size() * sizeof(float);
        glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(s.bytes), g_skinAttr8111->data(), GL_STATIC_DRAW);
        ++g_skinVboMade8111;
    }
    else
        glBindBuffer(GL_ARRAY_BUFFER, s.vbo);
    s.usedMs = now;
    const uintptr_t at = start * 8u * sizeof(float);
    glVertexAttribPointer(4, 4, GL_FLOAT, GL_FALSE, 8 * sizeof(float), reinterpret_cast<const void *>(at)); // in_indices
    glVertexAttribPointer(3, 4, GL_FLOAT, GL_FALSE, 8 * sizeof(float), reinterpret_cast<const void *>(at + 4u * sizeof(float))); // in_weights
    glEnableVertexAttribArray(3);
    glEnableVertexAttribArray(4);
    glBindBuffer(GL_ARRAY_BUFFER, static_cast<GLuint>(before));
    glUniform4fv(cur->uBones8111, static_cast<GLsizei>(g_skinBones8111->size() / 4u), g_skinBones8111->data());
    glUniform1i(cur->uSkin8111, 1);
    ++g_skinDraws8111;
    return true;
}
void skinDone8111(LitShader *L = nullptr)
{
    LitShader *const cur = L ? L : g_cur;
    glDisableVertexAttribArray(3);
    glDisableVertexAttribArray(4);
    if (cur && cur->uSkin8111 >= 0)
        glUniform1i(cur->uSkin8111, 0);
}
// port 8113 (12-10: GPU posing "should still be done"; the torch map, its silhouettes and the item viewer still
// took each character's CPU pose and sent it to the GPU for every draw, every picture): those draws pose on the GPU
// too, from the bind pose kept there (6000), when 8111 / 8112 can. Log "[librw draw] port 8113" every 30 s.
// PS2X_8113_OFF=1: the CPU's pose, as before
bool on8113Draw()
{
    static const bool v = []
    {
        const char *e = std::getenv("PS2X_8113_OFF");
        const bool off = e && e[0] && e[0] != '0';
        if (off)
            std::fprintf(stderr, "[librw draw] port 8113: torch map / item viewer GPU posing off (PS2X_8113_OFF=1)\n");
        return !off;
    }();
    return v;
}
uint64_t g_hostSkin8113 = 0, g_hostCpu8113 = 0;
int64_t g_hostLog8113 = 0;
void tidy8111()
{
    static int64_t s_last = 0, s_log = 0;
    const int64_t now = nowMs8111();
    if (now - s_last < 1000)
        return;
    s_last = now;
    for (auto it = g_skinVbo8111.begin(); it != g_skinVbo8111.end();)
        if (now - it->second.usedMs > 5000)
        {
            glDeleteBuffers(1, &it->second.vbo);
            it = g_skinVbo8111.erase(it);
        }
        else
            ++it;
    if (s_log == 0)
        s_log = now;
    else if (now - s_log >= 30000)
    {
        s_log = now;
        std::fprintf(stderr, "[librw draw] port 8111: last 30 s: %llu character pieces posed on the GPU; %zu bone buffers kept (%llu made)\n",
                     static_cast<unsigned long long>(g_skinDraws8111), g_skinVbo8111.size(), static_cast<unsigned long long>(g_skinVboMade8111));
        g_skinDraws8111 = g_skinVboMade8111 = 0;
    }
}
constexpr size_t kChunk = 9999; // (librw's im3d buffer holds 10,000; whole triangles)

// port 6000: LEVELS AND STILL MODELS KEPT ON THE GPU. Every librw draw of a level or model went through librw's immediate
// 3D: each frame every vertex was written again into a list (position, normal, colour, uv), then uploaded into librw's
// one im3d buffer (glBufferData + glBufferSubData), for the main picture and again for the torch map and the light
// picture. The levels and still models give the same vertices every frame. Now each chunk's vertices are kept in a GPU
// buffer of their own and drawn from it with librw's own im3d code (ps2xIm3DTransformKept6000: im3DTransform without
// the upload, cmake/LibrwGl3.cmake), so the same shader, the same attributes, the same draw: the picture is the same.
// Only still lists are kept (a level's, a model that isn't posed; not a posed character, the effects or the 2D). Their
// vertices are checked once a window frame (ps2xLibrwFrame6000) with a 64-bit sum of the arrays they come from
// (positions, normals, colours, uvs; the material colour is part of the key), so a list drawn in the torch map, the
// light picture and the main picture is checked once and drawn three times from the GPU; a change fills the buffer
// again. A list that changes 3 checks in a row is drawn the old way for 3 s; lists under 48 vertices always the old
// way. Buffers not drawn for 5 s are freed; at most 192 MB kept (then the old way). Log every 30 s: "[librw draw] port
// 6000:". PS2X_6000_OFF=1: every draw uploads its vertices, as before.
bool off6000()
{
    static const bool v = [] { const char *e = std::getenv("PS2X_6000_OFF"); return e && e[0] == '1'; }();
    return v;
}
// (port 6000) a 64-bit sum of a byte array, made for speed: XXH3's way (64-byte stripes, each 8 bytes further into a
// 192-byte key, every 1024 bytes the lanes scrambled), with SSE2 where there is SSE2 (every x86-64 CPU), else plain C++
struct Key6000Bytes
{
    alignas(16) unsigned char b[192];
    Key6000Bytes()
    {
        uint64_t x = 0x6000ull;
        for (int i = 0; i < 192; i += 8)
        {
            x += 0x9E3779B97F4A7C15ull; // (splitmix64)
            uint64_t z = x;
            z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
            z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
            z ^= z >> 31;
            std::memcpy(b + i, &z, 8);
        }
    }
};
const Key6000Bytes &key6000()
{
    static const Key6000Bytes k;
    return k;
}
uint64_t mix6000(uint64_t h)
{
    h ^= h >> 33;
    h *= 0xFF51AFD7ED558CCDull;
    h ^= h >> 33;
    h *= 0xC4CEB9FE1A85EC53ull;
    h ^= h >> 33;
    return h;
}
uint64_t bytes6000(const unsigned char *p, size_t n)
{
    const unsigned char *key = key6000().b;
    uint64_t h = 0x27D4EB2F165667C5ull ^ (static_cast<uint64_t>(n) * 0x9E3779B97F4A7C15ull);
    size_t i = 0;
    if (n >= 64u)
    {
#if defined(__SSE2__) || defined(_M_X64) || (defined(_M_IX86_FP) && _M_IX86_FP >= 2)
        __m128i acc[4] = {_mm_set1_epi64x(0x3C6EF372FE94F82Bll), _mm_set1_epi64x(0x6A09E667F3BCC908ll),
                          _mm_set1_epi64x(static_cast<long long>(0xBB67AE8584CAA73Bull)), _mm_set1_epi64x(0x510E527FADE682D1ll)};
        const __m128i prime = _mm_set1_epi32(static_cast<int>(0x9E3779B1u));
        size_t stripe = 0;
        for (; i + 64u <= n; i += 64u)
        {
            const unsigned char *k = key + stripe * 8u;
            for (int l = 0; l < 4; ++l)
            {
                const __m128i d = _mm_loadu_si128(reinterpret_cast<const __m128i *>(p + i + 16u * static_cast<size_t>(l)));
                const __m128i dk = _mm_xor_si128(d, _mm_loadu_si128(reinterpret_cast<const __m128i *>(k + 16 * l)));
                const __m128i prod = _mm_mul_epu32(dk, _mm_shuffle_epi32(dk, _MM_SHUFFLE(0, 3, 0, 1)));
                acc[l] = _mm_add_epi64(acc[l], _mm_add_epi64(_mm_shuffle_epi32(d, _MM_SHUFFLE(1, 0, 3, 2)), prod));
            }
            if (++stripe == 16u) // (1024 bytes: the lanes scrambled, so where a value sits counts)
            {
                stripe = 0;
                for (int l = 0; l < 4; ++l)
                {
                    __m128i a = _mm_xor_si128(acc[l], _mm_srli_epi64(acc[l], 47));
                    a = _mm_xor_si128(a, _mm_loadu_si128(reinterpret_cast<const __m128i *>(key + 128 + 16 * l)));
                    const __m128i lo = _mm_mul_epu32(a, prime);
                    const __m128i hi = _mm_mul_epu32(_mm_srli_epi64(a, 32), prime);
                    acc[l] = _mm_add_epi64(lo, _mm_slli_epi64(hi, 32));
                }
            }
        }
        alignas(16) uint64_t lanes[8];
        for (int l = 0; l < 4; ++l)
            _mm_store_si128(reinterpret_cast<__m128i *>(lanes + 2 * l), acc[l]);
#else
        uint64_t lanes[8] = {0x3C6EF372FE94F82Bull, 0x3C6EF372FE94F82Bull, 0x6A09E667F3BCC908ull, 0x6A09E667F3BCC908ull,
                             0xBB67AE8584CAA73Bull, 0xBB67AE8584CAA73Bull, 0x510E527FADE682D1ull, 0x510E527FADE682D1ull};
        size_t stripe = 0;
        for (; i + 64u <= n; i += 64u)
        {
            const unsigned char *k = key + stripe * 8u;
            uint64_t d[8], kk[8];
            std::memcpy(d, p + i, 64);
            std::memcpy(kk, k, 64);
            for (int l = 0; l < 8; ++l)
            {
                const uint64_t dk = d[l] ^ kk[l];
                lanes[l] += d[l ^ 1] + (dk & 0xFFFFFFFFull) * (dk >> 32);
            }
            if (++stripe == 16u)
            {
                stripe = 0;
                for (int l = 0; l < 8; ++l)
                {
                    uint64_t ke;
                    std::memcpy(&ke, key + 128 + 8 * l, 8);
                    const uint64_t a = lanes[l] ^ (lanes[l] >> 47) ^ ke;
                    lanes[l] = a * 0x9E3779B1ull;
                }
            }
        }
#endif
        for (int l = 0; l < 8; ++l)
            h = mix6000(h ^ (lanes[l] + static_cast<uint64_t>(l) * 0x9E3779B97F4A7C15ull));
    }
    for (; i + 8u <= n; i += 8u)
    {
        uint64_t w;
        std::memcpy(&w, p + i, 8);
        h = mix6000(h ^ w);
    }
    if (i < n)
    {
        uint64_t w = 0;
        std::memcpy(&w, p + i, n - i);
        h = mix6000(h ^ w ^ (static_cast<uint64_t>(n - i) << 56));
    }
    return h;
}
struct Sum6000
{
    uint64_t h = 0x6000600060006000ull;
    void add(const void *data, size_t n) { h = mix6000(h ^ ((data && n ? bytes6000(static_cast<const unsigned char *>(data), n) : 0x5EEDull) + n)); }
};
struct Key6000
{
    const void *list = nullptr;
    size_t start = 0, count = 0;
    uint32_t colour = 0;
    bool operator==(const Key6000 &o) const { return list == o.list && start == o.start && count == o.count && colour == o.colour; }
};
struct KeyHash6000
{
    size_t operator()(const Key6000 &k) const
    {
        uint64_t x = reinterpret_cast<uintptr_t>(k.list) ^ (static_cast<uint64_t>(k.start) << 20) ^ (static_cast<uint64_t>(k.count) << 40) ^ k.colour;
        x ^= x >> 31;
        x *= 0x9E3779B97F4A7C15ull;
        return static_cast<size_t>(x ^ (x >> 29));
    }
};
struct Kept6000
{
    GLuint vbo = 0;
    uint64_t sum = 0;
    size_t bytes = 0;
    int64_t usedMs = 0, oldWayUntilMs = 0;
    int changes = 0;          // checks in a row its vertices changed
    uint64_t checkedAt = 0;   // the window frame its sum was last checked (g_frame6000)
    uint64_t serial8102 = ~0ull, sample8102 = 0; // port 8102: the bridge's serial at its last full check, and a few of its vertices
    uint64_t pose8110 = 0; // port 8110: the pose number its vertices were last filled from (0: none)
};
uint64_t g_pose8110 = 0; // port 8110: the pose number of the posed model drawList is drawing now (0: not known)
uint64_t g_poseHits8110 = 0;
bool on8110Draw()
{
    static const bool v = [] { const char *e = std::getenv("PS2X_8110_OFF"); return !(e && e[0] && e[0] != '0'); }();
    return v;
}
uint64_t g_frame6000 = 1; // (ps2xLibrwFrame6000: once a window frame)
std::unordered_map<Key6000, Kept6000, KeyHash6000> g_kept6000;
size_t g_kept6000Bytes = 0;
uint64_t g_kept6000Hits = 0, g_kept6000Fills = 0, g_kept6000Old = 0;
uint64_t g_skipped8102 = 0, g_full8102 = 0; // port 8102 (6000's log)
bool on8102();
constexpr size_t kKept6000Max = 192u << 20;
struct Use6000
{
    Kept6000 *kept = nullptr; // null: the old way (upload through librw's im3d buffer)
    bool ready = false;       // the buffer holds these vertices already (else: fill g_verts, Draw6000 uploads them)
};
// port 6009: POSED CHARACTERS KEPT ON THE GPU WHILE THEIR POSE STAYS. 6000 kept levels and still models; a posed
// character (Travis, his reflection, Alessa, the nurses, the fire cards moved by their bones) was always drawn the old
// way: every window frame its vertices were built again and uploaded, for the torch map, the light picture and the
// picture. The game poses them 60 times a second but the window draws far more often uncapped (the laptop 12-03:
// 600-800 fps), so most of those uploads sent the same vertices again. Now each posed chunk has a buffer of its own
// (by its mesh, chunk, material colour and which use of that mesh it is in the frame: the 2nd nurse with the same mesh
// is another), and the vertices are only built and sent when the 64-bit sum of everything they are made from (the
// posed positions and normals, colours, uvs) differs from the buffer's: the same vertices, the same draw. Buffers not
// used for 5 s are freed; counted in 6000's 192 MB. Log with 6000's every 30 s. PS2X_6009_OFF=1: the old way.
struct Key6000;
bool off6009()
{
    static const bool v = [] { const char *e = std::getenv("PS2X_6009_OFF"); return e && e[0] == '1'; }();
    return v;
}
void tidy6009(int64_t now);
int64_t nowMs6000()
{
    return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
}
void tidy6000(int64_t now)
{
    static int64_t s_lastTidy = 0, s_lastLog = 0;
    if (now - s_lastTidy < 2000)
        return;
    s_lastTidy = now;
    for (auto it = g_kept6000.begin(); it != g_kept6000.end();)
    {
        if (now - it->second.usedMs > 5000)
        {
            if (it->second.vbo)
                glDeleteBuffers(1, &it->second.vbo);
            g_kept6000Bytes -= it->second.bytes;
            it = g_kept6000.erase(it);
        }
        else
            ++it;
    }
    tidy6009(now); // port 6009
    if (s_lastLog == 0)
        s_lastLog = now;
    else if (now - s_lastLog >= 30000)
    {
        size_t lists = 0;
        for (const auto &kv : g_kept6000)
            lists += kv.second.vbo ? 1u : 0u;
        std::fprintf(stderr, "[librw draw] port 6000: %zu vertex lists kept on the GPU (%.1f MB); last 30 s: %llu draws from them, "
                             "%llu filled (new or changed), %llu the old way (changing, small, or over 192 MB)\n",
                     lists, static_cast<double>(g_kept6000Bytes) / 1048576.0, static_cast<unsigned long long>(g_kept6000Hits),
                     static_cast<unsigned long long>(g_kept6000Fills), static_cast<unsigned long long>(g_kept6000Old));
        if (on8102()) // port 8102
            std::fprintf(stderr, "[librw draw] port 8102: last 30 s: %llu kept lists fully checked, %llu only sampled\n",
                         static_cast<unsigned long long>(g_full8102), static_cast<unsigned long long>(g_skipped8102));
        g_full8102 = g_skipped8102 = 0;
        g_kept6000Hits = g_kept6000Fills = g_kept6000Old = 0;
        s_lastLog = now;
    }
}
// port 8102: OUTDOORS SLOWER THAN INSIDE (12-10: outside 300-400 fps, inside 700). 6000 checked every kept list
// against a sum of ALL its vertices (positions, normals, colours, uvs) once every window picture, so the whole level was
// read every picture: to_ca's level is 42k triangles (126k vertices, ~4.5 MB), the rooms inside a small part of that.
// A level's and a still model's vertices are made once and never change while the bridge's serial stays the same (a
// load or a new model changes it). Now the full sum is taken when the list is new or the serial changed; in between
// only 32 of its vertices' positions are checked (a list at a freed one's address would differ there). Same picture,
// same draws. PS2X_8102_OFF=1: the full sum every picture (6000).
bool on8102()
{
    static const bool v = []
    {
        const char *e = std::getenv("PS2X_8102_OFF");
        const bool on = !(e && e[0] && e[0] != '0');
        std::fprintf(stderr, "[librw draw] port 8102: kept level / model vertices fully checked only after a load (PS2X_8102_OFF=1: every picture)%s\n",
                     on ? "" : " - OFF");
        return on;
    }();
    return v;
}
uint64_t sample8102(const void *list, size_t start, size_t count)
{
    const float *p = static_cast<const float *>(list) + start * 3u;
    uint64_t h = 0x8102810281028102ull ^ count;
    const size_t step = count > 32u ? count / 32u : 1u;
    for (size_t v = 0; v < count; v += step)
    {
        uint64_t w[2] = {0, 0};
        std::memcpy(w, p + v * 3u, 12);
        h = mix6000(h ^ w[0]);
        h = mix6000(h ^ w[1] ^ v);
    }
    return h;
}
// list: the array the vertices come from (null: not kept), start / count: the chunk; sum: adds every value its vertices
// are made from
template <class SumFn>
Use6000 use6000(const void *list, size_t start, size_t count, uint32_t colour, SumFn &&sum)
{
    Use6000 u;
    if (off6000() || !list || count < 48u)
        return u;
    const int64_t now = nowMs6000();
    tidy6000(now);
    Kept6000 &k = g_kept6000[Key6000{list, start, count, colour}];
    k.usedMs = now;
    if (now < k.oldWayUntilMs)
    {
        ++g_kept6000Old;
        return u;
    }
    if (k.vbo && k.checkedAt == g_frame6000) // (checked this frame already: drawn again in another pass)
    {
        ++g_kept6000Hits;
        u.kept = &k;
        u.ready = true;
        return u;
    }
    const uint64_t serial8102 = on8102() ? ps2xLibrwPreviewSerial() : ~0ull; // port 8102
    if (k.vbo && on8102() && k.serial8102 == serial8102 && k.sample8102 == sample8102(list, start, count))
    {
        k.checkedAt = g_frame6000;
        k.changes = 0;
        ++g_kept6000Hits;
        ++g_skipped8102;
        u.kept = &k;
        u.ready = true;
        return u;
    }
    Sum6000 s;
    sum(s);
    ++g_full8102;
    k.checkedAt = g_frame6000;
    k.serial8102 = serial8102; // (port 8102)
    k.sample8102 = on8102() ? sample8102(list, start, count) : 0u;
    if (k.vbo && k.sum == s.h)
    {
        k.changes = 0;
        ++g_kept6000Hits;
        u.kept = &k;
        u.ready = true;
        return u;
    }
    if (k.vbo && ++k.changes >= 3) // (changing every frame: the old way for a while)
    {
        glDeleteBuffers(1, &k.vbo);
        k.vbo = 0;
        g_kept6000Bytes -= k.bytes;
        k.bytes = 0;
        k.changes = 0;
        k.oldWayUntilMs = now + 3000;
        ++g_kept6000Old;
        return u;
    }
    const size_t bytes = count * sizeof(gl3::Im3DVertex);
    if (!k.vbo)
    {
        if (g_kept6000Bytes + bytes > kKept6000Max)
        {
            ++g_kept6000Old;
            return u;
        }
        glGenBuffers(1, &k.vbo);
        if (!k.vbo)
            return u;
    }
    k.sum = s.h;
    ++g_kept6000Fills;
    u.kept = &k;
    return u;
}
// port 6009: a posed chunk's buffer (see off6009)
struct Key6009
{
    const void *mesh = nullptr;
    size_t start = 0, count = 0;
    uint32_t colour = 0;
    int use = 0; // which use of this mesh / chunk / colour in the window frame
    bool operator==(const Key6009 &o) const
    {
        return mesh == o.mesh && start == o.start && count == o.count && colour == o.colour && use == o.use;
    }
};
struct KeyHash6009
{
    size_t operator()(const Key6009 &k) const
    {
        uint64_t x = reinterpret_cast<uintptr_t>(k.mesh) ^ (static_cast<uint64_t>(k.start) << 20) ^ (static_cast<uint64_t>(k.count) << 40) ^
                     k.colour ^ (static_cast<uint64_t>(k.use) << 56);
        x ^= x >> 31;
        x *= 0x9E3779B97F4A7C15ull;
        return static_cast<size_t>(x ^ (x >> 29));
    }
};
std::unordered_map<Key6009, Kept6000, KeyHash6009> g_posed6009;
struct Uses6009
{
    uint64_t frame = 0;
    int n = 0;
};
std::unordered_map<Key6009, Uses6009, KeyHash6009> g_uses6009; // (use = 0 in the key)
uint64_t g_posed6009Hits = 0, g_posed6009Fills = 0;
void tidy6009(int64_t now)
{
    for (auto it = g_posed6009.begin(); it != g_posed6009.end();)
    {
        if (now - it->second.usedMs > 5000)
        {
            if (it->second.vbo)
                glDeleteBuffers(1, &it->second.vbo);
            g_kept6000Bytes -= it->second.bytes;
            it = g_posed6009.erase(it);
        }
        else
            ++it;
    }
    if (g_uses6009.size() > 4096u)
        g_uses6009.clear();
    static int64_t s_log = 0;
    if (s_log == 0)
        s_log = now;
    else if (now - s_log >= 30000)
    {
        std::fprintf(stderr, "[librw draw] port 6009: %zu posed vertex lists kept on the GPU; last 30 s: %llu draws from them unchanged, "
                             "%llu filled (a new pose) (PS2X_6009_OFF=1 off); port 8110: %llu of the unchanged told by pose number\n",
                     g_posed6009.size(), static_cast<unsigned long long>(g_posed6009Hits), static_cast<unsigned long long>(g_posed6009Fills),
                     static_cast<unsigned long long>(g_poseHits8110));
        g_posed6009Hits = g_posed6009Fills = g_poseHits8110 = 0;
        s_log = now;
    }
}
template <class SumFn>
Use6000 use6009(const void *mesh, size_t start, size_t count, uint32_t colour, SumFn &&sum)
{
    Use6000 u;
    if (off6000() || off6009() || !mesh || count < 48u)
        return u;
    const int64_t now = nowMs6000();
    tidy6000(now);
    Key6009 key{mesh, start, count, colour, 0};
    Uses6009 &uses = g_uses6009[key];
    if (uses.frame != g_frame6000)
    {
        uses.frame = g_frame6000;
        uses.n = 0;
    }
    key.use = uses.n++;
    Kept6000 &k = g_posed6009[key];
    k.usedMs = now;
    // port 8110: the same pose number as its last fill: the same vertices, no sum needed
    if (k.vbo && g_pose8110 != 0u && k.pose8110 == g_pose8110 && on8110Draw())
    {
        ++g_posed6009Hits;
        ++g_poseHits8110;
        u.kept = &k;
        u.ready = true;
        return u;
    }
    k.pose8110 = g_pose8110;
    Sum6000 s;
    sum(s);
    if (k.vbo && k.sum == s.h)
    {
        ++g_posed6009Hits;
        u.kept = &k;
        u.ready = true;
        return u;
    }
    const size_t bytes = count * sizeof(gl3::Im3DVertex);
    if (!k.vbo)
    {
        if (g_kept6000Bytes + bytes > kKept6000Max)
            return u;
        glGenBuffers(1, &k.vbo);
        if (!k.vbo)
            return u;
    }
    k.sum = s.h;
    ++g_posed6009Fills;
    u.kept = &k;
    return u;
}

// port 8116 (12-10, "async"): how much each window picture had to fill and send for kept lists that were new
// or changed (a level, a still model drawn for the first time): a line when a picture's work was 1 ms or more, to
// show whether sending on another thread would matter. PS2X_8116_OFF=1: no lines
struct Fill8116
{
    size_t verts = 0, lists = 0;
    double sendMs = 0.0;
};
Fill8116 g_fill8116;
uint64_t g_fillPics8116 = 0;
void pictureDone8116()
{
    static const bool on = [] { const char *e = std::getenv("PS2X_8116_OFF"); return !(e && e[0] && e[0] != '0'); }();
    static int64_t s_win = 0;
    static int s_lines = 0;
    const Fill8116 f = g_fill8116;
    g_fill8116 = Fill8116{};
    ++g_fillPics8116;
    // (a fill is ~10 ns a vertex on top of the send: 100k vertices ~ 1 ms)
    if (!on || (f.sendMs < 1.0 && f.verts < 100000u))
        return;
    const int64_t now = nowMs6000();
    if (now - s_win > 30000)
    {
        s_win = now;
        s_lines = 0;
    }
    if (s_lines++ < 20)
        std::fprintf(stderr, "[librw draw] port 8116: window picture %llu filled %zu vertices for %zu new/changed kept lists, sending took %.2f ms\n",
                     static_cast<unsigned long long>(g_fillPics8116), f.verts, f.lists, f.sendMs);
}
// after use6000 gave a buffer: g_verts uploaded into it when it wasn't ready, then librw's im3d set up to draw from it
void draw6000(const Use6000 &u, size_t count, Matrix *world, uint32 flags)
{
    if (!u.ready)
    {
        const auto t8116 = std::chrono::steady_clock::now(); // (port 8116)
        const size_t bytes = count * sizeof(gl3::Im3DVertex);
        glBindBuffer(GL_ARRAY_BUFFER, u.kept->vbo);
        glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(bytes), g_verts.data(), GL_STATIC_DRAW);
        g_kept6000Bytes += bytes - u.kept->bytes;
        u.kept->bytes = bytes;
        g_fill8116.verts += count;
        ++g_fill8116.lists;
        g_fill8116.sendMs += std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t8116).count();
    }
    gl3::ps2xIm3DTransformKept6000(u.kept->vbo, static_cast<int>(count), world, flags);
}
// port 10105: a list that isn't kept, its count vertices in g_verts: into the next small buffer of the ring (exactly its
// size) and drawn from there as a 6000 kept list, not through im3d::Transform (which remakes librw's whole 10,000-vertex
// buffer for every draw). PS2X_10105_OFF=1: im3d::Transform as before
void stream10105(size_t count, Matrix *world, uint32 flags)
{
    static GLuint s_vbo[kPs2xStream10105Ring] = {};
    if (count == 0u || count > g_verts.size() || !ps2xStream10105On())
    {
        im3d::Transform(g_verts.data(), static_cast<int32>(count), world, flags);
        return;
    }
    size_t was = 0;
    const int slot = ps2xStream10105Next(&was);
    if (s_vbo[slot] == 0u)
        glGenBuffers(1, &s_vbo[slot]);
    if (s_vbo[slot] == 0u)
    {
        im3d::Transform(g_verts.data(), static_cast<int32>(count), world, flags);
        return;
    }
    const size_t bytes = count * sizeof(gl3::Im3DVertex);
    glBindBuffer(GL_ARRAY_BUFFER, s_vbo[slot]);
    glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(bytes), g_verts.data(), GL_STREAM_DRAW);
    ps2xStream10105Filled(slot, bytes);
    gl3::ps2xIm3DTransformKept6000(s_vbo[slot], static_cast<int>(count), world, flags);
    ps2xStream10105Log(static_cast<long long>(nowMs6000()));
}

// port 8137 (12-11: "keep looking at it until it runs as fast as the rest of the game"; log only): which meshes
// cost the GPU its time. Every librw mesh draw (drawList) gets two GL timestamps; their results are read a few
// frames later (never waited for) and added up by texture name and kind (solid / see-through). Every 30 s:
// "[librw draw] port 8137: GPU time by texture" with the 10 costliest (ms of GPU per second, draws, triangles), so
// the burning house's, mirror rooms' and sanitarium's costs show by name. OpenGL only. PS2X_8137_OFF=1: no timing
#ifndef PS2X_GLAPI
#if defined(_WIN32)
#define PS2X_GLAPI __stdcall
#else
#define PS2X_GLAPI
#endif
#endif
struct Gpu8137Rec
{
    GLuint q0 = 0, q1 = 0;
    std::string name;
    bool blend = false;
    size_t tris = 0;
};
struct Gpu8137Sum
{
    double ns = 0.0;
    uint64_t draws = 0, tris = 0;
    double worst = 0.0; // port 8167: the costliest single draw (ns)
};
using QueryCounter8137 = void(PS2X_GLAPI *)(GLuint, GLenum);
using GenQueries8137 = void(PS2X_GLAPI *)(GLsizei, GLuint *);
using GetQueryu64_8137 = void(PS2X_GLAPI *)(GLuint, GLenum, uint64_t *);
using GetQueryiv8137 = void(PS2X_GLAPI *)(GLuint, GLenum, GLint *);
struct Gpu8137
{
    bool on = false;
    QueryCounter8137 counter = nullptr;
    GenQueries8137 gen = nullptr;
    GetQueryu64_8137 getu64 = nullptr;
    GetQueryiv8137 getiv = nullptr;
    std::vector<GLuint> freeQ;
    std::vector<Gpu8137Rec> pending; // (oldest first)
    size_t head = 0;
    std::unordered_map<std::string, Gpu8137Sum> sums;
    int64_t at = 0;
    Gpu8137()
    {
        const char *e = std::getenv("PS2X_8137_OFF");
        // port 8140 (12-11: "Is there anything from the patches that are reducing speed?"): 8137's two GPU
        // timestamps on every mesh draw cost time themselves (hundreds of queries a frame), so it's off by default now,
        // for measuring only: PS2X_8137_ON=1 (play_8137_on.bat). PS2X_8140_OFF=1: on by default as 8137
        const char *on8140 = std::getenv("PS2X_8137_ON"), *off8140 = std::getenv("PS2X_8140_OFF");
        const bool byDefault8140 = (off8140 && off8140[0] && off8140[0] != '0') || (on8140 && on8140[0] == '1');
        const bool want = byDefault8140 && !(e && e[0] && e[0] != '0') && !gpuRunning10513();
        if (want)
        {
            counter = reinterpret_cast<QueryCounter8137>(ps2x::glw::proc("glQueryCounter"));
            gen = reinterpret_cast<GenQueries8137>(ps2x::glw::proc("glGenQueries"));
            getu64 = reinterpret_cast<GetQueryu64_8137>(ps2x::glw::proc("glGetQueryObjectui64v"));
            getiv = reinterpret_cast<GetQueryiv8137>(ps2x::glw::proc("glGetQueryObjectiv"));
        }
        on = want && counter && gen && getu64 && getiv;
        std::fprintf(stderr, "[librw draw] port 8137: GPU time by texture %s\n",
                     on ? "(on, every 30 s)" : want ? "(off: no GL timestamp queries)" : "(off: port 8140, PS2X_8137_ON=1 to measure)");
    }
    GLuint take()
    {
        if (freeQ.empty())
        {
            GLuint q[64];
            gen(64, q);
            freeQ.assign(q, q + 64);
        }
        const GLuint q = freeQ.back();
        freeQ.pop_back();
        return q;
    }
    void poll()
    {
        while (head < pending.size())
        {
            Gpu8137Rec &r = pending[head];
            GLint ready = 0;
            getiv(r.q1, 0x8867 /* GL_QUERY_RESULT_AVAILABLE */, &ready);
            if (!ready)
                break;
            uint64_t t0 = 0, t1 = 0;
            getu64(r.q0, 0x8866 /* GL_QUERY_RESULT */, &t0);
            getu64(r.q1, 0x8866, &t1);
            Gpu8137Sum &s = sums[(r.blend ? "see-through " : "solid ") + (r.name.empty() ? std::string("(no texture)") : r.name)];
            s.ns += t1 > t0 ? static_cast<double>(t1 - t0) : 0.0;
            s.worst = std::max(s.worst, t1 > t0 ? static_cast<double>(t1 - t0) : 0.0); // (port 8167)
            ++s.draws;
            s.tris += r.tris;
            freeQ.push_back(r.q0);
            freeQ.push_back(r.q1);
            ++head;
        }
        if (head > 0 && head == pending.size())
        {
            pending.clear();
            head = 0;
        }
        else if (head > 4096)
        {
            pending.erase(pending.begin(), pending.begin() + static_cast<std::ptrdiff_t>(head));
            head = 0;
        }
        const int64_t now = nowMs6000();
        if (at == 0)
            at = now;
        if (now - at < 30000)
            return;
        const double secs = static_cast<double>(now - at) / 1000.0;
        at = now;
        std::vector<std::pair<std::string, Gpu8137Sum>> v(sums.begin(), sums.end());
        sums.clear();
        std::sort(v.begin(), v.end(), [](const auto &a, const auto &b) { return a.second.ns > b.second.ns; });
        double total = 0.0;
        for (const auto &x : v)
            total += x.second.ns;
        std::fprintf(stderr, "[librw draw] port 8137: GPU time by texture, last %.0f s: all mesh draws %.1f ms a second; costliest:", secs,
                     total / 1e6 / secs);
        for (size_t i = 0; i < v.size() && i < 10u; ++i)
            std::fprintf(stderr, "%s %s %.2f ms/s (%.0f draws/s, %.0f triangles/s, costliest draw %.2f ms)", i ? ";" : "", v[i].first.c_str(),
                         v[i].second.ns / 1e6 / secs, static_cast<double>(v[i].second.draws) / secs,
                         static_cast<double>(v[i].second.tris) / secs, v[i].second.worst / 1e6); // (port 8167: costliest draw)
        std::fprintf(stderr, "\n");
    }
};
Gpu8137 &gpu8137()
{
    static Gpu8137 g;
    return g;
}
struct Time8137 // (one mesh draw: a timestamp before, one after)
{
    Gpu8137 *g = nullptr;
    Gpu8137Rec rec;
    Time8137(const Ps2xLibrwPreviewMesh &m, bool blend, size_t tris)
    {
        Gpu8137 &gg = gpu8137();
        if (!gg.on)
            return;
        gg.poll();
        if (gg.pending.size() - gg.head > 8192u) // (results not coming back: no more until they do)
            return;
        g = &gg;
        rec.q0 = gg.take();
        rec.q1 = gg.take();
        rec.name = m.texture;
        rec.blend = blend;
        rec.tris = tris;
        gg.counter(rec.q0, 0x8E28 /* GL_TIMESTAMP */);
    }
    ~Time8137()
    {
        if (!g)
            return;
        g->counter(rec.q1, 0x8E28);
        g->pending.push_back(std::move(rec));
    }
};

// port 12902 (12-24, the on-hold list: "occlusion culling test: skip hidden objects in big outdoor areas; measure
// before keeping it"; log only): how much of the drawing an occlusion test could skip. For a tenth of a second every
// 2 s, every solid mesh draw (drawList, not see-through) gets an occlusion query: a draw none of whose pixels passed
// the depth test was fully hidden behind what was drawn before it, so it could have been skipped. Its CPU time is
// measured too (an occlusion test mostly saves CPU per-draw work here). Results are read a few frames later, never
// waited for. Every 30 s, by room: "[librw draw] port 12902: hidden solid draws" with the share of draws, triangles
// and CPU time that were fully hidden. OpenGL only (as 8137). PS2X_12902_OFF=1: no queries
struct Occl12902Rec
{
    GLuint q = 0;
    std::string room;
    size_t tris = 0;
    double cpuMs = 0.0;
};
struct Occl12902Sum
{
    uint64_t draws = 0, hidden = 0, tris = 0, hiddenTris = 0;
    double cpuMs = 0.0, hiddenCpuMs = 0.0;
};
using BeginQuery12902 = void(PS2X_GLAPI *)(GLenum, GLuint);
using EndQuery12902 = void(PS2X_GLAPI *)(GLenum);
using GetQueryuiv12902 = void(PS2X_GLAPI *)(GLuint, GLenum, GLuint *);
struct Occl12902
{
    bool on = false;
    BeginQuery12902 begin = nullptr;
    EndQuery12902 end = nullptr;
    GenQueries8137 gen = nullptr;
    GetQueryuiv12902 getuiv = nullptr;
    std::vector<GLuint> freeQ;
    std::vector<Occl12902Rec> pending; // (oldest first)
    size_t head = 0;
    std::map<std::string, Occl12902Sum> sums;
    int64_t at = 0;
    std::string room;    // the room, looked up once per sampling window
    int64_t roomAt = -1; // (window start it was looked up for)
    Occl12902()
    {
        const char *e = std::getenv("PS2X_12902_OFF");
        const bool want = !(e && e[0] && e[0] != '0') && !gpuRunning10513();
        if (want)
        {
            begin = reinterpret_cast<BeginQuery12902>(ps2x::glw::proc("glBeginQuery"));
            end = reinterpret_cast<EndQuery12902>(ps2x::glw::proc("glEndQuery"));
            gen = reinterpret_cast<GenQueries8137>(ps2x::glw::proc("glGenQueries"));
            getuiv = reinterpret_cast<GetQueryuiv12902>(ps2x::glw::proc("glGetQueryObjectuiv"));
        }
        on = want && begin && end && gen && getuiv;
        std::fprintf(stderr, "[librw draw] port 12902: hidden solid draws (occlusion test) %s\n",
                     on ? "(on: 0.1 s of every 2 s measured, a line every 30 s; PS2X_12902_OFF=1: off)"
                        : want ? "(off: no GL occlusion queries)" : "(off)");
    }
    GLuint take()
    {
        if (freeQ.empty())
        {
            GLuint q[64];
            gen(64, q);
            freeQ.assign(q, q + 64);
        }
        const GLuint q = freeQ.back();
        freeQ.pop_back();
        return q;
    }
    void poll()
    {
        while (head < pending.size())
        {
            Occl12902Rec &r = pending[head];
            GLuint ready = 0;
            getuiv(r.q, 0x8867 /* GL_QUERY_RESULT_AVAILABLE */, &ready);
            if (!ready)
                break;
            GLuint passed = 0;
            getuiv(r.q, 0x8866 /* GL_QUERY_RESULT */, &passed);
            Occl12902Sum &s = sums[r.room.empty() ? std::string("(room not known)") : r.room];
            ++s.draws;
            s.tris += r.tris;
            s.cpuMs += r.cpuMs;
            if (passed == 0u)
            {
                ++s.hidden;
                s.hiddenTris += r.tris;
                s.hiddenCpuMs += r.cpuMs;
            }
            freeQ.push_back(r.q);
            ++head;
        }
        if (head > 0 && head == pending.size())
        {
            pending.clear();
            head = 0;
        }
        else if (head > 4096)
        {
            pending.erase(pending.begin(), pending.begin() + static_cast<std::ptrdiff_t>(head));
            head = 0;
        }
        const int64_t now = nowMs6000();
        if (at == 0)
            at = now;
        if (now - at < 30000)
            return;
        at = now;
        if (sums.empty())
            return;
        std::vector<std::pair<std::string, Occl12902Sum>> v(sums.begin(), sums.end());
        sums.clear();
        std::sort(v.begin(), v.end(), [](const auto &a, const auto &b) { return a.second.draws > b.second.draws; });
        std::fprintf(stderr, "[librw draw] port 12902: hidden solid draws (fully behind what was drawn before them) in the "
                             "measured moments, last 30 s, by room:");
        for (size_t i = 0; i < v.size() && i < 8u; ++i)
        {
            const Occl12902Sum &x = v[i].second;
            const double d = x.draws ? static_cast<double>(x.draws) : 1.0, t = x.tris ? static_cast<double>(x.tris) : 1.0;
            std::fprintf(stderr, "%s %s: %llu draws, %.0f%% hidden (%.0f%% of %llu triangles; %.0f%% of %.2f ms CPU)", i ? ";" : "",
                         v[i].first.c_str(), static_cast<unsigned long long>(x.draws), 100.0 * static_cast<double>(x.hidden) / d,
                         100.0 * static_cast<double>(x.hiddenTris) / t, static_cast<unsigned long long>(x.tris),
                         x.cpuMs > 0.0 ? 100.0 * x.hiddenCpuMs / x.cpuMs : 0.0, x.cpuMs);
        }
        std::fprintf(stderr, "\n");
    }
};
Occl12902 &occl12902()
{
    static Occl12902 g;
    return g;
}
struct Query12902 // (one solid mesh draw in a measured moment: an occlusion query around it)
{
    Occl12902 *g = nullptr;
    Occl12902Rec rec;
    std::chrono::steady_clock::time_point t0;
    Query12902(bool blend, size_t tris)
    {
        if (blend)
            return;
        Occl12902 &gg = occl12902();
        if (!gg.on)
            return;
        gg.poll();
        const int64_t now = nowMs6000();
        if (now % 2000 >= 100) // (measured: the first 0.1 s of every 2 s)
            return;
        if (gg.pending.size() - gg.head > 8192u)
            return;
        const int64_t window = now / 2000;
        if (gg.roomAt != window)
        {
            gg.room = ps2xLibrwPreviewZone6004();
            gg.roomAt = window;
        }
        g = &gg;
        rec.q = gg.take();
        rec.room = gg.room;
        rec.tris = tris;
        t0 = std::chrono::steady_clock::now();
        gg.begin(0x8C2F /* GL_ANY_SAMPLES_PASSED: its own target, so it never clashes with 0284 / 0282 SAMPLES_PASSED queries */, rec.q);
    }
    ~Query12902()
    {
        if (!g)
            return;
        g->end(0x8C2F);
        rec.cpuMs = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
        g->pending.push_back(std::move(rec));
    }
};

// port 12905 (12-24: "Also start on per draw CPU work and instancing"; measure first, log only): one mesh draw's
// CPU time in parts, in 12905's measured moments (native/ps2x_drawsplit_12905.c has the sums and the line)
struct Split12905
{
    bool on = false;
    const void *mesh = nullptr, *tex = nullptr;
    int lit = 0, pass = 0, world = 0;
    unsigned long tris = 0;
    Split12905(const Ps2xLibrwPreviewMesh &m, const std::vector<float> *posed, Raster *raster, const Matrix *w, const DrawParams *d, size_t t)
    {
        on = ps2xSplit12905Begin(static_cast<long long>(nowMs6000())) != 0;
        if (!on)
            return;
        mesh = posed ? nullptr : static_cast<const void *>(&m); // (a posed draw is never an instancing candidate)
        tex = raster;
        lit = d ? 1 : 0;
        pass = d && d->lightPic == 1 ? 1 : 0;
        world = w ? 1 : 0;
        tris = static_cast<unsigned long>(t);
    }
    void mark(int part)
    {
        if (on)
            ps2xSplit12905Mark(part);
    }
    ~Split12905()
    {
        if (!on)
            return;
        static std::string s_room;
        static int64_t s_roomAt = -1;
        const int64_t window = nowMs6000() / 2000;
        if (s_roomAt != window) // (the room once per measured moment)
        {
            s_room = ps2xLibrwPreviewZone6004();
            s_roomAt = window;
        }
        ps2xSplit12905End(lit, tris, mesh, pass, tex, world, s_room.c_str());
    }
    Split12905(const Split12905 &) = delete;
    Split12905 &operator=(const Split12905 &) = delete;
};

// port 8167 (12-12, the burning house's stairs cutscene drops a lot; 8165: its fog fx_fog2_alpha covers ~75-85
// screens a frame in one draw; log only): 8137's GPU timestamps also around each host draw (effects, 2D, light
// picture passes), named by the effect's texture when the effects loop gives one ("effect <texture>"), else "host
// draw", so the fog's real GPU cost shows; 8137's line also gives each name's costliest single draw. Same switch as
// 8137 (off by default since 8140; PS2X_8137_ON=1 / play_8137_on.bat to measure). PS2X_8167_OFF=1: host draws untimed
thread_local std::string g_name8167; // (set by ps2xLibrwHostName8167, outside this file's unnamed namespace)
struct Time8167
{
    Gpu8137 *g = nullptr;
    Gpu8137Rec rec;
    Time8167(size_t tris)
    {
        static const bool off = [] { const char *e = std::getenv("PS2X_8167_OFF"); return e && e[0] && e[0] != '0'; }();
        std::string name;
        name.swap(g_name8167);
        Gpu8137 &gg = gpu8137();
        if (off || !gg.on)
            return;
        gg.poll();
        if (gg.pending.size() - gg.head > 8192u)
            return;
        g = &gg;
        rec.q0 = gg.take();
        rec.q1 = gg.take();
        rec.name = name.empty() ? std::string("host draw") : "effect " + name;
        rec.blend = true;
        rec.tris = tris;
        gg.counter(rec.q0, 0x8E28 /* GL_TIMESTAMP */);
    }
    void end()
    {
        if (!g)
            return;
        g->counter(rec.q1, 0x8E28);
        g->pending.push_back(std::move(rec));
        g = nullptr;
    }
    ~Time8167() { end(); }
};

// port 8141 (12-11, his batching plan: "Before changing anything, I'd collect these numbers"; log only, no GL
// queries): every 5 s "[librw draw] port 8141:" per second: GPU draw calls (librw's mesh draws and the effects' /
// 2D's host draws), how many of them are fire / sparks / smoke (texture names fx_*), texture switches, blend-state
// changes, and librw scene passes (ps2xLibrwDrawScene calls: 4423 draws the game's alpha-pass models in runs between
// its effects). The CPU / GPU times are 6004's lines. PS2X_8141_OFF=1: no counting
struct Count8141
{
    uint64_t draws = 0, hostDraws = 0, fxDraws = 0, texSwitches = 0, blendChanges = 0, passes = 0;
    uint64_t join8142 = 0, joinAtlas8142 = 0, fxJoin8142 = 0, fxJoinAtlas8142 = 0, shaderChanges8142 = 0; // port 8142
    const void *lastTex = nullptr;
    const void *lastShader8142 = nullptr; // port 8142
    int lastZ8142 = -1;                   // port 8142
    bool lastFx8142 = false;              // port 8142: the last model drawn was fx_* (its sparks / smoke come right after)
    int lastSrc = -1, lastDst = -1, lastEq = -1;
    int64_t at = 0;
};
Count8141 g_count8141;
bool on8141()
{
    static const bool on = [] {
        const char *e = std::getenv("PS2X_8141_OFF");
        const bool v = !(e && e[0] && e[0] != '0');
        std::fprintf(stderr, "[librw draw] port 8141: draw call / texture / blend counts every 5 s %s\n", v ? "(on)" : "(off: PS2X_8141_OFF=1)");
        return v;
    }();
    return on;
}
// port 8142 (12-11, "ordered dynamic batching": keep the game's order, one draw wherever the state allows; log
// only): each draw is also compared with the draw just before it, whatever pass it is in. "join" = same shader, blend,
// depth test / write and texture, so it could go into the same draw in the same order; "join with an atlas" = all of
// that but the texture. Printed on 8141's line, also for the fire / sparks / smoke (fx_*) draws alone. shader is the
// program the draw goes through (librw's model program lit / plain, or the effect / 2D draw's own)
void note8141(bool host, const void *tex, const std::string *name, const void *shader = nullptr)
{
    if (!on8141())
        return;
    Count8141 &c = g_count8141;
    ++(host ? c.hostDraws : c.draws);
    const bool fxName = name && name->size() >= 3u && name->compare(0, 3, "fx_") == 0;
    if (fxName)
        ++c.fxDraws;
    if (!host)
        c.lastFx8142 = fxName;
    const bool fx = fxName || (host && c.lastFx8142); // (8142: an effect drawn after a fire model counts with the fire)
    const bool sameTex = tex == c.lastTex;
    if (!sameTex)
    {
        ++c.texSwitches;
        c.lastTex = tex;
    }
    const int src = static_cast<int>(GetRenderState(SRCBLEND)), dst = static_cast<int>(GetRenderState(DESTBLEND)), eq = gl3::ps2xBlend.eq;
    const bool sameBlend = src == c.lastSrc && dst == c.lastDst && eq == c.lastEq;
    if (!sameBlend)
    {
        ++c.blendChanges;
        c.lastSrc = src;
        c.lastDst = dst;
        c.lastEq = eq;
    }
    const int z = (GetRenderState(ZTESTENABLE) ? 1 : 0) | (GetRenderState(ZWRITEENABLE) ? 2 : 0); // port 8142
    const bool sameShader = shader == c.lastShader8142, sameZ = z == c.lastZ8142;
    if (!sameShader)
        ++c.shaderChanges8142;
    c.lastShader8142 = shader;
    c.lastZ8142 = z;
    if (sameShader && sameBlend && sameZ)
    {
        ++(sameTex ? c.join8142 : c.joinAtlas8142);
        if (fx)
            ++(sameTex ? c.fxJoin8142 : c.fxJoinAtlas8142);
    }
}
void pass8141()
{
    if (!on8141())
        return;
    Count8141 &c = g_count8141;
    ++c.passes;
    const int64_t now = nowMs6000();
    if (c.at == 0)
    {
        c.at = now;
        return;
    }
    if (now - c.at < 5000)
        return;
    const double secs = static_cast<double>(now - c.at) / 1000.0;
    std::fprintf(stderr, "[librw draw] port 8141: per second: %.0f draw calls (%.0f mesh, %.0f effect / 2D host draws), %.0f of the meshes fire / sparks / "
                         "smoke (fx_*), %.0f texture switches, %.0f blend changes, %.0f scene passes\n",
                 (c.draws + c.hostDraws) / secs, c.draws / secs, c.hostDraws / secs, c.fxDraws / secs, c.texSwitches / secs, c.blendChanges / secs,
                 c.passes / secs);
    std::fprintf(stderr, "[librw draw] port 8142: per second: %.0f draws could join the draw before them in the same order (%.0f more with an atlas); "
                         "fire (fx_* and the effects after them): %.0f (%.0f more with an atlas); %.0f shader changes\n",
                 c.join8142 / secs, c.joinAtlas8142 / secs, c.fxJoin8142 / secs, c.fxJoinAtlas8142 / secs, c.shaderChanges8142 / secs);
    c.join8142 = c.joinAtlas8142 = c.fxJoin8142 = c.fxJoinAtlas8142 = c.shaderChanges8142 = 0u;
    c.draws = c.hostDraws = c.fxDraws = c.texSwitches = c.blendChanges = c.passes = 0u;
    c.at = now;
}

// port 8147 (12-11: "do the fire atlas"; 8141/8142: in the burning house ~80,000 draws a second, nearly every one
// a texture change; with one texture for the fire most of the fire's draws could join the one before them in the
// same order): the fire's / smoke's / sparks' textures (fx_*) of one size are copied (GPU to GPU, glCopyImageSubData)
// into the layers of one array texture, once a window frame each, and neighbours in the see-through list that differ
// only by such a texture go into one draw (8138's joining, same order): each corner reads its own texture's layer
// (the runs of corners and their layers as uniforms, by gl_VertexID). Each layer is its texture as it is (same size,
// same smoothing and repeat / clamp, set from the draw's own settings), so the picture is the same.
// OpenGL only (not VULKAN / DIRECTX, not with palette textures on). PS2X_8147_OFF=1: one texture per draw as before
using CopyImage8147 = void(PS2X_GLAPI *)(GLuint, GLenum, GLint, GLint, GLint, GLint, GLuint, GLenum, GLint, GLint, GLint, GLint,
                                         GLsizei, GLsizei, GLsizei);
CopyImage8147 g_copy8147 = nullptr;
bool g_failed8147 = false;
bool arrShader8147()
{
    static int s_ok = -1; // (asked on the window thread when the first lit program is made)
    if (s_ok < 0)
    {
        const char *e = std::getenv("PS2X_8147_OFF");
        // port 8148 (12-11: "the fire speedup you may need to check still"): the 8147 run joined no fire draw at all
        // (every flame has its own moving UVs, fade colour and scale) and copied ~3,000 layers a second for nothing, so
        // 8147 is off by default now: PS2X_8147_ON=1 (or PS2X_8148_OFF=1) for it
        const char *on8148 = std::getenv("PS2X_8147_ON"), *off8148 = std::getenv("PS2X_8148_OFF");
        // port 8149: on again with 8149 (each flame's own moving UVs / fade colour per run, so fire draws can join)
        const bool want8148 = (on8148 && on8148[0] == '1') || (off8148 && off8148[0] && off8148[0] != '0') || runShader8149();
        const bool off = (e && e[0] && e[0] != '0') || !want8148;
        s_ok = 0;
        if (!off && joinRenderer9951() && !pal5600On()) // (port 9951: VULKAN too)
        {
            g_copy8147 = reinterpret_cast<CopyImage8147>(ps2x::glw::proc("glCopyImageSubData"));
            s_ok = g_copy8147 ? 1 : 0;
        }
        std::fprintf(stderr, "[librw draw] port 8147: fire texture atlas %s\n",
                     s_ok ? (gpuRunning10513() ? "on (VULKAN, port 9951)" : "on (OpenGL)") : off ? "off (port 8148: PS2X_8147_ON=1 for it; PS2X_8147_OFF=1 / PS2X_8149_OFF=1 off)" : gpuRunning10513() ? "off (not on this renderer)"
                         : pal5600On() ? "off (palette textures on)" : "off (no glCopyImageSubData)");
    }
    return s_ok == 1 && !g_failed8147;
}
struct Arr8147
{
    GLuint tex = 0;
    int w = 0, h = 0;
    uint64_t frame = 0;
    int used = 0;
    std::unordered_map<GLuint, int> layerOf; // source texture -> layer, this window frame
};
constexpr int kLayers8147 = 16;
std::vector<Arr8147> g_arrs8147;
uint64_t g_copies8147 = 0;
// the layer raster r has this window frame (copied in when first asked), in the array *arr; -1 when it can't have one
int layerFor8147(Raster *r, Arr8147 **arr)
{
    if (!r || !arrShader8147() || r->width <= 0 || r->height <= 0)
        return -1;
    gl3::Gl3Raster *n = PLUGINOFFSET(gl3::Gl3Raster, r, gl3::nativeRasterOffset);
    if (!n->texid || n->isCompressed || n->numLevels > 1 || n->autogenMipmap || n->fbo ||
        (n->internalFormat != GL_RGBA8 && n->internalFormat != GL_RGBA))
        return -1;
    Arr8147 *a = nullptr;
    for (Arr8147 &x : g_arrs8147)
        if (x.w == r->width && x.h == r->height)
            a = &x;
    if (!a)
    {
        if (g_arrs8147.size() >= 16u)
            return -1;
        g_arrs8147.emplace_back();
        a = &g_arrs8147.back();
        a->w = r->width;
        a->h = r->height;
        GLint active = GL_TEXTURE0;
        glGetIntegerv(GL_ACTIVE_TEXTURE, &active);
        glActiveTexture(GL_TEXTURE0 + kArrUnit8147);
        glGenTextures(1, &a->tex);
        glBindTexture(GL_TEXTURE_2D_ARRAY, a->tex);
        glTexImage3D(GL_TEXTURE_2D_ARRAY, 0, GL_RGBA8, a->w, a->h, kLayers8147, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
        glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAX_LEVEL, 0);
        glActiveTexture(static_cast<GLenum>(active));
        std::fprintf(stderr, "[librw draw] port 8147: texture array %dx%d made (%d layers)\n", a->w, a->h, kLayers8147);
    }
    if (a->frame != g_frame6000)
    {
        a->frame = g_frame6000;
        a->used = 0;
        a->layerOf.clear();
    }
    *arr = a;
    if (auto it = a->layerOf.find(n->texid); it != a->layerOf.end())
        return it->second;
    if (a->used >= kLayers8147)
        return -1;
    g_copy8147(n->texid, GL_TEXTURE_2D, 0, 0, 0, 0, a->tex, GL_TEXTURE_2D_ARRAY, 0, 0, 0, a->used, a->w, a->h, 1);
    ++g_copies8147;
    static int s_checks = 0;
    if (s_checks < 3) // (the first copies: an OpenGL error turns it off for good, one texture per draw as before)
    {
        ++s_checks;
        if (const GLenum err = glGetError(); err != GL_NO_ERROR)
        {
            g_failed8147 = true;
            std::fprintf(stderr, "[librw draw] port 8147: copying a texture into the array failed (OpenGL error 0x%X): atlas off\n", static_cast<unsigned>(err));
            return -1;
        }
    }
    a->layerOf[n->texid] = a->used;
    return a->used++;
}
// port 8149 (12-11: "I know that cutscene is heavy, but it shouldn't be as bad as it is"; the 8148 test: the lit
// shader on the fire's pixels is NOT the cost -- models 0.95-1.03 ms of GPU a frame with the fire drawn plain vs
// 0.8-0.96 with it lit; 8137: fx_fire_dahlia alone ~14,400 draws a second of ~5 triangles, ~5.7 us of GPU each; 8145:
// neighbouring fire meshes differ by their moving UVs and material colour (the fade), which 8138 / 8147 can't join):
// a run of neighbours in the see-through list that differ only by moving UVs, material colour and (with 8147's array)
// their fire textures go into one draw, each mesh's corners with its own values (uniform arrays by run of corners,
// the vertex shader picks them by gl_VertexID: the same sums with the same numbers, so the same picture), in the same
// order. Turns 8147's array on again with it. OpenGL only. "[librw draw] port 8149:" every 30 s. PS2X_8149_OFF=1: as
// 8148 (one draw each unless alike in everything)
bool runShader8149()
{
    static int s_ok = -1; // (asked on the window thread when the first lit program is made)
    if (s_ok < 0)
    {
        const char *e = std::getenv("PS2X_8149_OFF");
        const bool off = e && e[0] && e[0] != '0';
        s_ok = (!off && (joinRenderer9951() || dx9Join9952())) ? 1 : 0; // (port 9951: VULKAN too; port 9952: DIRECTX 9)
        std::fprintf(stderr, "[librw draw] port 8149: see-through neighbours with their own moving UVs / fade colour drawn together %s\n",
                     s_ok ? "(on)" : off ? "(off: PS2X_8149_OFF=1)" : "(off: not on this renderer)");
    }
    return s_ok == 1;
}
struct Val8149 // port 8149: one run's own moving UVs and material colour (DrawParams' values for that mesh and pass)
{
    int uvOn = 0, matOn = 0;
    float uvU[3] = {1, 0, 0}, uvV[3] = {0, 1, 0};
    float mat[4] = {1, 1, 1, 1};
    float w8150[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0}; // port 8150: its model matrix's 3 rows (none: as is)
};
// port 8150 (12-11 on 8149: "The fire is better, but not the best"; 8149 run: 8138/8147/8149 joined ~2,000 of
// 676,000 fire meshes in 30 s, because most fire meshes have a scaled matrix (8145: "corners"), which 8138 couldn't take
// into the world on the CPU without changing 2109's spot light test in the model's own space): a joined run with its own
// values (8147 / 8149) now keeps every mesh's corners in its own space and gives each run its own model matrix (3 rows,
// uniforms, picked by gl_VertexID as 8149's values), which the vertex shader uses wherever it used u_world: the same
// numbers as drawn alone, so the same picture, scaled or not. OpenGL only. PS2X_8150_OFF=1: as 8149
bool on8150()
{
    static const bool on = [] {
        const char *e = std::getenv("PS2X_8150_OFF");
        const bool v = !(e && e[0] && e[0] != '0');
        std::fprintf(stderr, "[librw draw] port 8150: joined fire draws keep each mesh's own (scaled) matrix %s\n", v ? "(on)" : "(off: PS2X_8150_OFF=1)");
        return v;
    }();
    return on;
}
struct Runs8147
{
    const Ps2xLibrwPreviewMesh *mesh = nullptr; // the joined mesh drawn with them (set around its drawList call)
    GLuint tex = 0;
    std::vector<std::pair<int, int>> runs; // (first corner, layer)
    std::vector<Val8149> vals; // port 8149: each run's own values (empty: the draw's own for all)
    bool worlds8150 = false;   // port 8150: the corners are in their own spaces, each run's matrix in vals
    float atlas9952[4] = {0, 0, 0, 0}; // port 9952: tex is an atlas: tile width / atlas width, tile height / atlas height, tiles a row
    int texW9952 = 0, texH9952 = 0;
};
Runs8147 g_runs8147;
GLuint g_runVbo9952 = 0; // port 9952: each corner's run number (DIRECTX 9), filled for each joined draw
// in drawList, before its draw: the array and the runs as this chunk's (corners counted from start)
// (1: the array is on for this draw; 2: port 8149's per-run values are)
int arrApply8147(const Ps2xLibrwPreviewMesh &m, size_t start, size_t count)
{
    if (g_runs8147.mesh != &m || !g_cur || g_cur->uRuns8147 < 0 || g_cur->uRunCount8147 < 0 || g_runs8147.runs.empty())
        return 0;
    GLint iv[32];
    int k = 0;
    for (const auto &r : g_runs8147.runs)
    {
        if (k >= runCap9952()) // (port 9952: 8 on DIRECTX 9)
            break;
        iv[k * 2] = r.first - static_cast<int>(start);
        iv[k * 2 + 1] = r.second;
        ++k;
    }
    glUniform2iv(g_cur->uRuns8147, k, iv);
    glUniform1i(g_cur->uRunCount8147, k);
    int out = 0;
    if (dx9Join9952()) // port 9952: each corner's run number (DIRECTX 9 has no gl_VertexID), as in_weights.x
    {
        static std::vector<float> s_run;
        s_run.assign(count, 0.0f);
        for (int i = 0; i < k; ++i)
        {
            const long from = std::max(0L, static_cast<long>(iv[i * 2]));
            for (size_t c = static_cast<size_t>(from); c < count; ++c)
                s_run[c] = static_cast<float>(i);
        }
        GLint before = 0;
        glGetIntegerv(GL_ARRAY_BUFFER_BINDING, &before);
        if (!g_runVbo9952)
            glGenBuffers(1, &g_runVbo9952);
        glBindBuffer(GL_ARRAY_BUFFER, g_runVbo9952);
        glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(count * sizeof(float)), s_run.data(), GL_STREAM_DRAW);
        glVertexAttribPointer(3, 1, GL_FLOAT, GL_FALSE, sizeof(float), nullptr); // in_weights
        glEnableVertexAttribArray(3);
        glBindBuffer(GL_ARRAY_BUFFER, static_cast<GLuint>(before));
        out |= 8;
    }
    if (!g_runs8147.vals.empty() && g_runs8147.vals.size() >= static_cast<size_t>(k) && g_cur->uVals8149 >= 0 && g_cur->uRunOn8149 >= 0 &&
        g_cur->uRunUvU8149 >= 0 && g_cur->uRunUvV8149 >= 0 && g_cur->uRunMat8149 >= 0) // port 8149
    {
        GLint on[32];
        float u[48], v[48], mc[64];
        for (int i = 0; i < k; ++i)
        {
            const Val8149 &x = g_runs8147.vals[static_cast<size_t>(i)];
            on[i * 2] = x.uvOn;
            on[i * 2 + 1] = x.matOn;
            std::memcpy(u + i * 3, x.uvU, sizeof x.uvU);
            std::memcpy(v + i * 3, x.uvV, sizeof x.uvV);
            std::memcpy(mc + i * 4, x.mat, sizeof x.mat);
        }
        glUniform2iv(g_cur->uRunOn8149, k, on);
        glUniform3fv(g_cur->uRunUvU8149, k, u);
        glUniform3fv(g_cur->uRunUvV8149, k, v);
        glUniform4fv(g_cur->uRunMat8149, k, mc);
        glUniform1i(g_cur->uVals8149, 1);
        out |= 2;
        if (g_runs8147.worlds8150 && g_cur->uWorlds8150 >= 0 && g_cur->uRunW8150 >= 0) // port 8150
        {
            float w[192];
            for (int i = 0; i < k; ++i)
                std::memcpy(w + i * 12, g_runs8147.vals[static_cast<size_t>(i)].w8150, sizeof(float) * 12u);
            glUniform4fv(g_cur->uRunW8150, k * 3, w);
            glUniform1i(g_cur->uWorlds8150, 1);
            out |= 4;
        }
    }
    if (!g_runs8147.tex || g_cur->uArr8147 < 0)
        return out;
    glUniform1i(g_cur->uArr8147, 1);
    out |= 1;
    if (g_runs8147.atlas9952[0] > 0.0f) // port 9952: an atlas (DIRECTX 9): read unsmoothed, the shader does the rest
    {
        const uint32_t f9 = GetRenderState(TEXTUREFILTER);
        auto mode = [](uint32_t a) { return a == Texture::CLAMP || a == Texture::BORDER ? 1.0f : a == Texture::MIRROR ? 2.0f : 0.0f; };
        const float tex[4] = {static_cast<float>(g_runs8147.texW9952), static_cast<float>(g_runs8147.texH9952),
                              (f9 == Texture::NEAREST || f9 == Texture::MIPNEAREST || f9 == Texture::LINEARMIPNEAREST) ? 0.0f : 1.0f, 0.0f};
        const float wrap[4] = {mode(GetRenderState(TEXTUREADDRESSU)), mode(GetRenderState(TEXTUREADDRESSV)), 0.0f, 0.0f};
        if (g_cur->uAtlasTile9952 >= 0)
            glUniform4fv(g_cur->uAtlasTile9952, 1, g_runs8147.atlas9952);
        if (g_cur->uAtlasTex9952 >= 0)
            glUniform4fv(g_cur->uAtlasTex9952, 1, tex);
        if (g_cur->uAtlasWrap9952 >= 0)
            glUniform4fv(g_cur->uAtlasWrap9952, 1, wrap);
        glActiveTexture(GL_TEXTURE0 + kArrUnit8147);
        glBindTexture(GL_TEXTURE_2D, g_runs8147.tex);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glActiveTexture(GL_TEXTURE0);
        return out;
    }
    const uint32_t f = GetRenderState(TEXTUREFILTER);
    const GLint filt = (f == Texture::NEAREST || f == Texture::MIPNEAREST || f == Texture::LINEARMIPNEAREST) ? GL_NEAREST : GL_LINEAR;
    auto wrap = [](uint32_t a) -> GLint
    {
        return a == Texture::CLAMP ? GL_CLAMP_TO_EDGE : a == Texture::BORDER ? GL_CLAMP_TO_BORDER : a == Texture::MIRROR ? GL_MIRRORED_REPEAT : GL_REPEAT;
    };
    glActiveTexture(GL_TEXTURE0 + kArrUnit8147);
    glBindTexture(GL_TEXTURE_2D_ARRAY, g_runs8147.tex);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, filt);
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, filt);
    {
        // port 11740: TEXTURE FILTERING for the joined meshes too (smooth ones only), never above the GPU's most
        static float s_most11740 = 0.0f;
        if (s_most11740 <= 0.0f)
        {
            s_most11740 = 1.0f;
            glGetFloatv(0x84FF, &s_most11740); // GL_MAX_TEXTURE_MAX_ANISOTROPY
            if (s_most11740 < 1.0f)
                s_most11740 = 1.0f;
        }
        float a11740 = static_cast<float>(ps2xAniso11740For(1, filt == GL_LINEAR ? 1 : 0));
        if (a11740 > s_most11740)
            a11740 = s_most11740;
        if (s_most11740 > 1.0f)
            glTexParameterf(GL_TEXTURE_2D_ARRAY, 0x84FE, a11740); // GL_TEXTURE_MAX_ANISOTROPY
    }
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, wrap(GetRenderState(TEXTUREADDRESSU)));
    glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, wrap(GetRenderState(TEXTUREADDRESSV)));
    glActiveTexture(GL_TEXTURE0);
    return out;
}

// port 9950 (12-17, the per-draw rework: "fewer draw calls by joining still props"; 8167's 12-12 run: of
// 56,162 still-model meshes 8166 could have joined, 49,345 were cut off because the next one had another texture).
// Every still model's texture is now also copied once, on the GPU, into a layer of a texture array of its size (32
// layers each, up to 64 MB in all), and kept there until the room changes or a texture leaves the GPU (9601's
// handle number moves on). 8166 then joins neighbours with different textures when theirs share an array: each run
// of corners reads its own layer, with the same smoothing and repeat as its own texture, so the same texels and the
// same picture, in the same order. Not for env-map masks or palette stand-ins (their own sampling). OpenGL (and
// VULKAN with 9953). "[librw draw] port 9950:" every 30 s. PS2X_9950_OFF=1: one texture per joined draw, as 8166
bool on9950()
{
    static const bool on = [] {
        const char *e = std::getenv("PS2X_9950_OFF");
        const bool v = !(e && e[0] && e[0] != '0');
        std::fprintf(stderr, "[librw draw] port 9950: still models' textures kept in texture arrays, so neighbours with other textures join %s\n",
                     v ? "(on)" : "(off: PS2X_9950_OFF=1)");
        return v;
    }();
    if (!on || !runShader8149() || !on8150() || joinVramCap9952() == 0u) // (port 9952: no video memory for it here)
        return false;
    if (dx9Join9952() && !g_copy8147 && !g_failed8147) // port 9952: DIRECTX 9's atlas copies (8147's arrays are off there)
        g_copy8147 = reinterpret_cast<CopyImage8147>(ps2x::glw::proc("glCopyImageSubData"));
    return (arrShader8147() || dx9Join9952()) && g_copy8147 != nullptr && !g_failed8147;
}
struct Arr9950
{
    GLuint tex = 0;
    int w = 0, h = 0, used = 0;
    int cap = 32;             // port 9952: layers it holds (an atlas: its tiles)
    int atlasW = 0, atlasH = 0; // port 9952: an atlas (DIRECTX 9): its size, tiles in rows of atlasW / w (0: an array)
    bool tiled10109 = false;  // port 10109: layers of 256 x 256 holding smaller repeating textures tiled
};
struct Layer9950
{
    Raster *r = nullptr;
    int arr = -1, layer = -1;
};
constexpr int kLayers9950 = 32;
constexpr size_t kBytesCap9950 = static_cast<size_t>(64) << 20;
std::vector<Arr9950> g_arrs9950;
std::unordered_map<GLuint, Layer9950> g_layer9950; // a texture -> its array and layer (kept across frames)
std::unordered_map<GLuint, Layer9950> g_layer10109; // port 10109: a texture -> its tiled array and layer (+ its tiling)
uint64_t g_gen9950 = 0, g_serial9950 = ~0ull;
size_t g_bytes9950 = 0;
uint64_t g_copies9950 = 0, g_full9950 = 0, g_asked9950 = 0;
uint64_t g_tiled10109 = 0, g_tileCopies10109 = 0; // port 10109 (the log's)
// port 9999b (12-17: one VRAM budget per platform, the 3DS under 6 MB): the joining arrays / atlases ask the
// shared renderer base (9999) before they make more: none while the whole count plus the new one would pass its
// budget (pxrVramBudget, 0 = none on PC). Their bytes go into its count as textures, unless the base made them itself
// (native VULKAN: its own texture calls counted them already). PS2X_9999B_OFF=1: 9952's own cap only, as before
size_t g_added9999b = 0; // (what this file added to the base's count: taken off again when the arrays go)
bool on9999b()
{
    static const bool on = [] {
        const char *e = std::getenv("PS2X_9999B_OFF");
        const bool v = !(e && e[0] && e[0] != '0');
        std::fprintf(stderr, "[librw draw] port 9999b: joining arrays keep to the platform's VRAM budget %s\n", v ? "(on)" : "(off: PS2X_9999B_OFF=1)");
        return v;
    }();
    return on;
}
bool baseSees9999b() { return pxr() != nullptr; } // (a backend in use = native VULKAN with 8503: our texture calls go through it and are counted there)
bool fits9999b(size_t bytes)
{
    if (!on9999b())
        return true;
    const size_t budget = pxrVramBudget();
    return budget == 0u || pxrVramUsed(-1) + bytes <= budget;
}
void made9999b(size_t bytes)
{
    if (on9999b() && !baseSees9999b())
    {
        pxrVramAdd(PXR_VRAM_TEXTURES, static_cast<long long>(bytes));
        g_added9999b += bytes;
    }
}
int64_t g_usedMs9950 = 0, g_logMs9950 = 0;
void forget9950(bool free)
{
    g_layer9950.clear();
    g_layer10109.clear(); // (port 10109)
    for (Arr9950 &a : g_arrs9950)
        a.used = 0;
    if (!free)
        return;
    for (Arr9950 &a : g_arrs9950)
        if (a.tex)
            glDeleteTextures(1, &a.tex);
    g_arrs9950.clear();
    g_bytes9950 = 0;
    if (g_added9999b != 0u) // (port 9999b)
    {
        pxrVramAdd(PXR_VRAM_TEXTURES, -static_cast<long long>(g_added9999b));
        g_added9999b = 0u;
    }
}
// once a window frame: the arrays given back when no still model has asked for 30 s; the log line
void tidy9950()
{
    const int64_t now = nowMs6000();
    if (!g_arrs9950.empty() && g_usedMs9950 != 0 && now - g_usedMs9950 > 30000)
    {
        forget9950(true);
        std::fprintf(stderr, "[librw draw] port 9950: texture arrays given back (not used for 30 s)\n");
    }
    if (g_logMs9950 == 0)
        g_logMs9950 = now;
    else if (now - g_logMs9950 >= 30000 && g_asked9950 != 0)
    {
        std::fprintf(stderr, "[librw draw] port 9950: last 30 s: %llu textures copied into %zu arrays (%.1f MB), %llu asks, %llu not taken (full)\n",
                     static_cast<unsigned long long>(g_copies9950), g_arrs9950.size(), static_cast<double>(g_bytes9950) / 1048576.0,
                     static_cast<unsigned long long>(g_asked9950), static_cast<unsigned long long>(g_full9950));
        if (g_tiled10109 != 0u) // port 10109
            std::fprintf(stderr, "[librw draw] port 10109: last 30 s: %llu repeating textures tiled into the shared 256 x 256 arrays (%llu copies)\n",
                         static_cast<unsigned long long>(g_tiled10109), static_cast<unsigned long long>(g_tileCopies10109));
        g_tiled10109 = g_tileCopies10109 = 0u;
        g_copies9950 = g_full9950 = g_asked9950 = 0;
        g_logMs9950 = now;
    }
}
// the array (*tex) and layer that raster r's texture has (copied in when first asked); -1: none (drawn alone)
int layerFor9950(Raster *r, GLuint *tex)
{
    *tex = 0;
    if (!r || !on9950() || r->width <= 0 || r->height <= 0 || g_pal5600.count(r) != 0u)
        return -1;
    ++g_asked9950;
    if (g_gen9950 != g_gen9601 || g_serial9950 != g_serial) // (a texture may have left the GPU, or a new room)
    {
        forget9950(false);
        g_gen9950 = g_gen9601;
        g_serial9950 = g_serial;
    }
    gl3::Gl3Raster *n = PLUGINOFFSET(gl3::Gl3Raster, r, gl3::nativeRasterOffset);
    if (!n->texid || n->isCompressed || n->numLevels > 1 || n->autogenMipmap || n->fbo ||
        (n->internalFormat != GL_RGBA8 && n->internalFormat != GL_RGBA))
        return -1;
    g_usedMs9950 = nowMs6000();
    if (auto it = g_layer9950.find(n->texid); it != g_layer9950.end())
    {
        if (it->second.r == r)
        {
            *tex = g_arrs9950[static_cast<size_t>(it->second.arr)].tex;
            return it->second.layer;
        }
        return -1; // (another raster on the same texture: drawn alone)
    }
    int ai = -1;
    for (size_t i = 0; i < g_arrs9950.size() && ai < 0; ++i)
        if (g_arrs9950[i].w == r->width && g_arrs9950[i].h == r->height && g_arrs9950[i].used < g_arrs9950[i].cap && !g_arrs9950[i].tiled10109)
            ai = static_cast<int>(i);
    if (ai < 0 && dx9Join9952()) // port 9952: an atlas of tiles of this size (DIRECTX 9), at least 4 tiles, at most 2048 a side
    {
        const int side = std::max(512, std::min(2048, std::max(r->width, r->height) * 4));
        const int cols = side / r->width, rows = side / r->height;
        const size_t bytes = static_cast<size_t>(side) * static_cast<size_t>(side) * 4u;
        if (cols * rows < 2 || g_bytes9950 + bytes > std::min(kBytesCap9950, joinVramCap9952()) || g_arrs9950.size() >= 256u ||
            !fits9999b(bytes)) // (port 9999b)
        {
            ++g_full9950;
            return -1;
        }
        Arr9950 a;
        a.w = r->width;
        a.h = r->height;
        a.atlasW = a.atlasH = side;
        a.cap = cols * rows;
        GLint active = GL_TEXTURE0;
        glGetIntegerv(GL_ACTIVE_TEXTURE, &active);
        glActiveTexture(GL_TEXTURE0 + kArrUnit8147);
        GLint was = 0;
        glGetIntegerv(GL_TEXTURE_BINDING_2D, &was);
        glGenTextures(1, &a.tex);
        glBindTexture(GL_TEXTURE_2D, a.tex);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, side, side, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
        glBindTexture(GL_TEXTURE_2D, static_cast<GLuint>(was));
        glActiveTexture(static_cast<GLenum>(active));
        if (!a.tex)
            return -1;
        g_bytes9950 += bytes;
        made9999b(bytes); // (port 9999b)
        g_arrs9950.push_back(a);
        ai = static_cast<int>(g_arrs9950.size() - 1u);
    }
    if (ai < 0)
    {
        const size_t bytes = static_cast<size_t>(r->width) * static_cast<size_t>(r->height) * 4u * kLayers9950;
        if (g_bytes9950 + bytes > std::min(kBytesCap9950, joinVramCap9952()) || g_arrs9950.size() >= 256u || // (port 9952: the platform's cap)
            !fits9999b(bytes)) // (port 9999b)
        {
            ++g_full9950;
            return -1;
        }
        Arr9950 a;
        a.w = r->width;
        a.h = r->height;
        GLint active = GL_TEXTURE0;
        glGetIntegerv(GL_ACTIVE_TEXTURE, &active);
        glActiveTexture(GL_TEXTURE0 + kArrUnit8147);
        GLint was = 0;
        glGetIntegerv(GL_TEXTURE_BINDING_2D_ARRAY, &was);
        glGenTextures(1, &a.tex);
        glBindTexture(GL_TEXTURE_2D_ARRAY, a.tex);
        glTexImage3D(GL_TEXTURE_2D_ARRAY, 0, GL_RGBA8, a.w, a.h, kLayers9950, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
        glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAX_LEVEL, 0);
        glBindTexture(GL_TEXTURE_2D_ARRAY, static_cast<GLuint>(was));
        glActiveTexture(static_cast<GLenum>(active));
        if (!a.tex)
            return -1;
        g_bytes9950 += bytes;
        made9999b(bytes); // (port 9999b)
        g_arrs9950.push_back(a);
        ai = static_cast<int>(g_arrs9950.size() - 1u);
    }
    Arr9950 &a = g_arrs9950[static_cast<size_t>(ai)];
    if (a.atlasW > 0) // port 9952: into its tile
    {
        const int cols = a.atlasW / a.w;
        g_copy8147(n->texid, GL_TEXTURE_2D, 0, 0, 0, 0, a.tex, GL_TEXTURE_2D, 0, (a.used % cols) * a.w, (a.used / cols) * a.h, 0, a.w, a.h, 1);
    }
    else
        g_copy8147(n->texid, GL_TEXTURE_2D, 0, 0, 0, 0, a.tex, GL_TEXTURE_2D_ARRAY, 0, 0, 0, a.used, a.w, a.h, 1);
    ++g_copies9950;
    static int s_checks = 0;
    if (s_checks < 3) // (the first copies: an OpenGL error turns arrays off for good, as 8147's)
    {
        ++s_checks;
        if (const GLenum err = glGetError(); err != GL_NO_ERROR)
        {
            g_failed8147 = true;
            std::fprintf(stderr, "[librw draw] port 9950: copying a texture into an array failed (OpenGL error 0x%X): arrays off\n", static_cast<unsigned>(err));
            return -1;
        }
    }
    g_layer9950[n->texid] = Layer9950{r, ai, a.used};
    *tex = a.tex;
    return a.used++;
}

// port 10109 (12-19, "yeah let's combine everything. in those areas"; 8167's runs: of the still models' meshes
// 8166 could join, most were cut because "next had another texture": 9950's arrays are one per texture SIZE, so a
// 64 x 64 prop never joined a 128 x 128 one). A repeating texture (both ways WRAP) whose sides are powers of two from 16
// to 256 now goes into a shared array of 256 x 256 layers, copied over its whole layer side by side (a 64 x 128 one: 4 x 2
// times), and the run reads it at its UV x its size / 256. Repeated like that, every texel's neighbours are the ones
// the texture's own repeat gives, so the GPU's smoothing reads the same 4 texels with the same weights (the sizes are
// powers of two: the UV scale is exact): the same colours. Textures that clamp or mirror, other sizes, and DIRECTX 9
// (its atlas, 9952): as 9950. The run's layer number carries the tiling (bits 12-15 / 16-19: the u / v shift).
// PS2X_10109_OFF=1: one array per size, as 9950
bool on10109()
{
    static const bool on = [] {
        const char *e = std::getenv("PS2X_10109_OFF");
        const bool v = !(e && e[0] && e[0] != '0');
        std::fprintf(stderr, "[librw draw] port 10109: repeating prop textures of different sizes share one array (tiled), so they join %s\n",
                     v ? "(on)" : "(off: PS2X_10109_OFF=1, one array per size)");
        return v;
    }();
    return on;
}
constexpr int kTile10109 = 256;
int shift10109(int n) // log2 of a power of two from 16 to 256; -1 otherwise
{
    for (int s = 4; s <= 8; ++s)
        if (n == (1 << s))
            return s;
    return -1;
}
int layerFor10109(Raster *r, GLuint *tex, uint8_t addrU, uint8_t addrV)
{
    const bool wrapU = addrU == 0u || addrU == Texture::WRAP, wrapV = addrV == 0u || addrV == Texture::WRAP;
    if (!r || !on10109() || !on9950() || dx9Join9952() || !wrapU || !wrapV || shift10109(r->width) < 0 || shift10109(r->height) < 0 ||
        g_pal5600.count(r) != 0u || !g_copy8147)
        return layerFor9950(r, tex);
    *tex = 0;
    ++g_asked9950;
    if (g_gen9950 != g_gen9601 || g_serial9950 != g_serial) // (as 9950's: a texture may have left the GPU, or a new room)
    {
        forget9950(false);
        g_gen9950 = g_gen9601;
        g_serial9950 = g_serial;
    }
    gl3::Gl3Raster *n = PLUGINOFFSET(gl3::Gl3Raster, r, gl3::nativeRasterOffset);
    if (!n->texid || n->isCompressed || n->numLevels > 1 || n->autogenMipmap || n->fbo ||
        (n->internalFormat != GL_RGBA8 && n->internalFormat != GL_RGBA))
        return -1;
    g_usedMs9950 = nowMs6000();
    const int code = ((8 - shift10109(r->width)) << 12) | ((8 - shift10109(r->height)) << 16);
    if (auto it = g_layer10109.find(n->texid); it != g_layer10109.end())
    {
        if (it->second.r == r)
        {
            *tex = g_arrs9950[static_cast<size_t>(it->second.arr)].tex;
            return it->second.layer | code;
        }
        return -1;
    }
    int ai = -1;
    for (size_t i = 0; i < g_arrs9950.size() && ai < 0; ++i)
        if (g_arrs9950[i].tiled10109 && g_arrs9950[i].used < g_arrs9950[i].cap)
            ai = static_cast<int>(i);
    if (ai < 0)
    {
        const size_t bytes = static_cast<size_t>(kTile10109) * kTile10109 * 4u * kLayers9950;
        if (g_bytes9950 + bytes > std::min(kBytesCap9950, joinVramCap9952()) || g_arrs9950.size() >= 256u || !fits9999b(bytes))
        {
            ++g_full9950;
            return layerFor9950(r, tex);
        }
        Arr9950 a;
        a.w = a.h = kTile10109;
        a.tiled10109 = true;
        GLint active = GL_TEXTURE0;
        glGetIntegerv(GL_ACTIVE_TEXTURE, &active);
        glActiveTexture(GL_TEXTURE0 + kArrUnit8147);
        GLint was = 0;
        glGetIntegerv(GL_TEXTURE_BINDING_2D_ARRAY, &was);
        glGenTextures(1, &a.tex);
        glBindTexture(GL_TEXTURE_2D_ARRAY, a.tex);
        glTexImage3D(GL_TEXTURE_2D_ARRAY, 0, GL_RGBA8, a.w, a.h, kLayers9950, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
        glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAX_LEVEL, 0);
        glBindTexture(GL_TEXTURE_2D_ARRAY, static_cast<GLuint>(was));
        glActiveTexture(static_cast<GLenum>(active));
        if (!a.tex)
            return -1;
        g_bytes9950 += bytes;
        made9999b(bytes);
        g_arrs9950.push_back(a);
        ai = static_cast<int>(g_arrs9950.size() - 1u);
    }
    Arr9950 &a = g_arrs9950[static_cast<size_t>(ai)];
    for (int y = 0; y < kTile10109; y += r->height)
        for (int x = 0; x < kTile10109; x += r->width)
        {
            g_copy8147(n->texid, GL_TEXTURE_2D, 0, 0, 0, 0, a.tex, GL_TEXTURE_2D_ARRAY, 0, x, y, a.used, r->width, r->height, 1);
            ++g_tileCopies10109;
        }
    ++g_copies9950;
    ++g_tiled10109;
    static int s_checks10109 = 0;
    if (s_checks10109 < 3)
    {
        ++s_checks10109;
        if (const GLenum err = glGetError(); err != GL_NO_ERROR)
        {
            g_failed8147 = true;
            std::fprintf(stderr, "[librw draw] port 10109: tiling a texture into an array failed (OpenGL error 0x%X): arrays off\n", static_cast<unsigned>(err));
            return -1;
        }
    }
    g_layer10109[n->texid] = Layer9950{r, ai, a.used};
    *tex = a.tex;
    return (a.used++) | code;
}

// port 9950, posed (12-17: "posed characters joined"; 8167's run: 116,295 posed meshes never joined, enemies ~35
// draws a frame outside): a character posed on the GPU (8111 / 8112) drew each of its pieces alone, each with the same
// bones. Neighbouring pieces of one character that 8166 would draw alike are now one draw: their bind-pose corners,
// bones + weights one after the other, the character's bones once, each piece's own material colour, moving UVs and
// (9950) texture layer picked per run of corners: the same sums, the same order, the same picture. PS2X_9950_POSED_OFF=1:
// each piece alone, as before
bool onPosed9950()
{
    static const bool on = [] {
        const char *e = std::getenv("PS2X_9950_POSED_OFF");
        const bool v = !(e && e[0] && e[0] != '0');
        std::fprintf(stderr, "[librw draw] port 9950 (posed): a posed character's pieces drawn alike put into one draw %s\n", v ? "(on)" : "(off: PS2X_9950_POSED_OFF=1)");
        return v;
    }();
    return on;
}
// port 9950, grouped (12-17: "draw repeated props in one call"): 8166 only joined neighbours, so two of the same chair or
// crate with another prop drawn between them stayed apart. Within a stretch of still props (nothing else drawn
// between), a prop may now join an earlier group drawn alike when its box in the world can't touch any prop it would
// be drawn before instead of after. Solid draws with the depth test and depth writes on give the same picture in any
// order when they never share a point in space (a pixel's nearest surface wins either way; an exact tie needs a
// shared point), so the picture is the same. Posed pieces and props without a box never move. PS2X_9950_MOVE_OFF=1: only
// neighbours, as 8166
bool onMove9950()
{
    static const bool on = [] {
        const char *e = std::getenv("PS2X_9950_MOVE_OFF");
        const bool v = !(e && e[0] && e[0] != '0');
        std::fprintf(stderr, "[librw draw] port 9950 (grouped): repeated still props drawn alike grouped when their boxes can't touch %s\n", v ? "(on)" : "(off: PS2X_9950_MOVE_OFF=1)");
        return v;
    }();
    return on;
}
struct Bounds9952
{
    const float *data = nullptr;
    size_t n = 0;
    float lo[3] = {0, 0, 0}, hi[3] = {0, 0, 0};
};
std::unordered_map<const void *, Bounds9952> g_bounds9952; // a still mesh's own box (forgotten with the room)
uint64_t g_boundsSerial9952 = ~0ull;
// the world box of a still mesh drawn with model matrix r (column-major 4x4, as Ps2xLibrwPreviewModel::m), padded;
// false: none
bool worldBox9952(const Ps2xLibrwPreviewMesh &m, const float *r, float out[6])
{
    if (g_boundsSerial9952 != g_serial)
    {
        g_bounds9952.clear();
        g_boundsSerial9952 = g_serial;
    }
    if (m.pos.size() < 3u)
        return false;
    Bounds9952 &b = g_bounds9952[&m];
    if (b.data != m.pos.data() || b.n != m.pos.size())
    {
        b.data = m.pos.data();
        b.n = m.pos.size();
        for (int k = 0; k < 3; ++k)
            b.lo[k] = b.hi[k] = m.pos[static_cast<size_t>(k)];
        for (size_t i = 3; i + 2 < m.pos.size(); i += 3)
            for (int k = 0; k < 3; ++k)
            {
                b.lo[k] = std::min(b.lo[k], m.pos[i + static_cast<size_t>(k)]);
                b.hi[k] = std::max(b.hi[k], m.pos[i + static_cast<size_t>(k)]);
            }
    }
    for (int k = 0; k < 3; ++k)
    {
        out[k] = 3.0e38f;
        out[3 + k] = -3.0e38f;
    }
    for (int c = 0; c < 8; ++c)
    {
        const float x = (c & 1) ? b.hi[0] : b.lo[0], y = (c & 2) ? b.hi[1] : b.lo[1], z = (c & 4) ? b.hi[2] : b.lo[2];
        for (int k = 0; k < 3; ++k)
        {
            const float v = x * r[k] + y * r[4 + k] + z * r[8 + k] + r[12 + k];
            out[k] = std::min(out[k], v);
            out[3 + k] = std::max(out[3 + k], v);
        }
    }
    for (int k = 0; k < 3; ++k)
    {
        if (!std::isfinite(out[k]) || !std::isfinite(out[3 + k]))
            return false;
        const float pad = 0.01f + 1.0e-4f * std::max(std::fabs(out[k]), std::fabs(out[3 + k])); // (the GPU's own rounding)
        out[k] -= pad;
        out[3 + k] += pad;
    }
    return true;
}
bool apart9952(const float a[6], const float b[6])
{
    for (int k = 0; k < 3; ++k)
        if (a[3 + k] < b[k] || b[3 + k] < a[k])
            return true;
    return false;
}

// port 8151 (12-11: "Yeah build it"; room 205's run: the level near the mirror 0.8-1.0 ms of GPU a frame, big
// solid surfaces like ho_metal01 ~0.07 ms each): the lit fragment shader can throw a pixel away (its cut-out test), and
// a shader that can do that keeps the GPU from testing depth before it shades, so every pixel of a wall or a model
// hidden behind another is shaded in full (torch, its shadow lookups, fog, light picture) and then dropped. A solid
// draw whose pixels can never be thrown away -- its texture's lowest alpha x its corners' lowest alpha x its material
// alpha at or over the cut, no 4424 part, not the light picture's pass -- and every draw that writes no depth (the
// see-through ones: fire, smoke, sparks, Alessa's particles; a pixel they throw away would write nothing either way)
// is drawn with the same program built with
// the depth test first (layout(early_fragment_tests)): the same pixels kept, the same colours, the hidden ones never
// shaded. Its values are copied from the scene's program when first used in a scene. OpenGL only. "[librw draw] port
// 8151:" every 30 s. PS2X_8151_OFF=1: one program as before
bool on8151()
{
    static const bool on = [] {
        const char *e = std::getenv("PS2X_8151_OFF");
        const bool v = !(e && e[0] && e[0] != '0') && !gpuRunning10513();
        std::fprintf(stderr, "[librw draw] port 8151: solid draws that never cut a pixel tested for depth before shading %s\n",
                     v ? "(on)" : (e && e[0] && e[0] != '0') ? "(off: PS2X_8151_OFF=1)" : "(off: not on this renderer)");
        return v;
    }();
    return on;
}
int minAlpha8151(const std::string &name) // the texture's lowest texel alpha (0-255), -1 when not known
{
    static std::unordered_map<std::string, std::pair<const void *, int>> cache;
    auto img = ps2xLibrwPreviewTexture(name);
    if (!img || !ps2xPvHasPixels5605(*img))
        return -1;
    auto &c = cache[name];
    if (c.first != img.get())
    {
        int lo = 255;
        const size_t n = ps2xPvTexels5605(*img);
        for (size_t i = 0; i < n && lo > 0; ++i)
            lo = std::min(lo, static_cast<int>(ps2xPvAlpha5605(*img, i)));
        c = {img.get(), n ? lo : -1};
    }
    return c.second;
}
int minVertAlpha8151(const Ps2xLibrwPreviewMesh &m, size_t n) // its corners' lowest alpha (0-255)
{
    struct E { const uint8_t *data = nullptr; size_t size = 0; int lo = 255; };
    static std::unordered_map<const Ps2xLibrwPreviewMesh *, E> cache;
    if (m.rgba.size() < n * 4u)
        return 255;
    E &e = cache[&m];
    if (e.data != m.rgba.data() || e.size != m.rgba.size())
    {
        e.data = m.rgba.data();
        e.size = m.rgba.size();
        e.lo = 255;
        for (size_t v = 0; v < m.rgba.size() / 4u && e.lo > 0; ++v)
            e.lo = std::min(e.lo, static_cast<int>(m.rgba[v * 4u + 3u]));
    }
    return e.lo;
}
bool canEarly8151(const Ps2xLibrwPreviewMesh &m, size_t n, const DrawParams &d, Raster *raster)
{
    if (!raster || d.seeThrough != 0 || d.cutPart4424 != 0 || d.lightPic == 1 || test8148())
        return false;
    const int t = d.envMask != 0 ? 255 : minAlpha8151(m.texture);
    if (t < 0)
        return false;
    const float cut = d.alphaRef >= 0.0f ? d.alphaRef : 0.125f;
    const float matA = d.matOn != 0 ? d.mat[3] : 1.0f;
    const float lowest = (static_cast<float>(t) / 255.0f) * (static_cast<float>(minVertAlpha8151(m, n)) / 255.0f) * matA;
    return lowest >= cut + 1.0f / 255.0f; // (a step of margin: the shader's sums round)
}
struct Sync8151
{
    GLint src, dst;
    GLenum type;
};
std::vector<Sync8151> g_sync8151;
GLuint g_syncFrom8151 = 0, g_syncTo8151 = 0;
uint64_t g_syncedScene8151 = ~0ull;
uint64_t g_early8151 = 0, g_solid8151 = 0, g_seeEarly8151 = 0, g_see8151 = 0;
int64_t g_at8151 = 0;
// port 8162 (12-12: with 8157 on, "the screen goes black" each time the torch shines into the mirror; his
// three runs: play_8157_on.bat black, play_8158_on.bat fine): the light picture's draws took 8151's twin as it was
// left by the scene's draws, and some of the program's values are set only by the scene's own draws, never by the
// preview's (material colour uMatOn / uMatColor, moving UVs uUvOn / uUvU / uUvV, 7209's spot, 8147-8150's runs...).
// The preview's own program keeps whatever its last scene draw set there, the twin whatever ITS last draw set -- in
// the mirror rooms the twin's last draw could be one with a black material colour, and the light picture's colour is
// the corner colour x that: a black light picture, so the whole screen multiplied by black. Now, before the twin draws
// the light picture, every value the preview's program doesn't have (so no copy of it ever reaches the twin) is taken
// from the program the light picture would have used (the same values as before 8157), and after any scene draw with
// the twin all the preview's values are copied again: the same values, so the same picture
bool g_scene8162 = false;
struct Sync8162
{
    GLint src, dst;
    GLenum type;
};
void sync8162(LitShader &from, LitShader &to, GLuint host)
{
    struct List
    {
        GLuint from = 0, to = 0;
        std::vector<Sync8162> v;
    };
    static List list;
    const GLuint fp = from.shader->program, tp = to.shader->program;
    if (list.from != fp || list.to != tp)
    {
        list.from = fp;
        list.to = tp;
        list.v.clear();
        GLint count = 0;
        glGetProgramiv(tp, GL_ACTIVE_UNIFORMS, &count);
        for (GLint i = 0; i < count; ++i)
        {
            char name[128];
            GLint size = 0;
            GLenum type = 0;
            glGetActiveUniform(tp, static_cast<GLuint>(i), sizeof name, nullptr, &size, &type, name);
            std::string base = name;
            if (base.size() > 3 && base.compare(base.size() - 3, 3, "[0]") == 0)
                base.erase(base.size() - 3);
            if (size > 4 || base.compare(0, 3, "gl_") == 0) // (big arrays: bones and runs, only read when the draw sets their switch)
                continue;
            for (GLint k = 0; k < size; ++k)
            {
                const std::string nm = size > 1 ? base + "[" + std::to_string(k) + "]" : base;
                if (glGetUniformLocation(host, nm.c_str()) >= 0)
                    continue; // (the preview has it: copyAll / the slots give it)
                const GLint sl = glGetUniformLocation(fp, nm.c_str()), dl = glGetUniformLocation(tp, nm.c_str());
                if (sl >= 0 && dl >= 0)
                    list.v.push_back({sl, dl, type});
            }
        }
        std::fprintf(stderr, "[librw draw] port 8162: the light picture's twin %u takes %zu values only the scene sets from program %u\n",
                     tp, list.v.size(), fp);
    }
    to.shader->use();
    for (const Sync8162 &c : list.v)
    {
        float f[16];
        GLint iv[4];
        switch (c.type)
        {
        case GL_FLOAT: glGetUniformfv(fp, c.src, f); glUniform1fv(c.dst, 1, f); break;
        case GL_FLOAT_VEC2: glGetUniformfv(fp, c.src, f); glUniform2fv(c.dst, 1, f); break;
        case GL_FLOAT_VEC3: glGetUniformfv(fp, c.src, f); glUniform3fv(c.dst, 1, f); break;
        case GL_FLOAT_VEC4: glGetUniformfv(fp, c.src, f); glUniform4fv(c.dst, 1, f); break;
        case GL_FLOAT_MAT3: glGetUniformfv(fp, c.src, f); glUniformMatrix3fv(c.dst, 1, GL_FALSE, f); break;
        case GL_FLOAT_MAT4: glGetUniformfv(fp, c.src, f); glUniformMatrix4fv(c.dst, 1, GL_FALSE, f); break;
        case GL_INT: case GL_BOOL: case GL_SAMPLER_2D: case GL_SAMPLER_2D_ARRAY: case GL_UNSIGNED_INT_SAMPLER_2D:
            glGetUniformiv(fp, c.src, iv); glUniform1iv(c.dst, 1, iv); break;
        case GL_INT_VEC2: case GL_BOOL_VEC2: glGetUniformiv(fp, c.src, iv); glUniform2iv(c.dst, 1, iv); break;
        case GL_INT_VEC3: case GL_BOOL_VEC3: glGetUniformiv(fp, c.src, iv); glUniform3iv(c.dst, 1, iv); break;
        case GL_INT_VEC4: case GL_BOOL_VEC4: glGetUniformiv(fp, c.src, iv); glUniform4iv(c.dst, 1, iv); break;
        default: break;
        }
    }
    forgetWorld10544(to.shader); // port 10544
}

// the early program, with every value the scene's program holds now (once a scene)
LitShader *early8151()
{
    if (!on8151() || !g_cur || !g_cur->shader || !g_host8151 || !g_fs8151)
        return nullptr;
    // port 8154 (12-12, mirror rooms slower on 8151, the Otherworld one most): 8151 also stood in for 4413's
    // shine program (its pass writes no depth), so every shine pass (metal, mirrors, env-mapped models) was drawn
    // with the plain lit program -- its base colour added again instead of the shine -- and each switch between the
    // two programs rebuilt the value list (480 names looked up) and logged a line: 62,817 lines in his run. Now only
    // the scene's own lit program gets its early twin; any other program draws as before 8151. PS2X_8154_OFF=1: as 8151
    static const bool off8154 = [] { const char *e = std::getenv("PS2X_8154_OFF"); return e && e[0] && e[0] != '0'; }();
    if (!off8154 && g_cur != g_litProg8154)
        return nullptr;
    LitShader *E = progReady(g_host8151, g_fs8151, false, nullptr, false, true);
    if (!E || !E->shader || E == g_cur)
        return nullptr;
    g_scene8162 = true; // port 8162: the scene's per-mesh values go into the twin from here
    const GLuint from = g_cur->shader->program, to = E->shader->program;
    if (from != g_syncFrom8151 || to != g_syncTo8151)
    {
        g_syncFrom8151 = from;
        g_syncTo8151 = to;
        g_sync8151.clear();
        GLint count = 0;
        glGetProgramiv(to, GL_ACTIVE_UNIFORMS, &count);
        for (GLint i = 0; i < count; ++i)
        {
            char name[128];
            GLint size = 0;
            GLenum type = 0;
            glGetActiveUniform(to, static_cast<GLuint>(i), sizeof name, nullptr, &size, &type, name);
            std::string base = name;
            if (base.size() > 3 && base.compare(base.size() - 3, 3, "[0]") == 0)
                base.erase(base.size() - 3);
            for (GLint k = 0; k < size; ++k)
            {
                const std::string nm = size > 1 ? base + "[" + std::to_string(k) + "]" : base;
                const GLint sl = glGetUniformLocation(from, nm.c_str()), dl = glGetUniformLocation(to, nm.c_str());
                if (sl >= 0 && dl >= 0)
                    g_sync8151.push_back({sl, dl, type});
            }
        }
        std::fprintf(stderr, "[librw draw] port 8151: early program %u for program %u: %zu values follow it\n", to, from, g_sync8151.size());
    }
    if (g_syncedScene8151 != g_scene8151)
    {
        g_syncedScene8151 = g_scene8151;
        E->fullCopy = true; // (port 8157: its values aren't the preview's now; a light picture draw copies them all again)
        E->shader->use();
        for (const Sync8151 &c : g_sync8151)
        {
            float f[16];
            GLint iv[4];
            switch (c.type)
            {
            case GL_FLOAT: glGetUniformfv(from, c.src, f); glUniform1fv(c.dst, 1, f); break;
            case GL_FLOAT_VEC2: glGetUniformfv(from, c.src, f); glUniform2fv(c.dst, 1, f); break;
            case GL_FLOAT_VEC3: glGetUniformfv(from, c.src, f); glUniform3fv(c.dst, 1, f); break;
            case GL_FLOAT_VEC4: glGetUniformfv(from, c.src, f); glUniform4fv(c.dst, 1, f); break;
            case GL_FLOAT_MAT3: glGetUniformfv(from, c.src, f); glUniformMatrix3fv(c.dst, 1, GL_FALSE, f); break;
            case GL_FLOAT_MAT4: glGetUniformfv(from, c.src, f); glUniformMatrix4fv(c.dst, 1, GL_FALSE, f); break;
            case GL_INT: case GL_BOOL: case GL_SAMPLER_2D: case GL_SAMPLER_2D_ARRAY: case GL_UNSIGNED_INT_SAMPLER_2D:
                glGetUniformiv(from, c.src, iv); glUniform1iv(c.dst, 1, iv); break;
            case GL_INT_VEC2: case GL_BOOL_VEC2: glGetUniformiv(from, c.src, iv); glUniform2iv(c.dst, 1, iv); break;
            case GL_INT_VEC3: case GL_BOOL_VEC3: glGetUniformiv(from, c.src, iv); glUniform3iv(c.dst, 1, iv); break;
            case GL_INT_VEC4: case GL_BOOL_VEC4: glGetUniformiv(from, c.src, iv); glUniform4iv(c.dst, 1, iv); break;
            default: break;
            }
        }
        forgetWorld10544(E->shader); // port 10544
        g_cur->shader->use();
    }
    return E;
}

// blend: see-through (blended by its alpha); else solid, as raylib's preview draws it (alpha out 1: only cut, never
// blended -- librw would blend any raster with alpha)
// lit (port 2103): drawn with the game's shader and these values; the material colour then goes to it, not into the
// vertex colours
void drawList(const Ps2xLibrwPreviewMesh &m, const std::vector<float> *posed, Matrix *world, uint32_t matColour,
              Raster *raster, bool blend, Ps2xLibrwDrawStats &stats, const DrawParams *lit = nullptr,
              const std::vector<float> *posedNrm = nullptr)
{
    const size_t n = (posed ? posed->size() : m.pos.size()) / 3u;
    if (n < 3u)
        return;
    Time8137 time8137(m, blend, n / 3u); // port 8137 (log only)
    Query12902 query12902(blend, n / 3u); // port 12902 (log only)
    Draw11015 draw11015(m.texture, blend, lit != nullptr, n / 3u); // port 11015 (log only)
    Split12905 split12905(m, posed, raster, world, lit, n / 3u); // port 12905 (log only; ends first, so the logs above aren't in it)
    const float *pos = posed ? posed->data() : m.pos.data();
    const std::vector<float> &nv = posed ? (posedNrm ? *posedNrm : m.nrm) : m.nrm;
    const bool nrmOk = nv.size() >= n * 3u;
    if (lit)
        matColour = 0xFFFFFFFFu;
    const bool uvOk = m.uv.size() >= n * 2u;
    const bool rgbaOk = m.rgba.size() >= n * 4u;
    const uint32_t mr = matColour & 0xFFu, mg = (matColour >> 8) & 0xFFu, mb = (matColour >> 16) & 0xFFu, ma = matColour >> 24;
    // port 8135 (12-11: the burning house's cutscene halves the frame rate; play_5600_off.bat "is faster"): a
    // palette texture costs the GPU up to 8 lookups a pixel (5600's own smoothing: 4 indices, then 4 palette colours),
    // and the fire, smoke and glass are drawn see-through in many layers over the same pixels (IGC 3: 95 models, 9,000
    // triangles, 1.7-1.9 ms of GPU time). A texture drawn see-through now uses its plain RGBA copy (5600's own, made
    // once when first needed and kept), smoothed by the GPU itself; solid draws keep the palette. "[librw draw] port
    // 8135:" every 30 s with how many see-through meshes used it. PS2X_8135_OFF=1: the palette lookup as before
    static const bool k8135 = [] {
        const char *e = std::getenv("PS2X_8135_OFF");
        const bool on = !(e && e[0] && e[0] != '0');
        std::fprintf(stderr, "[librw draw] port 8135: see-through draws use plain RGBA textures %s\n",
                     on ? "(on)" : "(off: PS2X_8135_OFF=1, the palette lookup as before)");
        return on;
    }();
    const bool rgba8135 = k8135 && blend && raster && g_pal5600.count(raster) != 0u;
    raster = drawable5600(raster, overrideHasPal5600() && !rgba8135); // port 5600: its RGBA copy for librw's own shader
    if (rgba8135)
    {
        static uint64_t s_n8135 = 0u;
        static int64_t s_at8135 = 0;
        ++s_n8135;
        const int64_t now8135 = nowMs6000();
        if (now8135 - s_at8135 >= 30000)
        {
            if (s_at8135 != 0)
                std::fprintf(stderr, "[librw draw] port 8135: last 30 s: %llu see-through meshes drawn with plain RGBA textures (%d RGBA copies made so far)\n",
                             static_cast<unsigned long long>(s_n8135), g_pal5600Fallbacks);
            s_at8135 = now8135;
            s_n8135 = 0u;
        }
    }
    bind5601(raster);
    SetRenderStatePtr(TEXTURERASTER, raster);
    // port 4411: Found checking librw against the game's code. RenderWare's PS2 driver sets the GS's CLAMP_1 and TEX1_1
    // from each texture's own addressing and filter (a clamped texture doesn't repeat, a NEAREST one isn't smoothed);
    // librw drew every texture repeating and smoothed, so a clamped one's edge picked up its far side when smoothed (thin
    // lines along the edges of signs, decals, cut-outs). Now each mesh is drawn with its texture's own (CLAMP / BORDER:
    // clamped; others repeat; NEAREST: not smoothed; others smoothed, no mipmaps as on the PS2), then put back.
    // PS2X_4411_OFF=1: as before
    static const bool k4411 = [] { const char *e = std::getenv("PS2X_4411_OFF"); return !(e && *e == '1'); }();
    const bool own4411 = k4411 && raster && (m.addrU != 0u || m.addrV != 0u || m.filter != 0u);
    if (own4411)
    {
        auto addr = [](uint8_t a) { return (a == Texture::CLAMP || a == Texture::BORDER) ? Texture::CLAMP : Texture::WRAP; };
        SetRenderState(TEXTUREADDRESSU, addr(m.addrU));
        SetRenderState(TEXTUREADDRESSV, addr(m.addrV));
        SetRenderState(TEXTUREFILTER, m.filter == Texture::NEAREST ? Texture::NEAREST : Texture::LINEAR);
    }
    gl3::setAlphaBlend(blend);
    LitShader *keep8151 = nullptr; // port 8151: a solid draw that never cuts a pixel: the early program
    if (lit && on8151())
    {
        // (a draw that doesn't write depth -- the see-through ones: fire, smoke, sparks, glass -- may throw pixels
        // away after an early depth test with the same result, as nothing it throws away would have written depth)
        const bool noDepthWrite = GetRenderState(ZWRITEENABLE) == 0 && !test8148();
        ++(noDepthWrite ? g_see8151 : g_solid8151);
        if (noDepthWrite || (!blend && canEarly8151(m, n, *lit, raster)))
            if (LitShader *E = early8151())
            {
                keep8151 = g_cur;
                g_cur = E;
                gl3::im3dOverrideShader = E->shader;
                E->shader->use();
                ++(noDepthWrite ? g_seeEarly8151 : g_early8151);
            }
        const int64_t now8151 = nowMs6000();
        if (g_at8151 == 0)
            g_at8151 = now8151;
        else if (now8151 - g_at8151 >= 30000)
        {
            std::fprintf(stderr, "[librw draw] port 8151: last 30 s: %llu of %llu solid lit draws and %llu of %llu that write no depth (see-through) shaded after the depth test\n",
                         static_cast<unsigned long long>(g_early8151), static_cast<unsigned long long>(g_solid8151),
                         static_cast<unsigned long long>(g_seeEarly8151), static_cast<unsigned long long>(g_see8151));
            g_early8151 = g_solid8151 = g_seeEarly8151 = g_see8151 = 0u;
            g_at8151 = now8151;
        }
    }
    LitShader *pre8158 = nullptr; // port 8158: the twin for the lit pass after a depth-only pass by the scene's program
    if (lit && !keep8151 && !blend && on8158() && g_cur && g_cur->uDepth8158 >= 0 && lit->lightPic != 1 && !test8148() &&
        GetRenderState(ZWRITEENABLE) != 0 && GetRenderState(ZTESTENABLE) != 0)
    {
        ++g_cand8158;
        GLint func = 0;
        glGetIntegerv(GL_DEPTH_FUNC, &func);
        if (func != GL_LEQUAL)
            ++g_notLequal8158;
        else if (LitShader *E = early8151(); E && E->uDepth8158 >= 0)
        {
            pre8158 = E;
            keep8151 = g_cur; // (8151's put-back below makes the scene's program current again)
            ++g_pre8158;
        }
        const int64_t now8158 = nowMs6000();
        if (g_at8158 == 0)
            g_at8158 = now8158;
        else if (now8158 - g_at8158 >= 30000)
        {
            std::fprintf(stderr, "[librw draw] port 8158: last 30 s: %llu of %llu cut-out solid lit draws given depth first (%llu not LEQUAL)\n",
                         static_cast<unsigned long long>(g_pre8158), static_cast<unsigned long long>(g_cand8158),
                         static_cast<unsigned long long>(g_notLequal8158));
            g_pre8158 = g_cand8158 = g_notLequal8158 = 0u;
            g_at8158 = now8158;
        }
    }
    GLboolean mask8158[4] = {GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE};
    if (pre8158)
        glGetBooleanv(GL_COLOR_WRITEMASK, mask8158);
    const uint32 flags = im3d::VERTEXXYZ | im3d::VERTEXRGBA | (raster && uvOk ? im3d::VERTEXUV : 0u);
    split12905.mark(PS2X_SPLIT12905_SETUP); // (port 12905)
    for (size_t start = 0; start + 3u <= n; start += kChunk)
    {
        const size_t count = std::min(kChunk, (n - start) / 3u * 3u);
        if (count < 3u)
            break;
        // port 6000: a level's or a still model's chunk drawn from its kept GPU copy (a posed one: the old way)
        auto sumOf = [&](Sum6000 &s)
        {
            s.add(pos + start * 3u, count * 3u * sizeof(float));
            s.add(nrmOk ? &nv[start * 3u] : nullptr, nrmOk ? count * 3u * sizeof(float) : 0u);
            s.add(rgbaOk ? &m.rgba[start * 4u] : nullptr, rgbaOk ? count * 4u : 0u);
            s.add(uvOk ? &m.uv[start * 2u] : nullptr, uvOk ? count * 2u * sizeof(float) : 0u);
        };
        // port 6009: a posed chunk from its kept buffer while its vertices are the same
        const Use6000 kept = posed ? use6009(&m, start, count, matColour, sumOf) : use6000(pos, start, count, matColour, sumOf);
        const size_t fill = kept.ready ? 0u : count;
        g_verts.resize(fill);
        for (size_t i = 0; i < fill; ++i)
        {
            const size_t v = start + i;
            gl3::Im3DVertex &o = g_verts[i];
            o.setX(pos[v * 3]);
            o.setY(pos[v * 3 + 1]);
            o.setZ(pos[v * 3 + 2]);
            o.setNormalX(nrmOk ? nv[v * 3] : 0.0f);
            o.setNormalY(nrmOk ? nv[v * 3 + 1] : 0.0f);
            o.setNormalZ(nrmOk ? nv[v * 3 + 2] : 1.0f);
            uint32_t r = 255, g = 255, b = 255, a = 255;
            if (rgbaOk)
            {
                r = m.rgba[v * 4];
                g = m.rgba[v * 4 + 1];
                b = m.rgba[v * 4 + 2];
                a = m.rgba[v * 4 + 3];
            }
            if (matColour != 0xFFFFFFFFu) // the material's colour as the game has it this frame (raylib's uMatColor)
            {
                r = r * mr / 255u;
                g = g * mg / 255u;
                b = b * mb / 255u;
                a = a * ma / 255u;
            }
            o.setColor(static_cast<uint8>(r), static_cast<uint8>(g), static_cast<uint8>(b), static_cast<uint8>(a));
            o.setU(uvOk ? m.uv[v * 2] : 0.0f);
            o.setV(uvOk ? m.uv[v * 2 + 1] : 0.0f);
        }
        split12905.mark(PS2X_SPLIT12905_VERTS); // (port 12905)
        for (int pass8158 = pre8158 ? 0 : 1; pass8158 < 2; ++pass8158) // port 8158: 0 = depth only, 1 = lit
        {
            if (pre8158) // (port 8158)
            {
                LitShader *P = pass8158 == 0 ? keep8151 : pre8158;
                g_cur = P;
                gl3::im3dOverrideShader = P->shader;
                P->shader->use();
                if (pass8158 == 0)
                    glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);
                else
                {
                    glColorMask(mask8158[0], mask8158[1], mask8158[2], mask8158[3]);
                    glDepthMask(GL_FALSE);
                }
            }
            if (kept.kept) // port 6000
                draw6000(kept, count, world, flags);
            else
                stream10105(count, world, flags); // port 10105 (was im3d::Transform)
            split12905.mark(PS2X_SPLIT12905_BUFFER); // (port 12905)
            if (lit && split12905.on)
                values12905(*lit); // (port 12905: counts only)
            if (lit)
                litSet(*lit);
            const bool skinned8111 = lit && g_skinAttr8111 && skinChunk8111(start, count); // port 8111
            palApply5600(raster); // port 5600 (after the filter and addressing above are set)
            note8141(false, raster, &m.texture, lit ? static_cast<const void *>(&g_count8141.passes) : static_cast<const void *>(&g_count8141.draws)); // port 8141/8142 (log only; two stand-ins: lit / plain model program)
            const bool fx8148 = lit && g_cur && g_cur->uFx8148 >= 0 && m.texture.compare(0, 3, "fx_") == 0; // port 8148 (test only)
            if (fx8148)
                glUniform1i(g_cur->uFx8148, 1);
            const int arr8147 = arrApply8147(m, start, count); // port 8147 / 8149: (after litSet: our program is current)
            split12905.mark(PS2X_SPLIT12905_VALUES); // (port 12905)
            if (pre8158 && pass8158 == 0)
                glUniform1i(g_cur->uDepth8158, 1); // (port 8158)
            const auto gl11015 = std::chrono::steady_clock::now(); // (port 11015)
            im3d::RenderPrimitive(PRIMTYPETRILIST);
            if (lit) // port 12612 (draw check only)
                note12612("list", m.texture, count, world);
            g_slow11015.glNow += msSince11015(gl11015);
            if (pre8158 && pass8158 == 0)
                glUniform1i(g_cur->uDepth8158, 0);
            split12905.mark(PS2X_SPLIT12905_DRAW); // (port 12905)
            if (arr8147 & 1)
                glUniform1i(g_cur->uArr8147, 0);
            if (arr8147 & 2)
                glUniform1i(g_cur->uVals8149, 0);
            if (arr8147 & 4)
                glUniform1i(g_cur->uWorlds8150, 0); // (port 8150)
            if (arr8147 & 8)
                glDisableVertexAttribArray(3); // (port 9952)
            if (fx8148)
                glUniform1i(g_cur->uFx8148, 0);
            if (skinned8111)
                skinDone8111();
            im3d::End();
            if (pre8158 && pass8158 == 1)
                glDepthMask(GL_TRUE); // (port 8158: as librw's state has it)
        }
        stats.triangles += static_cast<int>(count / 3u);
        split12905.mark(PS2X_SPLIT12905_AFTER); // (port 12905)
    }
    if (keep8151) // (port 8151: the scene's program again)
    {
        g_cur = keep8151;
        gl3::im3dOverrideShader = keep8151->shader;
        keep8151->shader->use();
    }
    stats.meshes++;
    if (own4411) // (port 4411: put back as the rest expects)
    {
        SetRenderState(TEXTUREFILTER, Texture::LINEAR);
        SetRenderState(TEXTUREADDRESSU, Texture::WRAP);
        SetRenderState(TEXTUREADDRESSV, Texture::WRAP);
    }
}

uint32_t matColourOf(const Ps2xLibrwPreviewModel &pm, const Ps2xLibrwPreviewMesh &src) // (raylib preview's, 0214)
{
    if (!src.liveColor)
        return 0xFFFFFFFFu;
    if (src.matIndex >= 0 && static_cast<size_t>(src.matIndex) < pm.matColors.size())
        return pm.matColors[static_cast<size_t>(src.matIndex)];
    return src.matColor;
}

// port 4406: 11-25 ~10:50 PM CT, the burning house: the stair piece that breaks in the cutscene (and a floor
// piece like it) looks off against the stairs and floor around it. It isn't level: it's a model (the stair clump's 8
// Da_wood01 planks, F9 03 / F11 04 of 11-08), so the game lights it as a model (its colours plus the lights) while the
// level around it shows its baked (prelit) colours. Now (always on, a plain fix: 10:53 PM CT) such a piece is
// drawn with the level's own baked colours instead: each vertex takes the colours of the level's vertices within 1.5 m of it that face the same
// way (weighted by how close they are), shown as they are, as the level is (no lights). A vertex with no level near it
// keeps its own colour. The pieces: Da_wood01 (and any names in PS2X_4406_TEXTURES, comma separated, lower case),
// and any other still model whose texture is the level's right where it sits (at least half its corners within 1.5 m
// of level corners with that same texture, facing the same way: a piece of the floor made into a model); those then
// take colours only from that same-textured level. Worked out once per piece and level (a grid of the level's
// vertices, 1 m cells); a model that keeps moving (an item, a door) is left alone.
// PS2X_4406_OFF=1: as before
bool fix4406On()
{
    static const bool off = [] { const char *e = std::getenv("PS2X_4406_OFF"); return e && *e == '1'; }();
    return !off;
}

bool fix4406Texture(const std::string &tex)
{
    static const std::vector<std::string> names = []
    {
        std::vector<std::string> v{"da_wood01"};
        if (const char *e = std::getenv("PS2X_4406_TEXTURES"))
        {
            std::string cur;
            for (const char *c = e;; ++c)
            {
                if (*c == ',' || *c == '\0')
                {
                    if (!cur.empty())
                        v.push_back(cur);
                    cur.clear();
                    if (*c == '\0')
                        break;
                }
                else if (*c != ' ')
                    cur.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(*c))));
            }
        }
        return v;
    }();
    return std::find(names.begin(), names.end(), tex) != names.end();
}

// port 8302: PSP ROOMS: the burning house floor piece that breaks (da_wood_floor_ps2) never took the level's baked
// colours in PSP mode: its texture is the PS2 disc's remake (the PS2's "_ps2" name), while the PSP room around it uses
// the PSP's own name for the same floor, so 4406's same-texture rule found no level with its texture and the piece
// stayed lit as a model (12-10: "on PSP wrong floor texture or lighting", a fix we had for the PS2; PS2 runs
// match it 40 times a run, PSP runs never). Names are now compared without a trailing "_ps2" on either side.
// PS2X_8302_OFF=1: names as they are (4406)
std::string name8302(const std::string &tex)
{
    static const bool off = []
    {
        const char *e = std::getenv("PS2X_8302_OFF");
        const bool o = e && e[0] && e[0] != '0';
        std::fprintf(stderr, "[librw draw] port 8302: breakable pieces match the level's texture with or without \"_ps2\" (PSP rooms)%s\n", o ? " - OFF" : "");
        return o;
    }();
    const size_t n = tex.size();
    if (off || n <= 4u)
        return tex;
    auto lo = [&](size_t i) { return static_cast<char>(std::tolower(static_cast<unsigned char>(tex[i]))); };
    if (lo(n - 4) == '_' && lo(n - 3) == 'p' && lo(n - 2) == 's' && lo(n - 1) == '2')
        return tex.substr(0, n - 4);
    return tex;
}

struct LevelGrid4406
{
    uint64_t key = ~0ull;
    std::vector<float> pos, nrm; // x y z per vertex
    std::vector<uint8_t> rgba;
    std::vector<uint32_t> tex; // per vertex: its texture's number in texIds
    std::unordered_map<std::string, uint32_t> texIds;
    std::unordered_map<int64_t, std::vector<uint32_t>> cells;
    static int64_t cellKey(int x, int y, int z)
    {
        return (static_cast<int64_t>(x & 0x1FFFFF) << 42) | (static_cast<int64_t>(y & 0x1FFFFF) << 21) | static_cast<int64_t>(z & 0x1FFFFF);
    }
};
LevelGrid4406 g_grid4406;

// the level's vertices of the worlds drawn this frame, in a grid; rebuilt when those worlds change
const LevelGrid4406 &levelGrid4406(const std::vector<uint32_t> &guests)
{
    std::vector<std::shared_ptr<const Ps2xLibrwPreviewWorld>> worlds;
    ps2xLibrwPreviewWorlds(worlds);
    uint64_t key = 1469598103934665603ull;
    std::vector<const Ps2xLibrwPreviewWorld *> use;
    for (uint32_t guest : guests)
        for (const auto &w : worlds)
            if (w && w->guest == guest)
            {
                use.push_back(w.get());
                key = (key ^ (static_cast<uint64_t>(guest) * 0x9E3779B97F4A7C15ull ^ w->serial)) * 1099511628211ull;
            }
    LevelGrid4406 &g = g_grid4406;
    if (g.key == key)
        return g;
    g = LevelGrid4406{};
    g.key = key;
    for (const Ps2xLibrwPreviewWorld *w : use)
        for (const Ps2xLibrwPreviewMesh &m : w->meshes)
        {
            const size_t n = m.pos.size() / 3u;
            if (m.seeThrough || !m.prelit || m.rgba.size() < n * 4u || m.nrm.size() < n * 3u)
                continue;
            const uint32_t texId = g.texIds.emplace(name8302(m.texture), static_cast<uint32_t>(g.texIds.size())).first->second; // (port 8302)
            for (size_t v = 0; v < n; ++v)
            {
                const uint32_t at = static_cast<uint32_t>(g.pos.size() / 3u);
                g.tex.push_back(texId);
                g.pos.insert(g.pos.end(), &m.pos[v * 3], &m.pos[v * 3] + 3);
                g.nrm.insert(g.nrm.end(), &m.nrm[v * 3], &m.nrm[v * 3] + 3);
                g.rgba.insert(g.rgba.end(), &m.rgba[v * 4], &m.rgba[v * 4] + 4);
                g.cells[LevelGrid4406::cellKey(static_cast<int>(std::floor(m.pos[v * 3])), static_cast<int>(std::floor(m.pos[v * 3 + 1])),
                                               static_cast<int>(std::floor(m.pos[v * 3 + 2])))]
                    .push_back(at);
            }
        }
    return g;
}

// port 10801 (PS2 BUG FIXES, 12-18: "gaps inside of the house floorboards where the falling through cutscene
// happens", PS2 and PSP, plus the off colour): the original data's floor piece (dh_2_shrine's breaking floor, and any
// other 4406 piece) has cracks of 1-5 mm between its own planks and up to a few cm at the hole's edge, and some
// planks sit 11.7 mm below the floor (asset-index/checks/FLOOR_GAPS_DH.md). Where 4406 bakes a piece (where it
// rests), its outline corners are moved onto the level's edge (taking the level's own colour there, so the two
// meet with no crack and no colour step) or onto the next plank's edge, and corners just below the floor are lifted to
// it (native/ps2x_seam_10801.c, plain C). Its shape then follows the game as before when it moves.
// PS2X_10801_OFF=1, or PS2 BUG FIXES off: as before. PS2X_10801_SNAP_CM (default 5): how far onto the level's edge.
// port 10808 (PS2 BUG FIXES, 12-19 after 10801: "we need to find a new method to hide the seams in the floor it's
// not big seams but they're noticeable"; he chose welding the edges, nothing under the planks, as the floor breaks in
// the cutscene). The breaking floor is one RpAtomic per plank (dh_2_shrine: 20 with floor, 1-9 triangles each), and
// 4406 / 10801 bake each atomic alone: 10801's fit never saw the planks next to it, so the cracks between planks
// stayed, and corners in the middle of a neighbour's edge (T-junctions) leave hairlines the card fills differently.
// Now, where 10801 bakes a piece, the whole group (the frame's still models whose mesh has the same texture, touching
// each other within 2 cm, in atomic order so every plank works out the same answer) is fitted at once, then welded
// (native/ps2x_weld_10808.c): corners up to 3 mm off a neighbour's edge go onto it and each edge is split where a
// corner sits on it. Each plank keeps only its own (split) triangles, so it still falls on its own in the cutscene;
// while it rests where it was welded it is drawn from its world-space corners (no per-plank matrix rounding, so
// shared corners land on the same pixel). PS2X_10808_OFF=1 (or 10801 off): as 10801.
static const std::vector<Ps2xLibrwPreviewModel> *g_models10808 = nullptr;
struct World10808
{
    float m[16] = {};
    std::shared_ptr<Ps2xLibrwPreviewMesh> mesh;
};
static std::unordered_map<const Ps2xLibrwPreviewMesh *, World10808> g_world10808;

static bool weld10808On()
{
    static const bool on = []
    {
        const char *e = std::getenv("PS2X_10808_OFF");
        const bool o = !(e && e[0] == '1');
        std::fprintf(stderr, "[fixes] port 10808: breakable floor welded as one piece (planks fitted together, edges split at corners)%s\n", o ? "" : " - OFF");
        return o;
    }();
    return on;
}

// the welded world-space copy of a baked piece, while the piece is where it was welded
static const World10808 *world10808(const Ps2xLibrwPreviewMesh *baked, const float *mat)
{
    auto it = g_world10808.find(baked);
    if (it == g_world10808.end() || !it->second.mesh || std::memcmp(it->second.m, mat, sizeof it->second.m) != 0)
        return nullptr;
    return &it->second;
}

static Matrix *identity10808()
{
    static Matrix id = []
    {
        Matrix w{};
        w.right = V3d{1.0f, 0.0f, 0.0f};
        w.up = V3d{0.0f, 1.0f, 0.0f};
        w.at = V3d{0.0f, 0.0f, 1.0f};
        w.pos = V3d{0.0f, 0.0f, 0.0f};
        w.flags = 0;
        return w;
    }();
    return &id;
}

// port 10809 (PS2 BUG FIXES, 12-19 after 10808: "There is a single seam left in the floor ... between the normal
// board geometry and the boards that fall down"): (1) 10808 looked for the drawn plank in its group only after dropping
// repeats of the same model, and could drop the drawn one itself, so most planks fell back to 10801 alone (the run:
// 3 of the 20 shrine planks welded); now the drawn one is always kept and each fall-back says why. (2) where the boards
// meet the door threshold's upright front, the threshold's edge runs past a board corner (the level can't be split
// there): that corner goes 3 mm under the threshold, after the boards are split at the level's corners, so the front
// hides the join (native/ps2x_weld_10808.c tuckUnderWalls). PS2X_10809_OFF=1: no tuck (as 10808 with the fixed lookup).
static bool tuck10809On()
{
    static const bool on = []
    {
        const char *e = std::getenv("PS2X_10809_OFF");
        const bool o = e && e[0] == '1';
        std::fprintf(stderr, "[fixes] port 10809: breakable floor edges tucked under the door threshold (and every plank welded)%s\n", o ? " - OFF" : "");
        return !o;
    }();
    return on;
}
static bool skip10809(const char *why, const std::string &tex)
{
    static int lines = 0;
    if (lines < 64)
    {
        ++lines;
        std::fprintf(stderr, "[fixes] port 10809: piece texture %s not welded (%s), 10801 alone\n", tex.c_str(), why);
    }
    return false;
}

static bool group10808(Ps2xLibrwPreviewMesh &out, const Ps2xLibrwPreviewMesh &src, const float *mat, const std::vector<uint32_t> &guests, float snap)
{
    if (!weld10808On() || !g_models10808)
        return false;
    const std::string want = name8302(src.texture);
    struct Part
    {
        uint32_t atomic;
        size_t mi;
        const Ps2xLibrwPreviewMesh *m;
        const float *mat;
        float lo[3], hi[3];
        bool in;
        bool self; // port 10809: the one being drawn
    };
    std::vector<Part> parts;
    for (const Ps2xLibrwPreviewModel &pm : *g_models10808)
    {
        if (!pm.mesh)
            continue;
        const bool other = !pm.posed.empty() || pm.character || pm.offscreen || pm.liveVerts;
        for (size_t mi = 0; mi < pm.mesh->meshes.size(); ++mi)
        {
            const Ps2xLibrwPreviewMesh &m = pm.mesh->meshes[mi];
            const bool isSelf = &m == &src && pm.m == mat; // port 10809: always kept
            if (other && !isSelf)
                continue;
            const size_t mn = m.pos.size() / 3u;
            if (!isSelf && (m.seeThrough || mn < 3u || name8302(m.texture) != want))
                continue;
            Part p{pm.atomic, mi, &m, pm.m, {1e30f, 1e30f, 1e30f}, {-1e30f, -1e30f, -1e30f}, false, isSelf};
            for (size_t v = 0; v < mn; ++v)
                for (int k = 0; k < 3; ++k)
                {
                    const float *q = &m.pos[v * 3];
                    const float w = q[0] * pm.m[k] + q[1] * pm.m[4 + k] + q[2] * pm.m[8 + k] + pm.m[12 + k];
                    p.lo[k] = std::min(p.lo[k], w);
                    p.hi[k] = std::max(p.hi[k], w);
                }
            parts.push_back(p);
        }
    }
    // port 10809: repeats of a model (same atomic, mesh and place) counted once, the drawn one kept (10808 kept the first
    // after sorting and then looked for the drawn one, which it had sometimes dropped)
    std::stable_partition(parts.begin(), parts.end(), [](const Part &p) { return p.self; });
    std::vector<Part> kept;
    kept.reserve(parts.size());
    for (const Part &p : parts)
    {
        bool rep = false;
        for (const Part &k : kept)
            if (k.atomic == p.atomic && k.mi == p.mi && std::memcmp(k.mat, p.mat, 16 * sizeof(float)) == 0)
            {
                rep = true;
                break;
            }
        if (!rep)
            kept.push_back(p);
    }
    parts.swap(kept);
    std::stable_sort(parts.begin(), parts.end(), [](const Part &a, const Part &b) { return a.atomic != b.atomic ? a.atomic < b.atomic : a.mi < b.mi; });
    size_t self = parts.size();
    for (size_t i = 0; i < parts.size(); ++i)
        if (parts[i].self)
            self = i;
    if (self == parts.size())
        return skip10809("drawn piece not in the frame's list", want);
    parts[self].in = true;
    for (bool grew = true; grew;)
    {
        grew = false;
        for (Part &a : parts)
        {
            if (a.in)
                continue;
            for (const Part &b : parts)
            {
                if (!b.in)
                    continue;
                bool touch = true;
                for (int k = 0; k < 3 && touch; ++k)
                    touch = a.lo[k] <= b.hi[k] + 0.02f && b.lo[k] <= a.hi[k] + 0.02f;
                if (touch)
                {
                    a.in = grew = true;
                    break;
                }
            }
        }
    }
    // the group in world space, part by part (atomic order); ours with 4406's colours, the others' as they came
    std::vector<float> pw;
    std::vector<uint8_t> pc;
    std::vector<int> owner;
    size_t ourFirst = 0, ourCount = 0, members = 0;
    int ourOwner = -1;
    float lo[3] = {1e30f, 1e30f, 1e30f}, hi[3] = {-1e30f, -1e30f, -1e30f};
    for (size_t i = 0; i < parts.size(); ++i)
    {
        const Part &p = parts[i];
        if (!p.in)
            continue;
        const bool ours = i == self;
        const Ps2xLibrwPreviewMesh &m = ours ? out : *p.m;
        const size_t mn = m.pos.size() / 3u / 3u * 3u;
        if (ours)
        {
            ourFirst = pw.size() / 3u;
            ourCount = mn;
            ourOwner = static_cast<int>(members);
        }
        for (size_t v = 0; v < mn; ++v)
        {
            const float *q = &m.pos[v * 3];
            for (int k = 0; k < 3; ++k)
            {
                const float w = q[0] * p.mat[k] + q[1] * p.mat[4 + k] + q[2] * p.mat[8 + k] + p.mat[12 + k];
                pw.push_back(w);
                lo[k] = std::min(lo[k], w - 0.2f);
                hi[k] = std::max(hi[k], w + 0.2f);
            }
            for (int k = 0; k < 4; ++k)
                pc.push_back(m.rgba.size() >= (v + 1u) * 4u ? m.rgba[v * 4 + k] : static_cast<uint8_t>(255u));
        }
        for (size_t t = 0; t < mn / 3u; ++t)
            owner.push_back(static_cast<int>(members));
        ++members;
    }
    const size_t n = pw.size() / 3u;
    if (members < 2u)
        return skip10809("no piece next to it", want);
    if (ourOwner < 0 || ourCount < 3u || n > 4096u || out.pos.size() / 3u != ourCount)
        return skip10809("too many corners or a bad count", want);
    // the level's triangles with this texture next to the whole group (as 10801 gathers them for one piece)
    std::vector<float> lw;
    std::vector<uint8_t> lc;
    std::vector<std::shared_ptr<const Ps2xLibrwPreviewWorld>> worlds;
    ps2xLibrwPreviewWorlds(worlds);
    for (uint32_t guest : guests)
        for (const auto &w : worlds)
        {
            if (!w || w->guest != guest)
                continue;
            for (const Ps2xLibrwPreviewMesh &m : w->meshes)
            {
                const size_t mn = m.pos.size() / 3u;
                if (m.seeThrough || !m.prelit || m.rgba.size() < mn * 4u || name8302(m.texture) != want)
                    continue;
                for (size_t t = 0; t + 2 < mn; t += 3)
                {
                    bool near = false;
                    for (size_t c = t; c < t + 3 && !near; ++c)
                        near = m.pos[c * 3] >= lo[0] && m.pos[c * 3] <= hi[0] && m.pos[c * 3 + 1] >= lo[1] && m.pos[c * 3 + 1] <= hi[1] &&
                               m.pos[c * 3 + 2] >= lo[2] && m.pos[c * 3 + 2] <= hi[2];
                    if (!near)
                        continue;
                    lw.insert(lw.end(), &m.pos[t * 3], &m.pos[t * 3] + 9);
                    lc.insert(lc.end(), &m.rgba[t * 4], &m.rgba[t * 4] + 12);
                }
            }
        }
    if (lw.size() < 9u || lw.size() / 3u > 30000u)
        return skip10809(lw.size() < 9u ? "no level floor with its texture next to it" : "too much level next to it", want);
    // port 10809: the level's triangles of any texture next to the group (walls, the door threshold's front), for the tuck
    std::vector<float> ww;
    if (tuck10809On())
        for (uint32_t guest : guests)
            for (const auto &w : worlds)
            {
                if (!w || w->guest != guest)
                    continue;
                for (const Ps2xLibrwPreviewMesh &m : w->meshes)
                {
                    const size_t mn = m.pos.size() / 3u;
                    if (m.seeThrough)
                        continue;
                    for (size_t t = 0; t + 2 < mn && ww.size() / 3u < 30000u; t += 3)
                    {
                        bool near = false;
                        for (size_t c = t; c < t + 3 && !near; ++c)
                            near = m.pos[c * 3] >= lo[0] && m.pos[c * 3] <= hi[0] && m.pos[c * 3 + 1] >= lo[1] && m.pos[c * 3 + 1] <= hi[1] &&
                                   m.pos[c * 3 + 2] >= lo[2] && m.pos[c * 3 + 2] <= hi[2];
                        if (near)
                            ww.insert(ww.end(), &m.pos[t * 3], &m.pos[t * 3] + 9);
                    }
                }
            }
    const int moved = ps2xSeam10801Fit(pw.data(), pc.data(), n, lw.data(), lc.data(), lw.size() / 3u, snap, 0.02f, 0.012f);
    Ps2xWeld10808Out wo;
    const int splits = ps2xWeld10809(pw.data(), n, owner.data(), lw.data(), lw.size() / 3u, ww.empty() ? nullptr : ww.data(), ww.size() / 3u,
                                     ww.empty() ? 0.0f : 0.003f, 0.003f, 0.0005f, ourOwner, &wo); // (port 10809: the tuck)
    if (splits < 0 || wo.n < 3u)
    {
        ps2xWeld10808Free(&wo);
        return skip10809("weld failed", want);
    }
    // our triangles, split: corners carried over from the triangle each came from (uv, the fitted colour, normal)
    const std::vector<float> uv0 = out.uv, nrm0 = out.nrm;
    const bool hasUv = uv0.size() >= ourCount * 2u, hasNrm = nrm0.size() >= ourCount * 3u;
    auto world = std::make_shared<Ps2xLibrwPreviewMesh>(out);
    for (Ps2xLibrwPreviewMesh *dst : {&out, world.get()})
    {
        dst->pos.assign(wo.n * 3u, 0.0f);
        dst->rgba.assign(wo.n * 4u, static_cast<uint8_t>(255u));
        if (hasUv)
            dst->uv.assign(wo.n * 2u, 0.0f);
        if (hasNrm)
            dst->nrm.assign(wo.n * 3u, 0.0f);
    }
    for (size_t c = 0; c < wo.n; ++c)
    {
        const size_t lt = static_cast<size_t>(wo.tri[c]) - ourFirst / 3u; // our own triangle
        const float *w = &wo.bary[c * 3];
        std::memcpy(&world->pos[c * 3], &wo.pos[c * 3], 3 * sizeof(float));
        ps2xSeam10801ToLocal(mat, &wo.pos[c * 3], &out.pos[c * 3]);
        for (int k = 0; k < 4; ++k)
        {
            float a = 0.0f;
            for (int j = 0; j < 3; ++j)
                a += w[j] * pc[(ourFirst + lt * 3u + static_cast<size_t>(j)) * 4u + static_cast<size_t>(k)];
            out.rgba[c * 4 + k] = world->rgba[c * 4 + k] = static_cast<uint8_t>(std::clamp(a + 0.5f, 0.0f, 255.0f));
        }
        if (hasUv)
            for (int k = 0; k < 2; ++k)
            {
                float a = 0.0f;
                for (int j = 0; j < 3; ++j)
                    a += w[j] * uv0[(lt * 3u + static_cast<size_t>(j)) * 2u + static_cast<size_t>(k)];
                out.uv[c * 2 + k] = world->uv[c * 2 + k] = a;
            }
        if (hasNrm)
        {
            float nl[3] = {0.0f, 0.0f, 0.0f};
            for (int k = 0; k < 3; ++k)
                for (int j = 0; j < 3; ++j)
                    nl[k] += w[j] * nrm0[(lt * 3u + static_cast<size_t>(j)) * 3u + static_cast<size_t>(k)];
            for (int k = 0; k < 3; ++k)
            {
                out.nrm[c * 3 + k] = nl[k];
                world->nrm[c * 3 + k] = nl[0] * mat[k] + nl[1] * mat[4 + k] + nl[2] * mat[8 + k];
            }
        }
    }
    const size_t outTris = wo.n / 3u;
    ps2xWeld10808Free(&wo);
    World10808 &rec = g_world10808[&out];
    std::memcpy(rec.m, mat, sizeof rec.m);
    rec.mesh = world;
    std::fprintf(stderr, "[fixes] port 10808: piece texture %s: welded with %zu pieces next to it (%zu corners in all, %d fitted), %zu -> %zu triangles (%d edge splits)\n",
                 src.texture.c_str(), members - 1u, n, moved, ourCount / 3u, outTris, splits);
    return true;
}

void seam10801(Ps2xLibrwPreviewMesh &out, const Ps2xLibrwPreviewMesh &src, const float *mat, const std::vector<uint32_t> &guests)
{
    static const bool off = []
    {
        const char *e = std::getenv("PS2X_10801_OFF");
        const bool o = e && e[0] == '1';
        std::fprintf(stderr, "[fixes] port 10801: breakable pieces fitted into the level's hole (no cracks, same colour at the edge)%s\n", o ? " - OFF" : "");
        return o;
    }();
    static const float snap = []
    {
        const char *e = std::getenv("PS2X_10801_SNAP_CM");
        const float cm = e && *e ? static_cast<float>(std::atof(e)) : 5.0f;
        return std::clamp(cm, 0.0f, 20.0f) * 0.01f;
    }();
    if (off || !ps2xPs2FixesOn())
        return;
    const size_t n = out.pos.size() / 3u;
    if (n < 3u || n > 4096u)
        return;
    if (group10808(out, src, mat, guests, snap)) // port 10808: the whole floor at once, welded
        return;
    std::vector<float> pw(n * 3u);
    float lo[3] = {1e30f, 1e30f, 1e30f}, hi[3] = {-1e30f, -1e30f, -1e30f};
    for (size_t v = 0; v < n; ++v)
    {
        const float *p = &out.pos[v * 3];
        for (int k = 0; k < 3; ++k)
        {
            pw[v * 3 + k] = p[0] * mat[k] + p[1] * mat[4 + k] + p[2] * mat[8 + k] + mat[12 + k];
            lo[k] = std::min(lo[k], pw[v * 3 + k] - 0.2f);
            hi[k] = std::max(hi[k], pw[v * 3 + k] + 0.2f);
        }
    }
    // the level's triangles with the piece's texture (as 8302 names it) next to it, with their baked colours
    const std::string want = name8302(src.texture);
    std::vector<float> lw;
    std::vector<uint8_t> lc;
    std::vector<std::shared_ptr<const Ps2xLibrwPreviewWorld>> worlds;
    ps2xLibrwPreviewWorlds(worlds);
    for (uint32_t guest : guests)
        for (const auto &w : worlds)
        {
            if (!w || w->guest != guest)
                continue;
            for (const Ps2xLibrwPreviewMesh &m : w->meshes)
            {
                const size_t mn = m.pos.size() / 3u;
                if (m.seeThrough || !m.prelit || m.rgba.size() < mn * 4u || name8302(m.texture) != want)
                    continue;
                for (size_t t = 0; t + 2 < mn; t += 3)
                {
                    bool near = false;
                    for (size_t c = t; c < t + 3 && !near; ++c)
                        near = m.pos[c * 3] >= lo[0] && m.pos[c * 3] <= hi[0] && m.pos[c * 3 + 1] >= lo[1] && m.pos[c * 3 + 1] <= hi[1] &&
                               m.pos[c * 3 + 2] >= lo[2] && m.pos[c * 3 + 2] <= hi[2];
                    if (!near)
                        continue;
                    lw.insert(lw.end(), &m.pos[t * 3], &m.pos[t * 3] + 9);
                    lc.insert(lc.end(), &m.rgba[t * 4], &m.rgba[t * 4] + 12);
                }
            }
        }
    if (lw.size() < 9u || lw.size() / 3u > 30000u)
        return;
    const int moved = ps2xSeam10801Fit(pw.data(), out.rgba.data(), n, lw.data(), lc.data(), lw.size() / 3u, snap, 0.02f, 0.012f);
    for (size_t v = 0; v < n; ++v)
        ps2xSeam10801ToLocal(mat, &pw[v * 3], &out.pos[v * 3]);
    std::fprintf(stderr, "[fixes] port 10801: piece texture %s: %d of %zu corners fitted to the level (%zu level triangles next to it)\n",
                 src.texture.c_str(), moved, n, lw.size() / 9u);
}

struct Baked4406
{
    uint64_t levelKey = 0;
    float m[16] = {};
    std::shared_ptr<Ps2xLibrwPreviewMesh> mesh;
    int keptVerts = 0;
    int moves = 0; // times its matrix changed (port 4406's same-texture pieces: 2 = it moves, left alone)
};
std::map<std::pair<uint32_t, const Ps2xLibrwPreviewMesh *>, Baked4406> g_baked4406;

// the piece's mesh with the level's baked colours (nullptr: none of its vertices has level near it)
const Ps2xLibrwPreviewMesh *baked4406(uint32_t atomic, const Ps2xLibrwPreviewMesh &src, const float *mat, const std::vector<uint32_t> &guests)
{
    const bool listed = fix4406Texture(src.texture);
    if (!listed && src.texture.empty())
        return nullptr;
    const LevelGrid4406 &g = levelGrid4406(guests);
    auto &b = g_baked4406[{atomic, &src}];
    if (b.mesh && b.levelKey == g.key && std::memcmp(b.m, mat, sizeof b.m) == 0)
        return b.keptVerts == 0 ? nullptr : b.mesh.get();
    // port 8306: THE STAIR RAILING CHANGING COLOUR (12-10, PSP mode, the burning house stairs cutscene). The
    // breakable stair planks (Da_wood01, 4406's listed pieces) move all through the cutscene, and 4406 worked their
    // colours out again at every new spot (2,697 times in run 134), each time from whichever level corners happened to
    // be within 1.5 m (57/60/63 of 69...), so their colours shifted frame to frame. A listed piece now keeps the
    // colours it got where it first rested until the level changes; its own shape and place still follow the game.
    // PS2X_8306_OFF=1: worked out again at every move (4406)
    static const bool k8306 = []
    {
        const char *e = std::getenv("PS2X_8306_OFF");
        const bool on = !(e && e[0] && e[0] != '0');
        std::fprintf(stderr, "[librw draw] port 8306: breakable pieces keep the level colours of where they rested (PS2X_8306_OFF=1: off)%s\n", on ? "" : " - OFF");
        return on;
    }();
    if (k8306 && listed && b.mesh && b.levelKey == g.key && b.keptVerts > 0)
        return b.mesh.get();
    // port 9609 (12-17 12:27 AM CT after 9607, room 204 dark: "The cooler lid is still orangish, the flashlight hits
    // it now at least"): a piece the game moves after 4406 baked it (the heart cooler's lid, lifted off) lost the level's
    // colours and 9607 lit it by its lights, and the lamp nearest it is orange (0.79 0.68 0.58). Any baked piece now keeps
    // the colours it got where it rested, as 8306 does for the listed planks; its shape and place still follow the game.
    // PS2X_9609_OFF=1: worked out again / left alone once it moves (4406 / 9607)
    static const bool k9609 = []
    {
        const char *e = std::getenv("PS2X_9609_OFF");
        const bool on = !(e && e[0] == '1');
        std::fprintf(stderr, "[librw draw] port 9609: moved pieces keep the level colours of where they rested (PS2X_9609_OFF=1: off)%s\n", on ? "" : " - OFF");
        return on;
    }();
    if (k9609 && !listed && b.mesh && b.levelKey == g.key && b.keptVerts > 0)
        return b.mesh.get();
    if (b.mesh && b.levelKey == g.key && ++b.moves >= 2 && !listed)
    {
        b.keptVerts = 0;
        std::memcpy(b.m, mat, sizeof b.m);
        return nullptr;
    }
    uint32_t sameTex = ~0u;
    if (!listed)
    {
        auto t = g.texIds.find(name8302(src.texture)); // (port 8302)
        if (t == g.texIds.end())
        {
            b.levelKey = g.key;
            std::memcpy(b.m, mat, sizeof b.m);
            if (!b.mesh)
                b.mesh = std::make_shared<Ps2xLibrwPreviewMesh>();
            b.keptVerts = 0;
            return nullptr;
        }
        sameTex = t->second;
    }
    b.levelKey = g.key;
    std::memcpy(b.m, mat, sizeof b.m);
    b.mesh = std::make_shared<Ps2xLibrwPreviewMesh>(src);
    b.keptVerts = 0;
    Ps2xLibrwPreviewMesh &out = *b.mesh;
    const size_t n = src.pos.size() / 3u;
    out.rgba.resize(n * 4u, 255u);
    constexpr float kRadius = 1.5f;
    for (size_t v = 0; v < n; ++v)
    {
        const float *p = &src.pos[v * 3];
        float w3[3], n3[3] = {0.0f, 1.0f, 0.0f};
        for (int k = 0; k < 3; ++k)
            w3[k] = p[0] * mat[k] + p[1] * mat[4 + k] + p[2] * mat[8 + k] + mat[12 + k];
        if (src.nrm.size() >= (v + 1u) * 3u)
        {
            const float *q = &src.nrm[v * 3];
            for (int k = 0; k < 3; ++k)
                n3[k] = q[0] * mat[k] + q[1] * mat[4 + k] + q[2] * mat[8 + k];
            const float l = std::sqrt(n3[0] * n3[0] + n3[1] * n3[1] + n3[2] * n3[2]);
            if (l > 1e-6f)
                for (float &c : n3)
                    c /= l;
        }
        double sum[3] = {}, wsum = 0.0;
        const int cx = static_cast<int>(std::floor(w3[0])), cy = static_cast<int>(std::floor(w3[1])), cz = static_cast<int>(std::floor(w3[2]));
        for (int dx = -2; dx <= 2; ++dx)
            for (int dy = -2; dy <= 2; ++dy)
                for (int dz = -2; dz <= 2; ++dz)
                {
                    auto it = g.cells.find(LevelGrid4406::cellKey(cx + dx, cy + dy, cz + dz));
                    if (it == g.cells.end())
                        continue;
                    for (uint32_t i : it->second)
                    {
                        if (sameTex != ~0u && g.tex[i] != sameTex)
                            continue;
                        const float ex = g.pos[i * 3] - w3[0], ey = g.pos[i * 3 + 1] - w3[1], ez = g.pos[i * 3 + 2] - w3[2];
                        const float d2 = ex * ex + ey * ey + ez * ez;
                        if (d2 > kRadius * kRadius)
                            continue;
                        const float *ln = &g.nrm[i * 3];
                        const float ll = std::sqrt(ln[0] * ln[0] + ln[1] * ln[1] + ln[2] * ln[2]);
                        const float facing = ll > 1e-6f ? (ln[0] * n3[0] + ln[1] * n3[1] + ln[2] * n3[2]) / ll : 0.0f;
                        if (facing <= 0.3f) // (a wall beside a step's top, a step's underside: not the same surface)
                            continue;
                        const double w = static_cast<double>(facing * facing) / (static_cast<double>(d2) + 0.05);
                        for (int k = 0; k < 3; ++k)
                            sum[k] += w * g.rgba[i * 4 + k];
                        wsum += w;
                    }
                }
        if (wsum > 0.0)
        {
            for (int k = 0; k < 3; ++k)
                out.rgba[v * 4 + k] = static_cast<uint8_t>(std::clamp(sum[k] / wsum + 0.5, 0.0, 255.0));
            out.rgba[v * 4 + 3] = src.rgba.size() >= (v + 1u) * 4u ? src.rgba[v * 4 + 3] : 255u;
            ++b.keptVerts;
        }
    }
    out.prelit = true;
    out.lit = true;
    if (!listed && static_cast<size_t>(b.keptVerts) * 2u < n) // (not a piece of the level here)
        b.keptVerts = 0;
    g_world10808.erase(&out); // port 10808: a new bake, its welded copy made again
    if (b.keptVerts > 0)
        seam10801(out, src, mat, guests);
    if (b.keptVerts == 0)
        return nullptr;
    std::fprintf(stderr, "[fixes] port 4406: piece %08x texture %s drawn with the level's baked colours (%d of %zu corners had level near them)\n",
                 atomic, src.texture.c_str(), b.keptVerts, n);
    return b.keptVerts == 0 ? nullptr : b.mesh.get();
}

void setAlphaRef(float ref01) // librw: 0..255, kept when >= ref
{
    if (ref01 <= 0.0f)
    {
        SetRenderState(ALPHATESTFUNC, ALPHAALWAYS);
        return;
    }
    SetRenderState(ALPHATESTFUNC, ALPHAGREATEREQUAL);
    SetRenderState(ALPHATESTREF, static_cast<uint32>(std::clamp(std::ceil(ref01 * 255.0f), 1.0f, 255.0f)));
}

std::vector<uint64_t> g_keys10106; // port 10106: (one buffer, made again each joined draw)
uint64_t hash10114(const void *p, size_t bytes) // port 10114: a fast hash of a mesh's corner data (8 bytes at a time)
{
    const unsigned char *b = static_cast<const unsigned char *>(p);
    uint64_t h = 0xCBF29CE484222325ull ^ bytes;
    size_t i = 0;
    for (; i + 8u <= bytes; i += 8u)
    {
        uint64_t w;
        std::memcpy(&w, b + i, 8u);
        h = (h ^ w) * 0x100000001B3ull;
        h ^= h >> 29;
    }
    for (; i < bytes; ++i)
        h = (h ^ b[i]) * 0x100000001B3ull;
    return h;
}
struct SeeThrough
{
    const Ps2xLibrwPreviewMesh *mesh;
    const std::vector<float> *posed;
    Matrix world;
    bool hasWorld;
    uint32_t matColour;
    int cull;
    float dist2;
    DrawParams d = {};                    // (port 2103)
    const std::vector<float> *posedNrm = nullptr;
    const float *uvm = nullptr;           // the game's moving UVs (Ps2xLibrwPreviewModel::uvAnim), models only
    uint32_t gsAlpha = 0x44u, gsFix = 0x80u; // (port 2108: the game's GS blend, 0205's; 0x44 the usual see-through)
    bool noDual = false;                       // (port 2108: a level mesh drawn by its GS blend: no dual pass)
    bool depthOnly = false;                    // (port 4408: the GS blend leaves the colour as it is: depth only)
    uint64_t pose10106 = 0;                    // port 10106: a posed member's pose number (8110's; 0 = not known)
    uint32_t alphaPassAt = 0;                  // (port 4418: 1 + the model's place in the game's draw order when the
                                               // game drew it in its alpha pass, 0 otherwise)
};

// port 4408: 11-25 11:36 PM CT (check librw against the game's code). The game's see-through list (DrawAllEffects
// 0x1DC6E8, after everything solid) draws a ClimaxT1 model of render mode 6 with DrawWithBlend_1DC868: first with GS
// ALPHA 0x6A ((0 - 0) x FIX + Cd: the colour stays, only its depth is written), then with 0x64 and FIX = its fade
// ((Cs - Cd) x FIX + Cd: mixed in by fade / 128), so it fades without its own back parts showing. A monster close to
// the camera fades out this way (F9 05 of 11-25, the alley: the Straight-Jacket by the camera at gs=0x6a/0x7f then
// gs=0x64/0x35, see-through on the GS, the fence behind it showing). librw drew both as solid models (characters never
// took the game's blend, and 0x64 looked like the usual 0x44), so it stood there fully solid. Now a model drawn with
// such a blend goes on librw's see-through list at the game's place: a GS blend that leaves the colour (A = B, D = Cd)
// writes depth only, and one by FIX (C = FIX) is drawn with that fixed strength as its alpha (FIX / 128, 1 from 0x80),
// the pair kept together and in order. PS2X_4408_OFF=1: as before
bool fix4408On()
{
    static const bool v = [] { const char *e = std::getenv("PS2X_4408_OFF"); return !(e && *e == '1'); }();
    return v;
}
bool gsBlendDepthOnly4408(uint32_t ga) { return (ga & 3u) == ((ga >> 2) & 3u) && ((ga >> 6) & 3u) == 1u; }
bool gsBlendByFix4408(uint32_t ga) { return ((ga >> 4) & 3u) == 2u && ((ga >> 6) & 3u) == 1u && !gsBlendDepthOnly4408(ga); }

// port 2108: the preview's 0205 rules. A blend that adds to (or takes from) what's under it, not the usual see-through
bool gsBlendIsUnusual(uint32_t ga)
{
    const uint32_t gB = (ga >> 2) & 3u, gD = (ga >> 6) & 3u;
    return ga != 0x44u && gD == 1u && gB != 1u;
}
// the GS blend (A - B) x C + D as librw's blend factors and GL's equation (librwGsBlend's, through ps2xGsBlendGl);
// false when a factor has no librw name
bool gsBlendRw(uint32_t ga, uint32_t fix, int &src, int &dst, int &eq)
{
    const uint32_t gA = ga & 3u, gB = (ga >> 2) & 3u, gC = (ga >> 4) & 3u, gD = (ga >> 6) & 3u;
    const bool fixOne = fix >= 0x40u;
    const int c = gC == 0u ? GL_SRC_ALPHA : gC == 1u ? GL_DST_ALPHA : fixOne ? GL_ONE : GL_ZERO;
    const int c1 = gC == 0u ? GL_ONE_MINUS_SRC_ALPHA : gC == 1u ? GL_ONE_MINUS_DST_ALPHA : fixOne ? GL_ZERO : GL_ONE;
    const Ps2xGsBlendGl b = ps2xGsBlendGl(gA, gB, gD, c, c1);
    auto rw = [](int f, int &o)
    {
        switch (f)
        {
        case GL_ZERO: o = BLENDZERO; return true;
        case GL_ONE: o = BLENDONE; return true;
        case GL_SRC_ALPHA: o = BLENDSRCALPHA; return true;
        case GL_ONE_MINUS_SRC_ALPHA: o = BLENDINVSRCALPHA; return true;
        case GL_DST_ALPHA: o = BLENDDESTALPHA; return true;
        case GL_ONE_MINUS_DST_ALPHA: o = BLENDINVDESTALPHA; return true;
        case GL_SRC_COLOR: o = BLENDSRCCOLOR; return true;
        case GL_ONE_MINUS_SRC_COLOR: o = BLENDINVSRCCOLOR; return true;
        case GL_DST_COLOR: o = BLENDDESTCOLOR; return true;
        case GL_ONE_MINUS_DST_COLOR: o = BLENDINVDESTCOLOR; return true;
        default: return false;
        }
    };
    eq = b.eq;
    return rw(b.src, src) && rw(b.dst, dst);
}
// port 2110: a GS subtract (A=0, B=Cs, D=Cd: Cd - Cs x C, as 0x42) takes the texture's colour from what's under it, so
// its black texels take nothing: drawn so whatever its alpha (0205 asked for soft alpha too, so the blood pools'
// blood_pool_sub, solid alpha 0x80 and half black, were drawn solid: black boxes round the bloody footprints, the
// 11-21 Ally list, F9 capture 01, hallway 2). PS2X_LIBRW_SUB_SOLID_OLD=1: 0205's way
bool gsBlendSubtracts(uint32_t ga)
{
    static const bool kOld = []
    {
        const char *e = std::getenv("PS2X_LIBRW_SUB_SOLID_OLD");
        return e && *e == '1';
    }();
    return !kOld && (ga & 3u) == 2u && ((ga >> 2) & 3u) == 0u && ((ga >> 6) & 3u) == 1u;
}
// port 2141: a GS add (A=Cs, B=0, D=Cd: Cs x C + Cd, as 0x48) puts the texture's colour on what's under it, so a
// solid texture is drawn added too, not solid. 11-23 (F9 capture 04, the burning house's 2nd floor, the floor
// breaking in the cutscene): black gaps round the broken boards in librw, the fog-grey room box behind them on the GS.
// The box's 'skybox_light' (material colour 33 18 0, solid texture) is drawn by the GS with ALPHA 0x48 (capture 04's
// packets: RGBAQ 16 9 0 128, added, next to nothing), and librw drew it solid: near black over the gaps.
// PS2X_LIBRW_ADD_SOLID_OLD=1: drawn solid, as before
bool gsBlendAdds(uint32_t ga)
{
    static const bool kOld = []
    {
        const char *e = std::getenv("PS2X_LIBRW_ADD_SOLID_OLD");
        return e && *e == '1';
    }();
    return !kOld && (ga & 3u) == 0u && ((ga >> 2) & 3u) == 2u && ((ga >> 6) & 3u) == 1u;
}
// 0205's "soft alpha": 2 % or more of the texture's texels between 9 and 246 (kept per picture)
bool partialAlpha(const std::string &name)
{
    static std::unordered_map<std::string, std::pair<const void *, bool>> cache;
    auto img = ps2xLibrwPreviewTexture(name);
    if (!img)
        return false;
    auto &c = cache[name];
    if (c.first != img.get())
    {
        size_t partial = 0;
        const size_t n = ps2xPvHasPixels5605(*img) ? ps2xPvTexels5605(*img) : 0u; // (port 5605: by texel)
        for (size_t i = 0; i < n; ++i)
        {
            const uint8_t a = ps2xPvAlpha5605(*img, i);
            partial += (a > 8u && a < 247u) ? 1u : 0u;
        }
        c = {img.get(), partial * 50u >= n};
    }
    return c.second;
}

// port 2144: a level texture that is mostly part-clear (glass): half its texels or more between 9 and 246 (kept per
// picture); its share for the log
int g_levelGlassDrawn = 0; // port 2144 (the log's)
bool glassAlpha(const std::string &name, int *percent = nullptr)
{
    static std::unordered_map<std::string, std::pair<const void *, int>> cache;
    auto img = ps2xLibrwPreviewTexture(name);
    if (!img || !ps2xPvHasPixels5605(*img))
        return false;
    auto &c = cache[name];
    if (c.first != img.get())
    {
        size_t partial = 0;
        const size_t n = ps2xPvTexels5605(*img); // (port 5605: by texel)
        for (size_t i = 0; i < n; ++i)
        {
            const uint8_t a = ps2xPvAlpha5605(*img, i);
            partial += (a > 8u && a < 247u) ? 1u : 0u;
        }
        c = {img.get(), static_cast<int>(partial * 100u / n)};
    }
    if (percent)
        *percent = c.second;
    return c.second >= 50;
}

// port 2103: the preview's rules
uint8_t lightMode(const Ps2xLibrwPreviewMesh &m) { return !m.lit ? 2u : m.prelit ? 1u : 0u; } // (librwLightMode, 0205)
int worldPrelit(const Ps2xLibrwPreviewMesh &m) { return m.prelit && m.lit ? 2 : lightMode(m); } // (0210)

bool envFlag(const char *name, bool dflt)
{
    const char *e = std::getenv(name);
    if (!e || !*e)
        return dflt;
    return *e != '0';
}

// a level's cut (0229 / 0237), as a 0..1 alpha; < 0 = the preview's 1/8
float levelAlphaRef(uint32_t guest)
{
    static const bool kOld = envFlag("PS2X_LIBRW_ALPHAREF_OLD", false), kPass = envFlag("PS2X_LIBRW_ALPHAREF_PASS", true);
    if (kOld)
        return -1.0f;
    uint32_t ar = 0u;
    if (kPass && ps2xLibrwPreviewLevelAlphaRef(guest, ar))
        return std::min(1.0f, (static_cast<float>(ar & 0xFFu) - 0.5f) / 128.0f);
    return 63.0f / 128.0f;
}

// port 4424: the GS's own cut for a level. RenderStateSet230338 state 30 (ALPHATESTREF) puts value x 0.502 (128/255,
// chopped) in TEST AREF, and the TEST the sky driver starts with (StartVideo239628: 0x140B) is ATE on, GEQUAL, AREF
// 0x40, AFAIL FB_ONLY; nothing in the game sets state 29, which would clear AFAIL. So the torch rooms' and outdoor
// modes' 0x80 is AREF 0x40 (alpha >= 1/2), as in the plain rooms, not nearly full alpha. As a 0..1 alpha of librw's
// textures (librw's ps2 raster: a x 255 / 128)
float levelGsCut4424(uint32_t guest)
{
    uint32_t ar = 0u, aref = 0x40u;
    if (ps2xLibrwPreviewLevelAlphaRef(guest, ar))
        aref = static_cast<uint32_t>(static_cast<float>(ar & 0xFFu) * 0.50196081f) & 0xFFu;
    const uint32_t a8 = std::min(255u, aref * 255u / 128u);
    return a8 == 0u ? 0.0f : (static_cast<float>(a8) - 0.5f) / 255.0f;
}

// port 4424: a texture with soft edges: some texels part-clear (alpha 3..251 of 255), at least 1 in 500
bool softTexels4424(const std::string &name)
{
    static std::unordered_map<std::string, std::pair<const void *, bool>> cache;
    auto img = ps2xLibrwPreviewTexture(name);
    if (!img || !ps2xPvHasPixels5605(*img))
        return false;
    auto &c = cache[name];
    if (c.first != img.get())
    {
        size_t partial = 0;
        const size_t n = ps2xPvTexels5605(*img); // (port 5605: by texel)
        for (size_t i = 0; i < n; ++i)
        {
            const uint8_t a = ps2xPvAlpha5605(*img, i);
            partial += (a >= 3u && a <= 251u) ? 1u : 0u;
        }
        c = {img.get(), partial >= 4u && partial * 500u >= n};
    }
    return c.second;
}

// a model's fog as the game drew it (0234: setFog)
void fogOf(DrawParams &d, const Ps2xLibrwDrawScene &scene, uint8_t on, bool colourSet, uint32_t colour)
{
    static const bool kModelFog = envFlag("PS2X_LIBRW_MODEL_FOG", true);
    if (!kModelFog)
        return;
    std::memcpy(d.fog, scene.sceneFog, sizeof d.fog);
    if (on == 0u)
        d.fog[0] = 0.0f;
    const uint32_t c = (on != 2u && colourSet) ? colour : scene.sceneFogColour;
    d.fogColour[0] = static_cast<float>(c & 0xFFu) / 255.0f;
    d.fogColour[1] = static_cast<float>((c >> 8) & 0xFFu) / 255.0f;
    d.fogColour[2] = static_cast<float>((c >> 16) & 0xFFu) / 255.0f;
}

void matOf(DrawParams &d, bool on, uint32_t c)
{
    d.matOn = on ? 1 : 0;
    d.mat[0] = float(c & 0xFFu) / 255.0f;
    d.mat[1] = float((c >> 8) & 0xFFu) / 255.0f;
    d.mat[2] = float((c >> 16) & 0xFFu) / 255.0f;
    d.mat[3] = float(c >> 24) / 255.0f;
}

// a model's place in a torch room (0216 / 0231 / 0235)
// port 7204: an item 7203 darkens with the light picture (the same test as modelLightPic's)
// port 9607 (12-17 12:12 AM CT, room 204 dark, the heart cooler: "the light sorta pops onto it ... light from the
// flashlight doesn't shine onto it either", the same with play_9600_off.bat): the lid is a still model while it sits on
// the cooler, so 4406 gives it the level's baked colours and 7500 darkens it by the light picture. Once the game moves it
// (taken off), 4406 leaves it alone (a moving piece) and it falls back to a group 0x01 prop: drawn after the multiply,
// lit only by the room's orange lamp, no flashlight: it pops bright orange. A piece 4406 once baked now stays darkened
// by the light picture after it moves, lit by its lights as 7203's floor items are (dark in the dark, lit where the
// flashlight falls). With PS2 BUG FIXES on (as 7203). PS2X_9607_OFF=1: as before
std::set<std::pair<uint32_t, const void *>> g_onceBaked9607;
bool onceBaked9607(const Ps2xLibrwPreviewModel &pm)
{
    static const bool off = envFlag("PS2X_9607_OFF", false);
    return !off && !pm.character && pm.posed.empty() && !pm.offscreen && ps2xPs2FixesOn() &&
           g_onceBaked9607.count({pm.atomic, static_cast<const void *>(pm.mesh.get())}) != 0u;
}
bool item7203(const Ps2xLibrwDrawScene &scene, const Ps2xLibrwPreviewModel &pm)
{
    static const bool off7203 = envFlag("PS2X_7203_OFF", false);
    static const bool kGroupsOld = envFlag("PS2X_LIBRW_GROUPS_OLD", false);
    if (scene.lightPicDrawn && onceBaked9607(pm)) // port 9607
        return true;
    return scene.lightPicDrawn && !off7203 && !kGroupsOld && (pm.renderGroups & 0x10u) != 0u && !pm.character &&
           pm.posed.empty() && !pm.offscreen && ps2xPs2FixesOn();
}
// port 7209: (see the 2109 prop branch below)
bool spotBoth7209()
{
    static const bool off = envFlag("PS2X_7209_OFF", false);
    return !off && ps2xPs2FixesOn();
}
// port 10802 (PS2 BUG FIXES): FLAT NOTES AND CARDS CATCH THE FLASHLIGHT ON EITHER FACE. Read from the disc (asset map
// 12-19): every note item (cinventoryitemdef.notes_*, the staff lounge's HO_8_Note = notes_ho_7 included) is a flat
// card with geometry flags 0x37: LIGHT and normals, NOT prelit (its colour stream is all black but unused), normals
// straight up in its own space. So it reaches the draw as lit-not-prelit (uPrelit 0), and 7204 / 7209 / 7215 only
// changed the prelit-black branch (uPrelit 2): the note never took their either-face rule, and a card hung on a wall
// whose up face points into the wall gets N . L <= 0 from the flashlight: never lit. Now a still, non-character mesh
// that is lit and not prelit and is one flat card (every normal within ~8 degrees of the first) takes the flashlight
// and point lights on either face, as 7209 does. Solid shapes (a box's faces differ) are untouched.
// PS2X_10802_OFF=1: as before
bool flatCard10802(const Ps2xLibrwPreviewMesh &m)
{
    static const bool off = envFlag("PS2X_10802_OFF", false);
    if (off || !m.lit || m.prelit || m.nrm.size() < 9u || m.nrm.size() != m.pos.size() || !ps2xPs2FixesOn())
        return false;
    const float ax = m.nrm[0], ay = m.nrm[1], az = m.nrm[2];
    const float al = std::sqrt(ax * ax + ay * ay + az * az);
    if (al < 1e-4f)
        return false;
    for (size_t i = 3; i + 2 < m.nrm.size(); i += 3)
    {
        const float bx = m.nrm[i], by = m.nrm[i + 1], bz = m.nrm[i + 2];
        const float bl = std::sqrt(bx * bx + by * by + bz * bz);
        if (bl < 1e-4f || (ax * bx + ay * by + az * bz) < 0.99f * al * bl)
            return false;
    }
    static bool told = false;
    if (!told)
    {
        told = true;
        std::fprintf(stderr, "[fixes] port 10802: flat card '%s' (%zu corners) takes the flashlight on either face\n",
                     m.texture.c_str(), m.pos.size() / 3u);
    }
    return true;
}
int modelLightPic(const Ps2xLibrwDrawScene &scene, const Ps2xLibrwPreviewModel &pm)
{
    static const bool kGroupsOld = envFlag("PS2X_LIBRW_GROUPS_OLD", false);
    if (!scene.lightPicDrawn)
        return 0;
    const uint32_t grp = pm.renderGroups & 0xFFu;
    if (onceBaked9607(pm)) // port 9607: a 4406 piece the game moved stays under the light picture
        return 2;
    // port 7203 (PS2 BUG FIXES): ITEMS LIT UP IN A DARK TORCH ROOM (12-05 list: "items still lit up in the dark in
    // the sanitarium otherworld laundry room", sa_1_laundry_d). Items lying on the floor are in render group 0x10 as
    // well as 0x01 (SetupItem_191B50 -> 0x192138; game_mechanics.md part 1); in a torch room the PS2 draws group 0x01
    // after the light picture's multiply, so an item shows at its own lights (ambient, lamps) with the room around it
    // black: it glows. With BUG FIXES on, such an item (not a character, not posed) is darkened by the light picture as
    // the room's walls and group 0x04 objects are: dark in the dark, lit where the flashlight falls. Off: as the PS2.
    // PS2X_7203_OFF=1: as the PS2 always
    static const bool off7203 = envFlag("PS2X_7203_OFF", false);
    if (!off7203 && !kGroupsOld && (grp & 0x10u) != 0u && !pm.character && pm.posed.empty() && !pm.offscreen &&
        ps2xPs2FixesOn())
        return 2;
    if (kGroupsOld || grp == 0u)
        return pm.character ? ((pm.lightMask & 4u) != 0u ? 3 : 0) : 2;
    if ((grp & 0x4Bu) == 0u)
        return 2;
    return (pm.lightMask & 4u) != 0u ? 3 : 0;
}

int rwBlend(int rw, int dflt) { return rw >= 1 && rw <= 11 ? rw : dflt; }

// port 6003: ONE READ OF THE BLEND / DEPTH / CULL STATE PER TORCH OR LIGHT DRAW. Each draw handed to librw
// (ps2xLibrwHostDrawMesh: the torch map, the light picture, the effects, the screen passes; ~80 a frame) asked OpenGL
// for the blend, depth and cull state twice: once to set librw's render states the same (RwFromGl) and once more to put
// raylib's state back after (HostGlState), 13 questions each time, and each question can make the driver wait for its
// own thread (NVIDIA's threaded driver). Nothing changes that state between the two (only the program's set-up runs
// there), so now it is asked once and both use the answers: the same values, the same draw, the same state put back.
// PS2X_6003_OFF=1: asked twice, as before.
bool off6003()
{
    static const bool v = [] { const char *e = std::getenv("PS2X_6003_OFF"); return e && e[0] == '1'; }();
    return v;
}
// port 9602: every value HostGlState keeps, asked of the driver (the active unit put back after the units are read)
void glAsk9602(Ps2xGl9602 &g)
{
    g.blend = glIsEnabled(GL_BLEND) ? 1u : 0u;
    g.depthTest = glIsEnabled(GL_DEPTH_TEST) ? 1u : 0u;
    g.cull = glIsEnabled(GL_CULL_FACE) ? 1u : 0u;
    g.stencil = glIsEnabled(GL_STENCIL_TEST) ? 1u : 0u;
    g.scissor = glIsEnabled(GL_SCISSOR_TEST) ? 1u : 0u;
    GLboolean b = GL_TRUE, cm[4] = {GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE};
    glGetBooleanv(GL_DEPTH_WRITEMASK, &b);
    g.depthMask = b ? 1u : 0u;
    glGetBooleanv(GL_COLOR_WRITEMASK, cm);
    for (int i = 0; i < 4; ++i)
        g.colorMask[i] = cm[i] ? 1u : 0u;
    GLint v = 0;
    auto geti = [&](GLenum e) { v = 0; glGetIntegerv(e, &v); return static_cast<int>(v); };
    g.depthFunc = geti(GL_DEPTH_FUNC);
    g.cullMode = geti(GL_CULL_FACE_MODE);
    g.frontFace = geti(GL_FRONT_FACE);
    g.program = geti(GL_CURRENT_PROGRAM);
    g.arrayBuf = geti(GL_ARRAY_BUFFER_BINDING);
    g.vao = geti(GL_VERTEX_ARRAY_BINDING);
    g.srcRgb = geti(GL_BLEND_SRC_RGB);
    g.dstRgb = geti(GL_BLEND_DST_RGB);
    g.srcA = geti(GL_BLEND_SRC_ALPHA);
    g.dstA = geti(GL_BLEND_DST_ALPHA);
    g.eqRgb = geti(GL_BLEND_EQUATION_RGB);
    g.eqA = geti(GL_BLEND_EQUATION_ALPHA);
    g.activeTex = geti(GL_ACTIVE_TEXTURE);
    for (int i = 0; i < 4; ++i)
    {
        glActiveTexture(GL_TEXTURE0 + i);
        g.units[i] = geti(GL_TEXTURE_BINDING_2D);
    }
    glActiveTexture(static_cast<GLenum>(g.activeTex));
}
// port 9602: the caller's OpenGL state as kept by ps2x_glstate_9602.c (asked of the driver only when not known yet, and
// on its checks); false: 9602 off or not in use (the callers ask the driver themselves, as before)
bool glState9602(Ps2xGl9602 &g)
{
    Ps2xGl9602 kept;
    const int r = ps2xGl9602Get(&kept);
    if (r < 0)
        return false;
    if (r > 0 && !ps2xGl9602Verify())
    {
        g = kept;
        return true;
    }
    glAsk9602(g);
    if (r > 0)
        ps2xGl9602Compare(&kept, &g); // (a difference: logged, 9602 off from now; g is the driver's either way)
    ps2xGl9602Put(&g);
    return true;
}

struct GlRead6003
{
    bool have = false;
    GLboolean blend = GL_FALSE, depthTest = GL_FALSE, cull = GL_FALSE, depthMask = GL_TRUE;
    GLint srcRgb = 0, dstRgb = 0, srcA = 0, dstA = 0, eqRgb = 0, eqA = 0, depthFunc = 0, cullMode = 0, frontFace = 0;
    void read()
    {
        Ps2xGl9602 g9602; // port 9602: kept, not asked
        if (glState9602(g9602))
        {
            blend = g9602.blend;
            srcRgb = g9602.srcRgb;
            dstRgb = g9602.dstRgb;
            srcA = g9602.srcA;
            dstA = g9602.dstA;
            eqRgb = g9602.eqRgb;
            eqA = g9602.eqA;
            depthTest = g9602.depthTest;
            depthMask = g9602.depthMask;
            depthFunc = g9602.depthFunc;
            cull = g9602.cull;
            cullMode = g9602.cullMode;
            frontFace = g9602.frontFace;
            have = true;
            return;
        }
        blend = glIsEnabled(GL_BLEND);
        glGetIntegerv(GL_BLEND_SRC_RGB, &srcRgb);
        glGetIntegerv(GL_BLEND_DST_RGB, &dstRgb);
        glGetIntegerv(GL_BLEND_SRC_ALPHA, &srcA);
        glGetIntegerv(GL_BLEND_DST_ALPHA, &dstA);
        glGetIntegerv(GL_BLEND_EQUATION_RGB, &eqRgb);
        glGetIntegerv(GL_BLEND_EQUATION_ALPHA, &eqA);
        depthTest = glIsEnabled(GL_DEPTH_TEST);
        glGetBooleanv(GL_DEPTH_WRITEMASK, &depthMask);
        glGetIntegerv(GL_DEPTH_FUNC, &depthFunc);
        cull = glIsEnabled(GL_CULL_FACE);
        glGetIntegerv(GL_CULL_FACE_MODE, &cullMode);
        glGetIntegerv(GL_FRONT_FACE, &frontFace);
        have = true;
    }
};

// the caller's OpenGL state (raylib's, mid-picture), saved before librw draws and put back after
struct HostGlState
{
    GLboolean depthTest, blend, cull, stencil, scissor, depthMask, colorMask[4];
    GLint depthFunc, cullMode, frontFace, program, activeTex, tex2D, arrayBuf, vao;
    GLint srcRgb, dstRgb, srcA, dstA, eqRgb, eqA;
    GLint units[4] = {};
    void save(const GlRead6003 *known = nullptr) // (port 6003: known = the blend / depth / cull state just read)
    {
        Ps2xGl9602 g; // port 9602: the state kept as it was set, not asked of the driver
        if (glState9602(g))
        {
            depthTest = g.depthTest;
            blend = g.blend;
            cull = g.cull;
            stencil = g.stencil;
            scissor = g.scissor;
            depthMask = g.depthMask;
            for (int i = 0; i < 4; ++i)
                colorMask[i] = g.colorMask[i];
            depthFunc = g.depthFunc;
            cullMode = g.cullMode;
            frontFace = g.frontFace;
            program = g.program;
            activeTex = g.activeTex;
            for (int i = 0; i < 4; ++i)
                units[i] = g.units[i];
            tex2D = units[0];
            arrayBuf = g.arrayBuf;
            vao = g.vao;
            srcRgb = g.srcRgb;
            dstRgb = g.dstRgb;
            srcA = g.srcA;
            dstA = g.dstA;
            eqRgb = g.eqRgb;
            eqA = g.eqA;
            glActiveTexture(GL_TEXTURE0); // (as the units' reading below always left it)
            return;
        }
        const bool k = known && known->have;
        depthTest = k ? known->depthTest : glIsEnabled(GL_DEPTH_TEST);
        blend = k ? known->blend : glIsEnabled(GL_BLEND);
        cull = k ? known->cull : glIsEnabled(GL_CULL_FACE);
        stencil = glIsEnabled(GL_STENCIL_TEST);
        scissor = glIsEnabled(GL_SCISSOR_TEST);
        if (k)
            depthMask = known->depthMask;
        else
            glGetBooleanv(GL_DEPTH_WRITEMASK, &depthMask);
        glGetBooleanv(GL_COLOR_WRITEMASK, colorMask);
        if (k)
        {
            depthFunc = known->depthFunc;
            cullMode = known->cullMode;
            frontFace = known->frontFace;
        }
        else
        {
            glGetIntegerv(GL_DEPTH_FUNC, &depthFunc);
            glGetIntegerv(GL_CULL_FACE_MODE, &cullMode);
            glGetIntegerv(GL_FRONT_FACE, &frontFace);
        }
        glGetIntegerv(GL_CURRENT_PROGRAM, &program);
        glGetIntegerv(GL_ACTIVE_TEXTURE, &activeTex);
        for (int i = 3; i >= 0; --i) // (port 2103: units 1-3 too, the torch's textures and the light picture)
        {
            glActiveTexture(GL_TEXTURE0 + i);
            glGetIntegerv(GL_TEXTURE_BINDING_2D, &units[i]);
        }
        tex2D = units[0];
        glGetIntegerv(GL_ARRAY_BUFFER_BINDING, &arrayBuf);
        glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &vao);
        if (k)
        {
            srcRgb = known->srcRgb;
            dstRgb = known->dstRgb;
            srcA = known->srcA;
            dstA = known->dstA;
            eqRgb = known->eqRgb;
            eqA = known->eqA;
            return;
        }
        glGetIntegerv(GL_BLEND_SRC_RGB, &srcRgb);
        glGetIntegerv(GL_BLEND_DST_RGB, &dstRgb);
        glGetIntegerv(GL_BLEND_SRC_ALPHA, &srcA);
        glGetIntegerv(GL_BLEND_DST_ALPHA, &dstA);
        glGetIntegerv(GL_BLEND_EQUATION_RGB, &eqRgb);
        glGetIntegerv(GL_BLEND_EQUATION_ALPHA, &eqA);
    }
    static void set(GLenum cap, GLboolean on) { on ? glEnable(cap) : glDisable(cap); }
    void restore() const
    {
        set(GL_DEPTH_TEST, depthTest);
        set(GL_BLEND, blend);
        set(GL_CULL_FACE, cull);
        set(GL_STENCIL_TEST, stencil);
        set(GL_SCISSOR_TEST, scissor);
        glDepthMask(depthMask);
        glColorMask(colorMask[0], colorMask[1], colorMask[2], colorMask[3]);
        glDepthFunc(depthFunc);
        glCullFace(cullMode);
        glFrontFace(frontFace);
        glBlendFuncSeparate(srcRgb, dstRgb, srcA, dstA);
        glBlendEquationSeparate(eqRgb, eqA);
        glBindVertexArray(vao);
        glBindBuffer(GL_ARRAY_BUFFER, arrayBuf);
        for (int i = 3; i >= 0; --i)
        {
            glActiveTexture(GL_TEXTURE0 + i);
            glBindTexture(GL_TEXTURE_2D, i == 0 ? tex2D : units[i]);
        }
        glActiveTexture(activeTex);
        glUseProgram(program);
    }
};

int64_t g_lastLog = 0;
Ps2xLibrwDrawStats g_sum;
int g_frames = 0;

// port 4413: Found checking librw against the game's code (F9 10 of 11-24, the nurses' room: GS draws 46 / 47). RenderWare's
// PS2 MatFX draws an env-mapped material twice: the mesh (ALPHA 0x0A: its texture's alpha written to the frame), then, in
// GS context 2, the env texture at texcoords from the normal as the camera sees it, the same lit vertex colours, added
// by the frame's alpha (0x58: Cs x Ad + Cd; without fbAlpha 0x68: x FIX, the coefficient). librw drew only the first pass:
// the shine on the nurses' bodies (and any other env-mapped model) was missing. Now each solid mesh with a MatFX env map
// gets a second, added pass: the preview's shader built again with PS2X_ENV_PASS_4413 (librw's own matfx_env formula:
// env x lit colour x coefficient x (fbAlpha: the texture's alpha), faded by the fog), depth tested on the mesh just
// drawn, not writing depth or alpha. The env frame is the camera's (a material with its own frame logged once).
// PS2X_4413_OFF=1: as before
int g_env4413Drawn = 0;
bool env4413On()
{
    static const bool off = [] { const char *e = std::getenv("PS2X_4413_OFF"); return e && *e == '1'; }();
    return !off;
}

void envPass4413(const Ps2xLibrwDrawScene &scene, const Ps2xLibrwPreviewMesh &m, const std::vector<float> *posed, Matrix *world,
                 uint32_t matColour, Raster *base, const DrawParams &d, Ps2xLibrwDrawStats &stats, const std::vector<float> *posedNrm)
{
    if (!g_cur || m.envTexture.empty() || m.envCoef <= 0.0f || d.lightPic == 1)
        return;
    Raster *er = scene.textures ? rasterForMesh9601(m, 2, stats.textures) : nullptr; // (port 5600: bound by its id: RGBA; 9601)
    if (!er)
        return;
    LitShader *E = progReady(scene.hostProgram, scene.fragmentShader, false, nullptr, true);
    if (!E || !E->shader)
        return;
    static std::unordered_map<std::string, bool> said;
    if (!said[m.envTexture + "|" + m.texture])
    {
        said[m.envTexture + "|" + m.texture] = true;
        std::fprintf(stderr, "[librw draw] port 4413: shine pass: %s over %s, coefficient %.3f, fbAlpha %d, own frame %d%s\n",
                     m.envTexture.c_str(), m.texture.c_str(), m.envCoef, m.envFbAlpha ? 1 : 0, m.envOwnFrame ? 1 : 0,
                     m.envOwnFrame ? " (drawn with the camera's)" : "");
    }
    if (E->copiedAt != g_frames)
    {
        copyAll(*E, scene.hostProgram);
        E->copiedAt = g_frames;
    }
    LitShader *keep = g_cur;
    g_cur = E;
    gl3::im3dOverrideShader = E->shader;
    E->shader->use();
    // the camera's screen right and up in the world, from the world -> clip matrix's first two rows
    const float *p = scene.proj;
    float rt[3] = {p[0], p[4], p[8]}, up[3] = {p[1], p[5], p[9]};
    for (float *v : {rt, up})
    {
        const float l = std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
        if (l > 1e-8f)
            for (int k = 0; k < 3; ++k)
                v[k] /= l;
    }
    glUniform1f(E->uEnvCoef, m.envCoef);
    glUniform3fv(E->uEnvRight, 1, rt);
    glUniform3fv(E->uEnvUp, 1, up);
    // port 4437: in the game's world the PS2 adds the shine by the frame's alpha (ALPHA 0x58, Cs x Ad + Cd) whatever the
    // material's fbAlpha. Every MatFX material on the PS2 disc is an env map with coefficient 1.0 and fbAlpha 0 (247:
    // 129 on characters, 88 on items, 30 on room props; no bump, dual or UV-anim effects; fx4437\matfx_all.txt), and F9 01
    // and 02 of 11-26 (Travis carrying Alessa) have 105 / 106 env-mapped meshes drawn ALPHA 0x0A (their texture's alpha
    // written to the frame), each followed by its env pass at ALPHA 0x58 and none at 0x68. So in the world the shine is x
    // the mesh texture's alpha: on Alessa's burnt skin (SHO_PS2_Burnt_Alessa_1 / _2, alpha mean 32 / 20 of 255: a gloss
    // mask) about a tenth of what librw drew (x 1); textures with full alpha (most items, the nurses) are unchanged. (The
    // examine / pickup view draws its env pass at 0x68 FIX 0x80, x 1: F9 03, the health drink; that view's models don't
    // come through here.) PS2X_4437_OFF=1: by fbAlpha as before
    static const bool off4437 = [] { const char *e = std::getenv("PS2X_4437_OFF"); return e && *e == '1'; }();
    glUniform1i(E->uEnvFba, (m.envFbAlpha || !off4437) ? 1 : 0);
    GLint active = GL_TEXTURE0;
    glGetIntegerv(GL_ACTIVE_TEXTURE, &active);
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, PLUGINOFFSET(gl3::Gl3Raster, er, gl3::nativeRasterOffset)->texid); // (the macro names Gl3Raster bare)
    glActiveTexture(static_cast<GLenum>(active));
    SetRenderState(ZWRITEENABLE, 0);
    SetRenderState(SRCBLEND, BLENDONE);
    SetRenderState(DESTBLEND, BLENDONE);
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(-1.0f, -1.0f);
    // (the texture with its alpha: an env-masked one is drawn from its opaque copy, but fbAlpha needs the alpha)
    Raster *withAlpha = rasterForMesh9601(m, 0, stats.textures); // (port 9601)
    drawList(m, posed, world, matColour, withAlpha ? withAlpha : base, true, stats, &d, posedNrm);
    glPolygonOffset(0.0f, 0.0f);
    glDisable(GL_POLYGON_OFFSET_FILL);
    SetRenderState(SRCBLEND, BLENDSRCALPHA);
    SetRenderState(DESTBLEND, BLENDINVSRCALPHA);
    SetRenderState(ZWRITEENABLE, 1);
    glGetIntegerv(GL_ACTIVE_TEXTURE, &active);
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, scene.torchTex);
    glActiveTexture(static_cast<GLenum>(active));
    g_cur = keep;
    gl3::im3dOverrideShader = keep->shader;
    keep->shader->use();
    ++g_env4413Drawn;
}
} // namespace

bool ps2xLibrwDrawOn()
{
    static int said = 0;
    const bool on = envOn() && ps2xLibrwGl3Started();
    if (envOn() && !on && said++ == 0)
        std::cerr << "[librw draw] librw's OpenGL 3 backend isn't running: raylib draws (port 2117: librw draws by default)" << std::endl;
    return on;
}

// port 5301: the first call (the window's thread) gets the texts, makes the helper context and starts the thread; true
// while that path is in use (false: no helper context, 4438's way instead)
bool warmUp5301(unsigned host, const char *fs)
{
    Builds5301 &b = builds5301();
    if (b.started)
        return true;
    static bool s_failed = false;
    if (s_failed)
        return false;
    if (!binary4442()) // (no program binaries: 4438's way, librw's own Shader::create)
    {
        s_failed = true;
        return false;
    }
    if (gl3::Shader *const already = g_progs[host].shader) // (built already: nothing to do)
    {
        (void)already;
        return false;
    }
    // the texts, as progReady makes them (port 8152: and 8151's early program, so none is built during play)
    const bool shine = env4413On();
    for (int k = 0; k < 3; ++k)
    {
        if ((k == 1 && !shine) || (k == 2 && !on8151()))
            continue;
        Build5301 &job = b.jobs[{static_cast<GLuint>(host), k}];
        g_capture5301 = &job;
        progReady(host, fs, false, nullptr, k == 1, k == 2);
        g_capture5301 = nullptr;
        if (job.vs.empty() || job.fs.empty())
        {
            b.jobs.clear();
            s_failed = true;
            return false;
        }
    }
    // the hidden window, sharing the window's objects (OpenGL 3.3 core, as raylib's)
    if (ps2x::glw::current()) // port 6601: hidden, 3.3 core, shared; the window's context stays current
        b.helper = ps2x::glw::createHidden(3, 3, true, "librw shaders");
    if (!b.helper)
    {
        std::fprintf(stderr, "[librw draw] port 5301: no helper context: librw's lit programs built on the window's thread\n");
        b.jobs.clear();
        s_failed = true;
        return false;
    }
    b.started = true;
    ps2x::glw::Context const helper = b.helper;
    b.thread = std::thread([&b, helper]
    {
        ps2x::glw::makeCurrent(helper);
        for (auto &kv : b.jobs)
        {
            Build5301 &job = kv.second;
            std::vector<const char *> vs, fs;
            for (const std::string &t : job.vs)
                vs.push_back(t.c_str());
            vs.push_back(nullptr);
            for (const std::string &t : job.fs)
                fs.push_back(t.c_str());
            fs.push_back(nullptr);
            const auto t0 = std::chrono::steady_clock::now();
            job.prog = linkProgram4438(vs.data(), fs.data());
            glFinish(); // (done before the window's context uses it)
            job.ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
        }
        ps2x::glw::makeCurrent(nullptr);
        b.done = true;
    });
    std::fprintf(stderr, "[librw draw] port 5301: librw's lit programs for program %u building on a helper thread (the window keeps going)\n", host);
    return true;
}
// port 5911: LESS GPU-DRIVER RAM AFTER THE BOOT SHADERS (12-03: "Any way to reduce the program's usage?"). The
// Ally X lobby run (12-03) went from 370 MB to ~760 MB in the boot frames that build the shaders, with nothing of the
// game's own counted. Two things the driver keeps for the rest of the run, let go once the boot programs are made:
//  1. 5301's hidden helper window and its OpenGL context (a whole second context in the driver, used once at boot):
//     destroyed on the window's thread (where it was made; its programs belong to the shared objects and stay).
//  2. the driver's GLSL compiler (glReleaseShaderCompiler, a hint the driver may take): programs made later come from
//     4442's disk cache, or the driver loads its compiler again for that one (once, as at boot).
// Nothing drawn changes; nothing is done on a frame after boot. PS2X_5911_OFF=1: both kept, as before.
void afterBoot5911()
{
    static bool s_done = false;
    if (s_done)
        return;
    s_done = true;
    static const bool s_off = [] { const char *e = std::getenv("PS2X_5911_OFF"); return e && *e == '1'; }();
    if (s_off)
        return;
    Builds5301 &b = builds5301();
    bool freed = false;
    if (b.helper && b.done.load())
    {
        if (b.thread.joinable())
            b.thread.join(); // (it has finished: done is set as its last step)
        b.joined = true;
        ps2x::glw::Context const main = ps2x::glw::current();
        ps2x::glw::destroy(b.helper); // (port 6601)
        b.helper = nullptr;
        if (main && ps2x::glw::current() != main)
            ps2x::glw::makeCurrent(main);
        freed = true;
    }
#if defined(APIENTRY)
    using Release = void(APIENTRY *)(void);
#else
    using Release = void (*)(void);
#endif
    const Release release = reinterpret_cast<Release>(ps2x::glw::proc("glReleaseShaderCompiler"));
    if (release)
        release();
    std::fprintf(stderr, "[librw draw] port 5911: after the boot shaders: %s, the driver's shader compiler %s (PS2X_5911_OFF=1: kept)\n",
                 freed ? "the helper's hidden window and context closed" : "no helper context to close",
                 release ? "let go" : "kept (the driver has no glReleaseShaderCompiler)");
}

// port 5301: the helper is done: its programs handed to librw on the window's thread
bool finish5301(unsigned host, const char *fs)
{
    const auto t0 = std::chrono::steady_clock::now();
    GLint prev = 0;
    glGetIntegerv(GL_CURRENT_PROGRAM, &prev);
    progReady(host, fs);
    if (env4413On())
        progReady(host, fs, false, nullptr, true);
    if (on8151()) // (port 8152)
        progReady(host, fs, false, nullptr, false, true);
    glUseProgram(static_cast<GLuint>(prev));
    gl3::ps2xForgetGlState(); // (librw sets its own state again at its next draw)
    std::fprintf(stderr, "[librw draw] port 5301: librw's lit programs for program %u ready (the window's thread spent %.0f ms on them)\n", host,
                 std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count());
    afterBoot5911();
    return true;
}

// port 4438: librw's lit program (and the 4413 shine variant) for the preview's program `host`, built now (boot) instead
// of on the first lit 3D frame; true once done (or when there is nothing to do), false while librw isn't running yet
bool ps2xBootPictureShown9315(); // port 9315 (ps2x_gfx_ogl.cpp)
bool ps2xLibrwDrawWarmUp4438(unsigned host, const char *fs)
{
    if (off4438() || !host || !fs)
        return true;
    if (!ps2xLibrwDrawOn())
        return false;
    if (!off5301() && warmUp5301(host, fs)) // port 5301: on the helper thread (false while it works)
        return builds5301().done.load() && finish5301(host, fs);
    // port 9315 (12-19: "The first loading screen was skipped", "is it skipped in our code now? Or maybe not
    // rendered"): not rendered. Since 10510 (OpenGL through the shared base, Ally runs 318 on) 5301 has no helper
    // context, so this boot build runs on the window's thread: 7.0-9.8 s on the Ally X's AMD driver (runs 318-329: "ready
    // at boot in 6908-9754 ms"; run 317 and before: on 5301's helper), right after the window opens, while the game
    // draws its first pictures; the window shows none of them, its first is flip 4 (the save check) at 12.3 s. Now it
    // waits (tried again each frame) until the window has shown the game's newest picture, so the loading screen comes
    // up first, as 9314 does for 7608's list. PS2X_9315_OFF=1: at once, as before
    if (!ps2xBootPictureShown9315())
        return false;
    GLint prev = 0;
    glGetIntegerv(GL_CURRENT_PROGRAM, &prev);
    const auto t0 = std::chrono::steady_clock::now();
    // port 9323 (12-24: start on everything on the later list; "shaders on the loading screen": the picture only
    // came again every few seconds; Ally OpenGL autotest 025: WINDOW GAP 7574 ms at the start of the hold = these three
    // programs, 3.0 + 1.2 + 3.4 s on the AMD driver, built in ONE window frame): now one of them per window frame, so the
    // window draws the loading screen and 9312's bar between them (gaps of 1-3.5 s, not 7.6). PS2X_9323_OFF=1: all three
    // in one frame, as before
    static const bool off9323 = []
    {
        const char *e = std::getenv("PS2X_9323_OFF");
        return e && *e == '1';
    }();
    static int s_step9323 = 0;
    static double s_ms9323 = 0.0;
    const bool shine = env4413On(), early = on8151(); // (port 8152: 8151's early program at boot too, never during play)
    for (;;)
    {
        const int k = s_step9323++;
        if (k == 0)
            progReady(host, fs);
        else if (k == 1 && shine)
            progReady(host, fs, false, nullptr, true);
        else if (k == 2 && early)
            progReady(host, fs, false, nullptr, false, true);
        else if (k < 3)
            continue; // (that one isn't used)
        else
            break;
        if (!off9323 && s_step9323 < 3)
        {
            glUseProgram(static_cast<GLuint>(prev));
            gl3::ps2xForgetGlState();
            s_ms9323 += std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
            return false; // (the next one at the next window frame)
        }
    }
    glUseProgram(static_cast<GLuint>(prev));
    gl3::ps2xForgetGlState(); // (librw sets its own state again at its next draw)
    s_ms9323 += std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
    std::fprintf(stderr, "[librw draw] port 4438: librw's lit programs for program %u ready at boot in %.0f ms%s\n", host, s_ms9323,
                 off9323 ? "" : " (port 9323: one a window frame)");
    return true;
}

// port 8103: THE LEVEL'S PER-TEXTURE CHECKS KEPT (12-10, after 8102: "let's do it"). For every level mesh (one
// per texture) every picture, the level loop asked the bridge for the texture's picture twice (2144's glass share and
// 4424's soft texels: each a lock and two name lookups) and, for each soft-edged texture (leaves, wires, fences:
// many outdoors), went through all the mesh's vertices for the middle of its box. A level mesh's vertices and its
// texture's picture don't change while the bridge's serial stays the same, so these are worked out once per mesh and
// serial and kept. The answers are the same as before, so the picture is the same. PS2X_8103_OFF=1: every picture.
bool on8103()
{
    static const bool v = []
    {
        const char *e = std::getenv("PS2X_8103_OFF");
        const bool on = !(e && e[0] && e[0] != '0');
        std::fprintf(stderr, "[librw draw] port 8103: the level's per-texture checks kept until a load (PS2X_8103_OFF=1: every picture)%s\n",
                     on ? "" : " - OFF");
        return on;
    }();
    return v;
}
struct Level8103
{
    const float *data = nullptr; // (the mesh's vertices these were worked out from)
    size_t n = 0;
    bool centreOk = false;
    float centre[3] = {0, 0, 0};
    int glass = -1, share = 0; // -1: not worked out yet (or the texture wasn't there yet)
    int soft = -1;
    bool boxOk = false; // port 8104: the mesh's box
    float box[6] = {0, 0, 0, 0, 0, 0};
};
std::unordered_map<const Ps2xLibrwPreviewMesh *, Level8103> g_level8103;
uint64_t g_level8103Serial = ~0ull;
Level8103 *level8103(const Ps2xLibrwPreviewMesh &m)
{
    if (!on8103())
        return nullptr;
    Level8103 &e = g_level8103[&m];
    if (e.data != m.pos.data() || e.n != m.pos.size())
    {
        e = Level8103{};
        e.data = m.pos.data();
        e.n = m.pos.size();
    }
    return &e;
}
// the middle of the mesh's box (2108 / 2144 / 4424's), kept
void centre8103(const Ps2xLibrwPreviewMesh &m, float c[3])
{
    Level8103 *e = level8103(m);
    if (e && e->centreOk)
    {
        std::memcpy(c, e->centre, sizeof e->centre);
        return;
    }
    c[0] = c[1] = c[2] = 0.0f;
    const size_t nv = m.pos.size() / 3u;
    if (nv)
    {
        float lo[3] = {m.pos[0], m.pos[1], m.pos[2]}, hi[3] = {m.pos[0], m.pos[1], m.pos[2]};
        for (size_t v = 1; v < nv; ++v)
            for (int k = 0; k < 3; ++k)
            {
                lo[k] = std::min(lo[k], m.pos[v * 3 + k]);
                hi[k] = std::max(hi[k], m.pos[v * 3 + k]);
            }
        for (int k = 0; k < 3; ++k)
            c[k] = 0.5f * (lo[k] + hi[k]);
    }
    if (e)
    {
        std::memcpy(e->centre, c, sizeof e->centre);
        e->centreOk = true;
    }
}
bool glass8103(const Ps2xLibrwPreviewMesh &m, int *share)
{
    Level8103 *e = level8103(m);
    if (e && e->glass >= 0)
    {
        if (share)
            *share = e->share;
        return e->glass != 0;
    }
    int sh = 0;
    const bool g = glassAlpha(m.texture, &sh);
    if (share)
        *share = sh;
    if (e && ps2xLibrwPreviewTexture(m.texture)) // (kept only once the texture is there)
    {
        e->glass = g ? 1 : 0;
        e->share = sh;
    }
    return g;
}
bool soft8103(const Ps2xLibrwPreviewMesh &m)
{
    Level8103 *e = level8103(m);
    if (e && e->soft >= 0)
        return e->soft != 0;
    const bool s = softTexels4424(m.texture);
    if (e && ps2xLibrwPreviewTexture(m.texture))
        e->soft = s ? 1 : 0;
    return s;
}

// port 8104: a level piece left out when the camera can't see any of it (see the bridge's split8104): its box wholly
// outside one side of the view (scene.proj: the camera's view and projection; the level is drawn with no world matrix),
// or wholly farther than the room's far plane when the room's fog is on (sceneFog: on, far; RenderWare on the PS2
// leaves out the sectors past it; the GS fogs everything there fully). PS2X_8104_FAR_OFF=1: only the sides
bool cull8104On()
{
    static const bool v = [] { const char *e = std::getenv("PS2X_8104_OFF"); return !(e && e[0] && e[0] != '0'); }();
    return v;
}
bool cullFar8104On()
{
    static const bool v = [] { const char *e = std::getenv("PS2X_8104_FAR_OFF"); return !(e && e[0] && e[0] != '0'); }();
    return v;
}
uint64_t g_drawn8104 = 0, g_culled8104 = 0, g_far8104 = 0;
bool box8104(const Ps2xLibrwPreviewMesh &m, float b[6])
{
    Level8103 *e = level8103(m);
    if (e && e->boxOk)
    {
        std::memcpy(b, e->box, sizeof e->box);
        return true;
    }
    const size_t nv = m.pos.size() / 3u;
    if (!nv)
        return false;
    float lo[3] = {m.pos[0], m.pos[1], m.pos[2]}, hi[3] = {m.pos[0], m.pos[1], m.pos[2]};
    for (size_t v = 1; v < nv; ++v)
        for (int k = 0; k < 3; ++k)
        {
            lo[k] = std::min(lo[k], m.pos[v * 3 + k]);
            hi[k] = std::max(hi[k], m.pos[v * 3 + k]);
        }
    for (int k = 0; k < 3; ++k)
    {
        b[k] = lo[k];
        b[3 + k] = hi[k];
    }
    if (e)
    {
        std::memcpy(e->box, b, sizeof e->box);
        e->boxOk = true;
    }
    return true;
}
// true: none of the mesh can show
bool outOfView8104(const Ps2xLibrwPreviewMesh &m, const Ps2xLibrwDrawScene &scene)
{
    if (!cull8104On())
        return false;
    float b[6];
    if (!box8104(m, b))
        return false;
    const float *c = scene.proj; // (columns: x' = c0 x + c4 y + c8 z + c12, ..., w = c3 x + c7 y + c11 z + c15)
    unsigned allOut = 0x3Fu;
    float nearestW = 1e30f;
    for (int i = 0; i < 8; ++i)
    {
        const float x = b[(i & 1) ? 3 : 0], y = b[(i & 2) ? 4 : 1], z = b[(i & 4) ? 5 : 2];
        const float cx = c[0] * x + c[4] * y + c[8] * z + c[12], cy = c[1] * x + c[5] * y + c[9] * z + c[13],
                    cz = c[2] * x + c[6] * y + c[10] * z + c[14], cw = c[3] * x + c[7] * y + c[11] * z + c[15];
        unsigned out = 0u;
        out |= cx > cw ? 1u : 0u;
        out |= cx < -cw ? 2u : 0u;
        out |= cy > cw ? 4u : 0u;
        out |= cy < -cw ? 8u : 0u;
        out |= cz > cw ? 16u : 0u;
        out |= cz < -cw ? 32u : 0u;
        allOut &= out;
        nearestW = std::min(nearestW, cw);
    }
    if (allOut != 0u)
        return true;
    if (cullFar8104On() && scene.sceneFog[0] > 0.5f && scene.sceneFog[1] > 1.0f && nearestW > scene.sceneFog[1] + 1.0f)
    {
        ++g_far8104;
        return true;
    }
    return false;
}

// port 8155 (12-12: "look at the fire code completely"; the burning-house cutscene costs more than the fire
// alone): log only. The game draws its alpha pass one see-through model at a time with each model's particles right
// after it (0x1DC6E8 / 0x1DC588); we keep that order (4418/4423) by drawing the pass's models in runs between the
// particles, each run one call here -- up to ~1,500 a second in the burning house, each saving and restoring the GL
// state and setting up the lit program again. This times each call (its set-up, and all of it) and the host draws
// (particles, shadows, silhouettes), so the next fix goes where the time is. Every 5 s while it matters:
// "[librw draw] port 8155: per second ...". PS2X_8155_OFF=1: nothing.
namespace
{
bool on8155()
{
    static const bool v = [] { const char *e = std::getenv("PS2X_8155_OFF"); return !(e && e[0] && e[0] != '0'); }();
    return v;
}
int64_t ns8155() { return std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
// [0] the frame's own passes (part 0/1), [1] the alpha pass's runs (part 2), [2] host draws
uint64_t g_n8155[3] = {}, g_setupNs8155[3] = {}, g_allNs8155[3] = {}, g_maxNs8155[3] = {};
int64_t g_logAt8155 = 0;
// port 8156 (log only, with 8155): a host draw's time in parts -- [0] reading the GL state + the program, [1] saving the
// state + librw's states + texture + values copied, [2] the vertices and the draw, [3] putting the state back -- and
// counts: [0] full value copies, [1] 2D (raylib's own texture), [2] game textures, [3] no texture, [4] kept vertices,
// [5] vertices filled, [6] vertices in all, [7] raylib fallbacks
uint64_t g_partNs8156[4] = {}, g_count8156[8] = {};
void log8155()
{
    const int64_t now = ns8155();
    if (g_logAt8155 == 0)
        g_logAt8155 = now;
    if (now - g_logAt8155 < 5000000000ll)
        return;
    const double secs = static_cast<double>(now - g_logAt8155) / 1e9;
    g_logAt8155 = now;
    if (g_n8155[1] + g_n8155[2] >= 500u)
    {
        auto per = [](uint64_t ns, uint64_t n) { return n ? static_cast<double>(ns) / static_cast<double>(n) / 1000.0 : 0.0; };
        std::fprintf(stderr, "[librw draw] port 8155: per second: %.0f frame passes (set-up %.1f us, all %.1f us each, longest %.2f ms), "
                             "%.0f alpha-pass runs (set-up %.1f us, all %.1f us each, longest %.2f ms), %.0f host draws (%.1f us each); "
                             "CPU ms a second: passes %.1f, runs %.1f (of it set-up %.1f), host draws %.1f\n",
                     g_n8155[0] / secs, per(g_setupNs8155[0], g_n8155[0]), per(g_allNs8155[0], g_n8155[0]), g_maxNs8155[0] / 1e6,
                     g_n8155[1] / secs, per(g_setupNs8155[1], g_n8155[1]), per(g_allNs8155[1], g_n8155[1]), g_maxNs8155[1] / 1e6,
                     g_n8155[2] / secs, per(g_allNs8155[2], g_n8155[2]),
                     g_allNs8155[0] / 1e6 / secs, g_allNs8155[1] / 1e6 / secs, g_setupNs8155[1] / 1e6 / secs, g_allNs8155[2] / 1e6 / secs);
        const double h = g_n8155[2] ? static_cast<double>(g_n8155[2]) : 1.0;
        std::fprintf(stderr, "[librw draw] port 8156: a host draw: read state %.1f us, save + set up %.1f us, vertices + draw %.1f us, "
                             "put back %.1f us; per second: %.0f full value copies, %.0f 2D (raylib texture), %.0f game textures, %.0f no texture, "
                             "%.0f kept vertex lists, %.0f filled, %.1f vertices each, %.0f left to raylib\n",
                     g_partNs8156[0] / h / 1000.0, g_partNs8156[1] / h / 1000.0, g_partNs8156[2] / h / 1000.0, g_partNs8156[3] / h / 1000.0,
                     g_count8156[0] / secs, g_count8156[1] / secs, g_count8156[2] / secs, g_count8156[3] / secs, g_count8156[4] / secs,
                     g_count8156[5] / secs, g_count8156[6] / h, g_count8156[7] / secs);
    }
    for (int k = 0; k < 4; ++k)
        g_partNs8156[k] = 0u;
    for (int k = 0; k < 8; ++k)
        g_count8156[k] = 0u;
    for (int k = 0; k < 3; ++k)
        g_n8155[k] = g_setupNs8155[k] = g_allNs8155[k] = g_maxNs8155[k] = 0u;
}
struct Time8155
{
    int kind = -1;
    int64_t from = 0, setupAt = 0;
    explicit Time8155(int k) : kind(on8155() ? k : -1), from(kind >= 0 ? ns8155() : 0) {}
    void setupDone() { if (kind >= 0) setupAt = ns8155(); }
    ~Time8155()
    {
        if (kind < 0)
            return;
        const int64_t now = ns8155();
        const uint64_t all = static_cast<uint64_t>(now - from);
        ++g_n8155[kind];
        g_allNs8155[kind] += all;
        if (setupAt)
            g_setupNs8155[kind] += static_cast<uint64_t>(setupAt - from);
        if (all > g_maxNs8155[kind])
            g_maxNs8155[kind] = all;
        if (kind != 2)
            log8155();
    }
    Time8155(const Time8155 &) = delete;
    Time8155 &operator=(const Time8155 &) = delete;
};
} // namespace

bool ps2xLibrwDrawScene(const Ps2xLibrwDrawScene &scene, Ps2xLibrwDrawStats &stats)
{
    // port 8702: this frame's see-through and part-clear lists come from the drawing thread's frame arena (no malloc
    // and free for them every frame); all of it is let go in one step when this function returns. PS2X_8702_OFF=1:
    // plain new/delete, as before
    ShoArena *const fa8702 = ps2xFrameArena8702();
    ShoArenaScope scope8702(fa8702);
    stats = Ps2xLibrwDrawStats{};
    g_now9601 = std::chrono::steady_clock::now(); // port 9601: (a handle's draw marks its texture used at the scene's start)
    ps2xGl9602Forget(); // port 9602: the scene's own save below asks everything once a frame (anything missed is mended)
    pass8141(); // port 8141 (log only)
    ps2xSplit12905Picture(static_cast<long long>(nowMs6000())); // port 12905 (log only: a picture starts)
    ps2xMirror10108Log(nowMs6000()); // port 10108 (its line every 30 s)
    { // port 8104: the count every 30 s
        static auto s_log8104 = std::chrono::steady_clock::now();
        const auto now8104 = std::chrono::steady_clock::now();
        if (cull8104On() && now8104 - s_log8104 > std::chrono::seconds(30))
        {
            s_log8104 = now8104;
            std::fprintf(stderr, "[librw draw] port 8104: last 30 s: level pieces drawn %llu, left out %llu (%llu of them past the far plane)\n",
                         static_cast<unsigned long long>(g_drawn8104), static_cast<unsigned long long>(g_culled8104),
                         static_cast<unsigned long long>(g_far8104));
            g_drawn8104 = g_culled8104 = g_far8104 = 0;
        }
    }
    if (on8103()) // port 8103: a load: everything worked out again
    {
        const uint64_t serial8103 = ps2xLibrwPreviewSerial();
        if (serial8103 != g_level8103Serial || g_level8103.size() > 20000u)
        {
            g_level8103.clear();
            g_level8103Serial = serial8103;
        }
    }
    if (!ps2xLibrwDrawOn())
        return false;
    const Draw8153 draw8153; // port 8153: the drawing from here is marked
    Time8155 time8155(scene.seePart4419 == 2 ? 1 : 0); // port 8155 (log only)
    const bool on10102 = scene.seePart4419 == 2 && ps2xAlpha10102On(); // port 10102 (log only): the alpha pass in parts
    int64_t at10102 = on10102 ? ns8155() : 0;
    const auto t0 = std::chrono::steady_clock::now();

    static int errChecks = 0; // the first frames: OpenGL errors librw's drawing caused, logged
    if (errChecks < 3)
        while (glGetError() != GL_NO_ERROR)
        {
        }
    HostGlState host;
    host.save();
    static GLuint vao = 0; // librw's attributes go on a vertex array of its own (raylib binds its own between draws)
    if (!vao)
        glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);
    gl3::ps2xForgetGlState(); // raylib changed the state since librw last drew: librw sets all of its own again

    // port 2103: the game's lights, torch and fog: the preview's values for this frame, its torch's textures
    const bool lit = litReady(scene);
    stats.lit = lit;
    DrawParams level; // the level's values as the preview has them (its level loop sets only prelit, env mask, cut)
    level.gloss11720 = 1; // port 11720: the level's meshes may show REFLECTIONS (the models below: never)
    // port 4419: the alpha-pass part (2) is drawn later in the frame, after the preview's program was given the
    // effects' values (no torch self, no light picture): it keeps the frame's values the first part (1) copied
    static DrawParams s_level4419;
    static bool s_level4419Ok = false;
    const bool keep4419 = scene.seePart4419 == 2 && s_level4419Ok;
    if (scene.seePart4419 != 2)
        s_level4419Ok = false;
    if (lit)
    {
        if (keep4419)
            level = s_level4419;
        else
        {
        litCopyFrame(scene.hostProgram);
        const GLuint p = g_cur->shader->program;
        glGetUniformiv(p, g_cur->uMask, &level.mask);
        glGetUniformiv(p, g_cur->uSelf, &level.self);
        glGetUniformiv(p, g_cur->uLightPic, &level.lightPic);
        glGetUniformfv(p, g_cur->uFog, level.fog);
        glGetUniformfv(p, g_cur->uFogColor, level.fogColour);
        }
        if (scene.seePart4419 == 1)
        {
            s_level4419 = level;
            s_level4419Ok = true;
        }
        const GLuint units[3] = {scene.torchTex, scene.shadowTex, scene.lightPicTex};
        for (int i = 0; i < 3; ++i)
        {
            glActiveTexture(GL_TEXTURE1 + i);
            glBindTexture(GL_TEXTURE_2D, units[i]);
        }
        glActiveTexture(GL_TEXTURE0);
        gl3::im3dOverrideShader = g_cur->shader;
    }
    const DrawParams *useLit = lit ? &level : nullptr; // (non-null = lit; each draw passes its own)
    static const bool kGlass = envFlag("PS2X_LIBRW_GLASS_TORCH", true);

    float view[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
    gl3::setProjectionMatrix(const_cast<float *>(scene.proj));
    gl3::setViewMatrix(view);
    time8155.setupDone(); // port 8155

    SetRenderState(FOGENABLE, 0);
    SetRenderState(TEXTUREFILTER, Texture::LINEAR);
    SetRenderState(TEXTUREADDRESSU, Texture::WRAP);
    SetRenderState(TEXTUREADDRESSV, Texture::WRAP);
    SetRenderState(ZTESTENABLE, 1);
    SetRenderState(ZWRITEENABLE, 1);
    SetRenderState(VERTEXALPHA, 0);
    SetRenderState(SRCBLEND, BLENDSRCALPHA);
    SetRenderState(DESTBLEND, BLENDINVSRCALPHA);
    SetRenderState(CULLMODE, CULLNONE);

    g_pspLights4427 = scene.pspLights4427; // port 4427
    ShoArenaVector<SeeThrough> see{ShoArenaAllocator<SeeThrough>(fa8702)}; // (port 8702)
    auto dist2 = [&](const float *c)
    {
        const float dx = c[0] - scene.camPos[0], dy = c[1] - scene.camPos[1], dz = c[2] - scene.camPos[2];
        return dx * dx + dy * dy + dz * dz;
    };

    // the levels: solid, cut where the game cuts them (0229 / 0237); port 2108: back faces culled like the preview's
    // (0174: the stop sign, two quads back to back, was half its plain back), unless PS2X_LIBRW_TWOSIDED=1
    const int levelCull = scene.twoSided ? CULLNONE : (scene.cullFlip ? CULLFRONT : CULLBACK);
    std::function<bool(const Ps2xLibrwPreviewMesh &, Raster *, const DrawParams &, int)> join10110; // port 10110 (set below)
    std::function<void()> flush10110;
    auto drawLevels10110 = [&]() // port 10110: the levels drawn after 8166 / 9950's joining is made (below), so they join too
    {
    if (scene.seePart4419 != 2) // port 4419: (the alpha-pass part: no levels)
    {
        // port 4424: the level as the GS cuts and blends it. The game draws its level with the blend on (ALPHA 0x44)
        // and TEST alpha >= AREF 0x40 with AFAIL FB_ONLY (levelGsCut4424): texels at 1/2 or more are blended and
        // write depth, the ones under it are still blended in but write no depth. librw drew a level mesh solid
        // (alpha out 1) and dropped everything under its cut, which in the torch rooms and outdoors was nearly full
        // alpha (0237 took the game's ALPHATESTREF 0x80 as the GS's AREF; the driver halves it): a texture's soft
        // edges (wires, railings, leaves, grates) were hard, and in torch rooms its half-clear texels were gone. Now a
        // level mesh whose texture has part-clear texels draws its full-alpha texels solid as before, then, after all
        // the level's solid meshes (so what's behind is there to blend over, farthest first), its texels from the
        // GS's cut up blended with depth, and those under the cut blended without depth. Not a mesh 2144 already
        // draws as glass, an env-map mask or one drawn with an unusual GS blend. PS2X_4424_OFF=1: as before
        static const bool k4424 = [] { const char *e = std::getenv("PS2X_4424_OFF"); return !(e && *e == '1'); }();
        struct Soft4424
        {
            const Ps2xLibrwPreviewMesh *m;
            Raster *r;
            DrawParams d;
            float cut, dist;
        };
        ShoArenaVector<Soft4424> soft4424{ShoArenaAllocator<Soft4424>(fa8702)}; // (port 8702)
        std::vector<std::shared_ptr<const Ps2xLibrwPreviewWorld>> worlds;
        ps2xLibrwPreviewWorlds(worlds);
        for (const uint32_t &guest : scene.worlds) // (port 10108: by reference, for its place in the list)
        {
            auto w = std::find_if(worlds.begin(), worlds.end(), [&](const auto &p) { return p && p->guest == guest; });
            if (w == worlds.end())
                continue;
            const float ref = levelAlphaRef(guest);
            setAlphaRef(ref < 0.0f ? 1.0f / 8.0f : ref);
            // port 10108: a mirror's reflected half (see native/ps2x_mirror_10108.h): the level looked at once for a
            // mirror; its reflected meshes that can't show through the glass this picture are left out, the others
            // drawn after the real side. The loop's body is as before, as a lambda (continue -> return)
            const size_t wi10108 = static_cast<size_t>(&guest - scene.worlds.data());
            const int slot10108 = wi10108 < 7u ? static_cast<int>(wi10108) : -1;
            if (slot10108 >= 0 && ps2xMirror10108On())
            {
                const uint64_t key10108 = (static_cast<uint64_t>(guest) << 32) ^ (*w)->serial ^ (static_cast<uint64_t>((*w)->meshes.size()) << 52);
                if (!ps2xMirror10108Known(slot10108, key10108))
                {
                    std::vector<Ps2xMirrorMeshIn10108> in10108((*w)->meshes.size());
                    for (size_t i = 0; i < in10108.size(); ++i)
                    {
                        const Ps2xLibrwPreviewMesh &m = (*w)->meshes[i];
                        in10108[i].key = ps2xMirror10108Hash(m.texture.data(), m.texture.size());
                        in10108[i].verts = static_cast<uint32_t>(m.pos.size() / 3u);
                        in10108[i].pos = m.pos.empty() ? nullptr : m.pos.data();
                        in10108[i].glass = m.seeThrough || (!m.texture.empty() && glass8103(m, nullptr)) ? 1 : 0;
                    }
                    ps2xMirror10108Build(slot10108, key10108, in10108.data(), in10108.size());
                    dump10113(key10108, (*w)->meshes, [](const Ps2xLibrwPreviewMesh &m) { return !m.texture.empty() && glass8103(m, nullptr); }); // port 10113 (log only)
                }
                ps2xMirror10108View(slot10108, scene.proj, scene.camPos);
            }
            std::vector<size_t> later10108;
            auto level10108 = [&](const Ps2xLibrwPreviewMesh &m)
            {
                if (outOfView8104(m, scene)) // port 8104
                {
                    ++g_culled8104;
                    return;
                }
                ++g_drawn8104;
                if (m.seeThrough)
                {
                    float c[3] = {0, 0, 0};
                    if (m.pos.size() >= 3u)
                        std::memcpy(c, m.pos.data(), sizeof c);
                    see.push_back({&m, nullptr, Matrix{}, false, 0xFFFFFFFFu, CULLNONE, dist2(c)});
                    DrawParams &d = see.back().d; // (the preview's see-through loop: a level's)
                    d = level;
                    d.prelit = worldPrelit(m);
                    d.mask = 1;
                    d.self = 0;
                    d.seeThrough = 1;
                    d.glass = kGlass && scene.torchMode != 0 ? 1 : 0;
                    fogOf(d, scene, scene.levelSeeFogOn, scene.levelSeeFogColourSet, scene.levelSeeFogColour);
                    return;
                }
                // port 2144: 11-23 (F9 of 5:31 PM, a room with a window): the window's glass solid dark blue in
                // librw, the street seen through it on the GS. The level's glass is a material with alpha 255 and a
                // part-clear texture (most texels about 0x40 of the PS2's 0x80); the game draws the level with its usual
                // blend on (ALPHA 0x44, ABE) and TEST alpha >= 0x40, failing texels still written blended (AFAIL
                // FB_ONLY), so the GS mixes the glass over what's behind it. librw drew such a mesh solid, cut at the
                // level's cut, so what passed the cut was opaque. Now a level mesh whose texture is mostly part-clear
                // (half its texels or more, not an env-map mask, and not where the game cuts at nearly full alpha as in
                // torch rooms) is drawn with the see-through ones: blended, farthest first. PS2X_LIBRW_LEVEL_GLASS_OLD=1:
                // solid as before
                {
                    static const bool kGlassOld = envFlag("PS2X_LIBRW_LEVEL_GLASS_OLD", false);
                    int share = 0;
                    if (!kGlassOld && !m.alphaIsEnvMask && ref < 0.9f && !m.texture.empty() && glass8103(m, &share)) // (port 8103)
                    {
                        static std::unordered_map<std::string, bool> s_told;
                        if (!s_told[m.texture])
                        {
                            s_told[m.texture] = true;
                            std::fprintf(stderr, "[librw draw] port 2144: the level's '%s' drawn blended as glass (%d%% of its texels part-clear)\n",
                                         m.texture.c_str(), share);
                        }
                        float c[3];
                        centre8103(m, c); // (the middle of its box, as 2108's) (port 8103: kept)
                        see.push_back({&m, nullptr, Matrix{}, false, 0xFFFFFFFFu, levelCull, dist2(c)});
                        SeeThrough &st = see.back();
                        st.noDual = true;
                        DrawParams &d = st.d;
                        d = level;
                        d.prelit = worldPrelit(m);
                        d.envMask = 0;
                        d.mask = 1;
                        d.self = 0;
                        d.seeThrough = 1;
                        d.glass = kGlass && scene.torchMode != 0 ? 1 : 0;
                        fogOf(d, scene, scene.levelSeeFogOn, scene.levelSeeFogColourSet, scene.levelSeeFogColour);
                        ++g_levelGlassDrawn;
                        return;
                    }
                }
                { // port 2108: a texture the game draws with an unusual GS blend (0205: the truck's headlight beam, added)
                    uint32_t ga = 0x44u, gf = 0x80u;
                    if (ps2xLibrwPreviewTextureBlend(m.texture, ga, gf) && gsBlendIsUnusual(ga) && (partialAlpha(m.texture) || gsBlendSubtracts(ga))) // (2110)
                    {
                        float c[3];
                        centre8103(m, c); // (the preview's: the middle of its box) (port 8103: kept)
                        see.push_back({&m, nullptr, Matrix{}, false, 0xFFFFFFFFu, CULLNONE, dist2(c)});
                        SeeThrough &st = see.back();
                        st.gsAlpha = ga;
                        st.gsFix = gf;
                        st.noDual = true;
                        DrawParams &d = st.d;
                        d = level;
                        d.prelit = worldPrelit(m);
                        d.mask = 1;
                        d.self = 0;
                        d.seeThrough = 1;
                        d.glass = kGlass && scene.torchMode != 0 ? 1 : 0;
                        fogOf(d, scene, scene.levelSeeFogOn, scene.levelSeeFogColourSet, scene.levelSeeFogColour);
                        return;
                    }
                }
                SetRenderState(CULLMODE, levelCull);
                Raster *r = scene.textures ? rasterForMesh9601(m, m.alphaIsEnvMask ? 1 : 0, stats.textures) : nullptr; // (port 9601)
                DrawParams d = level;
                d.prelit = worldPrelit(m);
                d.envMask = m.alphaIsEnvMask ? 1 : 0;
                d.alphaRef = ref;
                // port 11798 (12-24: "make the screen space reflections only work on the correct surfaces. The
                // streets themselves shouldn't be this way."): REFLECTIONS only on the level surfaces the game itself
                // makes shiny, those its materials give an environment map (RenderWare MatFX ENVMAP / BUMPENVMAP,
                // alphaIsEnvMask: polished floors, metal, wet tiles), no longer on every upward-facing level surface
                // (streets, earth, grass). Each such texture is logged once. PS2X_11798_OFF=1: every level surface.
                {
                    static const bool k11798 = [] {
                        const char *e = std::getenv("PS2X_11798_OFF");
                        const bool v = !(e && e[0] && e[0] != '0');
                        std::fprintf(stderr, "[librw draw] port 11798: REFLECTIONS only on the level's surfaces with the game's environment map %s\n",
                                     v ? "(on; PS2X_11798_OFF=1: every level surface)" : "(off: PS2X_11798_OFF=1, every level surface)");
                        return v;
                    }();
                    if (k11798)
                    {
                        d.gloss11720 = m.alphaIsEnvMask ? 1 : 0;
                        static std::unordered_map<std::string, bool> s_told11798;
                        if (m.alphaIsEnvMask && !s_told11798[m.texture] && s_told11798.size() < 200u)
                        {
                            s_told11798[m.texture] = true;
                            std::fprintf(stderr, "[librw draw] port 11798: the level's '%s' may show REFLECTIONS (environment map '%s', %.2f)\n",
                                         m.texture.c_str(), m.envTexture.c_str(), m.envCoef);
                        }
                    }
                }
                if (k4424 && useLit && r && !m.alphaIsEnvMask && soft8103(m)) // port 4424 (port 8103: kept)
                {
                    float c[3];
                    centre8103(m, c); // (the middle of its box, as 2144's; port 8103: kept)
                    soft4424.push_back({&m, r, d, levelGsCut4424(guest), dist2(c)});
                    d.alphaRef = 251.5f / 255.0f; // (its full-alpha texels: solid, as before)
                }
                // port 10110 (12-19, "yeah let's combine everything. in those areas"): every solid level mesh was a draw
                // of its own (8166 / 9950 / 10109 joined only the still models: a room is tens to hundreds of level draws a
                // picture, the mirror rooms twice the room). Now neighbouring level meshes drawn alike (same texture or
                // one array's layers, addressing, filter, cull, cut and every shader value) are put into one draw as 8166
                // puts still models: the same corners in the same order, each run in its own (here: the world's) space,
                // so the same picture; joined lists kept while the same meshes come. PS2X_10110_OFF=1: one draw each
                {
                    static const bool k10110 = [] {
                        const char *e = std::getenv("PS2X_10110_OFF");
                        const bool v = !(e && e[0] && e[0] != '0');
                        std::fprintf(stderr, "[librw draw] port 10110: the level's solid neighbours drawn alike put into one draw %s\n",
                                     v ? "(on)" : "(off: PS2X_10110_OFF=1, one draw each)");
                        return v;
                    }();
                    if (k10110 && join10110 && join10110(m, r, d, levelCull)) // (waits to be joined with the alike ones after it)
                        return;
                    if (flush10110)
                        flush10110(); // (the joined ones before it first)
                    SetRenderState(CULLMODE, levelCull);
                }
                drawList(m, nullptr, nullptr, 0xFFFFFFFFu, r, false, stats, useLit ? &d : nullptr);
            };
            for (size_t i10108 = 0; i10108 < (*w)->meshes.size(); ++i10108)
            {
                const int r10108 = slot10108 >= 0 ? ps2xMirror10108Mesh(slot10108, i10108) : 0;
                if (r10108 == 1)
                    continue;
                if (r10108 == 2)
                {
                    later10108.push_back(i10108);
                    continue;
                }
                level10108((*w)->meshes[i10108]);
            }
            for (size_t i10108 : later10108) // (port 10108: the reflected side, after the real one)
                level10108((*w)->meshes[i10108]);
            if (flush10110)
                flush10110(); // port 10110: the world's last joined level meshes (before the next world's cut)
        }
        if (!soft4424.empty()) // port 4424: the part-clear texels, blended, farthest first
        {
            std::stable_sort(soft4424.begin(), soft4424.end(), [](const Soft4424 &a, const Soft4424 &b) { return a.dist > b.dist; });
            SetRenderState(CULLMODE, levelCull);
            for (Soft4424 &s : soft4424)
            {
                DrawParams d = s.d;
                d.cutPart4424 = 1;
                d.cutLo4424 = s.cut; // from the GS's cut up to full alpha: blended, writing depth
                d.cutHi4424 = 251.5f / 255.0f;
                if (d.cutLo4424 < d.cutHi4424)
                    drawList(*s.m, nullptr, nullptr, 0xFFFFFFFFu, s.r, true, stats, &d);
                d.cutLo4424 = 0.5f / 255.0f; // under it: blended, no depth (AFAIL FB_ONLY)
                d.cutHi4424 = std::min(s.cut, 251.5f / 255.0f);
                if (d.cutLo4424 < d.cutHi4424)
                {
                    SetRenderState(ZWRITEENABLE, 0);
                    drawList(*s.m, nullptr, nullptr, 0xFFFFFFFFu, s.r, true, stats, &d);
                    SetRenderState(ZWRITEENABLE, 1);
                }
            }
            static std::unordered_map<std::string, bool> s_told4424;
            for (const Soft4424 &s : soft4424)
                if (!s_told4424[s.m->texture] && s_told4424.size() < 200u)
                {
                    s_told4424[s.m->texture] = true;
                    std::fprintf(stderr, "[fixes] port 4424: the level's '%s' soft edges blended as the GS does (cut %.3f)\n",
                                 s.m->texture.c_str(), s.cut);
                }
        }
    }
    }; // port 10110: (the levels, drawn below once 8166's joining is made)

    // port 7501: LINES ALONG THE SANITARIUM GATE (12-06: "lines show through the gate at the sanitarium"). The
    // GS draws models with the same TEST as the level (4424: alpha >= AREF 0x40 = 1/2, AFAIL FB_ONLY, blend on): a
    // texture's soft edges are blended in, the texels under 1/2 without writing depth. librw drew models solid, cut
    // at 1/8, so the part-clear rim of an iron gate's bars (and railings, wire, grilles on still models) came out as
    // hard opaque strips in the rim's own colour, drawn over what's behind and hiding it from depth. 4424 fixed this
    // for the level only. Now a still model's (not a character's, not posed) mesh whose texture has soft edges is
    // drawn as 4424 draws the level's: its full-alpha texels solid in the model loop, then after every model's solid
    // meshes, farthest first, its texels from the GS's cut up blended with depth and those under the cut blended
    // without depth. Not an env-map mask or a see-through / 4408 / 4406 mesh (they have their own ways); lit shader
    // only, and off when 4424 is (PS2X_4424_OFF=1). PS2X_7501_OFF=1: as before
    static const bool k7501 = [] {
        const char *a = std::getenv("PS2X_7501_OFF"), *b = std::getenv("PS2X_4424_OFF");
        return !(a && *a == '1') && !(b && *b == '1');
    }();
    struct Soft7501
    {
        const Ps2xLibrwPreviewMesh *m;
        Raster *r;
        DrawParams d;
        Matrix world;
        uint32_t mc;
        int cull;
        float dist;
    };
    ShoArenaVector<Soft7501> soft7501{ShoArenaAllocator<Soft7501>(fa8702)}; // (port 8702)
    const float cut7501 = levelGsCut4424(scene.worlds.empty() ? 0u : scene.worlds.front());

    // the models, where the game drew them: solid, cut at 1/8 (the raylib preview's cut-out test)
    setAlphaRef(1.0f / 8.0f);
    // port 8166 (12-12, the draw queue, step 2: "need everything in one call that can be"): every still model's
    // solid mesh (props, furniture, debris, trees: not posed characters, no shine pass) was one draw of its own. Now
    // neighbours in the models' own order that would be drawn the same way -- same texture, addressing, filter, cull,
    // fade and every shader value but their material colour and moving UVs -- are put into one draw, up to 16: each
    // keeps its corners in its own space and its own matrix, material colour and moving UVs, picked by the vertex
    // shader per run of corners (8149 / 8150's runs): the same numbers as drawn alone, in the same order, so the same
    // picture. A joined set that is the same as last frame's is drawn from the same joined lists (kept on the GPU by
    // 6000 / 6009). OpenGL only. "[librw draw] port 8166" every 30 s. PS2X_8166_OFF=1: one draw each, as before
    static const bool k8166env = [] {
        const char *e = std::getenv("PS2X_8166_OFF");
        const bool on = !(e && e[0] && e[0] != '0');
        std::fprintf(stderr, "[librw draw] port 8166: still models' solid neighbours drawn alike put into one draw %s\n",
                     on ? "(on)" : "(off: PS2X_8166_OFF=1, one draw each)");
        return on;
    }();
    const bool k8166 = k8166env && useLit && runShader8149() && on8150() && g_cur && g_cur->uRuns8147 >= 0 && g_cur->uRunCount8147 >= 0 &&
                       g_cur->uVals8149 >= 0 && g_cur->uWorlds8150 >= 0 && g_cur->uRunW8150 >= 0;
    struct Solid8166
    {
        const Ps2xLibrwPreviewMesh *m;
        Raster *r;
        DrawParams d;
        Matrix world;
        uint32_t mc;
        int cull;
        GLuint arr = 0;                             // port 9950: its texture's array (0: none) and layer
        int layer = -1;
        const std::vector<float> *skin = nullptr;  // port 9950 (posed): a posed piece's bones + weights, and its bones
        const std::vector<float> *bones = nullptr;
        bool boxOk = false;                         // port 9950 (grouped): its padded box in the world
        float box[6] = {0, 0, 0, 0, 0, 0};
    };
    std::vector<Solid8166> pend8166;
    std::vector<Solid8166> stretch9952; // port 9950 (grouped): the still props since the last other draw, in their order
    struct Merged8166
    {
        std::vector<const Ps2xLibrwPreviewMesh *> members;
        Ps2xLibrwPreviewMesh mm;
        std::vector<float> mp, mn;
        std::vector<float> skin; // port 9950 (posed): the joined pieces' bones + weights
        uint64_t pose9950 = 0;   // port 9950: its number for 8110's check (new each time it is made again: no sums)
    };
    static std::deque<Merged8166> s_merged8166; // (by its place in the frame; the same members: as last frame)
    size_t next8166 = 0;
    static uint64_t s_draws8166 = 0, s_into8166 = 0, s_reused8166 = 0;
    static uint64_t s_arr9950 = 0, s_posed9951 = 0, s_posedInto9951 = 0, s_moved9952 = 0, s_stretches9952 = 0; // (port 9950: the log's)
    // port 8167 (log only; 8166 joined nothing in the 12-12 run): why. [0] candidates, [1] posed, [2] env shine, [3]
    // no normals / colours / UVs, [4] a next one with another texture, [5] other state, [6] the 16 cap, [7] scenes
    // without 8166's shader values, [8] scenes, [9] singles drawn alone
    static uint64_t s_why8167[10] = {};
    ++s_why8167[8];
    if (k8166env && !k8166)
        ++s_why8167[7];
    static int64_t s_at8166 = 0;
    auto alike8166 = [](const Solid8166 &a, const Solid8166 &b)
    {
        const Ps2xLibrwPreviewMesh &x = *a.m, &y = *b.m;
        const bool sameTex = (a.r == b.r && x.texture == y.texture) || (a.arr != 0u && a.arr == b.arr); // (port 9950: or one array's layers)
        if (!sameTex || a.cull != b.cull || (a.skin != nullptr) != (b.skin != nullptr) || a.bones != b.bones || // (port 9950 (posed): one character's bones)
            x.addrU != y.addrU || x.addrV != y.addrV ||
            x.filter != y.filter || x.prelit != y.prelit || x.lit != y.lit || x.alphaIsEnvMask != y.alphaIsEnvMask)
            return false;
        DrawParams p = a.d, q = b.d; // (all but the material colour's red / green / blue and the moving UVs: each run's own)
        for (DrawParams *z : {&p, &q})
        {
            z->uvOn = 0;
            std::fill(z->uvU, z->uvU + 3, 0.0f);
            std::fill(z->uvV, z->uvV + 3, 0.0f);
            z->mat[0] = z->mat[1] = z->mat[2] = 0.0f;
        }
        return std::memcmp(&p, &q, sizeof(DrawParams)) == 0;
    };
    auto flush8166 = [&]()
    {
        if (pend8166.empty())
            return;
        const Solid8166 &f0 = pend8166.front();
        SetRenderState(CULLMODE, f0.cull);
        if (pend8166.size() == 1u)
        {
            DrawParams d = f0.d;
            Matrix w = f0.world;
            if (f0.skin) // port 9950 (posed): a posed piece alone, posed on the GPU as before
            {
                tidy8111();
                g_skinAttr8111 = f0.skin;
                g_skinBones8111 = f0.bones;
                g_pose8110 = 0u;
                drawList(*f0.m, nullptr, nullptr, f0.mc, f0.r, false, stats, &d);
                g_skinAttr8111 = nullptr;
                g_skinBones8111 = nullptr;
            }
            else
                drawList(*f0.m, nullptr, &w, f0.mc, f0.r, false, stats, &d);
            pend8166.clear();
            return;
        }
        if (next8166 >= s_merged8166.size())
            s_merged8166.emplace_back();
        Merged8166 &g = s_merged8166[next8166++];
        bool same = g.members.size() == pend8166.size();
        for (size_t i = 0; same && i < pend8166.size(); ++i)
            same = g.members[i] == pend8166[i].m;
        if (same)
            ++s_reused8166;
        else
        {
            g.members.clear();
            const Ps2xLibrwPreviewMesh &first = *f0.m;
            Ps2xLibrwPreviewMesh &mm = g.mm;
            mm.texture = first.texture;
            mm.dualTexture.clear();
            mm.addrU = first.addrU;
            mm.addrV = first.addrV;
            mm.filter = first.filter;
            mm.prelit = first.prelit;
            mm.lit = first.lit;
            mm.alphaIsEnvMask = first.alphaIsEnvMask;
            mm.seeThrough = first.seeThrough;
            mm.matIndex = first.matIndex;
            mm.matColor = first.matColor;
            mm.liveColor = first.liveColor;
            mm.pos.clear();
            mm.nrm.clear();
            mm.uv.clear();
            mm.rgba.clear();
            static uint64_t s_pose9950 = 1ull << 62; // (never a game pose number)
            g.pose9950 = ++s_pose9950;
            g.mp.clear();
            g.mn.clear();
            g.skin.clear();
            if (auto kept9951 = g_skinVbo8111.find(&g.skin); kept9951 != g_skinVbo8111.end()) // port 9950 (posed): other pieces now
            {
                glDeleteBuffers(1, &kept9951->second.vbo);
                g_skinVbo8111.erase(kept9951);
            }
            for (const Solid8166 &x : pend8166)
            {
                g.members.push_back(x.m);
                g.mp.insert(g.mp.end(), x.m->pos.begin(), x.m->pos.end());
                g.mn.insert(g.mn.end(), x.m->nrm.begin(), x.m->nrm.end());
                mm.uv.insert(mm.uv.end(), x.m->uv.begin(), x.m->uv.end());
                mm.rgba.insert(mm.rgba.end(), x.m->rgba.begin(), x.m->rgba.end());
                if (x.skin) // (port 9950, posed)
                    g.skin.insert(g.skin.end(), x.skin->begin(), x.skin->end());
            }
        }
        bool arr9950 = false; // port 9950: other textures in it: each run reads its own layer of the array
        for (const Solid8166 &x : pend8166)
            arr9950 = arr9950 || x.r != f0.r;
        g_runs8147 = Runs8147{};
        g_runs8147.mesh = &g.mm;
        g_runs8147.worlds8150 = f0.skin == nullptr; // (port 9950 (posed): a posed character's corners are in the world already)
        g_runs8147.tex = arr9950 ? f0.arr : 0u;
        if (arr9950) // port 9952: an atlas's layout (DIRECTX 9)
            for (const Arr9950 &a : g_arrs9950)
                if (a.tex == f0.arr && a.atlasW > 0)
                {
                    g_runs8147.atlas9952[0] = static_cast<float>(a.w) / static_cast<float>(a.atlasW);
                    g_runs8147.atlas9952[1] = static_cast<float>(a.h) / static_cast<float>(a.atlasH);
                    g_runs8147.atlas9952[2] = static_cast<float>(a.atlasW / a.w);
                    g_runs8147.texW9952 = a.w;
                    g_runs8147.texH9952 = a.h;
                }
        int corner = 0;
        for (const Solid8166 &x : pend8166)
        {
            g_runs8147.runs.emplace_back(corner, arr9950 ? x.layer : 0);
            corner += static_cast<int>(x.m->pos.size() / 3u);
            Val8149 v;
            v.uvOn = x.d.uvOn;
            std::memcpy(v.uvU, x.d.uvU, sizeof v.uvU);
            std::memcpy(v.uvV, x.d.uvV, sizeof v.uvV);
            v.matOn = x.d.matOn;
            std::memcpy(v.mat, x.d.mat, sizeof v.mat);
            const Matrix &w = x.world;
            const float rows[12] = {w.right.x, w.up.x, w.at.x, w.pos.x, w.right.y, w.up.y, w.at.y, w.pos.y,
                                    w.right.z, w.up.z, w.at.z, w.pos.z};
            std::memcpy(v.w8150, rows, sizeof rows);
            g_runs8147.vals.push_back(v);
        }
        ++s_draws8166;
        s_into8166 += pend8166.size();
        if (arr9950)
            ++s_arr9950;
        DrawParams d = f0.d;
        if (f0.skin) // port 9950 (posed): posed on the GPU from the joined bind pose, the character's bones once
        {
            tidy8111();
            g_skinAttr8111 = &g.skin;
            g_skinBones8111 = f0.bones;
            g_pose8110 = 0u;
            ++s_posed9951;
            s_posedInto9951 += pend8166.size();
        }
        g_pose8110 = g.pose9950; // (port 9950: the same joined lists as when made: their kept buffer, no sum)
        drawList(g.mm, &g.mp, nullptr, f0.mc, f0.r, false, stats, &d, &g.mn);
        g_pose8110 = 0u;
        g_skinAttr8111 = nullptr;
        g_skinBones8111 = nullptr;
        g_runs8147 = Runs8147{};

        pend8166.clear();
    };
    // port 9950 (grouped): the stretch's still props into joined draws: neighbours as 8166 did; with its grouping a prop may join an
    // earlier group when its box can't touch any prop of the groups it now goes before (depth test + writes on only)
    auto join9952 = [&](const Solid8166 &a, const Solid8166 &b)
    {
        return alike8166(a, b) && a.d.mat[3] == b.d.mat[3] && a.d.matOn == b.d.matOn;
    };
    auto flushAll9952 = [&]()
    {
        if (stretch9952.empty())
            return;
        struct Pose9952 // (the pose number of the mesh being looked at stays out of the stretch's draws, and comes back)
        {
            uint64_t was = g_pose8110;
            Pose9952() { g_pose8110 = 0u; }
            ~Pose9952() { g_pose8110 = was; }
        } pose9952;
        const bool move = onMove9950() && stretch9952.size() > 2u && GetRenderState(ZTESTENABLE) != 0 && GetRenderState(ZWRITEENABLE) != 0;
        if (!move)
        {
            for (const Solid8166 &x : stretch9952)
            {
                if (!pend8166.empty()) // (port 8167: why the one before ends here)
                {
                    ++s_why8167[pend8166.size() >= static_cast<size_t>(runCap9952()) ? 6 : !join9952(pend8166.front(), x) && pend8166.front().arr != x.arr &&
                                                                 pend8166.front().m->texture != x.m->texture ? 4
                                                             : !join9952(pend8166.front(), x) ? 5 : 9];
                    if (pend8166.size() >= static_cast<size_t>(runCap9952()) || !join9952(pend8166.front(), x))
                        flush8166();
                }
                pend8166.push_back(x);
            }
            flush8166();
            stretch9952.clear();
            return;
        }
        ++s_stretches9952;
        struct Group9952
        {
            std::vector<size_t> idx;
            bool boxOk = true;
            float box[6] = {3.0e38f, 3.0e38f, 3.0e38f, -3.0e38f, -3.0e38f, -3.0e38f};
        };
        std::vector<Group9952> groups;
        auto grow = [](Group9952 &g, const Solid8166 &x)
        {
            if (!x.boxOk)
                g.boxOk = false;
            else
                for (int k = 0; k < 3; ++k)
                {
                    g.box[k] = std::min(g.box[k], x.box[k]);
                    g.box[3 + k] = std::max(g.box[3 + k], x.box[3 + k]);
                }
        };
        for (size_t i = 0; i < stretch9952.size(); ++i)
        {
            const Solid8166 &x = stretch9952[i];
            int into = -1;
            if (!groups.empty())
            {
                Group9952 &last = groups.back();
                if (last.idx.size() < static_cast<size_t>(runCap9952()) && join9952(stretch9952[last.idx.front()], x))
                    into = static_cast<int>(groups.size() - 1u);
                else if (x.boxOk && last.boxOk)
                { // (an earlier group: x must be apart from every group it now goes before)
                    Group9952 later;
                    grow(later, stretch9952[last.idx.front()]);
                    for (size_t j : last.idx)
                        grow(later, stretch9952[j]);
                    int looked = 0;
                    for (size_t gi = groups.size() - 1u; gi-- > 0u && looked < 64; ++looked)
                    {
                        if (!later.boxOk || !apart9952(x.box, later.box))
                            break;
                        Group9952 &g = groups[gi];
                        if (g.idx.size() < static_cast<size_t>(runCap9952()) && join9952(stretch9952[g.idx.front()], x))
                        {
                            into = static_cast<int>(gi);
                            ++s_moved9952;
                            break;
                        }
                        for (size_t j : g.idx)
                            grow(later, stretch9952[j]);
                    }
                }
            }
            if (into < 0)
            {
                groups.emplace_back();
                into = static_cast<int>(groups.size() - 1u);
            }
            groups[static_cast<size_t>(into)].idx.push_back(i);
            grow(groups[static_cast<size_t>(into)], x);
        }
        for (const Group9952 &g : groups)
        {
            for (size_t j : g.idx)
                pend8166.push_back(stretch9952[j]);
            ++s_why8167[g.idx.size() > 1u ? 9 : 4];
            flush8166();
        }
        stretch9952.clear();
    };
    join10110 = [&](const Ps2xLibrwPreviewMesh &m, Raster *r, const DrawParams &d, int cull) // port 10110: a level mesh into the stretch
    {
        const size_t n = m.pos.size() / 3u;
        if (!k8166 || !useLit || !m.envTexture.empty() || n < 3u || m.uv.size() != n * 2u || m.rgba.size() != n * 4u || m.nrm.size() != n * 3u)
            return false;
        Matrix id{};
        id.right = V3d{1, 0, 0};
        id.up = V3d{0, 1, 0};
        id.at = V3d{0, 0, 1};
        id.pos = V3d{0, 0, 0};
        id.flags = 0;
        Solid8166 me{&m, r, d, id, 0xFFFFFFFFu, cull};
        if (r && !m.alphaIsEnvMask)
            me.layer = layerFor10109(r, &me.arr, m.addrU, m.addrV);
        ++s_why8167[0];
        stretch9952.push_back(me);
        return true;
    };
    flush10110 = [&]() { flushAll9952(); };
    drawLevels10110(); // port 10110: the levels (above), now that they can join
    setAlphaRef(1.0f / 8.0f); // (port 10110: the models' cut again, as set before the levels moved here)
    if (scene.models)
        for (const Ps2xLibrwPreviewModel &pm : *scene.models)
        {
            if (!pm.mesh || pm.offscreen || !(pm.character ? scene.characters : scene.items))
                continue;
            if (scene.seePart4419 != 0 && (scene.seePart4419 == 2) != pm.alphaPass4418) // port 4419: in its part only
                continue;
            if (scene.seePart4419 == 2 && (pm.drawSeq4423 < scene.seqLo4423 || pm.drawSeq4423 >= scene.seqHi4423)) // (4423)
                continue;
            // port 10108: a reflection model (a mirrored copy of a model also drawn unmirrored: the reflection's Travis,
            // its props) wholly through a mirror's glass whose box misses the glass on the screen: not drawn
            if (pm.mirrored && ps2xMirror10108On())
            {
                bool twin10108 = false;
                for (const Ps2xLibrwPreviewModel &o : *scene.models)
                    if (&o != &pm && !o.mirrored && o.mesh == pm.mesh)
                    {
                        twin10108 = true;
                        break;
                    }
                float b10108[6] = {3.0e38f, 3.0e38f, 3.0e38f, -3.0e38f, -3.0e38f, -3.0e38f};
                bool any10108 = false;
                auto grow10108 = [&](float x, float y, float z)
                {
                    const float p[3] = {x, y, z};
                    for (int k = 0; k < 3; ++k)
                    {
                        b10108[k] = std::min(b10108[k], p[k]);
                        b10108[3 + k] = std::max(b10108[3 + k], p[k]);
                    }
                    any10108 = true;
                };
                if (twin10108 && !pm.posed.empty())
                {
                    for (const std::vector<float> &v : pm.posed)
                        for (size_t i = 0; i + 2u < v.size(); i += 3u)
                            grow10108(v[i], v[i + 1u], v[i + 2u]);
                }
                else if (twin10108)
                {
                    float lb[6] = {3.0e38f, 3.0e38f, 3.0e38f, -3.0e38f, -3.0e38f, -3.0e38f};
                    for (const Ps2xLibrwPreviewMesh &mm : pm.mesh->meshes)
                        for (size_t i = 0; i + 2u < mm.pos.size(); i += 3u)
                            for (int k = 0; k < 3; ++k)
                            {
                                lb[k] = std::min(lb[k], mm.pos[i + static_cast<size_t>(k)]);
                                lb[3 + k] = std::max(lb[3 + k], mm.pos[i + static_cast<size_t>(k)]);
                            }
                    if (lb[0] <= lb[3])
                        for (int c = 0; c < 8; ++c)
                        {
                            const float x = lb[(c & 1) ? 3 : 0], y = lb[(c & 2) ? 4 : 1], z = lb[(c & 4) ? 5 : 2];
                            const float *r = pm.m;
                            grow10108(x * r[0] + y * r[4] + z * r[8] + r[12], x * r[1] + y * r[5] + z * r[9] + r[13],
                                      x * r[2] + y * r[6] + z * r[10] + r[14]);
                        }
                }
                if (any10108 && ps2xMirror10108BoxAny(b10108))
                    continue;
            }
            const bool posed = !pm.posed.empty();
            Matrix world{};
            bool mirrored = pm.mirrored;
            if (!posed)
            {
                const float *r = pm.m;
                world.right = V3d{r[0], r[1], r[2]};
                world.up = V3d{r[4], r[5], r[6]};
                world.at = V3d{r[8], r[9], r[10]};
                world.pos = V3d{r[12], r[13], r[14]};
                world.flags = 0;
                mirrored = mirrored || r[0] * (r[5] * r[10] - r[6] * r[9]) - r[4] * (r[1] * r[10] - r[2] * r[9]) +
                                           r[8] * (r[1] * r[6] - r[2] * r[5]) < 0.0f;
            }
            const int cull = scene.twoSided ? CULLNONE : ((mirrored != scene.cullFlip) ? CULLFRONT : CULLBACK);
            stats.models++;
            DrawParams md = level; // (the preview's model loop)
            md.gloss11720 = 0; // port 11720
            md.mask = static_cast<int>(pm.lightMask & 0xFFu);
            md.self = std::find(scene.torchHolders.begin(), scene.torchHolders.end(), pm.atomic) != scene.torchHolders.end() ? 1 : 0;
            md.lightPic = modelLightPic(scene, pm);
            fogOf(md, scene, pm.fogOn, pm.fogColourSet, pm.fogColour);
            for (size_t mi = 0; mi < pm.mesh->meshes.size(); ++mi)
            {
                const Ps2xLibrwPreviewMesh &m = pm.mesh->meshes[mi];
                const std::vector<float> *pp = posed ? (mi < pm.posed.size() ? &pm.posed[mi] : nullptr) : nullptr;
                if (posed && !pp)
                    continue;
                const uint32_t mc = matColourOf(pm, m);
                if (fix4408On() && pm.gsAlpha != 0x44u && (gsBlendDepthOnly4408(pm.gsAlpha) || gsBlendByFix4408(pm.gsAlpha)))
                { // port 4408: the game's fade (render mode 6) or another blend by FIX: on the see-through list
                    float c[3] = {pm.m[12], pm.m[13], pm.m[14]}; // (one place for all its meshes and both passes)
                    if (posed && !pm.posed.empty() && pm.posed[0].size() >= 3u)
                        std::memcpy(c, pm.posed[0].data(), sizeof c);
                    const int seeCull = (pm.cullMode == 2u || pm.cullMode == 3u) ? cull : CULLNONE;
                    const bool depthOnly = gsBlendDepthOnly4408(pm.gsAlpha);
                    const uint32_t fixA = std::min<uint32_t>(pm.gsFix & 0xFFu, 0x80u) * 255u / 128u;
                    const uint32_t col = depthOnly ? mc : (((m.liveColor ? mc : 0xFFFFFFFFu) & 0xFFFFFFu) |
                                                           ((((m.liveColor ? mc >> 24 : 255u) * fixA) / 255u) << 24));
                    see.push_back({&m, pp, world, !posed, col, seeCull, dist2(c)});
                    SeeThrough &st = see.back();
                    st.pose10106 = pp ? pm.poseSerial8110 : 0u; // port 10106
                    st.alphaPassAt = pm.alphaPass4418 ? 1u + static_cast<uint32_t>(&pm - scene.models->data()) : 0u; // port 4418
                    st.depthOnly = depthOnly;
                    st.gsAlpha = depthOnly ? 0x44u : (pm.gsAlpha & ~0x30u); // (C = FIX now As: the strength is in the alpha)
                    st.gsFix = 0x80u;
                    st.noDual = depthOnly;
                    st.d = md;
                    // port 10547 (12-25, the hospital boss see-through for a moment in the cutscene; 10546, Ally runs
                    // 075 / 076: the game's camera-near fade takes her from 255 to only 251 for ~0.2 s, the same on DIRECTX 9
                    // and OpenGL): a mesh whose texture alpha is its shine's strength (alphaIsEnvMask, 4413's; drawn solid
                    // with d.envMask = 1) came on this list without it, so the shader took that shine mask as how see-through
                    // it is (c.a = t.a x fade). The GS blends a fade by FIX alone (C = FIX), never by the texture's alpha.
                    // Now its envMask is kept here as in its solid draw: the fade's strength only, 98% solid at 251.
                    // PS2X_10547_OFF=1: as before
                    static const bool off10547 = envFlag("PS2X_10547_OFF", false);
                    if (!off10547 && m.alphaIsEnvMask)
                    {
                        st.d.envMask = 1;
                        static int said10547 = 0;
                        if (said10547 < 20 && !depthOnly)
                        {
                            ++said10547;
                            std::fprintf(stderr, "[librw draw] port 10547: %s faded by the game: its shine mask not taken as see-through\n", m.texture.c_str());
                        }
                    }
                    st.d.prelit = posed ? lightMode(m) : worldPrelit(m);
                    static const bool off7204s = envFlag("PS2X_7204_OFF", false); // port 7204 (below)
                    if (!posed && st.d.prelit == 2 && !off7204s && item7203(scene, pm))
                    {
                        st.d.prelit = 1;
                        st.d.spotBoth7209 = spotBoth7209() ? 1 : 0; // port 7209
                    }
                    else if (!posed && !pm.character && st.d.prelit == 0 && flatCard10802(m))
                        st.d.spotBoth7209 = 1; // port 10802
                    st.d.seeThrough = 1;
                    matOf(st.d, true, col);
                    st.posedNrm = posed && mi < pm.posedNrm.size() ? &pm.posedNrm[mi] : nullptr;
                    constexpr int kStride = Ps2xLibrwPreviewModel::kUvAnimStride;
                    if (m.matIndex >= 0 && static_cast<size_t>(m.matIndex + 1) * kStride <= pm.uvAnim.size())
                        st.uvm = &pm.uvAnim[static_cast<size_t>(m.matIndex) * kStride];
                    continue;
                }
                // port 2108: drawn with the game's unusual GS blend (0205: not a character's; see-through or soft alpha)
                const bool gsBlended = !pm.character && gsBlendIsUnusual(pm.gsAlpha) &&
                                       (m.seeThrough || partialAlpha(m.texture) || gsBlendSubtracts(pm.gsAlpha) ||
                                        gsBlendAdds(pm.gsAlpha)); // (2110; port 2141: or added)
                // port 4422: in the game's alpha pass (4419's part 2) DrawAllEffects_1DC6E8 turns depth writes off and
                // draws each put-off atomic whole, all its meshes in their order, the atomics farthest first. librw drew
                // such a model's solid meshes first (writing depth) and its see-through ones after all of them, so a
                // farther model's smoke could be hidden by a nearer model's solid part, or a nearer one's drawn under a
                // farther one's. Now every mesh of those models goes on the see-through list with the model's place
                // (4418's order), drawn without writing depth as the PS2 does (not a mesh with a MatFX shine or an env-mask alpha:
                // the see-through draw has neither). PS2X_4422_OFF=1: as 4419
                static const bool k4422 = [] { const char *e = std::getenv("PS2X_4422_OFF"); return !(e && *e == '1'); }();
                if (m.seeThrough || gsBlended || (m.liveColor && (mc >> 24) < 255u) || (k4422 && scene.seePart4419 == 2 && !m.alphaIsEnvMask && m.envTexture.empty()))
                {
                    float c[3] = {pm.m[12], pm.m[13], pm.m[14]};
                    if (pp && pp->size() >= 3u)
                        std::memcpy(c, pp->data(), sizeof c);
                    const int seeCull = (pm.cullMode == 2u || pm.cullMode == 3u) ? cull : CULLNONE; // (0292)
                    if (!posed) // (the preview: the first vertex where the model puts it)
                        for (int k = 0; k < 3 && m.pos.size() >= 3u; ++k)
                            c[k] = m.pos[0] * pm.m[k] + m.pos[1] * pm.m[4 + k] + m.pos[2] * pm.m[8 + k] + pm.m[12 + k];
                    see.push_back({&m, pp, world, !posed, mc, seeCull, dist2(c)});
                    SeeThrough &st = see.back();
                    st.pose10106 = pp ? pm.poseSerial8110 : 0u; // port 10106
                    st.alphaPassAt = pm.alphaPass4418 ? 1u + static_cast<uint32_t>(&pm - scene.models->data()) : 0u; // port 4418
                    if (gsBlended)
                    {
                        st.gsAlpha = pm.gsAlpha;
                        st.gsFix = pm.gsFix;
                    }
                    st.d = md;
                    st.d.prelit = posed ? lightMode(m) : worldPrelit(m);
                    static const bool off7204s = envFlag("PS2X_7204_OFF", false); // port 7204 (below)
                    if (!posed && st.d.prelit == 2 && !off7204s && item7203(scene, pm))
                    {
                        st.d.prelit = 1;
                        st.d.spotBoth7209 = spotBoth7209() ? 1 : 0; // port 7209
                    }
                    else if (!posed && !pm.character && st.d.prelit == 0 && flatCard10802(m))
                        st.d.spotBoth7209 = 1; // port 10802
                    st.d.seeThrough = 1;
                    matOf(st.d, m.liveColor, mc);
                    st.posedNrm = posed && mi < pm.posedNrm.size() ? &pm.posedNrm[mi] : nullptr;
                    constexpr int kStride = Ps2xLibrwPreviewModel::kUvAnimStride;
                    if (m.matIndex >= 0 && static_cast<size_t>(m.matIndex + 1) * kStride <= pm.uvAnim.size())
                        st.uvm = &pm.uvAnim[static_cast<size_t>(m.matIndex) * kStride];
                    continue;
                }
                // port 4401: 11-25 (F9 02 of 7:52 PM CT): part of the open car trunk was missing in librw, the ground
                // showing through where the GS draws the trunk's dark inside. The car (and every model in that F9) is
                // drawn by the game with CULLMODE 1, none (0292's cull=1: a double-sided atomic, or the game's global),
                // so the PS2 draws both sides; librw culled the back faces of solid models, and the trunk's inside is the
                // back of the body's panels. Now a solid model the game drew with CULLMODE none is drawn two-sided as
                // the PS2 does (2 back / 3 front / unset: as before). PS2X_4401_OFF=1: as before
                static const bool k4401 = [] { const char *e = std::getenv("PS2X_4401_OFF"); return !(e && *e == '1'); }();
                const int cull4401 = (k4401 && pm.cullMode == 1u) ? CULLNONE : cull; // (port 7501 keeps it)
                SetRenderState(CULLMODE, cull4401);
                Raster *r = scene.textures ? rasterForMesh9601(m, m.alphaIsEnvMask ? 1 : 0, stats.textures) : nullptr; // (port 9601)
                DrawParams d = md;
                d.prelit = posed ? lightMode(m) : worldPrelit(m);
                // port 4406: a burning-house stair / floor piece with the level's baked colours, shown as the
                // level shows its own (no lights)
                if (!posed && !pm.character && fix4406On())
                    if (const Ps2xLibrwPreviewMesh *baked = (g_models10808 = scene.models, baked4406(pm.atomic, m, pm.m, scene.worlds))) // (port 10808: the frame's models)
                    {
                        if (g_onceBaked9607.size() < 4096u) // port 9607: remembered for when the game moves it
                            g_onceBaked9607.insert({pm.atomic, static_cast<const void *>(pm.mesh.get())});
                        d.prelit = 2;
                        // port 7500: THE HEART COOLER'S LID NOT IN THE ROOM'S LIGHT (12-06, hospital room 204, dark:
                        // "the lid in the cooler that holds the plastic heart isn't the room's light"). The lid is a still
                        // model with the level's own texture (ho_icebox), so 4406 gives it the level's baked colours. In a
                        // torch room the level is then multiplied by the light picture (dark, lit where the flashlight
                        // falls), but the lid kept its model place after the multiply: the level's lit colours with no room
                        // dark over them, so it stood out from the cooler under it. A 4406 piece is now drawn as the level
                        // is all the way: under the light picture's multiply too. Outside torch rooms: unchanged.
                        // PS2X_7500_OFF=1: as before
                        static const bool off7500 = envFlag("PS2X_7500_OFF", false);
                        if (!off7500 && scene.lightPicDrawn)
                            d.lightPic = 2;
                        d.envMask = baked->alphaIsEnvMask ? 1 : 0;
                        matOf(d, false, 0xFFFFFFFFu);
                        flushAll9952(); // port 8166: the joined ones before it first (its grouped stretch)
                        SetRenderState(CULLMODE, cull4401);
                        const World10808 *w10808 = world10808(baked, pm.m); // port 10808: the welded copy where it rests
                        drawList(w10808 ? *w10808->mesh : *baked, nullptr, w10808 ? identity10808() : &world, 0xFFFFFFFFu, r, false, stats, useLit ? &d : nullptr);
                        continue;
                    }
                // port 2109: a torch room's prop after the multiply: lit by its lights (as ps2_runtime.cpp's model loop)
                static const bool kPropsLit = envFlag("PS2X_LIBRW_PROPS_LIT", true);
                // port 7204: THE STAFF LOUNGE NOTE BLACK EVEN IN THE BEAM (12-05 after 7203: "fix the note in the
                // lounge, that one has no flashlight hitting it"). The note (HO_8_Note) is prelit black and the PS2 shows
                // it by its lights (2109); 7203 moved floor items to the light picture's multiply, where a prelit-only
                // mesh is drawn as its vertex colours: black always. A 7203 item is now lit by its lights too, then
                // darkened by the light picture: dark where the flashlight isn't, lit where it is (with BUG FIXES on the
                // spot is the world's, 2109). PS2X_7204_OFF=1: as 7203
                static const bool off7204 = envFlag("PS2X_7204_OFF", false);
                d.spotBoth7209 = 0;
                if (kPropsLit && !posed && d.prelit == 2 && scene.lightPicDrawn && (md.lightPic != 2 || (!off7204 && item7203(scene, pm))))
                {
                    d.prelit = 1;
                    // port 7209 (12-05 checklist after 7204: the staff lounge note "the flashlight doesn't affect
                    // it"): such a prop (prelit black, lit only by its lights) got the flashlight's spot only on the
                    // face its normal points to, with N . L per corner: a wall note whose normals face into the wall,
                    // or that has none (taken as straight up), never catches the beam. With BUG FIXES on, its spot and
                    // point lights now reach either face, and a corner with no normal takes them full. PS2X_7209_OFF=1:
                    // as before
                    d.spotBoth7209 = spotBoth7209() && !pm.character ? 1 : 0;
                }
                else if (!posed && !pm.character && d.prelit == 0 && flatCard10802(m))
                    d.spotBoth7209 = 1; // port 10802: a flat lit card (the staff lounge note) on either face
                d.envMask = m.alphaIsEnvMask ? 1 : 0;
                matOf(d, m.liveColor, mc);
                if (k7501 && !posed && !pm.character && useLit && r && !m.alphaIsEnvMask && softTexels4424(m.texture))
                { // port 7501: its soft edges later, as the GS (above)
                    const float c[3] = {pm.m[12], pm.m[13], pm.m[14]};
                    soft7501.push_back({&m, r, d, world, mc, cull4401, dist2(c)});
                    d.alphaRef = 251.5f / 255.0f; // (its full-alpha texels: solid, as before)
                }
                g_pose8110 = posed ? pm.poseSerial8110 : 0u; // port 8110
                // port 8111: posed on the GPU from its bind pose when it can (see skinDefine8111)
                const bool gpu8111 = posed && useLit && g_cur && g_cur->uSkin8111 >= 0 && on8111Draw() && pm.skin8111 &&
                                     !pm.bones8111.empty() && pm.bones8111.size() <= 65u * 12u && mi < pm.skin8111->size() &&
                                     (*pm.skin8111)[mi].size() == m.pos.size() / 3u * 8u && m.nrm.size() == m.pos.size() &&
                                     m.envTexture.empty();
                // port 8166: a still model's plain solid mesh waits to be joined with the alike ones after it (port 9950 (posed): a
                // posed character's piece too, posed on the GPU; port 9950 (grouped): kept with the stretch until another draw)
                {
                    const size_t n8166 = m.pos.size() / 3u;
                    const bool skin9951 = gpu8111 && onPosed9950();
                    const bool cand8166 = k8166 && (!posed || skin9951) && (!gpu8111 || skin9951) && m.envTexture.empty() && n8166 >= 3u &&
                                          m.uv.size() == n8166 * 2u && m.rgba.size() == n8166 * 4u && m.nrm.size() == n8166 * 3u;
                    if (k8166 && !cand8166) // (port 8167: why not)
                        ++s_why8167[posed || gpu8111 ? 1 : !m.envTexture.empty() ? 2 : 3];
                    if (cand8166)
                    {
                        Solid8166 me{&m, r, d, world, mc, cull4401};
                        if (r && !m.alphaIsEnvMask) // port 9950
                            me.layer = layerFor10109(r, &me.arr, m.addrU, m.addrV); // (port 10109: or 9950's)
                        if (skin9951) // port 9950 (posed)
                        {
                            me.skin = &(*pm.skin8111)[mi];
                            me.bones = &pm.bones8111;
                        }
                        else if (onMove9950()) // port 9950 (grouped)
                            me.boxOk = worldBox9952(m, pm.m, me.box);
                        ++s_why8167[0]; // (port 8167)
                        stretch9952.push_back(me);
                        continue;
                    }
                    flushAll9952();
                    SetRenderState(CULLMODE, cull4401);
                }
                if (gpu8111)
                {
                    tidy8111();
                    g_skinAttr8111 = &(*pm.skin8111)[mi];
                    g_skinBones8111 = &pm.bones8111;
                    g_pose8110 = 0u;
                }
                drawList(m, gpu8111 ? nullptr : pp, posed ? nullptr : &world, mc, r, false, stats, useLit ? &d : nullptr,
                         posed && !gpu8111 && mi < pm.posedNrm.size() ? &pm.posedNrm[mi] : nullptr);
                g_pose8110 = 0u;
                g_skinAttr8111 = nullptr;
                g_skinBones8111 = nullptr;
                if (useLit && env4413On() && !m.envTexture.empty()) // port 4413: its MatFX shine, added over it
                    envPass4413(scene, m, pp, posed ? nullptr : &world, mc, r, d, stats,
                                posed && mi < pm.posedNrm.size() ? &pm.posedNrm[mi] : nullptr);
            }
        }
    flushAll9952(); // port 8166: the last joined ones (its grouped stretch)
    if (k8166)
    {
        const int64_t now8166 = nowMs6000();
        if (s_at8166 == 0)
            s_at8166 = now8166;
        else if (now8166 - s_at8166 >= 30000)
        {
            std::fprintf(stderr, "[librw draw] port 8166: last 30 s: %llu draws made from %llu still models' solid meshes (%llu the same joined lists as the frame before)\n",
                         static_cast<unsigned long long>(s_draws8166), static_cast<unsigned long long>(s_into8166),
                         static_cast<unsigned long long>(s_reused8166));
            std::fprintf(stderr, "[librw draw] port 9950: last 30 s: %llu joined draws read several textures (arrays); %llu draws made from %llu posed pieces (posed); %llu props moved into an earlier group in %llu stretches (grouped)\n",
                         static_cast<unsigned long long>(s_arr9950), static_cast<unsigned long long>(s_posed9951),
                         static_cast<unsigned long long>(s_posedInto9951), static_cast<unsigned long long>(s_moved9952),
                         static_cast<unsigned long long>(s_stretches9952));
            s_arr9950 = s_posed9951 = s_posedInto9951 = s_moved9952 = s_stretches9952 = 0u;
            s_draws8166 = s_into8166 = s_reused8166 = 0u;
            s_at8166 = now8166;
        }
    }
    if (k8166env) // port 8167: why 8166 joined what it did ([9] here: a next one joined)
    {
        static int64_t s_at8167 = 0;
        const int64_t now8167 = nowMs6000();
        if (s_at8167 == 0)
            s_at8167 = now8167;
        else if (now8167 - s_at8167 >= 30000)
        {
            const auto u = [](uint64_t v) { return static_cast<unsigned long long>(v); };
            std::fprintf(stderr, "[librw draw] port 8167: 8166 last 30 s: %llu scenes (%llu without its shader values); %llu meshes could join, "
                                 "%llu joined the one before; not joined: %llu next had another texture, %llu other state, %llu at the 16 cap; "
                                 "not candidates: %llu posed, %llu env shine, %llu no normals / colours / UVs\n",
                         u(s_why8167[8]), u(s_why8167[7]), u(s_why8167[0]), u(s_why8167[9]), u(s_why8167[4]), u(s_why8167[5]), u(s_why8167[6]),
                         u(s_why8167[1]), u(s_why8167[2]), u(s_why8167[3]));
            std::fill(std::begin(s_why8167), std::end(s_why8167), 0u);
            s_at8167 = now8167;
        }
    }
    if (!soft7501.empty()) // port 7501: the models' part-clear texels, blended, farthest first (as 4424's level)
    {
        std::stable_sort(soft7501.begin(), soft7501.end(), [](const Soft7501 &a, const Soft7501 &b) { return a.dist > b.dist; });
        for (Soft7501 &s : soft7501)
        {
            SetRenderState(CULLMODE, s.cull);
            DrawParams d = s.d;
            d.cutPart4424 = 1;
            d.cutLo4424 = cut7501; // from the GS's cut up to full alpha: blended, writing depth
            d.cutHi4424 = 251.5f / 255.0f;
            if (d.cutLo4424 < d.cutHi4424)
                drawList(*s.m, nullptr, &s.world, s.mc, s.r, true, stats, &d);
            d.cutLo4424 = 0.5f / 255.0f; // under it: blended, no depth (AFAIL FB_ONLY)
            d.cutHi4424 = std::min(cut7501, 251.5f / 255.0f);
            if (d.cutLo4424 < d.cutHi4424)
            {
                SetRenderState(ZWRITEENABLE, 0);
                drawList(*s.m, nullptr, &s.world, s.mc, s.r, true, stats, &d);
                SetRenderState(ZWRITEENABLE, 1);
            }
        }
        static std::unordered_map<std::string, bool> s_told7501;
        for (const Soft7501 &s : soft7501)
            if (!s_told7501[s.m->texture] && s_told7501.size() < 200u)
            {
                s_told7501[s.m->texture] = true;
                std::fprintf(stderr, "[fixes] port 7501: model texture '%s' soft edges blended as the GS does (cut %.3f)\n",
                             s.m->texture.c_str(), cut7501);
            }
    }

    if (on10102) // port 10102: the model loop done; what the see-through list holds
    {
        const int64_t n10102 = ns8155();
        ps2xAlpha10102Time(kAlpha10102Models, n10102 - at10102);
        at10102 = n10102;
        uint32_t fx10102 = 0, posed10102 = 0;
        for (const SeeThrough &e10102 : see)
        {
            fx10102 += (e10102.mesh && e10102.mesh->texture.compare(0, 3, "fx_") == 0) ? 1u : 0u;
            posed10102 += e10102.posed ? 1u : 0u;
        }
        ps2xAlpha10102Count(kAlpha10102Entries, static_cast<uint32_t>(see.size()));
        ps2xAlpha10102Count(kAlpha10102Fx, fx10102);
        ps2xAlpha10102Count(kAlpha10102Posed, posed10102);
    }
    // port 11700 / 11710: the scene effects (AMBIENT OCCLUSION, REFLECTIONS), once the solid meshes are all in the
    // picture and its depth, before the see-through ones (smoke, glows, the torch's beam, glass) and everything drawn
    // after them, which they never touch. Not for the alpha pass's own part (4419: drawn later the same frame). librw
    // sets its own state again after them
    if (scene.seePart4419 != 2 && scene.aoFbo11700 != 0u && ps2xSfx11710Wanted())
    {
        Ps2xSfx11710Frame f11710{};
        f11710.fbo = scene.aoFbo11700;
        f11710.color = scene.aoColor11700;
        f11710.depth = scene.aoDepth11700;
        f11710.w = scene.aoW11700;
        f11710.h = scene.aoH11700;
        std::memcpy(f11710.proj, scene.camProj11710, sizeof f11710.proj);
        std::memcpy(f11710.up, scene.up11710, sizeof f11710.up);
        std::memcpy(f11710.fog, scene.sceneFog, sizeof f11710.fog);
        std::memcpy(f11710.view, scene.view11790, sizeof f11710.view); // port 11790: the fog volume's
        f11710.torchOn = scene.torch11790;
        std::memcpy(f11710.torchPos, scene.torchPos11790, sizeof f11710.torchPos);
        std::memcpy(f11710.torchDir, scene.torchDir11790, sizeof f11710.torchDir);
        f11710.torchCos = scene.torchCos11790;
        std::memcpy(f11710.torchColor, scene.torchColor11790, sizeof f11710.torchColor);
        std::memcpy(f11710.fogColor, scene.fogColour11790, sizeof f11710.fogColor);
        f11710.outdoor = scene.outdoor11790;
        f11710.time = scene.time11790;
        f11710.weather = scene.weather11791; // port 11791
        f11710.cutscene = scene.cutscene11793; // port 11793
        if (ps2xSfx11710Run(&f11710, &ps2x::glw::proc))
        {
            gl3::ps2xForgetGlState();
            glBindVertexArray(vao);
        }
    }
    // the see-through ones, farthest first, blended over what's drawn, not writing depth
    if (scene.effects && !see.empty())
    {
        std::stable_sort(see.begin(), see.end(), [](const SeeThrough &a, const SeeThrough &b) { return a.dist2 > b.dist2; });
        // port 4418: the ones the game drew in its alpha pass go last, in the order it drew them (each model's meshes
        // in their own order: a 4408 depth-then-colour pair stays together)
        static const bool k4418 = [] { const char *e = std::getenv("PS2X_4418_OFF"); return !(e && *e == '1'); }();
        if (k4418)
            std::stable_sort(see.begin(), see.end(), [](const SeeThrough &a, const SeeThrough &b)
                             { return (a.alphaPassAt != 0u) != (b.alphaPassAt != 0u) ? b.alphaPassAt != 0u
                                                                                      : a.alphaPassAt < b.alphaPassAt; });
        if (on10102) // port 10102: sorted
        {
            const int64_t n10102 = ns8155();
            ps2xAlpha10102Time(kAlpha10102Sort, n10102 - at10102);
            at10102 = n10102;
        }
        SetRenderState(ZWRITEENABLE, 0);
        SetRenderState(VERTEXALPHA, 1);
        setAlphaRef(1.0f / 255.0f);
        // port 8138 (12-11: "Let's fix this problem"; 8137: the burning house's fire cards fx_fire_dahlia_b/_h/_f
        // were ~20,000 separate draws a second of 10-20 triangles, ~100 ms of GPU a second; Alessa's fx_fractal_particle
        // in room 205 the same): neighbours in this list (already in the order they're drawn) that would be drawn
        // exactly alike -- same texture(s), blend, cull, material colour, moving UVs and every shader value -- are put
        // into one draw: their corners taken into the world here (as the shader's u_world would; only for matrices
        // without scaling, so the object-space spot light test 2109 gives the same), one after the other in the same
        // order, so the GPU blends the same triangles in the same order. PS2X_8138_OFF=1: one draw each as before
        static const bool k8138 = [] {
            const char *e = std::getenv("PS2X_8138_OFF");
            const bool on = !(e && e[0] && e[0] != '0');
            std::fprintf(stderr, "[librw draw] port 8138: see-through neighbours drawn alike put into one draw %s\n",
                         on ? "(on)" : "(off: PS2X_8138_OFF=1, one draw each)");
            return on;
        }();
        auto vertsOk8138 = [](const SeeThrough &x) -> size_t
        {
            const size_t n = (x.posed ? x.posed->size() : x.mesh->pos.size()) / 3u;
            const std::vector<float> &nv = x.posed ? (x.posedNrm ? *x.posedNrm : x.mesh->nrm) : x.mesh->nrm;
            if (n < 3u || x.mesh->uv.size() != n * 2u || x.mesh->rgba.size() != n * 4u || nv.size() != n * 3u)
                return 0u;
            if (x.hasWorld)
            {
                const Matrix &w = x.world;
                auto len = [](const V3d &v) { return std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z); };
                if (std::fabs(len(w.right) - 1.0f) > 1e-3f || std::fabs(len(w.up) - 1.0f) > 1e-3f || std::fabs(len(w.at) - 1.0f) > 1e-3f)
                    return 0u;
            }
            return n;
        };
        auto alike8138 = [](const SeeThrough &a, const SeeThrough &b)
        {
            if (a.depthOnly || b.depthOnly || a.cull != b.cull || a.gsAlpha != b.gsAlpha || a.gsFix != b.gsFix || a.noDual != b.noDual ||
                a.matColour != b.matColour)
                return false;
            const Ps2xLibrwPreviewMesh &x = *a.mesh, &y = *b.mesh;
            if (x.texture != y.texture || x.dualTexture != y.dualTexture || x.dualSrc != y.dualSrc || x.dualDst != y.dualDst ||
                x.addrU != y.addrU || x.addrV != y.addrV || x.filter != y.filter)
                return false;
            if ((a.uvm == nullptr) != (b.uvm == nullptr) || (a.uvm && std::memcmp(a.uvm, b.uvm, 13u * sizeof(float)) != 0))
                return false;
            return std::memcmp(&a.d, &b.d, sizeof(DrawParams)) == 0;
        };
        // port 8145 (12-11: "do the texture atlas and order batching"; log only, before the change): for every pair
        // of neighbours in this list where one is fire / smoke / sparks (fx_*), what differs between them, so the
        // atlas / batching covers what really splits the fire's draws: texture, second texture pass, addressing /
        // filter, moving UVs, material colour, fog, other shader values, GS blend, cull, corners not ready to join, or
        // the depth-only half of a fade. Every 30 s the 8 most common mixes + how many lists held one fx_ mesh alone
        // (a 4423 run between two of its effects); once per fx_ texture its size, addressing and second texture.
        // PS2X_8145_OFF=1: no lines
        static const bool k8145 = [] {
            const char *e = std::getenv("PS2X_8145_OFF");
            return !(e && e[0] && e[0] != '0');
        }();
        if (k8145)
        {
            static std::unordered_map<uint32_t, uint64_t> s_masks8145;
            static std::unordered_map<std::string, bool> s_told8145;
            static uint64_t s_alone8145 = 0, s_lists8145 = 0, s_pairs8145 = 0, s_fx8145 = 0;
            static int64_t s_at8145 = 0;
            auto fx8145 = [](const SeeThrough &x) { return x.mesh && x.mesh->texture.compare(0, 3, "fx_") == 0; };
            size_t fxHere = 0;
            for (size_t k = 0; k < see.size(); ++k)
            {
                const SeeThrough &a = see[k];
                if (fx8145(a))
                {
                    ++fxHere;
                    if (scene.textures && !s_told8145[a.mesh->texture] && s_told8145.size() < 64u)
                    {
                        s_told8145[a.mesh->texture] = true;
                        Raster *rr = rasterForMesh9601(*a.mesh, 0, stats.textures); // (port 9601)
                        std::fprintf(stderr, "[librw draw] port 8145: texture '%s' %dx%d, addressing %d/%d, filter %d, second texture '%s' (%d/%d), moving UVs %s, uvOn %d\n",
                                     a.mesh->texture.c_str(), rr ? rr->width : 0, rr ? rr->height : 0, static_cast<int>(a.mesh->addrU),
                                     static_cast<int>(a.mesh->addrV), static_cast<int>(a.mesh->filter), a.mesh->dualTexture.c_str(),
                                     static_cast<int>(a.mesh->dualSrc), static_cast<int>(a.mesh->dualDst), a.uvm ? "yes" : "no", a.d.uvOn);
                    }
                }
                if (k + 1u >= see.size())
                    break;
                const SeeThrough &b = see[k + 1u];
                if (!fx8145(a) && !fx8145(b))
                    continue;
                const Ps2xLibrwPreviewMesh &x = *a.mesh, &y = *b.mesh;
                uint32_t mk = 0;
                if (x.texture != y.texture) mk |= 1u;
                if (x.dualTexture != y.dualTexture || x.dualSrc != y.dualSrc || x.dualDst != y.dualDst) mk |= 2u;
                if (x.addrU != y.addrU || x.addrV != y.addrV || x.filter != y.filter) mk |= 4u;
                if ((a.uvm == nullptr) != (b.uvm == nullptr) || (a.uvm && std::memcmp(a.uvm, b.uvm, 13u * sizeof(float)) != 0) ||
                    a.d.uvOn != b.d.uvOn || std::memcmp(a.d.uvU, b.d.uvU, sizeof(a.d.uvU)) != 0 || std::memcmp(a.d.uvV, b.d.uvV, sizeof(a.d.uvV)) != 0)
                    mk |= 8u;
                if (a.matColour != b.matColour || a.d.matOn != b.d.matOn || std::memcmp(a.d.mat, b.d.mat, sizeof(a.d.mat)) != 0) mk |= 16u;
                if (std::memcmp(a.d.fog, b.d.fog, sizeof(a.d.fog)) != 0 || std::memcmp(a.d.fogColour, b.d.fogColour, sizeof(a.d.fogColour)) != 0) mk |= 32u;
                {
                    DrawParams da = a.d, db = b.d;
                    da.uvOn = db.uvOn = 0;
                    std::memset(da.uvU, 0, sizeof(da.uvU)); std::memset(db.uvU, 0, sizeof(db.uvU));
                    std::memset(da.uvV, 0, sizeof(da.uvV)); std::memset(db.uvV, 0, sizeof(db.uvV));
                    da.matOn = db.matOn = 0;
                    std::memset(da.mat, 0, sizeof(da.mat)); std::memset(db.mat, 0, sizeof(db.mat));
                    std::memset(da.fog, 0, sizeof(da.fog)); std::memset(db.fog, 0, sizeof(db.fog));
                    std::memset(da.fogColour, 0, sizeof(da.fogColour)); std::memset(db.fogColour, 0, sizeof(db.fogColour));
                    if (std::memcmp(&da, &db, sizeof(DrawParams)) != 0) mk |= 64u;
                }
                if (a.gsAlpha != b.gsAlpha || a.gsFix != b.gsFix || a.noDual != b.noDual) mk |= 128u;
                if (a.cull != b.cull) mk |= 256u;
                if (!vertsOk8138(a) || !vertsOk8138(b)) mk |= 512u;
                if (a.depthOnly || b.depthOnly) mk |= 1024u;
                ++s_masks8145[mk];
                ++s_pairs8145;
            }
            if (fxHere)
            {
                ++s_lists8145;
                s_fx8145 += fxHere;
                if (fxHere == 1u && see.size() == 1u)
                    ++s_alone8145;
            }
            const int64_t now8145 = nowMs6000();
            if (s_at8145 == 0)
                s_at8145 = now8145;
            else if (now8145 - s_at8145 >= 30000 && s_pairs8145 + s_lists8145 > 0u)
            {
                std::vector<std::pair<uint32_t, uint64_t>> v(s_masks8145.begin(), s_masks8145.end());
                std::sort(v.begin(), v.end(), [](const auto &l, const auto &r) { return l.second > r.second; });
                std::string top;
                static const char *names[] = {"texture", "2nd texture", "addressing", "moving UVs", "material colour", "fog",
                                              "other shader values", "GS blend", "cull", "corners", "depth-only"};
                for (size_t i = 0; i < v.size() && i < 8u; ++i)
                {
                    char buf[32];
                    std::snprintf(buf, sizeof(buf), "%s%llu x ", i ? "; " : "", static_cast<unsigned long long>(v[i].second));
                    top += buf;
                    if (v[i].first == 0u)
                        top += "nothing (would join)";
                    for (int bit = 0, first = 1; bit < 11; ++bit)
                        if (v[i].first & (1u << bit))
                        {
                            top += first ? "" : "+";
                            top += names[bit];
                            first = 0;
                        }
                }
                std::fprintf(stderr, "[librw draw] port 8145: last 30 s: %llu fx_ meshes in %llu see-through lists (%llu lists = one fx_ mesh alone), %llu neighbour pairs; differ by: %s\n",
                             static_cast<unsigned long long>(s_fx8145), static_cast<unsigned long long>(s_lists8145),
                             static_cast<unsigned long long>(s_alone8145), static_cast<unsigned long long>(s_pairs8145), top.c_str());
                s_masks8145.clear();
                s_alone8145 = s_lists8145 = s_pairs8145 = s_fx8145 = 0u;
                s_at8145 = now8145;
            }
        }
        // port 8147: two neighbours alike but for their fire textures (fx_*, both passes' textures in layers of one
        // array this window frame); their layers in L (pass 0, pass 1) and the arrays in A
        const bool k8147 = useLit && scene.textures && arrShader8147();
        struct Lay8147
        {
            int layer[2] = {-1, -1};
            Arr8147 *arr[2] = {nullptr, nullptr};
        };
        // port 8147 (and 8138): a mesh drawn twice (its MatFX second texture over it) only joins when both of its draws
        // add their colour (dst ONE, add): then drawing every member's first pass, then every member's second, gives the
        // same picture as each member's two passes in turn; any other second pass keeps one draw each
        auto dualOk8147 = [&](const SeeThrough &x) -> bool
        {
            if (!useLit || x.mesh->dualTexture.empty() || x.noDual)
                return true;
            int bs = BLENDSRCALPHA, bd = BLENDINVSRCALPHA, be = GL_FUNC_ADD;
            if (x.gsAlpha != 0x44u && !gsBlendRw(x.gsAlpha, x.gsFix, bs, bd, be))
            {
                bs = BLENDSRCALPHA;
                bd = BLENDINVSRCALPHA;
                be = GL_FUNC_ADD;
            }
            return bd == BLENDONE && be == GL_FUNC_ADD && rwBlend(x.mesh->dualDst, BLENDINVSRCALPHA) == BLENDONE;
        };
        auto lay8147 = [&](const SeeThrough &x, Lay8147 &out) -> bool
        {
            for (int pass = 0; pass < 2; ++pass)
            {
                const std::string &tex = pass == 0 ? x.mesh->texture : x.mesh->dualTexture;
                if (pass == 1 && (tex.empty() || x.noDual))
                    break;
                if (tex.compare(0, 3, "fx_") != 0)
                    return false;
                out.layer[pass] = layerFor8147(drawable5600(rasterFor(tex, false, stats.textures), false), &out.arr[pass]); // (the RGBA one drawList draws, 8135)
                if (out.layer[pass] < 0)
                    return false;
            }
            return true;
        };
        auto alike8147 = [&](const SeeThrough &a, const SeeThrough &b, const Lay8147 &la, Lay8147 &lb) -> bool
        {
            if (!k8147 || a.depthOnly || b.depthOnly || a.cull != b.cull || a.gsAlpha != b.gsAlpha || a.gsFix != b.gsFix ||
                a.noDual != b.noDual || a.matColour != b.matColour)
                return false;
            const Ps2xLibrwPreviewMesh &x = *a.mesh, &y = *b.mesh;
            if (x.dualTexture.empty() != y.dualTexture.empty() || x.dualSrc != y.dualSrc || x.dualDst != y.dualDst ||
                x.addrU != y.addrU || x.addrV != y.addrV || x.filter != y.filter)
                return false;
            if ((a.uvm == nullptr) != (b.uvm == nullptr) || (a.uvm && std::memcmp(a.uvm, b.uvm, 13u * sizeof(float)) != 0))
                return false;
            if (std::memcmp(&a.d, &b.d, sizeof(DrawParams)) != 0 || la.layer[0] < 0 || !lay8147(b, lb))
                return false;
            return lb.arr[0] == la.arr[0] && lb.arr[1] == la.arr[1];
        };
        // port 8149: alike but for their moving UVs and material colour (each run gets its own in the vertex shader);
        // the textures the same, or both fire textures in 8147's array
        const bool k8149 = useLit && g_cur && g_cur->uVals8149 >= 0 && g_cur->uRunOn8149 >= 0 && g_cur->uRunUvU8149 >= 0 &&
                           g_cur->uRunUvV8149 >= 0 && g_cur->uRunMat8149 >= 0 && g_cur->uRuns8147 >= 0 && g_cur->uRunCount8147 >= 0;
        auto alike8149 = [&](const SeeThrough &a, const SeeThrough &b) -> bool
        {
            if (!k8149 || a.depthOnly || b.depthOnly || a.cull != b.cull || a.gsAlpha != b.gsAlpha || a.gsFix != b.gsFix ||
                a.noDual != b.noDual)
                return false;
            const Ps2xLibrwPreviewMesh &x = *a.mesh, &y = *b.mesh;
            if (x.dualTexture.empty() != y.dualTexture.empty() || x.dualSrc != y.dualSrc || x.dualDst != y.dualDst ||
                x.addrU != y.addrU || x.addrV != y.addrV || x.filter != y.filter)
                return false;
            DrawParams da = a.d, db = b.d;
            for (DrawParams *q : {&da, &db})
            {
                q->uvOn = 0;
                q->matOn = 0;
                std::memset(q->uvU, 0, sizeof q->uvU);
                std::memset(q->uvV, 0, sizeof q->uvV);
                std::memset(q->mat, 0, sizeof q->mat);
            }
            return std::memcmp(&da, &db, sizeof(DrawParams)) == 0;
        };
        auto sameTex8149 = [](const SeeThrough &a, const SeeThrough &b)
        {
            return a.mesh->texture == b.mesh->texture && (a.noDual || a.mesh->dualTexture == b.mesh->dualTexture);
        };
        auto val8149 = [](const SeeThrough &x, int pass) // (as the pass loop below sets d for this mesh)
        {
            Val8149 v;
            v.uvOn = x.d.uvOn;
            std::memcpy(v.uvU, x.d.uvU, sizeof v.uvU);
            std::memcpy(v.uvV, x.d.uvV, sizeof v.uvV);
            const int set = x.uvm ? static_cast<int>(x.uvm[0]) : 0;
            if ((set & (pass == 0 ? 1 : 2)) != 0)
            {
                const float *q = x.uvm + 1 + pass * 6;
                v.uvOn = 1;
                std::memcpy(v.uvU, q, sizeof v.uvU);
                std::memcpy(v.uvV, q + 3, sizeof v.uvV);
            }
            v.matOn = x.d.matOn;
            std::memcpy(v.mat, x.d.mat, sizeof v.mat);
            return v;
        };
        static uint64_t s_batches8149 = 0, s_into8149 = 0;
        // port 8150: own matrices per run (a scaled matrix may join then)
        const bool k8150 = k8149 && on8150() && g_cur->uWorlds8150 >= 0 && g_cur->uRunW8150 >= 0;
        auto vertsN8150 = [](const SeeThrough &x) -> bool
        {
            const size_t n = (x.posed ? x.posed->size() : x.mesh->pos.size()) / 3u;
            const std::vector<float> &nv = x.posed ? (x.posedNrm ? *x.posedNrm : x.mesh->nrm) : x.mesh->nrm;
            return n >= 3u && x.mesh->uv.size() == n * 2u && x.mesh->rgba.size() == n * 4u && nv.size() == n * 3u;
        };
        auto ok8150 = [&](const SeeThrough &x) -> bool { return k8150 ? vertsN8150(x) : vertsOk8138(x) != 0u; };
        static uint64_t s_batches8150 = 0, s_into8150 = 0;
        static uint64_t s_batches8147 = 0, s_into8147 = 0;
        static int64_t s_at8147 = 0;
        Runs8147 runs8147[2];
        static std::deque<Ps2xLibrwPreviewMesh> s_merged8138; // (one per batch in a frame; kept for 6009's buffers)
        static std::deque<std::vector<float>> s_mergedPos8138, s_mergedNrm8138;
        static uint64_t s_batches8138 = 0, s_into8138 = 0;
        static int64_t s_at8138 = 0;
        size_t nextMerged8138 = 0;
        int64_t drawFrom10102 = 0; // port 10102: when the last entry's draws began
        const bool on10106 = ps2xJoinKeep10106On(); // port 10106
        // port 10114 (12-19, Ally OpenGL: the elevator's floor lights missing; back with 10106 off): 10106 kept a
        // joined see-through list while its members' meshes and sizes were the same, but the game changes some meshes'
        // colours / UVs / corners in the same buffers (the lift's lights), so the kept list showed an old state. Their
        // contents are now part of the key (a fast 64-bit hash). PS2X_10114_OFF=1: 10106's key as before
        static const bool k10114 = [] {
            const char *e = std::getenv("PS2X_10114_OFF");
            const bool v = !(e && *e == '1');
            std::fprintf(stderr, "[librw draw] port 10114: kept see-through joins also checked by what their corners hold %s\n", v ? "(on)" : "(off: PS2X_10114_OFF=1)");
            return v;
        }();
        const uint64_t serial10106 = on10106 ? ps2xLibrwPreviewSerial() : 0u;
        std::vector<uint64_t> &keys10106 = g_keys10106;
        for (size_t si8138 = 0; si8138 < see.size(); ++si8138)
        {
            const int64_t j10102 = on10102 ? ns8155() : 0; // port 10102
            if (drawFrom10102 != 0)
                ps2xAlpha10102Time(kAlpha10102Draw, j10102 - drawFrom10102);
            const size_t first10102 = si8138;
            int why10102 = -1;
            bool tried10102 = false;
            SeeThrough s = see[si8138];
            runs8147[0] = Runs8147{};
            runs8147[1] = Runs8147{};
            // port 8147: the layers of each member, when the run joins fire textures (else empty)
            std::vector<Lay8147> lays8147;
            Lay8147 first8147;
            const bool can8147 = k8147 && !s.depthOnly && ok8150(s) && lay8147(s, first8147);
            auto joins8147 = [&](size_t j, Lay8147 &lj) -> bool
            {
                return can8147 && j - si8138 < static_cast<size_t>(runCap9952()) && ok8150(see[j]) && alike8147(s, see[j], first8147, lj);
            };
            bool arr8147 = false, vals8149 = false;
            size_t end = si8138 + 1u;
            if (k8150 && !s.depthOnly && !vertsOk8138(s) && vertsN8150(s)) // port 8150: scaled: joins only with own matrices
                vals8149 = true;
            if (k8138 && !s.depthOnly && (vertsOk8138(s) || vals8149) && dualOk8147(s))
            {
                tried10102 = true; // (port 10102)
                lays8147.push_back(first8147);
                for (; end < see.size(); ++end)
                {
                    Lay8147 l;
                    const SeeThrough &b8149 = see[end];
                    const bool plain = alike8138(s, b8149) && vertsOk8138(b8149);
                    if (plain && !can8147 && !vals8149) // (8138 as before: no runs, no limit)
                        continue;
                    if (end - si8138 >= static_cast<size_t>(runCap9952())) // (a run with layers or its own values holds 16 at most; port 9952: 8 on DIRECTX 9)
                    {
                        why10102 = kAlpha10102StopCap; // (port 10102)
                        break;
                    }
                    if (can8147)
                    {
                        if (plain && lay8147(b8149, l) && l.arr[0] == first8147.arr[0] && l.arr[1] == first8147.arr[1])
                        {
                            lays8147.push_back(l);
                            continue;
                        }
                        if (joins8147(end, l))
                        {
                            arr8147 = true;
                            lays8147.push_back(l);
                            continue;
                        }
                    }
                    else if (plain)
                        continue;
                    // port 8149: its own moving UVs / material colour (8150: or its own scaled matrix)
                    if (!ok8150(b8149) || !alike8149(s, b8149))
                    {
                        why10102 = kAlpha10102StopState; // (port 10102)
                        break;
                    }
                    const bool same = sameTex8149(s, b8149);
                    if (can8147)
                    {
                        Lay8147 l2;
                        if (!lay8147(b8149, l2) || l2.arr[0] != first8147.arr[0] || l2.arr[1] != first8147.arr[1])
                        {
                            why10102 = kAlpha10102StopLayer; // (port 10102)
                            break;
                        }
                        if (!same)
                            arr8147 = true;
                        lays8147.push_back(l2);
                    }
                    else if (!same)
                    {
                        why10102 = kAlpha10102StopTex; // (port 10102)
                        break;
                    }
                    vals8149 = true;
                }
            }
            uint64_t token10106 = 0; // port 10106: the joined list's number for 6009's check (0: summed as before)
            if (end >= si8138 + 2u)
            {
                if (nextMerged8138 >= s_merged8138.size())
                {
                    s_merged8138.emplace_back();
                    s_mergedPos8138.emplace_back();
                    s_mergedNrm8138.emplace_back();
                }
                Ps2xLibrwPreviewMesh &mm = s_merged8138[nextMerged8138];
                std::vector<float> &mp = s_mergedPos8138[nextMerged8138], &mn = s_mergedNrm8138[nextMerged8138];
                const size_t slot10106 = nextMerged8138;
                ++nextMerged8138;
                if (k8150 && (arr8147 || vals8149)) // port 8150: every run with its own values and matrix
                    vals8149 = true;
                const bool worlds8150 = k8150 && vals8149;
                // port 10106: what this joined list is made from; the same as the last picture's list here: kept as it is
                bool keep10106 = false;
                if (on10106)
                {
                    keys10106.clear();
                    bool keepable = true;
                    keys10106.push_back(serial10106);
                    keys10106.push_back(worlds8150 ? 1u : 0u);
                    for (size_t k = si8138; k < end; ++k)
                    {
                        const SeeThrough &x = see[k];
                        if (x.posed && x.pose10106 == 0u)
                        {
                            keepable = false;
                            break;
                        }
                        const std::vector<float> &pv = x.posed ? *x.posed : x.mesh->pos;
                        const std::vector<float> &nv = x.posed ? (x.posedNrm ? *x.posedNrm : x.mesh->nrm) : x.mesh->nrm;
                        keys10106.push_back(static_cast<uint64_t>(reinterpret_cast<uintptr_t>(x.mesh)));
                        keys10106.push_back(static_cast<uint64_t>(reinterpret_cast<uintptr_t>(pv.data())));
                        keys10106.push_back(static_cast<uint64_t>(reinterpret_cast<uintptr_t>(nv.data())));
                        keys10106.push_back(x.pose10106);
                        keys10106.push_back(static_cast<uint64_t>(pv.size()) | (static_cast<uint64_t>(x.mesh->uv.size()) << 32));
                        keys10106.push_back(static_cast<uint64_t>(nv.size()) | (static_cast<uint64_t>(x.mesh->rgba.size()) << 32));
                        if (k10114) // port 10114: what the corners hold, not only where they are (changed in place: kept stale)
                        {
                            keys10106.push_back(hash10114(pv.data(), pv.size() * sizeof(float)));
                            keys10106.push_back(hash10114(x.mesh->uv.data(), x.mesh->uv.size() * sizeof(float)) ^
                                                (hash10114(x.mesh->rgba.data(), x.mesh->rgba.size() * sizeof(x.mesh->rgba[0])) * 0x9E3779B97F4A7C15ull));
                        }
                        if (x.hasWorld && !worlds8150) // (a matrix baked into the corners)
                        {
                            const Matrix &w = x.world;
                            const float rows[12] = {w.right.x, w.right.y, w.right.z, w.up.x, w.up.y, w.up.z,
                                                    w.at.x, w.at.y, w.at.z, w.pos.x, w.pos.y, w.pos.z};
                            uint64_t q[6];
                            std::memcpy(q, rows, sizeof q);
                            keys10106.insert(keys10106.end(), q, q + 6);
                        }
                        else
                            keys10106.push_back(0u);
                    }
                    if (keepable)
                        keep10106 = ps2xJoinKeep10106Check(slot10106, keys10106.data(), keys10106.size(), &token10106) != 0;
                    else
                        ps2xJoinKeep10106Forget(slot10106);
                    ps2xJoinKeep10106Log(static_cast<long long>(nowMs6000()));
                }
                const Ps2xLibrwPreviewMesh &first = *s.mesh;
                mm.texture = first.texture;
                mm.dualTexture = first.dualTexture;
                mm.dualSrc = first.dualSrc;
                mm.dualDst = first.dualDst;
                mm.addrU = first.addrU;
                mm.addrV = first.addrV;
                mm.filter = first.filter;
                mm.prelit = first.prelit;
                mm.lit = first.lit;
                mm.alphaIsEnvMask = first.alphaIsEnvMask;
                mm.seeThrough = first.seeThrough;
                mm.matIndex = first.matIndex;
                mm.matColor = first.matColor;
                mm.liveColor = first.liveColor;
                if (!keep10106) // (port 10106: kept: its corners stay as made)
                {
                    mm.pos.clear();
                    mm.nrm.clear();
                    mm.uv.clear();
                    mm.rgba.clear();
                    mp.clear();
                    mn.clear();
                }
                size_t at10106 = 0; // (port 10106: this member's first corner, the same as mp.size() / 3 when made)
                for (size_t k = si8138; k < end; ++k)
                {
                    const SeeThrough &x = see[k];
                    if (arr8147 || vals8149) // port 8147: this member's corners start here, with its layers (8149: and values)
                        for (int pass = 0; pass < 2; ++pass)
                        {
                            const int layer = arr8147 ? lays8147[k - si8138].layer[pass] : 0;
                            if (layer < 0)
                                continue;
                            runs8147[pass].runs.emplace_back(static_cast<int>(at10106), layer);
                            if (vals8149)
                            {
                                runs8147[pass].vals.push_back(val8149(x, pass));
                                if (worlds8150 && x.hasWorld) // port 8150: its matrix's rows (as u_world would hold it)
                                {
                                    const Matrix &w = x.world;
                                    const float rows[12] = {w.right.x, w.up.x, w.at.x, w.pos.x, w.right.y, w.up.y, w.at.y, w.pos.y,
                                                            w.right.z, w.up.z, w.at.z, w.pos.z};
                                    std::memcpy(runs8147[pass].vals.back().w8150, rows, sizeof rows);
                                }
                            }
                        }
                    const std::vector<float> &pv = x.posed ? *x.posed : x.mesh->pos;
                    const std::vector<float> &nv = x.posed ? (x.posedNrm ? *x.posedNrm : x.mesh->nrm) : x.mesh->nrm;
                    const size_t n = pv.size() / 3u;
                    at10106 += n;
                    if (keep10106) // (port 10106)
                        continue;
                    for (size_t v = 0; v < n; ++v)
                    {
                        const float px = pv[v * 3], py = pv[v * 3 + 1], pz = pv[v * 3 + 2];
                        const float nx = nv[v * 3], ny = nv[v * 3 + 1], nz = nv[v * 3 + 2];
                        if (x.hasWorld && !worlds8150) // (port 8150: kept in its own space, its matrix per run)
                        {
                            const Matrix &w = x.world;
                            mp.push_back(w.right.x * px + w.up.x * py + w.at.x * pz + w.pos.x);
                            mp.push_back(w.right.y * px + w.up.y * py + w.at.y * pz + w.pos.y);
                            mp.push_back(w.right.z * px + w.up.z * py + w.at.z * pz + w.pos.z);
                            mn.push_back(w.right.x * nx + w.up.x * ny + w.at.x * nz);
                            mn.push_back(w.right.y * nx + w.up.y * ny + w.at.y * nz);
                            mn.push_back(w.right.z * nx + w.up.z * ny + w.at.z * nz);
                        }
                        else
                        {
                            mp.insert(mp.end(), {px, py, pz});
                            mn.insert(mn.end(), {nx, ny, nz});
                        }
                    }
                    mm.uv.insert(mm.uv.end(), x.mesh->uv.begin(), x.mesh->uv.end());
                    mm.rgba.insert(mm.rgba.end(), x.mesh->rgba.begin(), x.mesh->rgba.end());
                }
                s.mesh = &mm;
                s.posed = &mp;
                s.posedNrm = &mn;
                s.hasWorld = false;
                if (arr8147 || vals8149)
                {
                    for (int pass = 0; pass < 2; ++pass)
                    {
                        runs8147[pass].mesh = &mm;
                        runs8147[pass].worlds8150 = worlds8150;
                        runs8147[pass].tex = arr8147 && first8147.arr[pass] ? first8147.arr[pass]->tex : 0u;
                        if (runs8147[pass].runs.size() != end - si8138)
                            runs8147[pass] = Runs8147{}; // (pass 1: drawn only if every member has one; see below)
                    }
                    if (arr8147)
                    {
                        ++s_batches8147;
                        s_into8147 += end - si8138;
                    }
                    if (vals8149)
                    {
                        ++s_batches8149;
                        s_into8149 += end - si8138;
                    }
                    if (worlds8150)
                    {
                        ++s_batches8150;
                        s_into8150 += end - si8138;
                    }
                }
                ++s_batches8138;
                s_into8138 += end - si8138;
                stats.seeThrough += static_cast<int>(end - si8138 - 1u);
                si8138 = end - 1u;
            }
            if (k8138)
            {
                const int64_t now8138 = nowMs6000();
                if (s_at8138 == 0)
                    s_at8138 = now8138;
                else if (now8138 - s_at8138 >= 30000)
                {
                    std::fprintf(stderr, "[librw draw] port 8138: last 30 s: %llu see-through draws made from %llu meshes\n",
                                 static_cast<unsigned long long>(s_batches8138), static_cast<unsigned long long>(s_into8138));
                    if (k8147)
                        std::fprintf(stderr, "[librw draw] port 8147: last 30 s: %llu of them with fire textures in one array, from %llu meshes (%llu layer copies)\n",
                                     static_cast<unsigned long long>(s_batches8147), static_cast<unsigned long long>(s_into8147),
                                     static_cast<unsigned long long>(g_copies8147));
                    if (k8149)
                        std::fprintf(stderr, "[librw draw] port 8149: last 30 s: %llu of them with each mesh's own moving UVs / fade colour, from %llu meshes\n",
                                     static_cast<unsigned long long>(s_batches8149), static_cast<unsigned long long>(s_into8149));
                    if (k8150)
                        std::fprintf(stderr, "[librw draw] port 8150: last 30 s: %llu of them with each mesh's own matrix, from %llu meshes\n",
                                     static_cast<unsigned long long>(s_batches8150), static_cast<unsigned long long>(s_into8150));
                    s_batches8150 = s_into8150 = 0u;
                    s_batches8149 = s_into8149 = 0u;
                    s_batches8147 = s_into8147 = g_copies8147 = 0u;
                    s_at8138 = now8138;
                    s_batches8138 = s_into8138 = 0u;
                }
            }
            if (on10102) // port 10102: this draw's joining done; its draws from here
            {
                const int64_t n10102 = ns8155();
                ps2xAlpha10102Time(kAlpha10102Join, n10102 - j10102);
                drawFrom10102 = n10102;
                const size_t members10102 = si8138 + 1u - first10102;
                ps2xAlpha10102Count(kAlpha10102Draws, 1u);
                ps2xAlpha10102Count(kAlpha10102Joined, static_cast<uint32_t>(members10102 - 1u));
                if (members10102 > 1u && s.posed)
                    ps2xAlpha10102Count(kAlpha10102Verts, static_cast<uint32_t>(s.posed->size() / 3u));
                if (why10102 >= 0)
                    ps2xAlpha10102Count(why10102, 1u);
                else if (!tried10102)
                    ps2xAlpha10102Count(kAlpha10102Alone, 1u);
            }
            SetRenderState(CULLMODE, s.cull);
            if (s.depthOnly) // port 4408: its depth, no colour (the game's first pass of a fade)
            {
                Raster *r = scene.textures ? rasterForMesh9601(*s.mesh, 0, stats.textures) : nullptr; // (port 9601)
                DrawParams d = s.d;
                d.seeThrough = 0; // (cut where its texture is clear, as the GS's alpha test keeps those out of the depth)
                GLboolean mask[4] = {GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE};
                glGetBooleanv(GL_COLOR_WRITEMASK, mask);
                glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);
                SetRenderState(ZWRITEENABLE, 1);
                setAlphaRef(1.0f / 8.0f);
                g_slow11015.depthNow = true; // (port 11015)
                drawList(*s.mesh, s.posed, s.hasWorld ? &s.world : nullptr, s.matColour, r, false, stats, useLit ? &d : nullptr, s.posedNrm);
                g_slow11015.depthNow = false;
                SetRenderState(ZWRITEENABLE, 0);
                setAlphaRef(1.0f / 255.0f);
                glColorMask(mask[0], mask[1], mask[2], mask[3]);
                stats.seeThrough++;
                continue;
            }
            // the preview's: its texture, then a MatFX dual pass's over it with that material's blend (lit only), each
            // with the game's moving UVs
            for (int pass = 0; pass < (useLit ? 2 : 1); ++pass)
            {
                const std::string &tex = pass == 0 ? s.mesh->texture : s.mesh->dualTexture;
                if (pass == 1 && (tex.empty() || s.noDual))
                    break;
                DrawParams d = s.d;
                const int set = s.uvm ? static_cast<int>(s.uvm[0]) : 0;
                if ((set & (pass == 0 ? 1 : 2)) != 0)
                {
                    const float *x = s.uvm + 1 + pass * 6;
                    d.uvOn = 1;
                    std::memcpy(d.uvU, x, sizeof d.uvU);
                    std::memcpy(d.uvV, x + 3, sizeof d.uvV);
                }
                int bs = pass == 0 ? BLENDSRCALPHA : rwBlend(s.mesh->dualSrc, BLENDSRCALPHA);
                int bd = pass == 0 ? BLENDINVSRCALPHA : rwBlend(s.mesh->dualDst, BLENDINVSRCALPHA);
                int be = GL_FUNC_ADD;
                if (pass == 0 && s.gsAlpha != 0x44u && !gsBlendRw(s.gsAlpha, s.gsFix, bs, bd, be)) // (port 2108: 0205's)
                {
                    bs = BLENDSRCALPHA;
                    bd = BLENDINVSRCALPHA;
                    be = GL_FUNC_ADD;
                }
                gl3::ps2xBlend = {be, be, -1, -1};
                SetRenderState(SRCBLEND, bs);
                SetRenderState(DESTBLEND, bd);
                Raster *r = scene.textures ? rasterFor(tex, false, stats.textures) : nullptr;
                g_runs8147 = runs8147[pass]; // port 8147: (empty unless this joined draw reads the array)
                const uint64_t pose10106 = g_pose8110;
                if (token10106 != 0u) // port 10106: kept / made under this number: 6009's buffer without a sum when unchanged
                    g_pose8110 = token10106;
                drawList(*s.mesh, s.posed, s.hasWorld ? &s.world : nullptr, s.matColour, r, true, stats, useLit ? &d : nullptr,
                         s.posedNrm);
                g_pose8110 = pose10106;
                g_runs8147 = Runs8147{};
            }
            stats.seeThrough++;
        }
        if (drawFrom10102 != 0) // port 10102: the last entry's draws
            ps2xAlpha10102Time(kAlpha10102Draw, ns8155() - drawFrom10102);
        gl3::ps2xBlend = {GL_FUNC_ADD, GL_FUNC_ADD, -1, -1};
        SetRenderState(SRCBLEND, BLENDSRCALPHA);
        SetRenderState(DESTBLEND, BLENDINVSRCALPHA);
        SetRenderState(ZWRITEENABLE, 1);
        SetRenderState(VERTEXALPHA, 0);
    }

    if (on10102) // port 10102: one alpha-pass call done
        ps2xAlpha10102Done(ns8155());
    if (errChecks < 3)
    {
        ++errChecks;
        const GLenum e = glGetError();
        std::fprintf(stderr, "[librw draw] frame %d: %s (OpenGL error 0x%X)\n", errChecks, e == GL_NO_ERROR ? "no OpenGL errors" : "an OpenGL error",
                     static_cast<unsigned>(e));
    }
    g_serial = ps2xLibrwPreviewSerial();
    gl3::im3dOverrideShader = nullptr;
    if (lit)
        g_cur->fullCopy = true; // (port 2104: the per-mesh values here aren't the preview's)
    gl3::ps2xForgetGlState(); // (sets librw's defaults; raylib's state goes back over them)
    host.restore();

    stats.ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
    g_sum.meshes += stats.meshes;
    g_sum.triangles += stats.triangles;
    g_sum.ms += stats.ms;
    if (scene.seePart4419 != 2) // port 4419: (one frame, drawn in two parts)
        ++g_frames;
    if (const int freed = trim5603(); freed > 0) // port 5603
        std::fprintf(stderr, "[librw draw] port 5603: %d textures not drawn for a while taken off the GPU (60 s; 5 s at a loading screen, 5613)\n", freed);
    const int64_t now = std::chrono::duration_cast<std::chrono::seconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
    if (now - g_lastLog >= 5)
    {
        g_lastLog = now;
        std::fprintf(stderr, "[librw draw] librw drew the levels and models%s: per frame %d meshes, %d triangles, %.2f ms (CPU), %zu textures\n",
                     stats.lit ? " (lit: the game's lights, torch, fog)" : " (unlit)", g_frames ? g_sum.meshes / g_frames : 0,
                     g_frames ? g_sum.triangles / g_frames : 0, g_frames ? g_sum.ms / g_frames : 0.0, g_rasters.size());
        char pal[200];
        ps2xPal5600Report(pal, sizeof pal);
        std::fprintf(stderr, "[librw draw] port 5600: %s\n", pal);
        if (on9601() && g_fast9601 + g_slow9601 > 0u) // port 9601
        {
            std::fprintf(stderr, "[librw draw] port 9601: last 5 s, %llu textures found by handle, %llu by name\n",
                         static_cast<unsigned long long>(g_fast9601), static_cast<unsigned long long>(g_slow9601));
            g_fast9601 = g_slow9601 = 0u;
        }
        static int s_ram5605 = 0;
        char ram[768] = {}; // port 5605: the bridge's RAM by kind (counted every 5 s for port 5900's counter, logged every 30 s)
        ps2xLibrwRamReport5605(ram, sizeof ram);
        if (ram[0] && s_ram5605++ % 6 == 0)
            std::fprintf(stderr, "[librw draw] port 5605 RAM: %s\n", ram);
        g_sum = Ps2xLibrwDrawStats{};
        g_frames = 0;
    }
    return true;
}

// ---- port 2104: the preview's other draws, one at a time
void ps2xLibrwHostUniform(unsigned program, int loc, const void *value, int type, int count)
{
    if (g_progs.empty() || loc < 0 || !value || count <= 0)
        return;
    auto p = g_progs.find(program);
    if (p == g_progs.end() || !p->second.shader)
        return;
    LitShader &L = p->second;
    auto m = L.hostToMine.find(loc);
    if (m == L.hostToMine.end())
        return;
    static const int kBytes[8] = {4, 8, 12, 16, 4, 8, 12, 16};
    const int each = type == 100 ? 64 : (type >= 0 && type < 8 ? kBytes[type] : 0);
    if (!each)
        return; // (samplers: ours are fixed)
    LitShader::Slot &s = L.slots[loc];
    s.mine = m->second;
    s.type = type;
    s.count = count;
    s.data.assign(static_cast<const uint8_t *>(value), static_cast<const uint8_t *>(value) + static_cast<size_t>(each) * count);
    s.dirty = true;
    // port 8157: the same value for its early twin (8151's program), which the light picture's draws may use
    if (auto q = g_progs8151.find(program); q != g_progs8151.end() && q->second.shader)
    {
        auto m2 = q->second.hostToMine.find(loc);
        if (m2 != q->second.hostToMine.end())
        {
            LitShader::Slot &s2 = q->second.slots[loc];
            s2 = s;
            s2.mine = m2->second;
        }
    }
}

namespace
{
// port 2106: a x b, both column by column (OpenGL's order)
void mat4Mul(const float *a, const float *b, float *out)
{
    for (int c = 0; c < 4; ++c)
        for (int r = 0; r < 4; ++r)
        {
            float v = 0.0f;
            for (int k = 0; k < 4; ++k)
                v += a[k * 4 + r] * b[c * 4 + k];
            out[c * 4 + r] = v;
        }
}

// port 8157 (12-12: "when the flashlight shines through the mirror there is a big framedrop"; his timed runs
// in room 205 and its Otherworld twin: the GPU took 0.4-0.7 ms more a frame with the torch on the mirror, the CPU and
// the levels' and models' own draws the same): the light picture (0216, the dark copy lit by the torch, drawn here
// through the preview's draws) has the program's cut-out test in it, so the GPU shades every one of its pixels in full
// -- torch, shadow lookups -- before testing depth; with the torch into the mirror its beam covers the mirrored room
// behind the walls too. A light picture draw with no cut (uLightPicCut below 0: the shader's only way to throw a
// pixel away there) is drawn with 8151's twin built with the depth test first: the same pixels kept, the same
// colours, hidden ones never shaded. Only when that twin is already built (8152 builds it at boot): nothing is built
// during play. OpenGL only (as 8151). "[librw draw] port 8157:" every 30 s. PS2X_8157_OFF=1: as before
uint64_t g_early8157 = 0, g_all8157 = 0, g_cut8157 = 0, g_none8157 = 0;
int64_t g_at8157 = 0;
bool on8157()
{
    static const bool on = []
    {
        // port 8159 (12-12: "each time the light hits the mirror the screen goes black" on 8157's build): 8157
        // OFF by default; PS2X_8157_ON=1 turns it on (tests only)
        // port 8162 (12-12: the black screen found, see sync8162): 8157 ON by default again; PS2X_8162_OFF=1: as 8159
        static const bool off8162 = [] { const char *e = std::getenv("PS2X_8162_OFF"); return e && e[0] && e[0] != '0'; }();
        const char *on8159 = std::getenv("PS2X_8157_ON");
        // port 8163 (12-12 on 8162: mirror still black, and the torch blinks in every room): 8157 OFF by default
        // again; PS2X_8157_ON=1 turns it on (with 8162's value copy unless PS2X_8162_OFF=1), tests only
        const bool want = on8159 && on8159[0] == '1';
        const char *e = std::getenv("PS2X_8157_OFF");
        const bool off = !want || (e && e[0] && e[0] != '0');
        const bool v = !off && on8151();
        std::fprintf(stderr, "[librw draw] port 8157: the light picture shaded after the depth test %s\n",
                     v ? (off8162 ? "(on: PS2X_8157_ON=1)" : "(on: PS2X_8157_ON=1, with 8162)") : !want ? "(off by default, ports 8159 / 8163: PS2X_8157_ON=1 for tests)" : off ? "(off: PS2X_8157_OFF=1)" : "(off: 8151 is off)");
        return v;
    }();
    return on;
}
LitShader *lightPicEarly8157(const Ps2xLibrwHostDraw &d, LitShader *L)
{
    if (!L || !L->shader || d.flat || d.vertexShader || d.tex0Gl || !on8157() || test8148())
        return nullptr;
    struct Locs
    {
        GLint pic = -2, cut = -1;
    };
    static std::unordered_map<GLuint, Locs> locs;
    Locs &lc = locs[static_cast<GLuint>(d.program)];
    if (lc.pic == -2)
    {
        lc.pic = glGetUniformLocation(static_cast<GLuint>(d.program), "uLightPic");
        lc.cut = glGetUniformLocation(static_cast<GLuint>(d.program), "uLightPicCut");
    }
    if (lc.pic < 0)
        return nullptr;
    GLint pic = 0;
    glGetUniformiv(static_cast<GLuint>(d.program), lc.pic, &pic);
    if (pic != 1)
        return nullptr;
    ++g_all8157;
    const int64_t now = nowMs6000();
    if (g_at8157 == 0)
        g_at8157 = now;
    else if (now - g_at8157 >= 30000)
    {
        std::fprintf(stderr, "[librw draw] port 8157: last 30 s: %llu of %llu light picture draws shaded after the depth test (%llu with a cut, %llu with no early program built)\n",
                     static_cast<unsigned long long>(g_early8157), static_cast<unsigned long long>(g_all8157),
                     static_cast<unsigned long long>(g_cut8157), static_cast<unsigned long long>(g_none8157));
        g_early8157 = g_all8157 = g_cut8157 = g_none8157 = 0u;
        g_at8157 = now;
    }
    GLfloat cut = -1.0f;
    if (lc.cut >= 0)
        glGetUniformfv(static_cast<GLuint>(d.program), lc.cut, &cut);
    if (cut >= 0.0f)
    {
        ++g_cut8157;
        return nullptr;
    }
    auto it = g_progs8151.find(static_cast<GLuint>(d.program));
    if (it == g_progs8151.end() || !it->second.shader || &it->second == L)
    {
        ++g_none8157;
        return nullptr;
    }
    g_syncedScene8151 = ~0ull; // (8151's own draws take the scene's values again at their next use)
    ++g_early8157;
    static const bool off8162 = [] { const char *e = std::getenv("PS2X_8162_OFF"); return e && e[0] && e[0] != '0'; }();
    if (!off8162) // port 8162: the values the light picture would have had with the preview's own program
    {
        if (g_scene8162) // (the scene drew with the twin since: every preview value again)
        {
            it->second.fullCopy = true;
            g_scene8162 = false;
        }
        sync8162(*L, it->second, static_cast<GLuint>(d.program));
    }
    return &it->second;
}

// raylib's state, as librw's render states; false = librw has no such state (that draw stays raylib's)
bool glBlendToRw(GLint f, int &rw)
{
    switch (f)
    {
    case GL_ZERO: rw = BLENDZERO; return true;
    case GL_ONE: rw = BLENDONE; return true;
    case GL_SRC_COLOR: rw = BLENDSRCCOLOR; return true;
    case GL_ONE_MINUS_SRC_COLOR: rw = BLENDINVSRCCOLOR; return true;
    case GL_SRC_ALPHA: rw = BLENDSRCALPHA; return true;
    case GL_ONE_MINUS_SRC_ALPHA: rw = BLENDINVSRCALPHA; return true;
    case GL_DST_ALPHA: rw = BLENDDESTALPHA; return true;
    case GL_ONE_MINUS_DST_ALPHA: rw = BLENDINVDESTALPHA; return true;
    case GL_DST_COLOR: rw = BLENDDESTCOLOR; return true;
    case GL_ONE_MINUS_DST_COLOR: rw = BLENDINVDESTCOLOR; return true;
    case GL_SRC_ALPHA_SATURATE: rw = BLENDSRCALPHASAT; return true;
    default: return false;
    }
}

// port 6001: F9'S CHECKS OF THE TORCH PASSES ONLY WHEN SAVED. Every one of librw's torch-map, light-picture, effect and
// screen-pass draws (~80 a frame) asked OpenGL for values only F9's librw.txt shows: the light picture's torch uniforms
// (2128: ~15 glGetUniformLocation / glGetUniform a draw), what was bound on texture units 1-3 before binding them again
// (2126: glGetIntegerv each), and texture2's sampler unit. Each such question makes the driver finish the work queued
// before it (with NVIDIA's threaded driver: a wait for its thread). Now asked only on frames that are saved (an F9
// capture, its librw picture, an F11 burst frame), so the F9 / F11 lines still have them; the drawing is the same (the
// units are bound again as before). PS2X_6001_OFF=1: asked on every draw, as before.
bool g_diag6001 = true; // (until the first frame says otherwise)

struct RwFromGl
{
    bool blend = false, ztest = false, zwrite = false;
    int src = BLENDSRCALPHA, dst = BLENDINVSRCALPHA, cull = CULLNONE;
    gl3::Ps2xBlend ext = {GL_FUNC_ADD, GL_FUNC_ADD, -1, -1}; // (port 2105)
    GlRead6003 gl; // (port 6003: the state as read, for HostGlState too)
    bool read()
    {
        if (!off6003())
            gl.read();
        blend = gl.have ? gl.blend : glIsEnabled(GL_BLEND);
        if (blend)
        {
            GLint s = gl.srcRgb, d = gl.dstRgb, sa = gl.srcA, da = gl.dstA, e = gl.eqRgb, ea = gl.eqA;
            if (!gl.have)
            {
                glGetIntegerv(GL_BLEND_SRC_RGB, &s);
                glGetIntegerv(GL_BLEND_DST_RGB, &d);
                glGetIntegerv(GL_BLEND_SRC_ALPHA, &sa);
                glGetIntegerv(GL_BLEND_DST_ALPHA, &da);
                glGetIntegerv(GL_BLEND_EQUATION_RGB, &e);
                glGetIntegerv(GL_BLEND_EQUATION_ALPHA, &ea);
            }
            // port 2105: any equation, the alpha's own factors (the GS's subtracts, the 2D keeping the frame's alpha)
            auto eqOk = [](GLint q) { return q == GL_FUNC_ADD || q == GL_FUNC_SUBTRACT || q == GL_FUNC_REVERSE_SUBTRACT || q == GL_MIN || q == GL_MAX; };
            int rwA = 0;
            if (!eqOk(e) || !eqOk(ea) || !glBlendToRw(s, src) || !glBlendToRw(d, dst) || !glBlendToRw(sa, rwA) || !glBlendToRw(da, rwA))
                return false;
            ext = {e, ea, (s != sa || d != da) ? sa : -1, (s != sa || d != da) ? da : -1};
        }
        ztest = gl.have ? gl.depthTest : glIsEnabled(GL_DEPTH_TEST);
        GLboolean mask = gl.have ? gl.depthMask : GL_TRUE;
        if (!gl.have)
            glGetBooleanv(GL_DEPTH_WRITEMASK, &mask);
        zwrite = ztest && mask; // (no depth test in OpenGL: nothing written either)
        if (ztest)
        {
            GLint f = gl.have ? gl.depthFunc : 0;
            if (!gl.have)
                glGetIntegerv(GL_DEPTH_FUNC, &f);
            if (f != GL_LEQUAL)
                return false;
        }
        if (gl.have ? gl.cull : glIsEnabled(GL_CULL_FACE))
        {
            GLint face = gl.have ? gl.cullMode : 0, front = gl.have ? gl.frontFace : 0;
            if (!gl.have)
            {
                glGetIntegerv(GL_CULL_FACE_MODE, &face);
                glGetIntegerv(GL_FRONT_FACE, &front);
            }
            if (front != GL_CCW || face == GL_FRONT_AND_BACK)
                return false;
            cull = face == GL_FRONT ? CULLFRONT : CULLBACK;
        }
        return true;
    }
};

int64_t g_hostLastLog = 0;
// port 2126: texture1-3 found on their units right before a host draw: checks, wrong, the last wrong (was / wanted)
unsigned g_unitChecks[3] = {}, g_unitWrong[3] = {}, g_unitWrongWas[3] = {}, g_unitWrongWant[3] = {};
int g_unitSampler2 = -1;
// port 2128: the torch's values our program held at the last light picture draw (F9's light_picture_uniforms_librw)
std::string g_lpSnap = "none";
void lightPicSnap(GLuint p)
{
    char b[1024];
    int n = 0;
    auto vec = [&](const char *name, int k)
    {
        float f[16] = {};
        const GLint l = glGetUniformLocation(p, name);
        if (l >= 0)
            glGetUniformfv(p, l, f);
        n += std::snprintf(b + n, sizeof b - static_cast<size_t>(n), "%s%s=", n ? " " : "", name);
        if (l < 0)
        {
            n += std::snprintf(b + n, sizeof b - static_cast<size_t>(n), "inactive");
            return;
        }
        for (int i = 0; i < k && n < static_cast<int>(sizeof b) - 16; ++i)
            n += std::snprintf(b + n, sizeof b - static_cast<size_t>(n), "%s%.4f", i == 0 ? "" : (k == 16 && i % 4 == 0 ? "|" : ","), f[i]);
    };
    auto one = [&](const char *name)
    {
        GLint v = -999;
        const GLint l = glGetUniformLocation(p, name);
        if (l >= 0)
            glGetUniformiv(p, l, &v);
        n += std::snprintf(b + n, sizeof b - static_cast<size_t>(n), " %s=%d", name, l < 0 ? -999 : v);
    };
    vec("uTorchPos", 3);
    vec("uTorchDir", 3);
    vec("uTorchProj", 2);
    vec("uShadowOrigin", 3);
    vec("uShadowDir", 3);
    vec("uShadowRange", 1);
    vec("uShadowVP", 16);
    one("uShadowOn");
    one("uShadowPs2");
    one("uShadowLevelSteps");
    one("uShadowLevelOffsetOld"); // (port 2131)
    one("uShadowLevelMapBilinear"); // (port 2132)
    vec("uShadowGrid", 1); // (port 2133)
    vec("uShadowDistScale", 1); // (port 2135)
    one("uTorchMode");
    one("uTorch2On");
    one("uLightPicPart");
    one("texture2");
    g_lpSnap = b;
}
int g_hostDraws = 0, g_hostRaylib = 0, g_hostTris = 0;
double g_hostMs = 0.0;
} // namespace

void ps2xLibrwHostName8167(const char *name) // port 8167: names the next host draw for 8137's GPU times
{
    g_name8167 = name ? name : "";
}

bool ps2xLibrwHostDrawMesh(const Ps2xLibrwHostDraw &d)
{
    if (!ps2xLibrwDrawOn() || d.count < 3 || !d.pos || !d.uv || !d.rgba)
        return false;
    const Draw8153 draw8153; // port 8153
    Time8155 time8155(2); // port 8155 (log only)
    const auto t0 = std::chrono::steady_clock::now();
    int64_t at8156 = time8155.kind >= 0 ? ns8155() : 0; // port 8156 (log only)
    auto part8156 = [&](int k)
    {
        if (!at8156)
            return;
        const int64_t now = ns8155();
        g_partNs8156[k] += static_cast<uint64_t>(now - at8156);
        at8156 = now;
    };
    RwFromGl st;
    LitShader *L = st.read() && (!d.vertexShader || d.tex0Gl) ? progReady(d.program, d.fragmentShader, d.flat, d.vertexShader) : nullptr;
    if (!L)
    {
        ++g_hostRaylib;
        ++g_count8156[7]; // (port 8156)
        return false;
    }
    if (LitShader *E8157 = lightPicEarly8157(d, L)) // port 8157: the light picture's draw with the depth test first
        L = E8157;
    part8156(0);
    HostGlState host;
    host.save(&st.gl); // (port 6003: the blend / depth / cull state RwFromGl just read)
    static GLuint vao = 0;
    if (!vao)
        glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);
    gl3::ps2xForgetGlState();
    gl3::setProjectionMatrix(const_cast<float *>(d.proj));
    gl3::setViewMatrix(const_cast<float *>(d.view));
    Matrix world{};
    world.right = V3d{d.world[0], d.world[1], d.world[2]};
    world.up = V3d{d.world[4], d.world[5], d.world[6]};
    world.at = V3d{d.world[8], d.world[9], d.world[10]};
    world.pos = V3d{d.world[12], d.world[13], d.world[14]};
    world.flags = 0;
    SetRenderState(FOGENABLE, 0);
    SetRenderState(TEXTUREFILTER, Texture::LINEAR);
    SetRenderState(TEXTUREADDRESSU, Texture::WRAP);
    SetRenderState(TEXTUREADDRESSV, Texture::WRAP);
    SetRenderState(ZTESTENABLE, st.ztest ? 1 : 0);
    SetRenderState(ZWRITEENABLE, st.zwrite ? 1 : 0);
    SetRenderState(CULLMODE, st.cull);
    SetRenderState(VERTEXALPHA, st.blend ? 1 : 0);
    SetRenderState(SRCBLEND, st.src);
    SetRenderState(DESTBLEND, st.dst);
    SetRenderState(ALPHATESTFUNC, ALPHAALWAYS); // (the preview's shaders cut themselves)
    int made = 0;
    Raster *raster = !d.tex0Gl && d.texture && *d.texture ? rasterFor(d.texture, false, made) : nullptr;
    raster = drawable5600(raster, progHasPal5600(static_cast<GLuint>(L->shader->program))); // port 5600
    bind5601(raster);
    SetRenderStatePtr(TEXTURERASTER, raster);
    gl3::setAlphaBlend(st.blend);
    gl3::ps2xBlend = st.ext;
    for (int i = 0; i < 3; ++i)
    {
        glActiveTexture(GL_TEXTURE1 + i);
        glBindTexture(GL_TEXTURE_2D, d.tex[i]);
    }
    glActiveTexture(GL_TEXTURE0);
    gl3::im3dOverrideShader = L->shader;
    if (L->fullCopy)
    {
        copyAll(*L, d.program);
        ++g_count8156[0]; // (port 8156)
    }
    ++g_count8156[d.tex0Gl ? 1 : raster ? 2 : 3]; // (port 8156)
    g_count8156[6] += static_cast<uint64_t>(d.count);
    part8156(1);
    const uint32 flags = im3d::VERTEXXYZ | im3d::VERTEXRGBA | (raster || d.tex0Gl ? im3d::VERTEXUV : 0u);
    const size_t n = static_cast<size_t>(d.count) / 3u * 3u;
    // port 8113: a skinned character's piece posed by the program from its bind pose (kept like a still mesh's)
    const bool gpu8113 = d.bindPos8113 && d.bindNrm8113 && d.skin8113 && d.bones8113 && on8111Draw() && on8113Draw() &&
                         L->uSkin8111 >= 0 && L->uBones8111 >= 0 && !d.bones8113->empty() && d.bones8113->size() <= 65u * 12u &&
                         d.skin8113->size() >= n * 8u;
    const float *const pos = gpu8113 ? d.bindPos8113 : d.pos;
    const float *const nrmIn = gpu8113 ? d.bindNrm8113 : d.nrm;
    if (d.bindPos8113)
    {
        ++(gpu8113 ? g_hostSkin8113 : g_hostCpu8113);
        const int64_t nowLog = nowMs8111();
        if (g_hostLog8113 == 0)
            g_hostLog8113 = nowLog;
        else if (nowLog - g_hostLog8113 >= 30000)
        {
            g_hostLog8113 = nowLog;
            std::fprintf(stderr, "[librw draw] port 8113: last 30 s: %llu torch map / item viewer character pieces posed on the GPU, %llu on the CPU\n",
                         static_cast<unsigned long long>(g_hostSkin8113), static_cast<unsigned long long>(g_hostCpu8113));
            g_hostSkin8113 = g_hostCpu8113 = 0;
        }
    }
    if (gpu8113)
        tidy8111();
    Time8167 time8167(n / 3u); // port 8167 (log only)
    for (size_t start = 0; start < n; start += kChunk)
    {
        const size_t count = std::min(kChunk, n - start);
        // port 6000: the torch map's and the light picture's meshes from their kept GPU copies (checked each frame)
        const Use6000 kept = use6000(d.still6000 || gpu8113 ? pos : nullptr, start, count, 0xFFFFFFFFu, [&](Sum6000 &s)
                                     {
                                         s.add(pos + start * 3u, count * 3u * sizeof(float));
                                         s.add(nrmIn ? nrmIn + start * 3u : nullptr, nrmIn ? count * 3u * sizeof(float) : 0u);
                                         s.add(d.rgba + start * 4u, count * 4u);
                                         s.add(d.uv + start * 2u, count * 2u * sizeof(float));
                                     });
        const size_t fill = kept.ready ? 0u : count;
        ++g_count8156[kept.ready ? 4 : 5]; // (port 8156)
        g_verts.resize(fill);
        for (size_t i = 0; i < fill; ++i)
        {
            const size_t v = start + i;
            gl3::Im3DVertex &o = g_verts[i];
            o.setX(pos[v * 3]); // (port 8113: pos / nrmIn = d.pos / d.nrm, or the bind pose)
            o.setY(pos[v * 3 + 1]);
            o.setZ(pos[v * 3 + 2]);
            o.setNormalX(nrmIn ? nrmIn[v * 3] : 0.0f);
            o.setNormalY(nrmIn ? nrmIn[v * 3 + 1] : 0.0f);
            o.setNormalZ(nrmIn ? nrmIn[v * 3 + 2] : 1.0f);
            o.setColor(d.rgba[v * 4], d.rgba[v * 4 + 1], d.rgba[v * 4 + 2], d.rgba[v * 4 + 3]);
            o.setU(d.uv[v * 2]);
            o.setV(d.uv[v * 2 + 1]);
        }
        if (kept.kept) // port 6000
            draw6000(kept, count, &world, flags);
        else
            stream10105(count, &world, flags); // port 10105 (was im3d::Transform)
        applySlots(*L); // (ours is current now)
        if (start == 0 && g_diag6001) // port 2128: the light picture's torch values as our program holds them now (6001: F9 / F11 only)
        {
            GLint lp = 0;
            const GLint l = glGetUniformLocation(L->shader->program, "uLightPic");
            if (l >= 0)
                glGetUniformiv(L->shader->program, l, &lp);
            if (lp == 1)
                lightPicSnap(L->shader->program);
        }
        glUniform1i(L->uRawTex, d.tex0Gl ? 1 : 0);
        if (L->uMvp >= 0) // (port 2106: raylib's mvp, projection x modelview x transform)
        {
            float vw[16], mvp[16];
            mat4Mul(d.view, d.world, vw);
            mat4Mul(d.proj, vw, mvp);
            glUniformMatrix4fv(L->uMvp, 1, GL_FALSE, mvp);
        }
        for (int i = 0; i < d.samplers && i < 4; ++i) // (port 2106: raylib's extra textures, on the units raylib gave them)
        {
            auto it = L->samplerHostToMine.find(d.samplerLoc[i]);
            if (it == L->samplerHostToMine.end())
                continue;
            GLint unit = 0;
            glGetUniformiv(d.program, d.samplerLoc[i], &unit);
            if (unit < 1 || unit > 3)
                continue;
            glUniform1i(it->second, unit);
            glActiveTexture(GL_TEXTURE0 + unit);
            glBindTexture(GL_TEXTURE_2D, d.samplerTex[i]);
        }
        // port 2126: texture1-3 bound again right before the draw. 11-22 1:47 PM (sanitarium stairway, F9s with
        // 2125's probes): librw's own CPU run of the light picture's torch test said "shadowed" under the railing while
        // the picture lit it, as if the shader read no shadow map; librw's im3d (Transform, its cache flush) may bind
        // its own textures on those units after ours. What was there before is counted for F9 (light_picture_units).
        // PS2X_LIBRW_HOST_UNITS_OLD=1: bound once, as before
        static const bool kUnitsOld = []
        {
            const char *e = std::getenv("PS2X_LIBRW_HOST_UNITS_OLD");
            return e && *e && *e != '0';
        }();
        for (int i = 0; i < 3; ++i)
        {
            if (!d.tex[i])
                continue;
            glActiveTexture(GL_TEXTURE1 + i);
            if (!g_diag6001) // port 6001: bound again without asking what was there (the check is F9's / F11's)
            {
                if (!kUnitsOld)
                    glBindTexture(GL_TEXTURE_2D, d.tex[i]);
                continue;
            }
            GLint was = 0;
            glGetIntegerv(GL_TEXTURE_BINDING_2D, &was);
            ++g_unitChecks[i];
            if (static_cast<GLuint>(was) != d.tex[i])
            {
                ++g_unitWrong[i];
                g_unitWrongWas[i] = static_cast<unsigned>(was);
                g_unitWrongWant[i] = d.tex[i];
            }
            if (!kUnitsOld)
                glBindTexture(GL_TEXTURE_2D, d.tex[i]);
        }
        if (g_diag6001) // (port 6001: F9 / F11 only)
        {
            GLint u2 = -1;
            const GLint l2 = glGetUniformLocation(L->shader->program, "texture2");
            if (l2 >= 0)
                glGetUniformiv(L->shader->program, l2, &u2);
            g_unitSampler2 = u2;
        }
        glActiveTexture(GL_TEXTURE0);
        if (d.tex0Gl) // (port 2105: librw's own record says no raster on unit 0, so it leaves this one bound)
        {
            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, d.tex0Gl);
        }
        // port 5600: the palette's values: the raster's own, or (a texture0 of raylib's) the raylib program's as the 2D
        // set them (ps2_runtime.cpp's 2D binds its indices and palette itself), else none
        if (raster || !d.tex0Gl)
            palApply5600(raster);
        else if (const GLint mine = palLocs5600(static_cast<GLuint>(L->shader->program)).info; mine >= 0)
        {
            GLint v[4] = {0, 0, 0, 0};
            if (const GLint hl = palLocs5600(d.program).info; hl >= 0)
                glGetUniformiv(d.program, hl, v);
            glUniform4i(mine, v[0], v[1], v[2], v[3]);
        }
        bool skinned8113 = false; // port 8113
        if (gpu8113)
        {
            g_skinAttr8111 = d.skin8113;
            g_skinBones8111 = d.bones8113;
            skinned8113 = skinChunk8111(start, count, L);
            g_skinAttr8111 = nullptr;
            g_skinBones8111 = nullptr;
        }
        note8141(true, raster ? static_cast<const void *>(raster) : reinterpret_cast<const void *>(static_cast<uintptr_t>(d.tex0Gl)), nullptr, L); // port 8141/8142
        im3d::RenderPrimitive(PRIMTYPETRILIST);
        if (skinned8113)
            skinDone8111(L);
        im3d::End();
    }
    time8167.end(); // (port 8167)
    part8156(2); // (port 8156)
    gl3::im3dOverrideShader = nullptr;
    gl3::ps2xBlend = {GL_FUNC_ADD, GL_FUNC_ADD, -1, -1};
    gl3::ps2xForgetGlState();
    host.restore();
    part8156(3); // (port 8156)
    ++g_hostDraws;
    g_hostTris += static_cast<int>(n / 3u);
    g_hostMs += std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
    const int64_t now = std::chrono::duration_cast<std::chrono::seconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
    if (now - g_hostLastLog >= 5)
    {
        if (g_hostLastLog)
            std::fprintf(ps2xDiagLog(), "[librw draw] ports 2104-2106: librw drew %d of the torch map's, light picture's, effects', 2D's and screen passes' draws (%d triangles, %.1f ms CPU) in 5 s, raylib %d\n",
                         g_hostDraws, g_hostTris, g_hostMs, g_hostRaylib);
        g_hostLastLog = now;
        g_hostDraws = g_hostRaylib = g_hostTris = 0;
        g_hostMs = 0.0;
    }
    return true;
}

// port 11004 (12-19: "How would we test if textures are wrong like the elevator for example?"): THE STALE TEXTURE
// CHECK. The elevator's numbers (12-19) were drawn from an old GPU copy: a texture made again by rasterFor (destroy +
// new) got the same texture id and address, and the joining arrays (9950 / 10109) kept serving the copy of the old one.
// Now, once a window frame, a few of the textures drawn are read back from the GPU (their own texture, or the array
// layer / tile / fire array layer they were drawn from) and compared with the picture the game's material holds now
// (the bridge's, by name); one that differs is logged once with its room and texture name: "[tex] port 11004: STALE
// texture ...". It also says when an array still holds a copy for a texture id its texture no longer has. Log only:
// nothing drawn changes. OpenGL only (it reads the GPU's textures back; native VULKAN / DIRECTX 9 keep their own).
// Off unless PS2X_11004_ON=1 (autotest.bat sets it): reading back stalls the GPU for a moment, which would show as
// small hitches in normal play. PS2X_11004_PER_FRAME=N textures a frame (default 2). PS2X_11004_OFF=1 wins
#include "native/ps2x_texcheck_11004.h" // port 11004
std::string ps2xLibrwPreviewZone6004(); // (ps2x_librw_bridge.cpp, port 6004: the room the main camera last drew)
namespace
{
#ifndef GL_PIXEL_PACK_BUFFER
#define GL_PIXEL_PACK_BUFFER 0x88EB
#endif
#ifndef GL_PIXEL_PACK_BUFFER_BINDING
#define GL_PIXEL_PACK_BUFFER_BINDING 0x88ED
#endif
#ifndef GL_PACK_ALIGNMENT
#define GL_PACK_ALIGNMENT 0x0D05
#endif
#ifndef GL_TEXTURE_WIDTH
#define GL_TEXTURE_WIDTH 0x1000
#endif
#ifndef GL_TEXTURE_HEIGHT
#define GL_TEXTURE_HEIGHT 0x1001
#endif
#ifndef GL_TEXTURE_DEPTH
#define GL_TEXTURE_DEPTH 0x8071
#endif
struct Item11004
{
    int kind = 0;       // 0 its own texture, 1 a 9950 array layer, 2 a 10109 tiled layer, 3 an 8147 fire array layer
    std::string key;    // kind 0: its g_rasters key
    GLuint texid = 0;   // kinds 1-3: the texture id the array copy was made from
    GLuint arr = 0;     // kinds 1-3: the array texture
    int layer = -1;     // kinds 1-3
    Raster *r = nullptr; // kinds 1-3: the raster it was made from
};
std::vector<Item11004> g_items11004;
size_t g_at11004 = 0;
using GetTexImage11004 = void(PS2X_GLAPI *)(GLenum, GLint, GLenum, GLenum, void *);
using GetSub11004 = void(PS2X_GLAPI *)(GLuint, GLint, GLint, GLint, GLint, GLsizei, GLsizei, GLsizei, GLenum, GLenum, GLsizei, void *);
using LevelIv11004 = void(PS2X_GLAPI *)(GLenum, GLint, GLenum, GLint *);
using BindBuf11004 = void(PS2X_GLAPI *)(GLenum, GLuint);
GetTexImage11004 g_getTex11004 = nullptr;
GetSub11004 g_getSub11004 = nullptr;
LevelIv11004 g_levelIv11004 = nullptr;
BindBuf11004 g_bindBuf11004 = nullptr;
std::vector<uint8_t> g_px11004;

// the drawn textures, listed again each time the last list has been gone through
void list11004()
{
    g_items11004.clear();
    g_at11004 = 0;
    const auto recent = std::chrono::steady_clock::now() - std::chrono::seconds(2);
    for (auto &kv : g_rasters)
        if (kv.second.raster && kv.second.src && !kv.second.base5601 && kv.second.used5603 >= recent &&
            g_pal5600.count(kv.second.raster) == 0u)
        {
            Item11004 it;
            it.key = kv.first;
            g_items11004.push_back(std::move(it));
        }
    for (int pass = 0; pass < 2; ++pass)
    {
        // (port 10109's tiled layers are in g_layer10109; the plain ones in g_layer9950)
        const auto &map = pass == 0 ? g_layer9950 : g_layer10109;
        for (const auto &kv : map)
            if (kv.second.r && kv.second.arr >= 0 && static_cast<size_t>(kv.second.arr) < g_arrs9950.size() && g_arrs9950[kv.second.arr].atlasW == 0)
            {
                Item11004 it;
                it.kind = pass == 0 ? 1 : 2;
                it.texid = kv.first;
                it.arr = g_arrs9950[kv.second.arr].tex;
                it.layer = kv.second.layer;
                it.r = kv.second.r;
                g_items11004.push_back(std::move(it));
            }
    }
    for (const Arr8147 &a : g_arrs8147)
        if (a.frame == g_frame6000)
            for (const auto &kv : a.layerOf)
            {
                Item11004 it;
                it.kind = 3;
                it.texid = kv.first;
                it.arr = a.tex;
                it.layer = kv.second;
                g_items11004.push_back(std::move(it));
            }
}

// the g_rasters record a raster belongs to (nullptr: none has it now)
std::pair<const std::string *, RasterEntry *> entryOf11004(Raster *r, GLuint texid)
{
    for (auto &kv : g_rasters)
    {
        Raster *x = kv.second.raster;
        if (!x || kv.second.base5601)
            continue;
        if (r ? (x == r || drawable5600(x, false) == r) : PLUGINOFFSET(gl3::Gl3Raster, x, gl3::nativeRasterOffset)->texid == texid)
            return {&kv.first, &kv.second};
    }
    return {nullptr, nullptr};
}

// reads w x h texels: level 0 of a 2D texture (layer < 0) or one layer of an array (from its corner)
bool read11004(GLuint tex, int layer, int w, int h, int &gw, int &gh)
{
    gw = gh = 0;
    GLint active = GL_TEXTURE0, was = 0, pack = 0;
    glGetIntegerv(GL_ACTIVE_TEXTURE, &active);
    glGetIntegerv(GL_PIXEL_PACK_BUFFER_BINDING, &pack);
    if (pack)
        g_bindBuf11004(GL_PIXEL_PACK_BUFFER, 0); // (port 10100's ring may be bound: the read would go into it)
    glActiveTexture(GL_TEXTURE0 + kArrUnit8147);
    const GLenum target = layer < 0 ? GL_TEXTURE_2D : GL_TEXTURE_2D_ARRAY;
    glGetIntegerv(layer < 0 ? GL_TEXTURE_BINDING_2D : GL_TEXTURE_BINDING_2D_ARRAY, &was);
    glBindTexture(target, tex);
    GLint d = 1;
    g_levelIv11004(target, 0, GL_TEXTURE_WIDTH, &gw);
    g_levelIv11004(target, 0, GL_TEXTURE_HEIGHT, &gh);
    if (layer >= 0)
        g_levelIv11004(target, 0, GL_TEXTURE_DEPTH, &d);
    bool ok = gw >= w && gh >= h && gw > 0 && gh > 0 && layer < d;
    if (ok)
    {
        glPixelStorei(GL_PACK_ALIGNMENT, 4);
        if (layer >= 0 && g_getSub11004)
        {
            g_px11004.resize(static_cast<size_t>(gw) * gh * 4u);
            g_getSub11004(tex, 0, 0, 0, layer, gw, gh, 1, GL_RGBA, GL_UNSIGNED_BYTE, static_cast<GLsizei>(g_px11004.size()), g_px11004.data());
        }
        else
        {
            g_px11004.resize(static_cast<size_t>(gw) * gh * 4u * static_cast<size_t>(d));
            g_getTex11004(target, 0, GL_RGBA, GL_UNSIGNED_BYTE, g_px11004.data());
            if (layer > 0)
                std::memmove(g_px11004.data(), g_px11004.data() + static_cast<size_t>(gw) * gh * 4u * static_cast<size_t>(layer),
                             static_cast<size_t>(gw) * gh * 4u);
        }
        ok = glGetError() == GL_NO_ERROR;
    }
    glBindTexture(target, static_cast<GLuint>(was));
    glActiveTexture(static_cast<GLenum>(active));
    if (pack)
        g_bindBuf11004(GL_PIXEL_PACK_BUFFER, static_cast<GLuint>(pack));
    return ok;
}

// one item: 1 checked, 0 skipped
int checkOne11004(const Item11004 &it, const std::string &room)
{
    RasterEntry *e = nullptr;
    const std::string *name = nullptr;
    if (it.kind == 0)
    {
        auto f = g_rasters.find(it.key);
        if (f == g_rasters.end() || !f->second.raster || !f->second.src || f->second.base5601)
            return 0;
        name = &f->first;
        e = &f->second;
    }
    else
    {
        const auto found = entryOf11004(it.r, it.texid);
        name = found.first;
        e = found.second;
        if (!e || !e->raster || !e->src)
        {
            // an array copy no texture of ours has now: harmless unless drawn, so only noted (not stale)
            return 0;
        }
        Raster *x = drawable5600(e->raster, false);
        const GLuint now = PLUGINOFFSET(gl3::Gl3Raster, x, gl3::nativeRasterOffset)->texid;
        if (now != it.texid && it.r) // (the raster the array names has another texture id now: its copy can't be its picture)
        {
            ps2xTexCheck11004Report(name->c_str(), it.kind == 2 ? "tiled array copy (port 10109, kept for an old texture id)"
                                                               : "array copy (port 9950, kept for an old texture id)",
                                    room.c_str(), 0u, 0u);
            ps2xTexCheck11004Count(1, 1, 0);
            return 1;
        }
    }
    const bool opaque = name->size() > 7u && name->compare(name->size() - 7u, 7u, "#opaque") == 0;
    const std::string texName = opaque ? name->substr(0, name->size() - 7u) : *name;
    // the game's picture now: the bridge's for this name (the same serial: the one rasterFor would take)
    std::shared_ptr<const Ps2xLibrwPreviewTexture> want = e->src;
    if (g_serial == ps2xLibrwPreviewSerial())
        if (auto cur = ps2xLibrwPreviewTexture(texName))
            want = cur;
    if (!want || !ps2xPvHasPixels5605(*want))
        return 0;
    std::vector<uint8_t> scratch;
    const std::vector<uint8_t> &rgba = ps2xPvRgba5605(*want, scratch);
    const int w = want->width, h = want->height;
    if (w <= 0 || h <= 0 || rgba.size() < static_cast<size_t>(w) * h * 4u)
        return 0;
    Raster *x = drawable5600(e->raster, false);
    const GLuint own = PLUGINOFFSET(gl3::Gl3Raster, x, gl3::nativeRasterOffset)->texid;
    int gw = 0, gh = 0;
    if (!read11004(it.kind == 0 ? own : it.arr, it.kind == 0 ? -1 : it.layer, w, h, gw, gh))
        return 0;
    if (it.kind == 0 && (gw != w || gh != h)) // (another size on the GPU: made smaller for the VRAM budget)
        return 0;
    const size_t diff = ps2xTexCheck11004Diff(g_px11004.data(), static_cast<size_t>(gw) * 4u, rgba.data(), w, h, opaque ? 1 : 0);
    ps2xTexCheck11004Count(1, diff ? 1 : 0, 0);
    if (diff)
    {
        const char *how = it.kind == 0 ? "GPU copy" : it.kind == 1 ? "array copy (port 9950)" : it.kind == 2 ? "tiled array copy (port 10109)" : "fire array copy (port 8147)";
        ps2xTexCheck11004Report(texName.c_str(), how, room.c_str(), diff, static_cast<size_t>(w) * h);
    }
    return 1;
}

void check11004()
{
    if (!ps2xTexCheck11004On() || gpuRunning10513() || ps2x::gfxvk::on())
        return;
    ps2xTexCheck11004Tick(nowMs6000());
    if (!g_getTex11004)
    {
        g_getTex11004 = reinterpret_cast<GetTexImage11004>(ps2x::glw::proc("glGetTexImage"));
        g_getSub11004 = reinterpret_cast<GetSub11004>(ps2x::glw::proc("glGetTextureSubImage"));
        g_levelIv11004 = reinterpret_cast<LevelIv11004>(ps2x::glw::proc("glGetTexLevelParameteriv"));
        g_bindBuf11004 = reinterpret_cast<BindBuf11004>(ps2x::glw::proc("glBindBuffer"));
        if (!g_getTex11004 || !g_levelIv11004 || !g_bindBuf11004)
        {
            std::fprintf(stderr, "[tex] port 11004: no glGetTexImage here: the check is off\n");
            g_getTex11004 = reinterpret_cast<GetTexImage11004>(1); // (asked once)
            g_levelIv11004 = nullptr;
        }
    }
    if (!g_levelIv11004)
        return;
    while (glGetError() != GL_NO_ERROR) // (an earlier error is not ours)
        ;
    const std::string room = ps2xLibrwPreviewZone6004();
    int skipped = 0;
    for (int n = ps2xTexCheck11004PerFrame(); n > 0; --n)
    {
        if (g_at11004 >= g_items11004.size())
        {
            list11004();
            if (g_items11004.empty())
                break;
        }
        if (checkOne11004(g_items11004[g_at11004++], room) == 0)
            ++skipped;
    }
    if (skipped)
        ps2xTexCheck11004Count(0, 0, skipped);
}
} // namespace (port 11004)

// port 6000: a new window frame: each kept vertex list is checked again (once) when next drawn
void ps2xLibrwFrame6000()
{
    if (on11015()) // port 11015 (log only): the last window frame's librw work, when it was slow
    {
        Slow11015 &w = g_slow11015;
        const auto now = std::chrono::steady_clock::now();
        const double frame = w.frameAt.time_since_epoch().count() ? std::chrono::duration<double, std::milli>(now - w.frameAt).count() : 0.0;
        if ((w.drawMax >= 100.0 || w.texMax >= 100.0 || w.drawMs + w.texMs >= 250.0 || frame >= 500.0) && w.lines < 64) // (a slow frame with little here: elsewhere)
        {
            ++w.lines;
            std::fprintf(stderr, "[librw draw] port 11015: SLOW LIBRW WORK in one window frame (%.0f ms frame to frame): mesh draws %.0f ms (%d), "
                                 "longest %.0f ms (%.0f ms of it the GL draw call) texture '%s'%s%s%s, %zu triangles; textures made %.0f ms (%d), "
                                 "longest %.0f ms '%s'\n",
                         frame, w.drawMs, w.draws, w.drawMax, w.drawMaxGl, w.drawMaxTex.c_str(), w.drawMaxDepth ? " depth-only fade pass (4408)" : "",
                         w.drawMaxBlend ? " see-through" : "", w.drawMaxLit ? " lit" : "", w.drawMaxTris, w.texMs, w.texMade, w.texMax,
                         w.texMaxName.c_str());
        }
        const int lines = w.lines;
        w = Slow11015{};
        w.lines = lines;
        w.frameAt = now;
    }
    pictureDone8116(); // (port 8116: the last picture's fills)
    check11004(); // (port 11004: the stale texture check, before 9950 may give its arrays back)
    tidy9950(); // (port 9950: arrays not used for 30 s given back; its log line)
    ++g_frame6000;
}
// port 6001: whether this frame is saved (F9 capture, its librw picture, an F11 burst frame)
void ps2xLibrwDiag6001(bool saved)
{
    static const bool off = [] { const char *e = std::getenv("PS2X_6001_OFF"); return e && e[0] == '1'; }();
    g_diag6001 = off || saved;
}

// port 2128
void ps2xLibrwLightPicUniformReport(char *out, int size) { std::snprintf(out, static_cast<size_t>(size), "%s", g_lpSnap.c_str()); }
// port 2126: F9's light_picture_units line
void ps2xLibrwHostUnitReport(char *out, int size)
{
    std::snprintf(out, static_cast<size_t>(size), "checks=%u/%u/%u wrong=%u/%u/%u last_wrong_was=%u/%u/%u wanted=%u/%u/%u texture2_unit=%d",
                  g_unitChecks[0], g_unitChecks[1], g_unitChecks[2], g_unitWrong[0], g_unitWrong[1], g_unitWrong[2],
                  g_unitWrongWas[0], g_unitWrongWas[1], g_unitWrongWas[2], g_unitWrongWant[0], g_unitWrongWant[1],
                  g_unitWrongWant[2], g_unitSampler2);
}

// port 2800: HD FONTS' atlas as a librw texture, for port 2135's Im2D texture swap (window thread). The glyph
// cache's palette as RenderWare keeps it (FontInitGlyphCache: grey 0x11 n, alpha 0xFF; entry 0 all 0), so the
// letter's coverage is in both colour and alpha, as the game's own page samples.
rw::Texture *ps2xHdFontRwTexture()
{
    static rw::Texture *s_tex = nullptr;
    static uint64_t s_key = 0;
    uint32_t clut[16];
    for (uint32_t i = 0; i < 16u; ++i)
        clut[i] = i == 0u ? 0u : (0x11u * i) | ((0x11u * i) << 8) | ((0x11u * i) << 16) | (0xFFu << 24);
    const std::shared_ptr<const Ps2xUi2DTexture> t = ps2xHdFontTexture(clut);
    if (!t || t->width <= 0 || t->height <= 0)
        return nullptr;
    if (s_tex && s_key == t->key)
        return s_tex;
    rw::Raster *r = rw::Raster::create(t->width, t->height, 32,
                                       static_cast<rw::int32>(rw::Raster::TEXTURE) | rw::Raster::C8888 | rw::Raster::MIPMAP | rw::Raster::AUTOMIPMAP);
    if (!r)
        return nullptr;
    rw::uint8 *px = r->lock(0, rw::Raster::LOCKWRITE | rw::Raster::LOCKNOFETCH);
    if (!px)
    {
        r->destroy();
        return nullptr;
    }
    const size_t row = static_cast<size_t>(t->width) * 4u;
    for (int y = 0; y < t->height; ++y) // (C8888 locks as R G B A bytes in librw's GL3 raster)
        std::memcpy(px + static_cast<size_t>(y) * static_cast<size_t>(r->stride), t->rgba.data() + static_cast<size_t>(y) * row, row);
    r->unlock(0);
    rw::Texture *tex = rw::Texture::create(r);
    if (!tex)
    {
        r->destroy();
        return nullptr;
    }
    tex->setFilter(rw::Texture::LINEARMIPLINEAR);
    tex->setAddressU(rw::Texture::CLAMP);
    tex->setAddressV(rw::Texture::CLAMP);
    if (s_tex)
        s_tex->destroy();
    s_tex = tex;
    s_key = t->key;
    std::fprintf(stderr, "[hdfont] the HD atlas made a librw texture (%dx%d, mipmapped) (port 2800)\n", t->width, t->height);
    return s_tex;
}

// ---- port 5600: the 2D's pictures as palettes too (ps2_runtime.cpp, librwUiSync), and the shader text
bool ps2xPal5600On() { return pal5600On() && ps2xLibrwDrawOn(); }

// port 5609: the colour pass alone (no OpenGL: may run on another thread), then the upload (the window's thread)
bool ps2xPal5600Analyse2D(const uint8_t *rgba, int w, int h, Ps2xPalCpu5609 &cpu)
{
    cpu = Ps2xPalCpu5609{};
    if (!rgba || w <= 0 || h <= 0)
        return false;
    // the picture's own colours, exactly: 16 or fewer -> 4-bit, 256 or fewer -> 8-bit, more -> stays RGBA
    const size_t n = static_cast<size_t>(w) * h;
    std::vector<uint32_t> pal;
    pal.reserve(256);
    // port 5609: SPEED FIRST: the colours found so far in a small open table (1024 slots, at most 256 used) instead of a
    // std::unordered_map (a node and a hash call each): about a third quicker on a 512 x 512 picture
    uint32_t keys[1024];
    int16_t vals[1024];
    std::fill(vals, vals + 1024, static_cast<int16_t>(-1));
    std::vector<uint8_t> index(n);
    uint32_t last = 0;
    uint8_t lastI = 0;
    bool haveLast = false;
    for (size_t i = 0; i < n; ++i)
    {
        uint32_t c;
        std::memcpy(&c, rgba + i * 4u, 4u);
        if (haveLast && c == last)
        {
            index[i] = lastI;
            continue;
        }
        uint32_t slot = (c * 2654435761u) >> 22; // (10 bits)
        while (vals[slot] >= 0 && keys[slot] != c)
            slot = (slot + 1u) & 1023u;
        uint8_t k;
        if (vals[slot] >= 0)
            k = static_cast<uint8_t>(vals[slot]);
        else
        {
            if (pal.size() >= 256u)
                return false;
            k = static_cast<uint8_t>(pal.size());
            pal.push_back(c);
            keys[slot] = c;
            vals[slot] = static_cast<int16_t>(k);
        }
        index[i] = k;
        last = c;
        lastI = k;
        haveLast = true;
    }
    cpu.w = w;
    cpu.h = h;
    cpu.bits = pal.size() <= 16u ? 4 : 8;
    cpu.palette.assign((static_cast<size_t>(1) << cpu.bits) * 4u, 0);
    std::memcpy(cpu.palette.data(), pal.data(), pal.size() * 4u);
    // (palUpload5600 turns the rows over for librw's rasters; the 2D's are top row first: turned here first so they
    // come out as they are)
    cpu.index.resize(n);
    for (int y = 0; y < h; ++y)
        std::memcpy(&cpu.index[static_cast<size_t>(h - 1 - y) * w], &index[static_cast<size_t>(y) * w], static_cast<size_t>(w));
    return true;
}

bool ps2xPal5600Upload2D(Ps2xPalCpu5609 &cpu, Ps2xPal2D5600 &out)
{
    out = Ps2xPal2D5600{};
    if (!ps2xPal5600On() || cpu.w <= 0 || cpu.h <= 0 || cpu.bits == 0)
        return false;
    Ps2xLibrwPreviewTexture t;
    t.width = cpu.w;
    t.height = cpu.h;
    t.palBits5600 = cpu.bits;
    t.palette5600.swap(cpu.palette);
    t.index5600.swap(cpu.index);
    std::shared_ptr<Pal5600Gpu> g = palUpload5600(t);
    if (!g)
        return false;
    out.idx = g->idx;
    out.pal = g->pal;
    out.bits = g->bits;
    out.w = cpu.w;
    out.h = cpu.h;
    out.bytes = g->bytes;
    g->idx = g->pal = 0; // (the caller owns them now: ps2xPal5600Free2D)
    g_pal5600Bytes -= g->bytes;
    return true;
}

bool ps2xPal5600Make2D(const uint8_t *rgba, int w, int h, Ps2xPal2D5600 &out)
{
    out = Ps2xPal2D5600{};
    Ps2xPalCpu5609 cpu;
    return ps2xPal5600On() && ps2xPal5600Analyse2D(rgba, w, h, cpu) && ps2xPal5600Upload2D(cpu, out);
}

void ps2xPal5600Free2D(Ps2xPal2D5600 &p)
{
    if (p.idx)
        glDeleteTextures(1, reinterpret_cast<const GLuint *>(&p.idx));
    if (p.pal)
        glDeleteTextures(1, reinterpret_cast<const GLuint *>(&p.pal));
    p = Ps2xPal2D5600{};
}

void ps2xPal5600Bind2D(const Ps2xPal2D5600 &p)
{
    GLint active = GL_TEXTURE0;
    glGetIntegerv(GL_ACTIVE_TEXTURE, &active);
    glActiveTexture(GL_TEXTURE0 + kPalUnitIdx5600);
    glBindTexture(GL_TEXTURE_2D, p.idx);
    glActiveTexture(GL_TEXTURE0 + kPalUnitPal5600);
    glBindTexture(GL_TEXTURE_2D, p.pal);
    glActiveTexture(static_cast<GLenum>(active));
}

void ps2xPal5600Report(char *out, int size)
{
    std::snprintf(out, static_cast<size_t>(size), "palette textures %.1f MB, RGBA textures %.1f MB, RGBA copies for shaders without the lookup %d",
                  static_cast<double>(g_pal5600Bytes) / 1048576.0, static_cast<double>(g_rgba5600Bytes) / 1048576.0, g_pal5600Fallbacks);
}

#else

bool ps2xPal5600On() { return false; } // port 5600 (no librw)
bool ps2xPal5600Make2D(const uint8_t *, int, int, Ps2xPal2D5600 &out) { out = Ps2xPal2D5600{}; return false; }
bool ps2xPal5600Analyse2D(const uint8_t *, int, int, Ps2xPalCpu5609 &cpu) { cpu = Ps2xPalCpu5609{}; return false; }
bool ps2xPal5600Upload2D(Ps2xPalCpu5609 &, Ps2xPal2D5600 &out) { out = Ps2xPal2D5600{}; return false; }
void ps2xPal5600Free2D(Ps2xPal2D5600 &p) { p = Ps2xPal2D5600{}; }
void ps2xPal5600Bind2D(const Ps2xPal2D5600 &) {}
void ps2xPal5600Report(char *out, int size) { if (out && size > 0) *out = 0; }

rw::Texture *ps2xHdFontRwTexture() { return nullptr; } // port 2800 (no librw)

void ps2xLibrwHostUnitReport(char *out, int size) { if (out && size > 0) *out = 0; }
void ps2xLibrwLightPicUniformReport(char *out, int size) { if (out && size > 0) *out = 0; }

void ps2xLibrwHostUniform(unsigned, int, const void *, int, int) {}
bool ps2xLibrwHostDrawMesh(const Ps2xLibrwHostDraw &) { return false; }
void ps2xLibrwHostName8167(const char *) {} // (port 8167)
void ps2xLibrwFrame6000() {} // (port 6000)
void ps2xLibrwDiag6001(bool) {} // (port 6001)
bool ps2xLibrwDrawOn() { return false; }
bool ps2xLibrwDrawWarmUp4438(unsigned, const char *) { return true; } // (port 4438)
bool ps2xLibrwDrawScene(const Ps2xLibrwDrawScene &, Ps2xLibrwDrawStats &stats)
{
    stats = Ps2xLibrwDrawStats{};
    return false;
}

#endif
