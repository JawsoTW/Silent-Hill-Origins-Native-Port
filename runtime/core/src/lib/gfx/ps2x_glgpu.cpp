// port 6621: see ps2x_glgpu.h.
#include "ps2x_glgpu.h"
#include "ps2x_glgpu_shader.h"
#include "ps2x_glgpu_hlsl.h" // port 6627
#include "ps2x_profile.h"    // port 6629
#include "ThreadNaming.h"    // port 6629

#include "src/gl/glad/glad.h"
#include <SDL3/SDL.h>
#define PS2X_GPU9_REDIRECT // port 6650: DIRECTX 9: the SDL_GPU calls below answered on Direct3D 9 (ps2x_gpu9.h)
#include "ps2x_gpu9.h"

#include <algorithm>
#include <atomic> // port 6640
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <deque>
#include <functional>
#include <mutex>
#include <thread>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace ps2x::glgpu
{
namespace
{
constexpr int kUnits = 16, kAttribs = 16;

// port 6640: where each thread is in this layer, and a watch thread that logs it when nothing has moved for 5 s
// (DirectX 12 with librw on the Ally: no frame ever, no stack tool there). Cheap: a pointer stored per step
std::atomic<const char *> g_stepGame6640{"starting"}, g_stepRender6640{"idle"};
std::atomic<uint64_t> g_stepCount6640{0};
thread_local bool t_render6640 = false;
inline void step6640(const char *what)
{
    (t_render6640 ? g_stepRender6640 : g_stepGame6640).store(what, std::memory_order_relaxed);
    g_stepCount6640.fetch_add(1, std::memory_order_relaxed);
}
struct Watch6640
{
    std::thread th;
    std::mutex m;
    std::condition_variable cv;
    bool quit = false;
};
Watch6640 *g_watch6640 = nullptr;
struct After6640 // (the step after a call that returns in many places)
{
    const char *then;
    ~After6640() { step6640(then); }
};

void warnOnce(const char *what)
{
    static std::vector<std::string> seen;
    for (const auto &s : seen)
        if (s == what)
            return;
    seen.emplace_back(what);
    std::fprintf(stderr, "[gfx] port 6621: not done on SDL_GPU yet: %s\n", what);
}

// ---------------------------------------------------------------- objects
struct Tex
{
    SDL_GPUTexture *t = nullptr;
    SDL_GPUTextureFormat fmt = SDL_GPU_TEXTUREFORMAT_INVALID;
    int w = 0, h = 0, levels = 1, definedLevels = 0;
    int layers9951 = 0;                     // port 9951: a texture array's layers (0: a plain 2D texture)
    GLenum internalFormat = 0;
    bool depth = false, isInt = false;
    GLint minF = GL_NEAREST_MIPMAP_LINEAR, magF = GL_LINEAR, wrapS = GL_REPEAT, wrapT = GL_REPEAT, maxLevel = 1000;
    bool swizzleGray = false;               // raylib's grey (R) / grey-alpha (RG) textures: drawn as (g, g, g, a)
    std::vector<uint8_t> grayCopy;          // (kept to remake it as RGBA when the swizzle comes after the upload)
    uint64_t usedInPass = 0;                // the pass serial whose draws read it
    // port 6631: its copy, read by a draw that also draws into it (below)
    SDL_GPUTexture *shadow = nullptr;
    int shadowW = 0, shadowH = 0;
    uint64_t shadowPass = 0;
    size_t shadowDraws = 0;
};

struct Buf
{
    std::vector<uint8_t> data;
    SDL_GPUBuffer *gpu = nullptr;
    uint32_t gpuSize = 0;
    size_t dirtyLo = SIZE_MAX, dirtyHi = 0; // the bytes not on the GPU copy yet
    uint64_t usedInPass = 0;
    // port 6624: changed again after a draw of the same pass read it (a stream of vertices, as the drawing layer's
    // batch): from then on each draw's own vertices are copied into the pass's stream bytes, so the pass goes on
    bool stream = false;
    bool gpuIndex = false; // port 6636: its GPU copy is an index buffer (else a vertex buffer)
};

struct Attrib
{
    bool enabled = false;
    GLuint buffer = 0;
    GLint size = 4;
    GLenum type = GL_FLOAT;
    bool normalized = false;
    GLsizei stride = 0;
    uintptr_t offset = 0;
};

struct Vao
{
    Attrib a[kAttribs];
    GLuint elementBuffer = 0;
};

struct Rbo
{
    GLuint tex = 0; // a renderbuffer is kept as a texture of ours
};

struct Fbo
{
    GLuint color = 0;     // a texture id (renderbuffers are textures here too)
    GLuint depth = 0;
};

struct ShaderObj
{
    GLenum type = 0;
    std::string source;
};

struct UEntry // a uniform name, where it lives
{
    std::string name;
    int vs = -1, fs = -1; // member index in that stage's loose block
    int vsSampler = -1, fsSampler = -1;
    uint32_t arraySize = 1;
};

struct Prog
{
    std::vector<GLuint> attached;
    std::vector<std::pair<std::string, int>> boundAttribs;
    bool linked = false;
    std::string log;
    Program p;
    SDL_GPUShader *vs = nullptr, *fs = nullptr;
    std::vector<UEntry> entries;
    std::vector<uint8_t> vsBlock, fsBlock;
    std::vector<int> vsSamplerUnit, fsSamplerUnit;
    std::vector<int> vsSizeAt6651, fsSizeAt6651; // port 6651: DIRECTX 9: each texture's ps2x9Size_ uniform (bytes into the block; -1: none)
    uint64_t serial = 0;
    // port 6655: each block's changes counted, and where the pass's copy of it is: a draw whose block hasn't changed
    // since the last draw of the same pass uses that copy (no new copy, no new push on the render thread)
    uint64_t vsGen = 1, fsGen = 1;
    uint64_t vsSnapPass = 0, fsSnapPass = 0, vsSnapGen = 0, fsSnapGen = 0;
    uint32_t vsSnapOff = 0, fsSnapOff = 0;
};

// ---------------------------------------------------------------- recorded draws
struct PipeKey
{
    uint64_t prog = 0;
    uint32_t prim = 0;
    uint32_t numBuffers = 0, numAttrs = 0;
    SDL_GPUVertexBufferDescription bufs[kAttribs];
    SDL_GPUVertexAttribute attrs[kAttribs];
    SDL_GPUColorTargetBlendState blend;
    SDL_GPURasterizerState raster;
    SDL_GPUDepthStencilState ds;
    SDL_GPUTextureFormat colorFmt = SDL_GPU_TEXTUREFORMAT_INVALID, depthFmt = SDL_GPU_TEXTUREFORMAT_INVALID;
    uint32_t hasColor = 0, hasDepth = 0;
};

// port 6626: a pipeline is made where it is first drawn with (on the render thread, 6623), not where the draw is
// recorded: the window's thread doesn't wait for the driver to build it. The slot keeps what making it needs.
struct PipeSlot
{
    PipeKey key{};
    SDL_GPUShader *vs = nullptr, *fs = nullptr;
    SDL_GPUPrimitiveType prim = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
    SDL_GPUGraphicsPipeline *pipe = nullptr; // (render thread only)
    bool tried = false;                      // (render thread only)
};

struct DrawRec
{
    PipeSlot *pipe = nullptr; // port 6626 (was the pipeline itself)
    SDL_GPUBufferBinding vb[kAttribs];
    uint32_t numVb = 0;
    SDL_GPUBufferBinding ib{};
    bool indexed = false;
    SDL_GPUIndexElementSize indexSize = SDL_GPU_INDEXELEMENTSIZE_16BIT;
    uint32_t first = 0, count = 0;
    int32_t vertexOffset = 0;
    SDL_GPUTextureSamplerBinding vsTex[kUnits], fsTex[kUnits];
    uint32_t numVsTex = 0, numFsTex = 0;
    uint32_t vsUni = UINT32_MAX, fsUni = UINT32_MAX, vsUniLen = 0, fsUniLen = 0; // in the pass's uniform store
    SDL_GPUViewport vp{};
    SDL_Rect scissor{};
    uint8_t stencilRef = 0;
};

struct Upload // a buffer's changed bytes (copied when the draw was recorded), put on its GPU copy before the pass's draws
{
    SDL_GPUBuffer *gpu;
    uint32_t dstOff, at, len; // at: where the bytes sit in the pass's upload bytes
};

struct Pass
{
    SDL_GPUTexture *color = nullptr, *depth = nullptr;
    SDL_GPUTextureFormat colorFmt = SDL_GPU_TEXTUREFORMAT_INVALID, depthFmt = SDL_GPU_TEXTUREFORMAT_INVALID;
    int w = 0, h = 0;
    bool clearColor = false, clearDepth = false, clearStencil = false;
    SDL_FColor cc{0, 0, 0, 0};
    float cd = 1.0f;
    uint8_t cs = 0;
    std::vector<DrawRec> draws;
    std::vector<Upload> uploads;
    std::vector<uint8_t> uploadBytes;
    std::vector<uint8_t> uniforms;
    // port 6624: the pass's stream bytes: constant attribute values (an attribute array turned off) and the vertices /
    // indices of draws from stream buffers; put in the stream buffer before the draws. A binding with no buffer (nullptr)
    // is the stream buffer
    std::vector<uint8_t> stream;
    SDL_GPUBuffer *streamBuf = nullptr; // (filled in when the pass is closed)
    std::vector<uint8_t> istream;        // port 6636: the indices' own stream bytes (an index-only buffer)
    SDL_GPUBuffer *istreamBuf = nullptr;
    struct TexUpload // port 6623: a texture's new texels (already in a transfer buffer), put there before the draws
    {
        SDL_GPUTransferBuffer *tb;
        SDL_GPUTextureRegion dst;
    };
    std::vector<TexUpload> texUploads;
    bool open = false;
};

// ---------------------------------------------------------------- the context
struct Ctx
{
    SDL_GPUDevice *dev = nullptr;
    SDL_Window *win = nullptr;
    std::string driver;
    bool dxbc = false; // port 6627: DIRECTX 12 (shaders as DXBC, made from the SPIR-V through HLSL)
    bool d3d9 = false; // port 6650: DIRECTX 9 (shaders as shader model 3, ps2x_gpu9.cpp)
    bool vsync = true;
    SDL_GPUCommandBuffer *cmd = nullptr;
    SDL_GPUTexture *backColor = nullptr, *backDepth = nullptr;
    int backW = 0, backH = 0;
    SDL_GPUTextureFormat depthFmt = SDL_GPU_TEXTUREFORMAT_D32_FLOAT_S8_UINT;
    SDL_GPUTexture *black = nullptr, *blackInt = nullptr;
    SDL_GPUTexture *blackArr9951 = nullptr; // port 9951: a 1 x 1 x 1 black array, for an array slot with none bound
    GLuint fanBuf = 0; // port 6625: the indices made for a fan / 8-bit indices (a stream buffer)
    SDL_GPUBuffer *streamBuf = nullptr; // port 6624 (was 6621's 64 KB buffer of constant attributes)
    uint32_t streamBufSize = 0;
    SDL_GPUBuffer *istreamBuf = nullptr; // port 6636: the index stream buffer
    uint32_t istreamBufSize = 0;
    // PS2X_GLGPU_STATS=1: passes / draws / stream bytes per frame, logged every 300 frames (port 6624)
    int stats = -1;
    uint64_t statFrames = 0, statPasses = 0, statDraws = 0, statStream = 0;
    // port 6628: draws left out, by why (logged with the stats); PS2X_GLGPU_TRACE=N: frame N's passes and draws logged
    uint64_t skips[11] = {};
    uint64_t frameNo = 0;
    long traceAt = -2; // (-2: not read yet; -1: off)

    std::vector<std::unique_ptr<Tex>> tex{1};
    std::vector<std::unique_ptr<Buf>> buf{1};
    std::vector<std::unique_ptr<Vao>> vao{1};
    std::vector<std::unique_ptr<Fbo>> fbo{1};
    std::vector<std::unique_ptr<Rbo>> rbo{1};
    std::vector<std::unique_ptr<ShaderObj>> sh{1};
    std::vector<std::unique_ptr<Prog>> prog{1};
    std::unordered_map<std::string, std::unique_ptr<PipeSlot>> pipes; // port 6626: slots (made on the render thread)
    std::unordered_multimap<uint64_t, PipeSlot *> pipeIndex;         // port 6655: the same slots by a hash of the key
    PipeSlot *lastPipe = nullptr;                                     // port 6655: the last draw's
    SDL_GPUTransferBuffer *upTb = nullptr;                            // port 6655: the passes' upload bytes (render thread; cycled)
    uint32_t upTbSize = 0;
    std::unordered_map<uint64_t, SDL_GPUSampler *> samplers;
    uint64_t progSerial = 0, passSerial = 1;

    // OpenGL state
    Vao defaultVao;
    GLuint boundVao = 0, arrayBuffer = 0, uniformBuffer = 0, drawFbo = 0, readFbo = 0, renderbuffer = 0, program = 0;
    GLuint unitTex[kUnits] = {};
    int activeUnit = 0;
    GLfloat generic[kAttribs][4];
    bool blend = false, depthTest = false, cull = false, scissorTest = false, stencilTest = false, polyOffsetFill = false;
    GLenum srcRGB = GL_ONE, dstRGB = GL_ZERO, srcA = GL_ONE, dstA = GL_ZERO, eqRGB = GL_FUNC_ADD, eqA = GL_FUNC_ADD;
    GLenum depthFunc = GL_LESS, cullFace = GL_BACK, frontFace = GL_CCW;
    bool depthMask = true;
    bool colorMask[4] = {true, true, true, true};
    GLint vp[4] = {0, 0, 0, 0}, sc[4] = {0, 0, 0, 0};
    GLfloat clearC[4] = {0, 0, 0, 0};
    GLdouble clearD = 1.0;
    GLint clearS = 0;
    GLfloat polyFactor = 0, polyUnits = 0;
    GLenum stFunc = GL_ALWAYS, stFail = GL_KEEP, stZFail = GL_KEEP, stZPass = GL_KEEP;
    GLint stRef = 0;
    GLuint stMask = 0xFF, stWrite = 0xFF;
    GLint unpackAlign = 4, packAlign = 4, unpackRowLength = 0;
    GLuint ubBinding[16] = {};
    GLintptr ubOffset[16] = {};
    GLsizeiptr ubSize[16] = {};

    Pass pass;
    std::string versionStr, rendererStr;
};
Ctx *G = nullptr;

// ---------------------------------------------------------------- port 6623: the render thread
// The game's thread only turns its OpenGL calls into lists (passes, uploads); every SDL_GPU command is recorded and
// submitted on this thread, in the order the calls came, while the game thread carries on. The game thread waits for
// it only where OpenGL itself would: reading a picture back, and the end of a frame (the window's swapchain can only be
// taken on the window's thread, so the finished frame is shown from there). Objects are made on the game thread
// (SDL_GPU allows that from any thread) and given back through the queue, after every recorded use.
// PS2X_6623_OFF=1: no render thread (everything on the game thread, as 6621).
struct Worker
{
    std::thread th;
    std::mutex m;
    std::condition_variable cv, idle;
    std::deque<std::function<void()>> q;
    bool busy = false, quit = false;
};
Worker *W = nullptr;

void later(std::function<void()> job)
{
    if (!W)
    {
        job();
        return;
    }
    {
        std::lock_guard<std::mutex> lock(W->m);
        W->q.push_back(std::move(job));
    }
    W->cv.notify_one();
}

void drain() // (everything queued so far recorded)
{
    if (!W)
        return;
    const char *was = g_stepGame6640.load(std::memory_order_relaxed);
    step6640("waiting for the render thread");
    std::unique_lock<std::mutex> lock(W->m);
    W->idle.wait(lock, [] { return W->q.empty() && !W->busy; });
    step6640(was);
}

void workerLoop()
{
    ThreadNaming::SetCurrentThreadName("SDL_GPU render thread"); // port 6629 (its name in Tracy and debuggers)
    t_render6640 = true;                                          // port 6640
    std::unique_lock<std::mutex> lock(W->m);
    for (;;)
    {
        W->cv.wait(lock, [] { return W->quit || !W->q.empty(); });
        if (W->q.empty())
            break; // (quit)
        std::function<void()> job = std::move(W->q.front());
        W->q.pop_front();
        W->busy = true;
        lock.unlock();
        step6640("a job");
        job();
        step6640("idle (waiting for work)");
        lock.lock();
        W->busy = false;
        if (W->q.empty())
            W->idle.notify_all();
    }
}

void releaseLater(SDL_GPUTexture *t)
{
    if (t)
        later([t] { SDL_ReleaseGPUTexture(G->dev, t); });
}
void releaseLater(SDL_GPUBuffer *b)
{
    if (b)
        later([b] { SDL_ReleaseGPUBuffer(G->dev, b); });
}
void releaseLater(SDL_GPUShader *s)
{
    if (s)
        later([s] { SDL_ReleaseGPUShader(G->dev, s); });
}

template <class T> GLuint newObj(std::vector<std::unique_ptr<T>> &v)
{
    for (size_t i = 1; i < v.size(); ++i)
        if (!v[i])
        {
            v[i] = std::make_unique<T>();
            return static_cast<GLuint>(i);
        }
    v.push_back(std::make_unique<T>());
    return static_cast<GLuint>(v.size() - 1);
}
template <class T> T *getObj(std::vector<std::unique_ptr<T>> &v, GLuint id)
{
    return (id > 0 && id < v.size()) ? v[id].get() : nullptr;
}

Vao &curVao()
{
    Vao *v = getObj(G->vao, G->boundVao);
    return v ? *v : G->defaultVao;
}

// ---------------------------------------------------------------- command buffer and passes
SDL_GPUCommandBuffer *cmd()
{
    if (!G->cmd)
    {
        step6640("SDL_AcquireGPUCommandBuffer");
        G->cmd = SDL_AcquireGPUCommandBuffer(G->dev);
        step6640("recording");
    }
    return G->cmd;
}

void recordPass();

void closePass()
{
    if (G->pass.open)
        recordPass();
    G->pass = Pass();
    ++G->passSerial;
}

struct TargetInfo
{
    SDL_GPUTexture *color = nullptr, *depth = nullptr;
    SDL_GPUTextureFormat colorFmt = SDL_GPU_TEXTUREFORMAT_INVALID, depthFmt = SDL_GPU_TEXTUREFORMAT_INVALID;
    int w = 0, h = 0;
};

TargetInfo targetOf(GLuint fboId)
{
    TargetInfo t;
    if (fboId == 0)
    {
        t.color = G->backColor;
        t.colorFmt = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM;
        t.depth = G->backDepth;
        t.depthFmt = G->depthFmt;
        t.w = G->backW;
        t.h = G->backH;
        return t;
    }
    const Fbo *f = getObj(G->fbo, fboId);
    if (!f)
        return t;
    if (const Tex *c = getObj(G->tex, f->color); c && c->t)
    {
        t.color = c->t;
        t.colorFmt = c->fmt;
        t.w = c->w;
        t.h = c->h;
    }
    if (const Tex *d = getObj(G->tex, f->depth); d && d->t)
    {
        t.depth = d->t;
        t.depthFmt = d->fmt;
        if (!t.color)
        {
            t.w = d->w;
            t.h = d->h;
        }
    }
    return t;
}

// the pending pass for the framebuffer drawn to now (a new one when that changed)
Pass &passFor(GLuint fboId)
{
    const TargetInfo t = targetOf(fboId);
    Pass &p = G->pass;
    if (p.open && (p.color != t.color || p.depth != t.depth))
        closePass();
    if (!G->pass.open)
    {
        Pass &q = G->pass;
        q.open = true;
        q.color = t.color;
        q.depth = t.depth;
        q.colorFmt = t.colorFmt;
        q.depthFmt = t.depthFmt;
        q.w = t.w;
        q.h = t.h;
    }
    return G->pass;
}

// port 6636: a GPU buffer is a vertex buffer or an index buffer, never both: SDL_GPU (Vulkan) waits for a copy into a
// buffer only as its first use needs (vertex reads for a vertex+index buffer), so indices copied in could be read
// before the copy was done (the Ally's validation layer: SYNC-HAZARD-READ-AFTER-WRITE on the index reads). A buffer
// the game uses both ways gets a new copy of the other kind when its use changes
void ensureGpuBuffer(Buf &b, bool asIndex)
{
    const uint32_t need = static_cast<uint32_t>(std::max<size_t>(b.data.size(), 4));
    if (b.gpu && b.gpuSize >= need && b.gpuIndex == asIndex)
        return;
    if (b.gpu)
    {
        if (b.usedInPass == G->passSerial)
            closePass(); // (draws or uploads recorded in this pass still name the old one)
        releaseLater(b.gpu);
    }
    SDL_GPUBufferCreateInfo ci{};
    ci.usage = asIndex ? SDL_GPU_BUFFERUSAGE_INDEX : SDL_GPU_BUFFERUSAGE_VERTEX; // port 6636
    ci.size = (need + 255u) & ~255u;
    b.gpu = SDL_CreateGPUBuffer(G->dev, &ci);
    b.gpuSize = ci.size;
    b.gpuIndex = asIndex;
    b.dirtyLo = 0;
    b.dirtyHi = b.data.size();
}

// port 6626: the slot's pipeline, made the first time it is drawn with (render thread)
SDL_GPUGraphicsPipeline *makePipe(PipeSlot &s)
{
    if (s.tried)
        return s.pipe;
    s.tried = true;
    step6640("pipeline build"); // port 6640
    After6640 after{"play pass"};
    PS2X_ZONE("pipeline build"); // port 6629
    const PipeKey &key = s.key;
    SDL_GPUGraphicsPipelineCreateInfo ci{};
    ci.vertex_shader = s.vs;
    ci.fragment_shader = s.fs;
    ci.vertex_input_state.vertex_buffer_descriptions = key.bufs;
    ci.vertex_input_state.num_vertex_buffers = key.numBuffers;
    ci.vertex_input_state.vertex_attributes = key.attrs;
    ci.vertex_input_state.num_vertex_attributes = key.numAttrs;
    ci.primitive_type = s.prim;
    ci.rasterizer_state = key.raster;
    ci.multisample_state.sample_count = SDL_GPU_SAMPLECOUNT_1;
    ci.depth_stencil_state = key.ds;
    SDL_GPUColorTargetDescription cd{};
    cd.format = key.colorFmt;
    cd.blend_state = key.blend;
    ci.target_info.color_target_descriptions = key.hasColor ? &cd : nullptr;
    ci.target_info.num_color_targets = key.hasColor ? 1 : 0;
    ci.target_info.has_depth_stencil_target = key.hasDepth;
    ci.target_info.depth_stencil_format = key.depthFmt;
    s.pipe = SDL_CreateGPUGraphicsPipeline(G->dev, &ci);
    if (!s.pipe)
        std::fprintf(stderr, "[gfx] port 6621: a pipeline couldn't be made: %s\n", SDL_GetError());
    return s.pipe;
}

// port 6626: a program's pipelines let go (after the draws already queued that use them)
void dropPipes(uint64_t progSerial)
{
    for (auto it = G->pipes.begin(); it != G->pipes.end();)
        if (it->second->key.prog == progSerial)
        {
            PipeSlot *slot = it->second.release();
            for (auto r = G->pipeIndex.begin(); r != G->pipeIndex.end();) // port 6655
                r = r->second == slot ? G->pipeIndex.erase(r) : std::next(r);
            if (G->lastPipe == slot)
                G->lastPipe = nullptr;
            later([slot] {
                if (slot->pipe)
                    SDL_ReleaseGPUGraphicsPipeline(G->dev, slot->pipe);
                delete slot;
            });
            it = G->pipes.erase(it);
        }
        else
            ++it;
}

void playPass(Pass &p) // (render thread)
{
    PS2X_ZONE("play pass"); // port 6629
    step6640("play pass");    // port 6640
    const bool drawn = (p.color || p.depth) && !(p.draws.empty() && !p.clearColor && !p.clearDepth && !p.clearStencil);
    if (!drawn && p.texUploads.empty())
        return;
    SDL_GPUCommandBuffer *cb = cmd();
    // the pass's buffer bytes, texture uploads and constant attributes first
    if (!p.uploads.empty() || (drawn && (!p.stream.empty() || !p.istream.empty())) || !p.texUploads.empty())
    {
        SDL_GPUCopyPass *cp = SDL_BeginGPUCopyPass(cb);
        // port 6655: the buffer bytes, the stream and the index stream through one transfer buffer kept from pass to pass
        // (mapped cycled: SDL_GPU gives a fresh one while the GPU still reads the last); was up to three made and let
        // go for every pass
        const size_t up = (p.uploadBytes.size() + 15) & ~size_t(15);
        const size_t st = drawn ? (p.stream.size() + 15) & ~size_t(15) : 0, ist = drawn ? p.istream.size() : 0;
        const size_t all = up + st + ist;
        if (all)
        {
            if (G->upTbSize < all)
            {
                if (G->upTb)
                    SDL_ReleaseGPUTransferBuffer(G->dev, G->upTb);
                uint32_t size = 256 * 1024;
                while (size < all)
                    size *= 2;
                SDL_GPUTransferBufferCreateInfo ti{};
                ti.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
                ti.size = size;
                G->upTb = SDL_CreateGPUTransferBuffer(G->dev, &ti);
                G->upTbSize = G->upTb ? size : 0;
            }
            if (G->upTb)
            {
                auto *m = static_cast<uint8_t *>(SDL_MapGPUTransferBuffer(G->dev, G->upTb, true));
                if (m)
                {
                    if (!p.uploadBytes.empty())
                        std::memcpy(m, p.uploadBytes.data(), p.uploadBytes.size());
                    if (drawn && !p.stream.empty())
                        std::memcpy(m + up, p.stream.data(), p.stream.size());
                    if (drawn && !p.istream.empty())
                        std::memcpy(m + up + st, p.istream.data(), p.istream.size());
                    SDL_UnmapGPUTransferBuffer(G->dev, G->upTb);
                    for (const Upload &u : p.uploads)
                    {
                        SDL_GPUTransferBufferLocation loc{G->upTb, u.at};
                        SDL_GPUBufferRegion reg{u.gpu, u.dstOff, u.len};
                        SDL_UploadToGPUBuffer(cp, &loc, &reg, false);
                    }
                    if (drawn && !p.stream.empty()) // (cycled: a pass still reading the buffer's last bytes keeps them)
                    {
                        SDL_GPUTransferBufferLocation loc{G->upTb, static_cast<Uint32>(up)};
                        SDL_GPUBufferRegion reg{p.streamBuf, 0, static_cast<Uint32>(p.stream.size())};
                        SDL_UploadToGPUBuffer(cp, &loc, &reg, true);
                    }
                    if (drawn && !p.istream.empty()) // port 6636
                    {
                        SDL_GPUTransferBufferLocation loc{G->upTb, static_cast<Uint32>(up + st)};
                        SDL_GPUBufferRegion reg{p.istreamBuf, 0, static_cast<Uint32>(p.istream.size())};
                        SDL_UploadToGPUBuffer(cp, &loc, &reg, true);
                    }
                }
            }
        }
        for (const Pass::TexUpload &u : p.texUploads)
        {
            SDL_GPUTextureTransferInfo src{u.tb, 0, u.dst.w, u.dst.h};
            SDL_UploadToGPUTexture(cp, &src, &u.dst, false);
            SDL_ReleaseGPUTransferBuffer(G->dev, u.tb);
        }
        SDL_EndGPUCopyPass(cp);
    }
    if (!drawn)
        return;
    SDL_GPUColorTargetInfo ct{};
    SDL_GPUDepthStencilTargetInfo dt{};
    ct.texture = p.color;
    ct.load_op = p.clearColor ? SDL_GPU_LOADOP_CLEAR : SDL_GPU_LOADOP_LOAD;
    ct.store_op = SDL_GPU_STOREOP_STORE;
    ct.clear_color = p.cc;
    dt.texture = p.depth;
    dt.load_op = p.clearDepth ? SDL_GPU_LOADOP_CLEAR : SDL_GPU_LOADOP_LOAD;
    dt.store_op = SDL_GPU_STOREOP_STORE;
    dt.clear_depth = p.cd;
    const bool hasStencil = p.depthFmt == SDL_GPU_TEXTUREFORMAT_D24_UNORM_S8_UINT || p.depthFmt == SDL_GPU_TEXTUREFORMAT_D32_FLOAT_S8_UINT;
    dt.stencil_load_op = hasStencil ? (p.clearStencil ? SDL_GPU_LOADOP_CLEAR : SDL_GPU_LOADOP_LOAD) : SDL_GPU_LOADOP_DONT_CARE;
    dt.stencil_store_op = hasStencil ? SDL_GPU_STOREOP_STORE : SDL_GPU_STOREOP_DONT_CARE;
    dt.clear_stencil = p.cs;
    SDL_GPURenderPass *rp = SDL_BeginGPURenderPass(cb, p.color ? &ct : nullptr, p.color ? 1 : 0, p.depth ? &dt : nullptr);
    SDL_GPUGraphicsPipeline *lastPipe = nullptr;
    // port 6655: what the last draw of the pass set, so the same again isn't sent again (SDL_GPU keeps it across draws
    // and pipelines; each new uniform push costs a copy of the whole block and, every few, a new descriptor set)
    const DrawRec *prev = nullptr;
    uint32_t lastVsUni = UINT32_MAX, lastFsUni = UINT32_MAX;
    SDL_GPUBufferBinding lastIb{};
    SDL_GPUIndexElementSize lastIbSize = SDL_GPU_INDEXELEMENTSIZE_16BIT;
    bool ibSet = false;
    for (const DrawRec &d : p.draws)
    {
        SDL_GPUGraphicsPipeline *pipe = makePipe(*d.pipe);
        if (!pipe)
            continue;
        if (pipe != lastPipe)
        {
            SDL_BindGPUGraphicsPipeline(rp, pipe);
            lastPipe = pipe;
        }
        if (!prev || std::memcmp(&prev->vp, &d.vp, sizeof d.vp) != 0)
            SDL_SetGPUViewport(rp, &d.vp);
        if (!prev || std::memcmp(&prev->scissor, &d.scissor, sizeof d.scissor) != 0)
            SDL_SetGPUScissor(rp, &d.scissor);
        if (!prev || prev->stencilRef != d.stencilRef)
            SDL_SetGPUStencilReference(rp, d.stencilRef);
        if (d.numVb && (!prev || prev->numVb != d.numVb || std::memcmp(prev->vb, d.vb, sizeof d.vb[0] * d.numVb) != 0))
        {
            SDL_GPUBufferBinding vb[kAttribs];
            for (uint32_t i = 0; i < d.numVb; ++i)
                vb[i] = {d.vb[i].buffer ? d.vb[i].buffer : p.streamBuf, d.vb[i].offset};
            SDL_BindGPUVertexBuffers(rp, 0, vb, d.numVb);
        }
        if (d.numVsTex && (!prev || prev->numVsTex != d.numVsTex || std::memcmp(prev->vsTex, d.vsTex, sizeof d.vsTex[0] * d.numVsTex) != 0))
            SDL_BindGPUVertexSamplers(rp, 0, d.vsTex, d.numVsTex);
        if (d.numFsTex && (!prev || prev->numFsTex != d.numFsTex || std::memcmp(prev->fsTex, d.fsTex, sizeof d.fsTex[0] * d.numFsTex) != 0))
            SDL_BindGPUFragmentSamplers(rp, 0, d.fsTex, d.numFsTex);
        if (d.vsUni != UINT32_MAX && d.vsUni != lastVsUni)
        {
            SDL_PushGPUVertexUniformData(cb, 0, p.uniforms.data() + d.vsUni, d.vsUniLen);
            lastVsUni = d.vsUni;
        }
        if (d.fsUni != UINT32_MAX && d.fsUni != lastFsUni)
        {
            SDL_PushGPUFragmentUniformData(cb, 0, p.uniforms.data() + d.fsUni, d.fsUniLen);
            lastFsUni = d.fsUni;
        }
        prev = &d;
        if (d.indexed)
        {
            const SDL_GPUBufferBinding ib{d.ib.buffer ? d.ib.buffer : p.istreamBuf, d.ib.offset}; // port 6636
            if (!ibSet || ib.buffer != lastIb.buffer || ib.offset != lastIb.offset || d.indexSize != lastIbSize)
            {
                SDL_BindGPUIndexBuffer(rp, &ib, d.indexSize);
                lastIb = ib;
                lastIbSize = d.indexSize;
                ibSet = true;
            }
            SDL_DrawGPUIndexedPrimitives(rp, d.count, 1, d.first, d.vertexOffset, 0);
        }
        else
            SDL_DrawGPUPrimitives(rp, d.count, 1, d.first, 0);
    }
    SDL_EndGPURenderPass(rp);
}

// port 6628: why a draw was left out (PS2X_GLGPU_STATS=1 counts them; PS2X_GLGPU_TRACE logs each)
const char *const kSkipWhy[11] = {"no vertices", "program not linked", "draw mode", "no target", "no index buffer", "8-bit indices",
                                  "indices past their buffer", "vertices past their buffer", "both faces culled", "-", "scissor empty"};
bool tracing()
{
    if (G->traceAt == -2)
    {
        const char *e = std::getenv("PS2X_GLGPU_TRACE");
        G->traceAt = e && *e ? std::atol(e) : -1;
    }
    return G->traceAt >= 0 && G->frameNo == static_cast<uint64_t>(G->traceAt);
}
void skipDraw(int why)
{
    ++G->skips[why];
    if (tracing())
        std::fprintf(stderr, "[gfx] port 6628 trace:   draw left out: %s (program %u, fbo %u)\n", kSkipWhy[why], G->program, G->drawFbo);
}

void recordPass() // (game thread: the pass handed to the render thread)
{
    PS2X_ZONE("record pass"); // port 6629
    Pass &p = G->pass;
    const bool drawn = (p.color || p.depth) && !(p.draws.empty() && !p.clearColor && !p.clearDepth && !p.clearStencil);
    if (!drawn && p.texUploads.empty())
        return;
    if (drawn && G->streamBufSize < p.stream.size()) // port 6624: a bigger stream buffer (the old one given back after its passes)
    {
        releaseLater(G->streamBuf);
        uint32_t size = 64 * 1024;
        while (size < p.stream.size())
            size *= 2;
        SDL_GPUBufferCreateInfo ci{};
        ci.usage = SDL_GPU_BUFFERUSAGE_VERTEX | SDL_GPU_BUFFERUSAGE_INDEX;
        ci.size = size;
        G->streamBuf = SDL_CreateGPUBuffer(G->dev, &ci);
        G->streamBufSize = size;
    }
    p.streamBuf = G->streamBuf;
    if (drawn && G->istreamBufSize < p.istream.size()) // port 6636: the same for the index stream
    {
        releaseLater(G->istreamBuf);
        uint32_t size = 64 * 1024;
        while (size < p.istream.size())
            size *= 2;
        SDL_GPUBufferCreateInfo ci{};
        ci.usage = SDL_GPU_BUFFERUSAGE_INDEX;
        ci.size = size;
        G->istreamBuf = SDL_CreateGPUBuffer(G->dev, &ci);
        G->istreamBufSize = size;
    }
    p.istreamBuf = G->istreamBuf;
    if (tracing()) // port 6628
    {
        std::fprintf(stderr, "[gfx] port 6628 trace: pass %s %dx%d colour %p depth %p, clear%s%s%s, %zu draws\n", p.color == G->backColor ? "(window)" : "(texture)", p.w,
                     p.h, static_cast<void *>(p.color), static_cast<void *>(p.depth), p.clearColor ? " colour" : "", p.clearDepth ? " depth" : "",
                     p.clearStencil ? " stencil" : "", p.draws.size());
        for (const DrawRec &d : p.draws)
        {
            const PipeKey &k = d.pipe->key;
            int black = 0;
            for (uint32_t i = 0; i < d.numFsTex; ++i)
                black += d.fsTex[i].texture == G->black || d.fsTex[i].texture == G->blackInt;
            std::fprintf(stderr,
                         "[gfx] port 6628 trace:   draw prog#%llu prim %u count %u%s, %u attribs, %u textures (%d stand-in black), blend %d (%d %d), mask %x, "
                         "depth %d/%d, cull %d, vp %.0f %.0f %.0f %.0f, scissor %d %d %d %d\n",
                         static_cast<unsigned long long>(k.prog), k.prim, d.count, d.indexed ? " indexed" : "", d.numVb, d.numFsTex, black,
                         k.blend.enable_blend, k.blend.src_color_blendfactor, k.blend.dst_color_blendfactor, k.blend.color_write_mask,
                         k.ds.enable_depth_test, k.ds.enable_depth_write, k.raster.cull_mode, d.vp.x, d.vp.y, d.vp.w, d.vp.h, d.scissor.x, d.scissor.y,
                         d.scissor.w, d.scissor.h);
            // port 6634: which textures the draw reads (OpenGL names; "black" a stand-in, "copy" 6631's), and the start of
            // each stage's loose uniforms as floats (and as ints in brackets where a value looks like one)
            std::string ids;
            for (uint32_t i = 0; i < d.numFsTex; ++i)
            {
                const SDL_GPUTexture *tx = d.fsTex[i].texture;
                std::string nm = tx == G->black ? "black" : tx == G->blackInt ? "black(int)" : "?";
                for (size_t j = 0; j < G->tex.size() && nm == "?"; ++j)
                    if (const Tex *t = G->tex[j].get(); t && (t->t == tx || t->shadow == tx))
                        nm = std::to_string(j) + (t->t == tx ? "" : " copy") + " " + std::to_string(t->w) + "x" + std::to_string(t->h);
                ids += (i ? ", " : "") + nm;
            }
            auto words = [&](uint32_t off, uint32_t len) {
                std::string s;
                for (uint32_t k = 0; off != UINT32_MAX && k < len / 4 && k < 24; ++k)
                {
                    float f;
                    int32_t iv;
                    std::memcpy(&f, p.uniforms.data() + off + k * 4, 4);
                    std::memcpy(&iv, p.uniforms.data() + off + k * 4, 4);
                    char b[48];
                    if (iv != 0 && iv > -65536 && iv < 65536)
                        std::snprintf(b, sizeof b, " [%d]", iv);
                    else
                        std::snprintf(b, sizeof b, " %g", f);
                    s += b;
                }
                return s;
            };
            std::fprintf(stderr, "[gfx] port 6634 trace:     textures: %s; vs uniforms (%u bytes):%s; fs uniforms (%u bytes):%s\n", ids.c_str(), d.vsUniLen,
                         words(d.vsUni, d.vsUniLen).c_str(), d.fsUniLen, words(d.fsUni, d.fsUniLen).c_str());
        }
    }
    ++G->statPasses;
    G->statDraws += p.draws.size();
    G->statStream += p.stream.size() + p.istream.size();
    auto sp = std::make_shared<Pass>(std::move(p));
    later([sp] { playPass(*sp); });
}

// submit what's recorded and wait for it (before reading a picture back)
void finishNow()
{
    closePass();
    later([] {
        if (G->cmd)
        {
            step6640("finish: submit");
            SDL_GPUFence *f = SDL_SubmitGPUCommandBufferAndAcquireFence(G->cmd);
            G->cmd = nullptr;
            if (f)
            {
                step6640("finish: waiting for the GPU (fence)");
                SDL_WaitForGPUFences(G->dev, true, &f, 1);
                SDL_ReleaseGPUFence(G->dev, f);
            }
        }
    });
    drain();
}

// ---------------------------------------------------------------- textures
struct FmtInfo
{
    SDL_GPUTextureFormat fmt;
    int bpp; // bytes per texel on the GPU
    bool depth, isInt;
};
FmtInfo fmtOf(GLenum internalFormat)
{
    switch (internalFormat)
    {
    case GL_R8:
    case GL_RED: return {SDL_GPU_TEXTUREFORMAT_R8_UNORM, 1, false, false};
    case GL_RG8:
    case GL_RG: return {SDL_GPU_TEXTUREFORMAT_R8G8_UNORM, 2, false, false};
    case GL_R8UI: return {SDL_GPU_TEXTUREFORMAT_R8_UNORM, 1, false, true}; // port 6632: R8 0..1 (see ps2x_glgpu_shader.cpp)
    case GL_R32F: return {SDL_GPU_TEXTUREFORMAT_R32_FLOAT, 4, false, false};
    case GL_R16F: return {SDL_GPU_TEXTUREFORMAT_R16_FLOAT, 2, false, false};
    case GL_RGBA16F: return {SDL_GPU_TEXTUREFORMAT_R16G16B16A16_FLOAT, 8, false, false};
    case GL_RGBA32F: return {SDL_GPU_TEXTUREFORMAT_R32G32B32A32_FLOAT, 16, false, false};
    case GL_DEPTH_COMPONENT:
    case GL_DEPTH_COMPONENT16:
    case GL_DEPTH_COMPONENT24:
    case GL_DEPTH_COMPONENT32:
    case GL_DEPTH_COMPONENT32F:
    case GL_DEPTH24_STENCIL8:
    case GL_DEPTH_STENCIL: return {G->depthFmt, 4, true, false};
    default: return {SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, 4, false, false}; // RGBA8, RGB8, 565, 5551, 4444: as RGBA8
    }
}

int levelsFor(int w, int h)
{
    int n = 1;
    while ((w >> n) > 0 || (h >> n) > 0)
        ++n;
    return n;
}

void makeTexture(Tex &t, GLenum internalFormat, int w, int h, int levels, int layers9951 = 0)
{
    if (t.t)
    {
        closePass();
        releaseLater(t.t);
        t.t = nullptr;
    }
    releaseLater(t.shadow); // port 6631 (made again at the new size / format when needed)
    t.shadow = nullptr;
    FmtInfo fi = fmtOf(internalFormat);
    if (t.swizzleGray && !fi.depth)
        fi = {SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, 4, false, false};
    SDL_GPUTextureCreateInfo ci{};
    ci.type = layers9951 > 0 ? SDL_GPU_TEXTURETYPE_2D_ARRAY : SDL_GPU_TEXTURETYPE_2D; // (port 9951)
    ci.format = fi.fmt;
    ci.width = static_cast<Uint32>(std::max(w, 1));
    ci.height = static_cast<Uint32>(std::max(h, 1));
    ci.layer_count_or_depth = static_cast<Uint32>(layers9951 > 0 ? layers9951 : 1);
    ci.num_levels = static_cast<Uint32>(levels);
    ci.sample_count = SDL_GPU_SAMPLECOUNT_1;
    if (fi.depth)
        ci.usage = SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER;
    else
        ci.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER | (fi.isInt ? 0 : SDL_GPU_TEXTUREUSAGE_COLOR_TARGET);
    t.t = SDL_CreateGPUTexture(G->dev, &ci);
    if (!t.t)
        std::fprintf(stderr, "[gfx] port 6621: texture %dx%d not made: %s\n", w, h, SDL_GetError());
    t.fmt = fi.fmt;
    t.w = w;
    t.h = h;
    t.layers9951 = layers9951;
    t.levels = levels;
    t.definedLevels = 0;
    t.internalFormat = internalFormat;
    t.depth = fi.depth;
    t.isInt = fi.isInt;
}

// the caller's pixels (format / type as OpenGL takes them) -> the texture's GPU layout, rows packed
std::vector<uint8_t> convertIn(const Tex &t, int w, int h, GLenum format, GLenum type, const void *pixels)
{
    std::vector<uint8_t> out;
    const FmtInfo fi = fmtOf(t.internalFormat);
    const int outBpp = t.swizzleGray ? 4 : fi.bpp;
    out.resize(static_cast<size_t>(w) * h * outBpp);
    if (!pixels)
        return out;
    int comps = 4;
    switch (format)
    {
    case GL_RED:
    case GL_RED_INTEGER:
    case GL_DEPTH_COMPONENT: comps = 1; break;
    case GL_RG: comps = 2; break;
    case GL_RGB: comps = 3; break;
    default: comps = 4; break;
    }
    int srcBpp;
    switch (type)
    {
    case GL_FLOAT: srcBpp = 4 * comps; break;
    case GL_HALF_FLOAT: srcBpp = 2 * comps; break;
    case GL_UNSIGNED_SHORT_5_6_5:
    case GL_UNSIGNED_SHORT_5_5_5_1:
    case GL_UNSIGNED_SHORT_4_4_4_4: srcBpp = 2; break;
    default: srcBpp = comps; break;
    }
    const int rowLen = G->unpackRowLength > 0 ? G->unpackRowLength : w;
    size_t srcPitch = static_cast<size_t>(rowLen) * srcBpp;
    const size_t a = static_cast<size_t>(std::max(1, G->unpackAlign));
    srcPitch = (srcPitch + a - 1) / a * a;
    const auto *src = static_cast<const uint8_t *>(pixels);
    for (int y = 0; y < h; ++y)
    {
        const uint8_t *s = src + y * srcPitch;
        uint8_t *d = out.data() + static_cast<size_t>(y) * w * outBpp;
        if (t.swizzleGray) // (r) or (r, g) -> (r, r, r, 1) or (r, r, r, g)
        {
            for (int x = 0; x < w; ++x)
            {
                const uint8_t g = s[x * comps], al = comps >= 2 ? s[x * comps + 1] : 255;
                d[x * 4] = d[x * 4 + 1] = d[x * 4 + 2] = g;
                d[x * 4 + 3] = al;
            }
            continue;
        }
        if (fi.fmt == SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM && type != GL_UNSIGNED_BYTE)
        {
            for (int x = 0; x < w; ++x)
            {
                const uint16_t v = static_cast<uint16_t>(s[x * 2] | (s[x * 2 + 1] << 8));
                uint8_t *o = d + x * 4;
                if (type == GL_UNSIGNED_SHORT_5_6_5)
                {
                    o[0] = static_cast<uint8_t>(((v >> 11) & 31) * 255 / 31);
                    o[1] = static_cast<uint8_t>(((v >> 5) & 63) * 255 / 63);
                    o[2] = static_cast<uint8_t>((v & 31) * 255 / 31);
                    o[3] = 255;
                }
                else if (type == GL_UNSIGNED_SHORT_5_5_5_1)
                {
                    o[0] = static_cast<uint8_t>(((v >> 11) & 31) * 255 / 31);
                    o[1] = static_cast<uint8_t>(((v >> 6) & 31) * 255 / 31);
                    o[2] = static_cast<uint8_t>(((v >> 1) & 31) * 255 / 31);
                    o[3] = (v & 1) ? 255 : 0;
                }
                else if (type == GL_UNSIGNED_SHORT_4_4_4_4)
                {
                    o[0] = static_cast<uint8_t>(((v >> 12) & 15) * 17);
                    o[1] = static_cast<uint8_t>(((v >> 8) & 15) * 17);
                    o[2] = static_cast<uint8_t>(((v >> 4) & 15) * 17);
                    o[3] = static_cast<uint8_t>((v & 15) * 17);
                }
                else
                    warnOnce("texture data type for an RGBA8 texture");
            }
            continue;
        }
        if (fi.fmt == SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM && comps == 3)
        {
            for (int x = 0; x < w; ++x)
            {
                d[x * 4] = s[x * 3];
                d[x * 4 + 1] = s[x * 3 + 1];
                d[x * 4 + 2] = s[x * 3 + 2];
                d[x * 4 + 3] = 255;
            }
            continue;
        }
        std::memcpy(d, s, static_cast<size_t>(w) * std::min(srcBpp, outBpp));
    }
    return out;
}

void uploadTexture(Tex &t, int level, int x, int y, int w, int h, const std::vector<uint8_t> &data)
{
    if (!t.t || w <= 0 || h <= 0)
        return;
    SDL_GPUTransferBufferCreateInfo ti{};
    ti.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
    ti.size = static_cast<Uint32>(data.size());
    SDL_GPUTransferBuffer *tb = SDL_CreateGPUTransferBuffer(G->dev, &ti);
    void *m = SDL_MapGPUTransferBuffer(G->dev, tb, false);
    std::memcpy(m, data.data(), data.size());
    SDL_UnmapGPUTransferBuffer(G->dev, tb);
    SDL_GPUTextureRegion dst{};
    dst.texture = t.t;
    dst.mip_level = static_cast<Uint32>(level);
    dst.x = static_cast<Uint32>(x);
    dst.y = static_cast<Uint32>(y);
    dst.w = static_cast<Uint32>(w);
    dst.h = static_cast<Uint32>(h);
    dst.d = 1;
    // port 6623: a texture the open pass hasn't drawn with or into yet: its texels go in before that pass's draws (no
    // new pass for it); else the pass is closed first and the upload goes after it
    Pass &p = G->pass;
    if (p.open && t.usedInPass != G->passSerial && p.color != t.t && p.depth != t.t)
    {
        p.texUploads.push_back({tb, dst});
        return;
    }
    closePass();
    later([tb, dst] {
        SDL_GPUCopyPass *cp = SDL_BeginGPUCopyPass(cmd());
        SDL_GPUTextureTransferInfo src{tb, 0, dst.w, dst.h};
        SDL_UploadToGPUTexture(cp, &src, &dst, false);
        SDL_EndGPUCopyPass(cp);
        SDL_ReleaseGPUTransferBuffer(G->dev, tb);
    });
}

SDL_GPUSampler *samplerFor(const Tex &t)
{
    const bool mip = t.minF == GL_NEAREST_MIPMAP_NEAREST || t.minF == GL_LINEAR_MIPMAP_NEAREST || t.minF == GL_NEAREST_MIPMAP_LINEAR ||
                     t.minF == GL_LINEAR_MIPMAP_LINEAR;
    const int maxLod = mip ? std::max(0, std::min(t.definedLevels, t.maxLevel + 1) - 1) : 0;
    const uint64_t key = (static_cast<uint64_t>(t.minF) << 40) ^ (static_cast<uint64_t>(t.magF) << 24) ^ (static_cast<uint64_t>(t.wrapS) << 8) ^
                         (static_cast<uint64_t>(t.wrapT) << 52) ^ static_cast<uint64_t>(maxLod) ^ (t.isInt ? (1ull << 63) : 0);
    auto it = G->samplers.find(key);
    if (it != G->samplers.end())
        return it->second;
    auto wrap = [](GLint w) {
        return w == GL_CLAMP_TO_EDGE ? SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE
               : w == GL_MIRRORED_REPEAT ? SDL_GPU_SAMPLERADDRESSMODE_MIRRORED_REPEAT
                                         : SDL_GPU_SAMPLERADDRESSMODE_REPEAT;
    };
    SDL_GPUSamplerCreateInfo ci{};
    const bool linMin = !t.isInt && (t.minF == GL_LINEAR || t.minF == GL_LINEAR_MIPMAP_NEAREST || t.minF == GL_LINEAR_MIPMAP_LINEAR);
    ci.min_filter = linMin ? SDL_GPU_FILTER_LINEAR : SDL_GPU_FILTER_NEAREST;
    ci.mag_filter = (!t.isInt && t.magF == GL_LINEAR) ? SDL_GPU_FILTER_LINEAR : SDL_GPU_FILTER_NEAREST;
    ci.mipmap_mode = (!t.isInt && (t.minF == GL_NEAREST_MIPMAP_LINEAR || t.minF == GL_LINEAR_MIPMAP_LINEAR)) ? SDL_GPU_SAMPLERMIPMAPMODE_LINEAR
                                                                                                          : SDL_GPU_SAMPLERMIPMAPMODE_NEAREST;
    ci.address_mode_u = wrap(t.wrapS);
    ci.address_mode_v = wrap(t.wrapT);
    ci.address_mode_w = SDL_GPU_SAMPLERADDRESSMODE_REPEAT;
    ci.min_lod = 0;
    ci.max_lod = static_cast<float>(maxLod);
    SDL_GPUSampler *s = SDL_CreateGPUSampler(G->dev, &ci);
    G->samplers[key] = s;
    return s;
}

// ---------------------------------------------------------------- blend / depth enums
SDL_GPUBlendFactor bf(GLenum f)
{
    switch (f)
    {
    case GL_ZERO: return SDL_GPU_BLENDFACTOR_ZERO;
    case GL_ONE: return SDL_GPU_BLENDFACTOR_ONE;
    case GL_SRC_COLOR: return SDL_GPU_BLENDFACTOR_SRC_COLOR;
    case GL_ONE_MINUS_SRC_COLOR: return SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_COLOR;
    case GL_DST_COLOR: return SDL_GPU_BLENDFACTOR_DST_COLOR;
    case GL_ONE_MINUS_DST_COLOR: return SDL_GPU_BLENDFACTOR_ONE_MINUS_DST_COLOR;
    case GL_SRC_ALPHA: return SDL_GPU_BLENDFACTOR_SRC_ALPHA;
    case GL_ONE_MINUS_SRC_ALPHA: return SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA;
    case GL_DST_ALPHA: return SDL_GPU_BLENDFACTOR_DST_ALPHA;
    case GL_ONE_MINUS_DST_ALPHA: return SDL_GPU_BLENDFACTOR_ONE_MINUS_DST_ALPHA;
    case GL_CONSTANT_COLOR: return SDL_GPU_BLENDFACTOR_CONSTANT_COLOR;
    case GL_ONE_MINUS_CONSTANT_COLOR: return SDL_GPU_BLENDFACTOR_ONE_MINUS_CONSTANT_COLOR;
    case GL_SRC_ALPHA_SATURATE: return SDL_GPU_BLENDFACTOR_SRC_ALPHA_SATURATE;
    default: warnOnce("blend factor"); return SDL_GPU_BLENDFACTOR_ONE;
    }
}
SDL_GPUBlendOp bop(GLenum e)
{
    switch (e)
    {
    case GL_FUNC_SUBTRACT: return SDL_GPU_BLENDOP_SUBTRACT;
    case GL_FUNC_REVERSE_SUBTRACT: return SDL_GPU_BLENDOP_REVERSE_SUBTRACT;
    case GL_MIN: return SDL_GPU_BLENDOP_MIN;
    case GL_MAX: return SDL_GPU_BLENDOP_MAX;
    default: return SDL_GPU_BLENDOP_ADD;
    }
}
SDL_GPUCompareOp cmpOp(GLenum f)
{
    switch (f)
    {
    case GL_NEVER: return SDL_GPU_COMPAREOP_NEVER;
    case GL_LESS: return SDL_GPU_COMPAREOP_LESS;
    case GL_EQUAL: return SDL_GPU_COMPAREOP_EQUAL;
    case GL_LEQUAL: return SDL_GPU_COMPAREOP_LESS_OR_EQUAL;
    case GL_GREATER: return SDL_GPU_COMPAREOP_GREATER;
    case GL_NOTEQUAL: return SDL_GPU_COMPAREOP_NOT_EQUAL;
    case GL_GEQUAL: return SDL_GPU_COMPAREOP_GREATER_OR_EQUAL;
    default: return SDL_GPU_COMPAREOP_ALWAYS;
    }
}
SDL_GPUStencilOp stOp(GLenum o)
{
    switch (o)
    {
    case GL_ZERO: return SDL_GPU_STENCILOP_ZERO;
    case GL_REPLACE: return SDL_GPU_STENCILOP_REPLACE;
    case GL_INCR: return SDL_GPU_STENCILOP_INCREMENT_AND_CLAMP;
    case GL_DECR: return SDL_GPU_STENCILOP_DECREMENT_AND_CLAMP;
    case GL_INVERT: return SDL_GPU_STENCILOP_INVERT;
    case GL_INCR_WRAP: return SDL_GPU_STENCILOP_INCREMENT_AND_WRAP;
    case GL_DECR_WRAP: return SDL_GPU_STENCILOP_DECREMENT_AND_WRAP;
    default: return SDL_GPU_STENCILOP_KEEP;
    }
}

SDL_GPUVertexElementFormat vertexFormat(const Attrib &a)
{
    switch (a.type)
    {
    case GL_FLOAT:
        return a.size == 1 ? SDL_GPU_VERTEXELEMENTFORMAT_FLOAT
               : a.size == 2 ? SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2
               : a.size == 3 ? SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3
                             : SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4;
    case GL_UNSIGNED_BYTE:
        if (a.size == 2)
            return a.normalized ? SDL_GPU_VERTEXELEMENTFORMAT_UBYTE2_NORM : SDL_GPU_VERTEXELEMENTFORMAT_UBYTE2;
        return a.normalized ? SDL_GPU_VERTEXELEMENTFORMAT_UBYTE4_NORM : SDL_GPU_VERTEXELEMENTFORMAT_UBYTE4;
    case GL_BYTE:
        if (a.size == 2)
            return a.normalized ? SDL_GPU_VERTEXELEMENTFORMAT_BYTE2_NORM : SDL_GPU_VERTEXELEMENTFORMAT_BYTE2;
        return a.normalized ? SDL_GPU_VERTEXELEMENTFORMAT_BYTE4_NORM : SDL_GPU_VERTEXELEMENTFORMAT_BYTE4;
    case GL_UNSIGNED_SHORT:
        if (a.size == 2)
            return a.normalized ? SDL_GPU_VERTEXELEMENTFORMAT_USHORT2_NORM : SDL_GPU_VERTEXELEMENTFORMAT_USHORT2;
        return a.normalized ? SDL_GPU_VERTEXELEMENTFORMAT_USHORT4_NORM : SDL_GPU_VERTEXELEMENTFORMAT_USHORT4;
    case GL_SHORT:
        if (a.size == 2)
            return a.normalized ? SDL_GPU_VERTEXELEMENTFORMAT_SHORT2_NORM : SDL_GPU_VERTEXELEMENTFORMAT_SHORT2;
        return a.normalized ? SDL_GPU_VERTEXELEMENTFORMAT_SHORT4_NORM : SDL_GPU_VERTEXELEMENTFORMAT_SHORT4;
    case GL_HALF_FLOAT: return a.size == 2 ? SDL_GPU_VERTEXELEMENTFORMAT_HALF2 : SDL_GPU_VERTEXELEMENTFORMAT_HALF4;
    default: warnOnce("vertex attribute type"); return SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4;
    }
}
int typeSize(GLenum t)
{
    switch (t)
    {
    case GL_FLOAT:
    case GL_INT:
    case GL_UNSIGNED_INT: return 4;
    case GL_SHORT:
    case GL_UNSIGNED_SHORT:
    case GL_HALF_FLOAT: return 2;
    default: return 1;
    }
}

// ---------------------------------------------------------------- a draw
bool linkProgramNow(Prog &p);

// port 6631: a draw that reads the texture it draws into (the game's GS blending reads the picture under it, its depth
// effects the depth they test against; OpenGL gives the texture as it was, with glTextureBarrier between). A GPU can't
// read a texture inside the pass that draws into it: software Vulkan forgives it, a real GPU doesn't (the black picture
// on the Ally's AMD chip with librw on Vulkan; DirectX 12 never got a frame out). So the pass so far is ended, the
// texture copied, and the draw reads the copy; the copy is used again while nothing new was drawn into the texture.
// PS2X_6631_OFF=1: read as before
bool feedbackOn()
{
    static const bool on = [] { const char *e = std::getenv("PS2X_6631_OFF"); return !(e && e[0] == '1'); }();
    return on;
}
void snapshotTex(Tex &t)
{
    const bool reuse = t.shadow && t.shadowW == t.w && t.shadowH == t.h && G->pass.open && t.shadowPass == G->passSerial &&
                       G->pass.draws.size() == t.shadowDraws && !G->pass.clearColor && !G->pass.clearDepth && !G->pass.clearStencil;
    if (reuse)
        return;
    closePass();
    if (!t.shadow || t.shadowW != t.w || t.shadowH != t.h)
    {
        releaseLater(t.shadow);
        SDL_GPUTextureCreateInfo ci{};
        ci.type = SDL_GPU_TEXTURETYPE_2D;
        ci.format = t.fmt;
        ci.width = static_cast<Uint32>(std::max(t.w, 1));
        ci.height = static_cast<Uint32>(std::max(t.h, 1));
        ci.layer_count_or_depth = 1;
        ci.num_levels = 1;
        ci.sample_count = SDL_GPU_SAMPLECOUNT_1;
        ci.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER | (t.depth ? SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET : SDL_GPU_TEXTUREUSAGE_COLOR_TARGET);
        t.shadow = SDL_CreateGPUTexture(G->dev, &ci);
        t.shadowW = t.w;
        t.shadowH = t.h;
        static bool said = false;
        if (!said)
        {
            said = true;
            std::fprintf(stderr, "[gfx] port 6631: a draw reads the texture it draws into: it reads a copy made just before (%dx%d)\n", t.w, t.h);
        }
    }
    if (t.shadow)
    {
        SDL_GPUTexture *src = t.t, *dst = t.shadow;
        const Uint32 w = static_cast<Uint32>(std::max(t.w, 1)), h = static_cast<Uint32>(std::max(t.h, 1));
        later([src, dst, w, h] {
            PS2X_ZONE("copy of a texture drawn into");
            SDL_GPUCopyPass *cp = SDL_BeginGPUCopyPass(cmd());
            SDL_GPUTextureLocation s{};
            s.texture = src;
            SDL_GPUTextureLocation d{};
            d.texture = dst;
            SDL_CopyGPUTextureToTexture(cp, &s, &d, w, h, 1, false);
            SDL_EndGPUCopyPass(cp);
        });
    }
    passFor(G->drawFbo); // (the pass goes on, loading what was drawn)
    t.shadowPass = G->passSerial;
    t.shadowDraws = 0;
}

void recordDraw(GLenum mode, GLint first, GLsizei count, bool indexed, GLenum indexType, uintptr_t indexOffset)
{
    if (count <= 0)
        { skipDraw(0); return; }
    Prog *pr = getObj(G->prog, G->program);
    if (!pr || !pr->linked || !pr->vs || !pr->fs)
        { skipDraw(1); return; }
    SDL_GPUPrimitiveType prim;
    switch (mode)
    {
    case GL_TRIANGLES: prim = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST; break;
    case GL_TRIANGLE_STRIP: prim = SDL_GPU_PRIMITIVETYPE_TRIANGLESTRIP; break;
    case GL_LINES: prim = SDL_GPU_PRIMITIVETYPE_LINELIST; break;
    case GL_LINE_STRIP: prim = SDL_GPU_PRIMITIVETYPE_LINESTRIP; break;
    case GL_POINTS: prim = SDL_GPU_PRIMITIVETYPE_POINTLIST; break;
    default: warnOnce("draw mode (line loops)"); { skipDraw(2); return; }
    }
    // port 6631: textures it reads that it also draws into: copied first (see snapshotTex)
    SDL_GPUTexture *fbColor = nullptr, *fbDepth = nullptr;
    if (feedbackOn())
    {
        const TargetInfo tgt = targetOf(G->drawFbo);
        fbColor = tgt.color;
        fbDepth = tgt.depth;
        for (const std::vector<int> *units : {&pr->vsSamplerUnit, &pr->fsSamplerUnit})
            for (int u : *units)
                if (Tex *t = getObj(G->tex, G->unitTex[std::clamp(u, 0, kUnits - 1)]); t && t->t && (t->t == fbColor || t->t == fbDepth))
                {
                    snapshotTex(*t);
                    if (tracing())
                        std::fprintf(stderr, "[gfx] port 6631 trace:   the next draw reads its own target (a copy, %dx%d)\n", t->w, t->h);
                }
    }
    Pass *pass = &passFor(G->drawFbo);
    if (pass->w <= 0)
        { skipDraw(3); return; }
    Vao &va = curVao();
    // the buffers this draw reads: their new bytes go on the GPU before the pass. Port 6624: a buffer changed again
    // after this pass drew from it becomes a stream buffer (no new pass for it)
    auto prepare = [&](GLuint id, bool asIndex) -> Buf * {
        Buf *b = getObj(G->buf, id);
        if (!b)
            return nullptr;
        // port 6657: a stream buffer goes back to its GPU copy at the first draw of a later pass (its bytes changed since
        // put there in one go, as any buffer's). It stayed a stream for good: a buffer once changed after a draw (librw's
        // level geometry, at a load) had every draw's vertices copied out each frame from then on: the Ally's Vulkan
        // streamed 7 MB a frame for 79 draws, copied twice on the CPU (6654's Tracy: 2.4 ms of the render thread)
        if (b->stream && b->gpu && b->usedInPass != G->passSerial)
            b->stream = false;
        if (!b->stream && (b->dirtyHi > b->dirtyLo || !b->gpu || b->gpuIndex != asIndex)) // (6636: or used the other way now)
        {
            if (b->usedInPass == G->passSerial && b->gpu)
                b->stream = true;
            else
            {
                if (b->gpu && b->gpuIndex != asIndex) // port 6636: all of it on the new copy
                {
                    b->dirtyLo = 0;
                    b->dirtyHi = b->data.size();
                }
                ensureGpuBuffer(*b, asIndex);
                pass = &passFor(G->drawFbo); // (a new one if growing the buffer closed it)
                if (b->dirtyHi > b->dirtyLo)
                {
                    const size_t lo = b->dirtyLo, hi = std::min(b->dirtyHi, b->data.size());
                    if (hi > lo)
                    {
                        const uint32_t at = static_cast<uint32_t>(pass->uploadBytes.size());
                        pass->uploadBytes.insert(pass->uploadBytes.end(), b->data.begin() + lo, b->data.begin() + hi);
                        pass->uploads.push_back({b->gpu, static_cast<uint32_t>(lo), at, static_cast<uint32_t>(hi - lo)});
                    }
                }
            }
        }
        // (port 6657: a stream buffer's changed bytes stay marked, for its GPU copy when it goes back to it)
        b->usedInPass = G->passSerial;
        return b;
    };
    auto streamAppend = [&](const uint8_t *src, size_t len, size_t align, bool index = false) -> uint32_t {
        std::vector<uint8_t> &st = index ? pass->istream : pass->stream; // (port 6636: indices in their own)
        const size_t at = (st.size() + align - 1) / align * align;
        st.resize(at + len);
        if (len)
            std::memcpy(st.data() + at, src, len);
        return static_cast<uint32_t>(at);
    };
    PipeKey key{};
    std::memset(static_cast<void *>(&key), 0, sizeof key);
    key.prog = pr->serial;
    key.prim = prim;
    DrawRec d{};
    // index data first (a stream of vertices needs the range the indices use)
    Buf *ib = nullptr;
    uint32_t isz = 2;
    if (indexed)
    {
        ib = prepare(va.elementBuffer, true);
        if (!ib)
            { skipDraw(4); return; }
        if (indexType == GL_UNSIGNED_BYTE)
        {
            warnOnce("8-bit indices");
            { skipDraw(5); return; }
        }
        isz = indexType == GL_UNSIGNED_INT ? 4 : 2;
        if (indexOffset + static_cast<size_t>(count) * isz > ib->data.size())
            { skipDraw(6); return; }
    }
    struct Bound
    {
        Buf *b;
        const Attrib *a;
        int loc;
    } bound[kAttribs] = {};
    bool anyStream = false;
    for (const auto &[name, loc] : pr->p.inputs)
    {
        if (loc < 0 || loc >= kAttribs || key.numAttrs >= kAttribs)
            continue;
        const Attrib &a = va.a[loc];
        const uint32_t slot = key.numBuffers++;
        key.numAttrs++;
        Buf *b = (a.enabled && a.buffer) ? prepare(a.buffer, false) : nullptr;
        bound[slot] = {b, &a, loc};
        if (b && b->stream)
            anyStream = true;
        key.attrs[slot].location = static_cast<Uint32>(loc);
    }
    // the vertex range read (only needed with a stream buffer): its first vertex becomes vertex 0
    uint32_t vmin = 0, vmax = 0;
    if (anyStream)
    {
        if (indexed)
        {
            const uint8_t *ix = ib->data.data() + indexOffset;
            vmin = UINT32_MAX;
            for (GLsizei i = 0; i < count; ++i)
            {
                uint32_t v;
                if (isz == 4)
                    std::memcpy(&v, ix + static_cast<size_t>(i) * 4, 4);
                else
                {
                    uint16_t v16;
                    std::memcpy(&v16, ix + static_cast<size_t>(i) * 2, 2);
                    v = v16;
                }
                vmin = std::min(vmin, v);
                vmax = std::max(vmax, v);
            }
        }
        else
        {
            vmin = static_cast<uint32_t>(std::max(first, 0));
            vmax = vmin + static_cast<uint32_t>(count) - 1;
        }
    }
    // vertex inputs (each attribute its own binding)
    struct StreamGroup // port 6658: a stream buffer's vertices copied once per stride
    {
        Buf *b;
        uint32_t pitch;
        size_t lo, hi;
        uint32_t at;
    } groups[kAttribs];
    uint32_t numGroups = 0;
    for (uint32_t slot = 0; slot < key.numBuffers; ++slot)
    {
        const Attrib &a = *bound[slot].a;
        Buf *b = bound[slot].b;
        SDL_GPUVertexBufferDescription &bd = key.bufs[slot];
        SDL_GPUVertexAttribute &at = key.attrs[slot];
        bd.slot = slot;
        bd.input_rate = SDL_GPU_VERTEXINPUTRATE_VERTEX;
        at.buffer_slot = slot;
        at.offset = 0;
        if (b)
        {
            at.format = vertexFormat(a);
            const uint32_t elem = static_cast<uint32_t>(a.size * typeSize(a.type));
            bd.pitch = static_cast<Uint32>(a.stride ? a.stride : elem);
            const size_t start = a.offset + static_cast<size_t>(vmin) * bd.pitch;
            if (b->stream)
            {
                // this draw's vertices copied out (the attribute's bytes from vertex vmin to vmax). Port 6658: once for
                // all the attributes of one buffer with the same stride (interleaved vertices: position, normal, colour,
                // uv were each copied whole, 4-5 times the bytes; the Ally's Vulkan streamed 7 MB a frame for 79 draws)
                const size_t len = static_cast<size_t>(vmax - vmin) * bd.pitch + elem;
                if (start + len > b->data.size())
                    { skipDraw(7); return; }
                StreamGroup *g = nullptr;
                for (uint32_t i = 0; i < numGroups && !g; ++i)
                    if (groups[i].b == b && groups[i].pitch == bd.pitch)
                        g = &groups[i];
                if (!g) // (the group's span over all its attributes, worked out once)
                {
                    g = &groups[numGroups++];
                    *g = {b, bd.pitch, SIZE_MAX, 0, 0};
                    for (uint32_t s2 = slot; s2 < key.numBuffers; ++s2)
                    {
                        const Attrib &a2 = *bound[s2].a;
                        if (bound[s2].b != b || static_cast<uint32_t>(a2.stride ? a2.stride : a2.size * typeSize(a2.type)) != bd.pitch)
                            continue;
                        const size_t st2 = a2.offset + static_cast<size_t>(vmin) * bd.pitch;
                        g->lo = std::min(g->lo, st2);
                        g->hi = std::max(g->hi, st2 + static_cast<size_t>(vmax - vmin) * bd.pitch + static_cast<size_t>(a2.size * typeSize(a2.type)));
                    }
                    if (g->hi > b->data.size() || g->lo > start)
                        { skipDraw(7); return; }
                    g->at = streamAppend(b->data.data() + g->lo, g->hi - g->lo, 16);
                }
                d.vb[slot] = {nullptr, static_cast<Uint32>(g->at + (start - g->lo))};
            }
            else
                d.vb[slot] = {b->gpu, static_cast<Uint32>(start)};
        }
        else // (its constant value: one vec4 read by every vertex)
        {
            at.format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4;
            bd.pitch = 0;
            d.vb[slot] = {nullptr, streamAppend(reinterpret_cast<const uint8_t *>(G->generic[bound[slot].loc]), 16, 16)};
        }
    }
    d.numVb = key.numBuffers;
    if (indexed)
    {
        d.indexed = true;
        d.indexSize = isz == 4 ? SDL_GPU_INDEXELEMENTSIZE_32BIT : SDL_GPU_INDEXELEMENTSIZE_16BIT;
        if (ib->stream)
        {
            d.ib = {nullptr, streamAppend(ib->data.data() + indexOffset, static_cast<size_t>(count) * isz, 16, true)};
            d.first = 0;
        }
        else
        {
            d.ib = {ib->gpu, 0};
            d.first = static_cast<Uint32>(indexOffset / isz);
        }
        d.vertexOffset = -static_cast<int32_t>(vmin);
    }
    else
        d.first = static_cast<Uint32>(first) - vmin;
    d.count = static_cast<Uint32>(count);
    // the state
    const bool hasColor = pass->color != nullptr, hasDepth = pass->depth != nullptr;
    key.hasColor = hasColor;
    key.hasDepth = hasDepth;
    key.colorFmt = pass->colorFmt;
    key.depthFmt = pass->depthFmt;
    SDL_GPUColorTargetBlendState &bs = key.blend;
    bs.enable_blend = G->blend;
    if (G->blend)
    {
        bs.src_color_blendfactor = bf(G->srcRGB);
        bs.dst_color_blendfactor = bf(G->dstRGB);
        bs.src_alpha_blendfactor = bf(G->srcA);
        bs.dst_alpha_blendfactor = bf(G->dstA);
        bs.color_blend_op = bop(G->eqRGB);
        bs.alpha_blend_op = bop(G->eqA);
    }
    bs.enable_color_write_mask = true;
    bs.color_write_mask = static_cast<SDL_GPUColorComponentFlags>((G->colorMask[0] ? SDL_GPU_COLORCOMPONENT_R : 0) |
                                                                  (G->colorMask[1] ? SDL_GPU_COLORCOMPONENT_G : 0) |
                                                                  (G->colorMask[2] ? SDL_GPU_COLORCOMPONENT_B : 0) |
                                                                  (G->colorMask[3] ? SDL_GPU_COLORCOMPONENT_A : 0));
    SDL_GPURasterizerState &rs = key.raster;
    rs.fill_mode = SDL_GPU_FILLMODE_FILL;
    rs.cull_mode = !G->cull ? SDL_GPU_CULLMODE_NONE : G->cullFace == GL_FRONT ? SDL_GPU_CULLMODE_FRONT : G->cullFace == GL_BACK ? SDL_GPU_CULLMODE_BACK : SDL_GPU_CULLMODE_NONE;
    if (G->cull && G->cullFace == GL_FRONT_AND_BACK)
        { skipDraw(8); return; } // (nothing drawn)
    // (the vertex shaders turn y over for SDL_GPU's upside-down viewport, which turns the winding over too)
    rs.front_face = G->frontFace == GL_CW ? SDL_GPU_FRONTFACE_COUNTER_CLOCKWISE : SDL_GPU_FRONTFACE_CLOCKWISE;
    rs.enable_depth_clip = true;
    if (G->polyOffsetFill && hasDepth)
    {
        rs.enable_depth_bias = true;
        rs.depth_bias_constant_factor = G->polyUnits;
        rs.depth_bias_slope_factor = G->polyFactor;
    }
    SDL_GPUDepthStencilState &ds = key.ds;
    if (hasDepth)
    {
        ds.enable_depth_test = G->depthTest;
        ds.enable_depth_write = G->depthTest && G->depthMask;
        ds.compare_op = G->depthTest ? cmpOp(G->depthFunc) : SDL_GPU_COMPAREOP_ALWAYS;
        if (G->stencilTest)
        {
            ds.enable_stencil_test = true;
            SDL_GPUStencilOpState so{stOp(G->stFail), stOp(G->stZPass), stOp(G->stZFail), cmpOp(G->stFunc)};
            ds.front_stencil_state = ds.back_stencil_state = so;
            ds.compare_mask = static_cast<Uint8>(G->stMask);
            ds.write_mask = static_cast<Uint8>(G->stWrite);
            d.stencilRef = static_cast<uint8_t>(G->stRef);
        }
    }
    // port 6655: the last draw's slot when the state is the same (most draws), else looked up by a hash of the key
    // (was a string of the whole key made and hashed for every draw)
    if (G->lastPipe && std::memcmp(&G->lastPipe->key, &key, sizeof key) == 0)
        d.pipe = G->lastPipe;
    else
    {
        uint64_t h = 1469598103934665603ull;
        {
            const uint64_t *w = reinterpret_cast<const uint64_t *>(&key);
            for (size_t i = 0; i < sizeof key / 8; ++i)
                h = (h ^ w[i]) * 1099511628211ull;
        }
        PipeSlot *found = nullptr;
        auto range = G->pipeIndex.equal_range(h);
        for (auto r = range.first; r != range.second && !found; ++r)
            if (std::memcmp(&r->second->key, &key, sizeof key) == 0)
                found = r->second;
        if (!found)
        {
            auto slot = std::make_unique<PipeSlot>();
            slot->key = key;
            slot->vs = pr->vs;
            slot->fs = pr->fs;
            slot->prim = prim;
            found = slot.get();
            G->pipeIndex.emplace(h, found);
            G->pipes.emplace(std::string(reinterpret_cast<const char *>(&key), sizeof key), std::move(slot));
        }
        d.pipe = found;
        G->lastPipe = found;
    }
    // textures
    auto bindTex = [&](const std::vector<int> &units, const std::vector<bool> &isInt, SDL_GPUTextureSamplerBinding *out, uint32_t &n,
                       const std::vector<int> &sizeAt, std::vector<uint8_t> &blk, uint64_t &gen, const std::vector<bool> &isArr9951) {
        n = static_cast<uint32_t>(units.size());
        for (uint32_t i = 0; i < n; ++i)
        {
            Tex *t = getObj(G->tex, G->unitTex[std::clamp(units[i], 0, kUnits - 1)]);
            const bool wantInt = i < isInt.size() && isInt[i];
            const bool wantArr9951 = i < isArr9951.size() && isArr9951[i]; // port 9951: an array slot takes arrays only (and the reverse)
            if (t && (t->layers9951 > 0) != wantArr9951)
                t = nullptr;
            if (wantArr9951 && !t)
            {
                static Tex dummyArr;
                dummyArr.minF = dummyArr.magF = GL_NEAREST;
                out[i] = {G->blackArr9951 ? G->blackArr9951 : G->black, samplerFor(dummyArr)};
                continue;
            }
            if (i < sizeAt.size() && sizeAt[i] >= 0 && static_cast<size_t>(sizeAt[i]) + 16 <= blk.size()) // port 6651: its size
            {
                const bool real = t && t->t && t->definedLevels > 0 && t->isInt == wantInt;
                const float w = real ? static_cast<float>(std::max(t->w, 1)) : 1.0f, h = real ? static_cast<float>(std::max(t->h, 1)) : 1.0f;
                const float v[4] = {w, h, 1.0f / w, 1.0f / h};
                if (std::memcmp(blk.data() + sizeAt[i], v, sizeof v) != 0)
                {
                    std::memcpy(blk.data() + sizeAt[i], v, sizeof v);
                    ++gen; // port 6655
                }
            }
            if (t && t->t && t->definedLevels > 0 && t->isInt == wantInt)
            {
                const bool own = t->shadow && (t->t == fbColor || t->t == fbDepth); // port 6631: its copy
                out[i] = {own ? t->shadow : t->t, samplerFor(*t)};
                if (!own)
                    t->usedInPass = G->passSerial;
            }
            else
            {
                static Tex dummy;
                dummy.isInt = wantInt;
                dummy.minF = dummy.magF = GL_NEAREST;
                out[i] = {wantInt ? G->blackInt : G->black, samplerFor(dummy)};
            }
        }
    };
    bindTex(pr->vsSamplerUnit, pr->p.vs.samplerIsInt, d.vsTex, d.numVsTex, pr->vsSizeAt6651, pr->vsBlock, pr->vsGen, pr->p.vs.samplerIsArr9951);
    bindTex(pr->fsSamplerUnit, pr->p.fs.samplerIsInt, d.fsTex, d.numFsTex, pr->fsSizeAt6651, pr->fsBlock, pr->fsGen, pr->p.fs.samplerIsArr9951);
    // uniforms (a copy of each stage's block as it is now; port 6655: the pass's last copy when nothing changed since)
    auto snap = [&](const std::vector<uint8_t> &blk, uint32_t &off, uint32_t &len, uint64_t gen, uint64_t &snapPass, uint64_t &snapGen,
                    uint32_t &snapOff) {
        if (blk.empty())
            return;
        len = static_cast<uint32_t>(blk.size());
        if (snapPass == G->passSerial && snapGen == gen && static_cast<size_t>(snapOff) + len <= pass->uniforms.size())
        {
            off = snapOff;
            return;
        }
        off = static_cast<uint32_t>(pass->uniforms.size());
        pass->uniforms.insert(pass->uniforms.end(), blk.begin(), blk.end());
        snapPass = G->passSerial;
        snapGen = gen;
        snapOff = off;
    };
    snap(pr->vsBlock, d.vsUni, d.vsUniLen, pr->vsGen, pr->vsSnapPass, pr->vsSnapGen, pr->vsSnapOff);
    snap(pr->fsBlock, d.fsUni, d.fsUniLen, pr->fsGen, pr->fsSnapPass, pr->fsSnapGen, pr->fsSnapOff);
    if (pr->p.vs.blocks.size() + pr->p.fs.blocks.size() > 0)
        warnOnce("uniform blocks");
    d.vp = {static_cast<float>(G->vp[0]), static_cast<float>(G->vp[1]), static_cast<float>(std::max(G->vp[2], 1)),
            static_cast<float>(std::max(G->vp[3], 1)), 0.0f, 1.0f};
    if (G->scissorTest)
    {
        int x0 = std::clamp(G->sc[0], 0, pass->w), y0 = std::clamp(G->sc[1], 0, pass->h);
        int x1 = std::clamp(G->sc[0] + G->sc[2], 0, pass->w), y1 = std::clamp(G->sc[1] + G->sc[3], 0, pass->h);
        d.scissor = {x0, y0, std::max(0, x1 - x0), std::max(0, y1 - y0)};
        if (d.scissor.w == 0 || d.scissor.h == 0)
            { skipDraw(10); return; }
    }
    else
        d.scissor = {0, 0, pass->w, pass->h};
    pass->draws.push_back(d);
}

// ---------------------------------------------------------------- programs
bool linkProgramNow(Prog &p)
{
    step6640("shader build"); // port 6640
    After6640 after{"back in the game's code (after a shader build)"};
    PS2X_ZONE("shader build"); // port 6629
    std::string vsSrc, fsSrc;
    for (GLuint id : p.attached)
        if (const ShaderObj *s = getObj(G->sh, id))
            (s->type == GL_VERTEX_SHADER ? vsSrc : fsSrc) = s->source;
    p.log.clear();
    p.linked = false;
    closePass(); // (recorded draws may still use its old shaders)
    if (p.serial)
        dropPipes(p.serial); // port 6626 (the old shaders' pipelines were kept until the program was deleted)
    releaseLater(p.vs);
    releaseLater(p.fs);
    p.vs = p.fs = nullptr;
    step6640("shader build: GLSL to SPIR-V (glslang)"); // port 6641
    if (!compileProgram(vsSrc, fsSrc, p.boundAttribs, p.p, p.log))
        return false;
    auto make = [&](const Stage &st, SDL_GPUShaderStage stage) -> SDL_GPUShader * {
        SDL_GPUShaderCreateInfo ci{};
        ci.code = reinterpret_cast<const Uint8 *>(st.spirv.data());
        ci.code_size = st.spirv.size() * 4;
        ci.entrypoint = "main";
        ci.format = SDL_GPU_SHADERFORMAT_SPIRV;
        std::vector<uint8_t> dxbc; // port 6627: DIRECTX 12: SPIR-V -> HLSL 5.1 -> DXBC
#if defined(PS2X_GLGPU_HLSL_TEST) // (test builds only: each shader's HLSL written out on Vulkan too)
        {
            static int n = 0;
            std::string hlsl, why;
            const bool okH = spirvToHlsl(st.spirv, hlsl, why);
            const std::string name = "hlsl_" + std::to_string(n++) + (stage == SDL_GPU_SHADERSTAGE_VERTEX ? ".vs.hlsl" : ".ps.hlsl");
            if (FILE *f = std::fopen(name.c_str(), "wb"))
            {
                std::fwrite(hlsl.data(), 1, hlsl.size(), f);
                std::fclose(f);
            }
            std::fprintf(stderr, "[hlsl test] %s %s %s\n", name.c_str(), okH ? "OK" : "FAIL", why.c_str());
        }
#endif
#if defined(_WIN32)
        if (G->d3d9) // port 6650: DIRECTX 9: SPIR-V -> HLSL shader model 3 -> vs_3_0 / ps_3_0
        {
            std::string hlsl, why;
            Sm3Info info;
            const bool vertex = stage == SDL_GPU_SHADERSTAGE_VERTEX;
            step6640(vertex ? "shader build: vertex SPIR-V to HLSL 3 (SPIRV-Cross)" : "shader build: pixel SPIR-V to HLSL 3 (SPIRV-Cross)");
            const bool okHlsl = spirvToHlsl30(st.spirv, hlsl, info, why, vertex ? &p.p.fs.spirv : nullptr); // (6651: the outputs it reads)
            step6640(vertex ? "shader build: vertex HLSL to vs_3_0 (D3DCompile; its text in gs_shaders\\pending_*.hlsl)"
                            : "shader build: pixel HLSL to ps_3_0 (D3DCompile; its text in gs_shaders\\pending_*.hlsl)");
            std::vector<uint8_t> code;
            if (!okHlsl || !hlslToBytecode(hlsl, vertex ? "vs_3_0" : "ps_3_0", code, why))
            {
                p.log += std::string(vertex ? "vertex" : "fragment") + " shader for DIRECTX 9: " + why + "\n";
                std::fprintf(stderr, "[gfx] port 6650: a %s shader couldn't be made for DIRECTX 9: %s\n%s\n", vertex ? "vertex" : "fragment", why.c_str(),
                             okHlsl ? hlsl.c_str() : "");
                return nullptr;
            }
            return ps2x::gpu9::CreateShaderSm3(G->dev, code, vertex, info);
        }
#endif
        if (G->dxbc)
        {
            std::string hlsl, why;
            const bool vertex = stage == SDL_GPU_SHADERSTAGE_VERTEX;
            step6640(vertex ? "shader build: vertex SPIR-V to HLSL (SPIRV-Cross)" : "shader build: pixel SPIR-V to HLSL (SPIRV-Cross)"); // port 6641
            const bool okHlsl = spirvToHlsl(st.spirv, hlsl, why, vertex ? &p.p.fs.spirv : nullptr); // (6643: the outputs it reads)
            step6640(vertex ? "shader build: vertex HLSL to DXBC (D3DCompile; its text in gs_shaders\\pending_*.hlsl)"
                            : "shader build: pixel HLSL to DXBC (D3DCompile; its text in gs_shaders\\pending_*.hlsl)");
            if (!okHlsl || !hlslToDxbc(hlsl, vertex, dxbc, why))
            {
                p.log += std::string(vertex ? "vertex" : "fragment") + " shader for DIRECTX 12: " + why + "\n";
                std::fprintf(stderr, "[gfx] port 6627: a %s shader couldn't be made for DIRECTX 12: %s\n%s\n", vertex ? "vertex" : "fragment", why.c_str(),
                             hlsl.c_str());
                return nullptr;
            }
            ci.code = dxbc.data();
            ci.code_size = dxbc.size();
            ci.format = SDL_GPU_SHADERFORMAT_DXBC;
        }
        ci.stage = stage;
        ci.num_samplers = static_cast<Uint32>(st.samplers.size());
        ci.num_uniform_buffers = st.numUniformBuffers;
        step6640("shader build: SDL_CreateGPUShader"); // port 6641
        return SDL_CreateGPUShader(G->dev, &ci);
    };
    p.vs = make(p.p.vs, SDL_GPU_SHADERSTAGE_VERTEX);
    p.fs = make(p.p.fs, SDL_GPU_SHADERSTAGE_FRAGMENT);
    if (!p.vs || !p.fs)
    {
        p.log += std::string("SDL_GPU didn't take the shader: ") + SDL_GetError();
        return false;
    }
    p.vsBlock.assign(p.p.vs.uniformSize, 0);
    p.fsBlock.assign(p.p.fs.uniformSize, 0);
    ++p.vsGen; // port 6655
    ++p.fsGen;
    p.entries.clear();
    auto entry = [&](const std::string &name) -> UEntry & {
        for (UEntry &e : p.entries)
            if (e.name == name)
                return e;
        p.entries.push_back(UEntry{name});
        return p.entries.back();
    };
    for (size_t i = 0; i < p.p.vs.members.size(); ++i)
    {
        UEntry &e = entry(p.p.vs.members[i].name);
        e.vs = static_cast<int>(i);
        e.arraySize = p.p.vs.members[i].arraySize;
    }
    for (size_t i = 0; i < p.p.fs.members.size(); ++i)
    {
        UEntry &e = entry(p.p.fs.members[i].name);
        e.fs = static_cast<int>(i);
        e.arraySize = p.p.fs.members[i].arraySize;
    }
    for (const auto &[name, slot] : p.p.vs.samplers)
        entry(name).vsSampler = static_cast<int>(slot);
    for (const auto &[name, slot] : p.p.fs.samplers)
        entry(name).fsSampler = static_cast<int>(slot);
    p.vsSamplerUnit.assign(p.p.vs.samplers.size(), 0);
    p.fsSamplerUnit.assign(p.p.fs.samplers.size(), 0);
    auto sizeAt = [](const Stage &st, std::vector<int> &at) { // port 6651
        at.assign(st.samplers.size(), -1);
        for (const auto &[name, slot] : st.samplers)
            for (const UMember &m : st.members)
                if (slot < at.size() && m.name == "ps2x9Size_" + name)
                    at[slot] = static_cast<int>(m.offset);
    };
    sizeAt(p.p.vs, p.vsSizeAt6651);
    sizeAt(p.p.fs, p.fsSizeAt6651);
    p.serial = ++G->progSerial;
    p.linked = true;
    return true;
}

// a uniform's value into its place in each stage's block
void writeUniform(GLint location, int comps, int cols, const void *v, GLsizei count, UKind kind)
{
    Prog *p = getObj(G->prog, G->program);
    if (!p || !p->linked || location < 0)
        return;
    const int ei = location >> 8, elem = location & 0xFF;
    if (ei >= static_cast<int>(p->entries.size()))
        return;
    const UEntry &e = p->entries[ei];
    if (e.vsSampler >= 0 || e.fsSampler >= 0) // glUniform1i on a texture: its unit
    {
        const int unit = *static_cast<const GLint *>(v);
        if (e.vsSampler >= 0)
            p->vsSamplerUnit[e.vsSampler] = unit;
        if (e.fsSampler >= 0)
            p->fsSamplerUnit[e.fsSampler] = unit;
        return;
    }
    auto put = [&](std::vector<uint8_t> &blk, const UMember &m) {
        const auto *src = static_cast<const uint8_t *>(v);
        for (GLsizei i = 0; i < count; ++i)
        {
            const uint32_t el = static_cast<uint32_t>(elem + i);
            if (el >= m.arraySize)
                break;
            uint32_t base = m.offset + el * m.arrayStride;
            for (int c = 0; c < cols; ++c)
            {
                const uint32_t at = base + (cols > 1 ? c * m.matrixStride : 0);
                const size_t n = static_cast<size_t>(comps) * 4;
                if (at + n <= blk.size())
                {
                    if (kind == UKind::Bool || m.kind == UKind::Bool) // (any non-zero: true)
                        for (int k = 0; k < comps; ++k)
                        {
                            uint32_t b;
                            std::memcpy(&b, src + k * 4, 4);
                            b = b != 0;
                            std::memcpy(blk.data() + at + k * 4, &b, 4);
                        }
                    else
                        std::memcpy(blk.data() + at, src, n);
                }
                src += comps * 4;
            }
        }
    };
    if (e.vs >= 0)
    {
        put(p->vsBlock, p->p.vs.members[e.vs]);
        ++p->vsGen; // port 6655
    }
    if (e.fs >= 0)
    {
        put(p->fsBlock, p->p.fs.members[e.fs]);
        ++p->fsGen;
    }
}

// ---------------------------------------------------------------- the OpenGL functions
#define GLFN(ret, name, args) ret APIENTRY name args

GLFN(const GLubyte *, e_glGetString, (GLenum n))
{
    switch (n)
    {
    case GL_VERSION: return reinterpret_cast<const GLubyte *>(G->versionStr.c_str());
    case GL_RENDERER: return reinterpret_cast<const GLubyte *>(G->rendererStr.c_str());
    case GL_VENDOR: return reinterpret_cast<const GLubyte *>("ps2x");
    case GL_SHADING_LANGUAGE_VERSION: return reinterpret_cast<const GLubyte *>("3.30");
    case GL_EXTENSIONS: return reinterpret_cast<const GLubyte *>("GL_ps2x_sdl_gpu");
    default: return nullptr;
    }
}
GLFN(const GLubyte *, e_glGetStringi, (GLenum, GLuint)) { return reinterpret_cast<const GLubyte *>("GL_ps2x_sdl_gpu"); }
GLFN(void, e_glGetIntegerv, (GLenum n, GLint *v))
{
    switch (n)
    {
    case GL_NUM_EXTENSIONS: *v = 1; break;
    case GL_MAJOR_VERSION: *v = 3; break;
    case GL_MINOR_VERSION: *v = 3; break;
    case GL_MAX_TEXTURE_SIZE: *v = 8192; break;
    case GL_MAX_TEXTURE_IMAGE_UNITS:
    case GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS: *v = kUnits; break;
    case GL_MAX_VERTEX_ATTRIBS: *v = kAttribs; break;
    case GL_VIEWPORT: std::memcpy(v, G->vp, sizeof G->vp); break;
    case GL_SCISSOR_BOX: std::memcpy(v, G->sc, sizeof G->sc); break;
    case GL_DRAW_FRAMEBUFFER_BINDING: *v = static_cast<GLint>(G->drawFbo); break;
    case GL_READ_FRAMEBUFFER_BINDING: *v = static_cast<GLint>(G->readFbo); break;
    case GL_CURRENT_PROGRAM: *v = static_cast<GLint>(G->program); break;
    case GL_TEXTURE_BINDING_2D: *v = static_cast<GLint>(G->unitTex[G->activeUnit]); break;
    case GL_TEXTURE_BINDING_2D_ARRAY: // port 9951: the unit's texture when it is an array
    {
        const Tex *t = getObj(G->tex, G->unitTex[G->activeUnit]);
        *v = t && t->layers9951 > 0 ? static_cast<GLint>(G->unitTex[G->activeUnit]) : 0;
        break;
    }
    case GL_ACTIVE_TEXTURE: *v = GL_TEXTURE0 + G->activeUnit; break;
    case GL_ARRAY_BUFFER_BINDING: *v = static_cast<GLint>(G->arrayBuffer); break;
    case GL_VERTEX_ARRAY_BINDING: *v = static_cast<GLint>(G->boundVao); break;
    case GL_UNPACK_ALIGNMENT: *v = G->unpackAlign; break;
    case GL_PACK_ALIGNMENT: *v = G->packAlign; break;
    case GL_BLEND_SRC_RGB: *v = static_cast<GLint>(G->srcRGB); break;
    case GL_BLEND_DST_RGB: *v = static_cast<GLint>(G->dstRGB); break;
    case GL_BLEND_SRC_ALPHA: *v = static_cast<GLint>(G->srcA); break;
    case GL_BLEND_DST_ALPHA: *v = static_cast<GLint>(G->dstA); break;
    case GL_BLEND_EQUATION_RGB: *v = static_cast<GLint>(G->eqRGB); break;
    case GL_BLEND_EQUATION_ALPHA: *v = static_cast<GLint>(G->eqA); break;
    case GL_DEPTH_FUNC: *v = static_cast<GLint>(G->depthFunc); break;
    case GL_CULL_FACE_MODE: *v = static_cast<GLint>(G->cullFace); break; // (port 6625: librw's drawing code asks these)
    case GL_FRONT_FACE: *v = static_cast<GLint>(G->frontFace); break;
    case GL_ELEMENT_ARRAY_BUFFER_BINDING: *v = static_cast<GLint>(curVao().elementBuffer); break;
    case GL_RENDERBUFFER_BINDING: *v = static_cast<GLint>(G->renderbuffer); break;
    case GL_MAX_SAMPLES: *v = 1; break;
    case GL_MAX_UNIFORM_BUFFER_BINDINGS: *v = 16; break;
    case GL_UNIFORM_BUFFER_OFFSET_ALIGNMENT: *v = 256; break;
    default: *v = 0; break;
    }
}
GLFN(GLenum, e_glGetError, ()) { return GL_NO_ERROR; }
GLFN(void, e_glFinish, ()) { finishNow(); }
GLFN(void, e_glFlush, ()) {}
GLFN(void, e_glTextureBarrier, ()) {} // port 6631: a draw that reads its own target reads a copy made just before it


void setCap(GLenum cap, bool on)
{
    switch (cap)
    {
    case GL_BLEND: G->blend = on; break;
    case GL_DEPTH_TEST: G->depthTest = on; break;
    case GL_CULL_FACE: G->cull = on; break;
    case GL_SCISSOR_TEST: G->scissorTest = on; break;
    case GL_STENCIL_TEST: G->stencilTest = on; break;
    case GL_POLYGON_OFFSET_FILL: G->polyOffsetFill = on; break;
    default: break; // (GL_TEXTURE_CUBE_MAP_SEAMLESS, GL_MULTISAMPLE...: nothing to do)
    }
}
GLFN(void, e_glEnable, (GLenum c)) { setCap(c, true); }
GLFN(void, e_glDisable, (GLenum c)) { setCap(c, false); }
GLFN(GLboolean, e_glIsEnabled, (GLenum c))
{
    switch (c)
    {
    case GL_BLEND: return G->blend;
    case GL_DEPTH_TEST: return G->depthTest;
    case GL_CULL_FACE: return G->cull;
    case GL_SCISSOR_TEST: return G->scissorTest;
    case GL_STENCIL_TEST: return G->stencilTest;
    default: return GL_FALSE;
    }
}
GLFN(void, e_glBlendFunc, (GLenum s, GLenum d))
{
    G->srcRGB = G->srcA = s;
    G->dstRGB = G->dstA = d;
}
GLFN(void, e_glBlendFuncSeparate, (GLenum s, GLenum d, GLenum sa, GLenum da))
{
    G->srcRGB = s;
    G->dstRGB = d;
    G->srcA = sa;
    G->dstA = da;
}
GLFN(void, e_glBlendEquation, (GLenum e)) { G->eqRGB = G->eqA = e; }
GLFN(void, e_glBlendEquationSeparate, (GLenum e, GLenum ea))
{
    G->eqRGB = e;
    G->eqA = ea;
}
GLFN(void, e_glDepthFunc, (GLenum f)) { G->depthFunc = f; }
GLFN(void, e_glDepthMask, (GLboolean m)) { G->depthMask = m; }
GLFN(void, e_glCullFace, (GLenum m)) { G->cullFace = m; }
GLFN(void, e_glFrontFace, (GLenum m)) { G->frontFace = m; }
GLFN(void, e_glColorMask, (GLboolean r, GLboolean g, GLboolean b, GLboolean a))
{
    G->colorMask[0] = r;
    G->colorMask[1] = g;
    G->colorMask[2] = b;
    G->colorMask[3] = a;
}
GLFN(void, e_glViewport, (GLint x, GLint y, GLsizei w, GLsizei h))
{
    G->vp[0] = x;
    G->vp[1] = y;
    G->vp[2] = w;
    G->vp[3] = h;
}
GLFN(void, e_glScissor, (GLint x, GLint y, GLsizei w, GLsizei h))
{
    G->sc[0] = x;
    G->sc[1] = y;
    G->sc[2] = w;
    G->sc[3] = h;
}
GLFN(void, e_glPolygonOffset, (GLfloat f, GLfloat u))
{
    G->polyFactor = f;
    G->polyUnits = u;
}
GLFN(void, e_glStencilFunc, (GLenum f, GLint r, GLuint m))
{
    G->stFunc = f;
    G->stRef = r;
    G->stMask = m;
}
GLFN(void, e_glStencilOp, (GLenum f, GLenum zf, GLenum zp))
{
    G->stFail = f;
    G->stZFail = zf;
    G->stZPass = zp;
}
GLFN(void, e_glStencilMask, (GLuint m)) { G->stWrite = m; }
GLFN(void, e_glClearColor, (GLfloat r, GLfloat g, GLfloat b, GLfloat a))
{
    G->clearC[0] = r;
    G->clearC[1] = g;
    G->clearC[2] = b;
    G->clearC[3] = a;
}
GLFN(void, e_glClearDepth, (GLdouble d)) { G->clearD = d; }
GLFN(void, e_glClearStencil, (GLint s)) { G->clearS = s; }
void clearByDraw(bool color, bool depth, bool stencil); // port 6628 (below)
GLFN(void, e_glClear, (GLbitfield mask))
{
    Pass *p = &passFor(G->drawFbo);
    // port 6628: as OpenGL clears: only the colours the colour mask lets through, the depth only with the depth mask
    // on, the stencil's writable bits only, and inside the scissor box. A whole-target clear stays the pass's start
    // (cheapest); any other is drawn (a triangle over the target with those masks). 6621 cleared everything always
    // (warning "a clear with some colours masked off" / "inside a scissor box")
    bool color = (mask & GL_COLOR_BUFFER_BIT) && p->color && (G->colorMask[0] || G->colorMask[1] || G->colorMask[2] || G->colorMask[3]);
    bool depth = (mask & GL_DEPTH_BUFFER_BIT) && p->depth && G->depthMask;
    bool stencil = (mask & GL_STENCIL_BUFFER_BIT) && p->depth && (G->stWrite & 0xFFu) != 0 &&
                   (p->depthFmt == SDL_GPU_TEXTUREFORMAT_D24_UNORM_S8_UINT || p->depthFmt == SDL_GPU_TEXTUREFORMAT_D32_FLOAT_S8_UINT);
    if (!color && !depth && !stencil)
        return;
    const bool partialColor = color && !(G->colorMask[0] && G->colorMask[1] && G->colorMask[2] && G->colorMask[3]);
    const bool partialStencil = stencil && (G->stWrite & 0xFFu) != 0xFFu;
    const bool inBox = G->scissorTest && (G->sc[0] > 0 || G->sc[1] > 0 || G->sc[0] + G->sc[2] < p->w || G->sc[1] + G->sc[3] < p->h);
    if (partialColor || partialStencil || inBox)
    {
        clearByDraw(color, depth, stencil);
        return;
    }
    if (!p->draws.empty()) // (a clear after draws: a new pass that starts cleared)
    {
        closePass();
        p = &passFor(G->drawFbo);
    }
    if (color)
    {
        p->clearColor = true;
        p->cc = {G->clearC[0], G->clearC[1], G->clearC[2], G->clearC[3]};
    }
    if (depth)
    {
        p->clearDepth = true;
        p->cd = static_cast<float>(G->clearD);
    }
    if (stencil)
    {
        p->clearStencil = true;
        p->cs = static_cast<uint8_t>(G->clearS);
    }
}
GLFN(void, e_glPixelStorei, (GLenum n, GLint v))
{
    if (n == GL_UNPACK_ALIGNMENT)
        G->unpackAlign = v;
    else if (n == GL_PACK_ALIGNMENT)
        G->packAlign = v;
    else if (n == GL_UNPACK_ROW_LENGTH)
        G->unpackRowLength = v;
}

// textures
GLFN(void, e_glGenTextures, (GLsizei n, GLuint *ids))
{
    for (GLsizei i = 0; i < n; ++i)
        ids[i] = newObj(G->tex);
}
GLFN(void, e_glDeleteTextures, (GLsizei n, const GLuint *ids))
{
    for (GLsizei i = 0; i < n; ++i)
        if (Tex *t = getObj(G->tex, ids[i]))
        {
            if (t->t)
            {
                if (G->pass.open && (G->pass.color == t->t || G->pass.depth == t->t || t->usedInPass == G->passSerial))
                    closePass();
                releaseLater(t->t);
            }
            releaseLater(t->shadow); // port 6631
            G->tex[ids[i]].reset();
            for (GLuint &u : G->unitTex)
                if (u == ids[i])
                    u = 0;
        }
}
GLFN(void, e_glActiveTexture, (GLenum u)) { G->activeUnit = std::clamp(static_cast<int>(u - GL_TEXTURE0), 0, kUnits - 1); }
GLFN(void, e_glBindTexture, (GLenum, GLuint id))
{
    if (id && !getObj(G->tex, id))
    {
        if (id >= G->tex.size())
            G->tex.resize(id + 1);
        G->tex[id] = std::make_unique<Tex>();
    }
    G->unitTex[G->activeUnit] = id;
}
Tex *boundTex() { return getObj(G->tex, G->unitTex[G->activeUnit]); }
GLFN(void, e_glTexImage2D, (GLenum, GLint level, GLint internalFormat, GLsizei w, GLsizei h, GLint, GLenum format, GLenum type, const void *px))
{
    Tex *t = boundTex();
    if (!t)
        return;
    if (level == 0)
    {
        const int want = std::max(t->levels, 1);
        if (!t->t || t->w != w || t->h != h || t->internalFormat != static_cast<GLenum>(internalFormat))
            makeTexture(*t, static_cast<GLenum>(internalFormat), w, h, want > 1 && t->w == w && t->h == h ? want : 1);
        if ((internalFormat == GL_R8 || internalFormat == GL_RG8) && type == GL_UNSIGNED_BYTE && px)
        {
            const int c = internalFormat == GL_R8 ? 1 : 2;
            t->grayCopy.assign(static_cast<const uint8_t *>(px), static_cast<const uint8_t *>(px) + static_cast<size_t>(w) * h * c);
        }
    }
    else if (level >= t->levels) // (a mip level the texture hasn't room for: made again with the whole chain)
    {
        if (!t->t)
            return;
        const int full = levelsFor(t->w, t->h);
        warnOnce("mip levels given one by one (the texture is made again with room for all; level 0 is kept only if re-sent)");
        makeTexture(*t, t->internalFormat, t->w, t->h, full);
    }
    if (t->depth || (level > 0 && (w <= 0 || h <= 0)))
    {
        t->definedLevels = std::max(t->definedLevels, level + 1);
        return;
    }
    if (px || level == 0)
        uploadTexture(*t, level, 0, 0, w, h, convertIn(*t, w, h, format, type, px));
    t->definedLevels = std::max(t->definedLevels, level + 1);
}
// port 9951 (12-17: the per-draw rework on every renderer): texture arrays, for the joined draws' textures
// (8147 / 9950). Only what they use: an empty array made by glTexImage3D (GL_TEXTURE_2D_ARRAY, level 0, no pixels),
// filled layer by layer by glCopyImageSubData from plain textures of the same size and format (a GPU copy, in order
// with the draws), read by sampler2DArray (a shader's array slot gets a 1 x 1 x 1 black array when none is bound)
GLFN(void, e_glTexImage3D, (GLenum target, GLint level, GLint internalFormat, GLsizei w, GLsizei h, GLsizei d, GLint, GLenum, GLenum, const void *px))
{
    Tex *t = boundTex();
    if (!t || target != GL_TEXTURE_2D_ARRAY || level != 0 || d <= 0)
    {
        warnOnce("glTexImage3D other than an empty 2D texture array");
        return;
    }
    if (px)
        warnOnce("glTexImage3D with pixels (left empty)");
    makeTexture(*t, static_cast<GLenum>(internalFormat), w, h, 1, d);
    t->definedLevels = 1;
}
GLFN(void, e_glCopyImageSubData, (GLuint srcName, GLenum, GLint srcLevel, GLint srcX, GLint srcY, GLint srcZ, GLuint dstName, GLenum,
                                  GLint dstLevel, GLint dstX, GLint dstY, GLint dstZ, GLsizei w, GLsizei h, GLsizei d))
{
    Tex *s = getObj(G->tex, srcName), *t = getObj(G->tex, dstName);
    if (!s || !t || !s->t || !t->t || w <= 0 || h <= 0 || d <= 0)
        return;
    if (s->fmt != t->fmt)
    {
        warnOnce("glCopyImageSubData between formats (not copied)");
        return;
    }
    closePass();
    SDL_GPUTexture *src = s->t, *dst = t->t;
    later([src, dst, srcLevel, srcX, srcY, srcZ, dstLevel, dstX, dstY, dstZ, w, h, d] {
        SDL_GPUCopyPass *cp = SDL_BeginGPUCopyPass(cmd());
        for (GLsizei k = 0; k < d; ++k)
        {
            SDL_GPUTextureLocation a{src, static_cast<Uint32>(srcLevel), static_cast<Uint32>(srcZ + k), static_cast<Uint32>(srcX), static_cast<Uint32>(srcY), 0},
                b{dst, static_cast<Uint32>(dstLevel), static_cast<Uint32>(dstZ + k), static_cast<Uint32>(dstX), static_cast<Uint32>(dstY), 0};
            SDL_CopyGPUTextureToTexture(cp, &a, &b, static_cast<Uint32>(w), static_cast<Uint32>(h), 1, false);
        }
        SDL_EndGPUCopyPass(cp);
    });
}
GLFN(void, e_glTexSubImage2D, (GLenum, GLint level, GLint x, GLint y, GLsizei w, GLsizei h, GLenum format, GLenum type, const void *px))
{
    Tex *t = boundTex();
    if (!t || !t->t || !px)
        return;
    uploadTexture(*t, level, x, y, w, h, convertIn(*t, w, h, format, type, px));
}
GLFN(void, e_glCompressedTexImage2D, (GLenum, GLint, GLenum, GLsizei, GLsizei, GLint, GLsizei, const void *)) { warnOnce("compressed textures"); }
GLFN(void, e_glTexParameteri, (GLenum, GLenum p, GLint v))
{
    Tex *t = boundTex();
    if (!t)
        return;
    switch (p)
    {
    case GL_TEXTURE_MIN_FILTER: t->minF = v; break;
    case GL_TEXTURE_MAG_FILTER: t->magF = v; break;
    case GL_TEXTURE_WRAP_S: t->wrapS = v; break;
    case GL_TEXTURE_WRAP_T: t->wrapT = v; break;
    case GL_TEXTURE_MAX_LEVEL: t->maxLevel = v; break;
    default: break;
    }
}
GLFN(void, e_glTexParameterf, (GLenum target, GLenum p, GLfloat v)) { e_glTexParameteri(target, p, static_cast<GLint>(v)); }
GLFN(void, e_glTexParameteriv, (GLenum, GLenum p, const GLint *v))
{
    Tex *t = boundTex();
    if (!t || p != GL_TEXTURE_SWIZZLE_RGBA || !t->t)
        return;
    // raylib's grey textures: (r, r, r, 1) / (r, r, r, g). Made again as RGBA from the copy kept
    if ((t->internalFormat == GL_R8 || t->internalFormat == GL_RG8) && v[0] == GL_RED && v[1] == GL_RED && v[2] == GL_RED)
    {
        t->swizzleGray = true;
        const GLenum f = t->internalFormat;
        const int w = t->w, h = t->h;
        makeTexture(*t, f, w, h, 1);
        if (!t->grayCopy.empty())
        {
            const GLint align = G->unpackAlign;
            G->unpackAlign = 1;
            uploadTexture(*t, 0, 0, 0, w, h, convertIn(*t, w, h, f == GL_R8 ? GL_RED : GL_RG, GL_UNSIGNED_BYTE, t->grayCopy.data()));
            G->unpackAlign = align;
        }
        t->definedLevels = 1;
    }
    else
        warnOnce("texture swizzles other than grey");
}
GLFN(void, e_glGenerateMipmap, (GLenum))
{
    Tex *t = boundTex();
    if (!t || !t->t || t->depth || t->isInt)
        return;
    if (t->levels < 2)
    {
        // (made again with room for the chain; level 0 copied over on the GPU)
        closePass();
        SDL_GPUTexture *old = t->t;
        t->t = nullptr;
        const int w = t->w, h = t->h;
        const GLenum f = t->internalFormat;
        const bool gray = t->swizzleGray;
        makeTexture(*t, f, w, h, levelsFor(w, h));
        t->swizzleGray = gray;
        SDL_GPUTexture *nw = t->t;
        later([old, nw, w, h] {
            SDL_GPUCopyPass *cp = SDL_BeginGPUCopyPass(cmd());
            SDL_GPUTextureLocation a{old, 0, 0, 0, 0, 0}, b{nw, 0, 0, 0, 0, 0};
            SDL_CopyGPUTextureToTexture(cp, &a, &b, static_cast<Uint32>(w), static_cast<Uint32>(h), 1, false);
            SDL_EndGPUCopyPass(cp);
            SDL_ReleaseGPUTexture(G->dev, old);
        });
    }
    closePass();
    SDL_GPUTexture *tt = t->t;
    // port 6638: each level made from the one above by a blit of our own. SDL 3.2's SDL_GenerateMipmapsForGPUTexture
    // works a level's size out as size >> level with no 1 at the bottom, so a texture wider than high (or higher than
    // wide) got its last levels from blits of height (or width) 0 (the Ally's validation layer: vkCmdBlitImage
    // dstOffsets-12519, 14 times): those levels were never filled, and a far-away surface read whatever was there
    const int tw = t->w, th = t->h, tl = t->levels;
    later([tt, tw, th, tl] {
        SDL_GPUCommandBuffer *c = cmd();
        for (int l = 1; l < tl; ++l)
        {
            SDL_GPUBlitInfo bi{};
            bi.source.texture = tt;
            bi.source.mip_level = static_cast<Uint32>(l - 1);
            bi.source.w = static_cast<Uint32>(std::max(1, tw >> (l - 1)));
            bi.source.h = static_cast<Uint32>(std::max(1, th >> (l - 1)));
            bi.destination.texture = tt;
            bi.destination.mip_level = static_cast<Uint32>(l);
            bi.destination.w = static_cast<Uint32>(std::max(1, tw >> l));
            bi.destination.h = static_cast<Uint32>(std::max(1, th >> l));
            bi.load_op = SDL_GPU_LOADOP_DONT_CARE;
            bi.filter = SDL_GPU_FILTER_LINEAR;
            SDL_BlitGPUTexture(c, &bi);
        }
    });
    t->definedLevels = t->levels;
}

// buffers
GLFN(void, e_glGenBuffers, (GLsizei n, GLuint *ids))
{
    for (GLsizei i = 0; i < n; ++i)
        ids[i] = newObj(G->buf);
}
GLFN(void, e_glDeleteBuffers, (GLsizei n, const GLuint *ids))
{
    for (GLsizei i = 0; i < n; ++i)
        if (Buf *b = getObj(G->buf, ids[i]))
        {
            if (b->usedInPass == G->passSerial)
                closePass();
            releaseLater(b->gpu);
            G->buf[ids[i]].reset();
        }
}
GLuint *bufferTarget(GLenum target)
{
    switch (target)
    {
    case GL_ARRAY_BUFFER: return &G->arrayBuffer;
    case GL_ELEMENT_ARRAY_BUFFER: return &curVao().elementBuffer;
    case GL_UNIFORM_BUFFER: return &G->uniformBuffer;
    default: return nullptr;
    }
}
GLFN(void, e_glBindBuffer, (GLenum target, GLuint id))
{
    if (id && !getObj(G->buf, id))
    {
        if (id >= G->buf.size())
            G->buf.resize(id + 1);
        G->buf[id] = std::make_unique<Buf>();
    }
    if (GLuint *t = bufferTarget(target))
        *t = id;
}
GLFN(void, e_glBufferData, (GLenum target, GLsizeiptr size, const void *data, GLenum))
{
    GLuint *t = bufferTarget(target);
    Buf *b = t ? getObj(G->buf, *t) : nullptr;
    if (!b)
        return;
    b->data.assign(static_cast<size_t>(size), 0);
    if (data)
        std::memcpy(b->data.data(), data, static_cast<size_t>(size));
    b->dirtyLo = 0;
    b->dirtyHi = static_cast<size_t>(size);
}
GLFN(void, e_glBufferSubData, (GLenum target, GLintptr off, GLsizeiptr size, const void *data))
{
    GLuint *t = bufferTarget(target);
    Buf *b = t ? getObj(G->buf, *t) : nullptr;
    if (!b || off < 0 || static_cast<size_t>(off + size) > b->data.size() || !data)
        return;
    std::memcpy(b->data.data() + off, data, static_cast<size_t>(size));
    b->dirtyLo = std::min(b->dirtyLo, static_cast<size_t>(off));
    b->dirtyHi = std::max(b->dirtyHi, static_cast<size_t>(off + size));
}
GLFN(void, e_glBindBufferBase, (GLenum target, GLuint index, GLuint id))
{
    if (target == GL_UNIFORM_BUFFER && index < 16)
    {
        G->ubBinding[index] = id;
        G->ubOffset[index] = 0;
        G->ubSize[index] = 0;
    }
    e_glBindBuffer(target, id);
}
GLFN(void, e_glBindBufferRange, (GLenum target, GLuint index, GLuint id, GLintptr off, GLsizeiptr size))
{
    if (target == GL_UNIFORM_BUFFER && index < 16)
    {
        G->ubBinding[index] = id;
        G->ubOffset[index] = off;
        G->ubSize[index] = size;
    }
    e_glBindBuffer(target, id);
}

// vertex arrays
GLFN(void, e_glGenVertexArrays, (GLsizei n, GLuint *ids))
{
    for (GLsizei i = 0; i < n; ++i)
        ids[i] = newObj(G->vao);
}
GLFN(void, e_glDeleteVertexArrays, (GLsizei n, const GLuint *ids))
{
    for (GLsizei i = 0; i < n; ++i)
        if (getObj(G->vao, ids[i]))
        {
            G->vao[ids[i]].reset();
            if (G->boundVao == ids[i])
                G->boundVao = 0;
        }
}
GLFN(void, e_glBindVertexArray, (GLuint id)) { G->boundVao = id; }
GLFN(void, e_glEnableVertexAttribArray, (GLuint i))
{
    if (i < kAttribs)
        curVao().a[i].enabled = true;
}
GLFN(void, e_glDisableVertexAttribArray, (GLuint i))
{
    if (i < kAttribs)
        curVao().a[i].enabled = false;
}
GLFN(void, e_glVertexAttribPointer, (GLuint i, GLint size, GLenum type, GLboolean norm, GLsizei stride, const void *ptr))
{
    if (i >= kAttribs)
        return;
    Attrib &a = curVao().a[i];
    a.buffer = G->arrayBuffer;
    a.size = size;
    a.type = type;
    a.normalized = norm;
    a.stride = stride;
    a.offset = reinterpret_cast<uintptr_t>(ptr);
}
GLFN(void, e_glVertexAttrib2fv, (GLuint i, const GLfloat *v))
{
    if (i < kAttribs)
    {
        G->generic[i][0] = v[0];
        G->generic[i][1] = v[1];
        G->generic[i][2] = 0;
        G->generic[i][3] = 1;
    }
}
GLFN(void, e_glVertexAttrib3fv, (GLuint i, const GLfloat *v))
{
    if (i < kAttribs)
    {
        G->generic[i][0] = v[0];
        G->generic[i][1] = v[1];
        G->generic[i][2] = v[2];
        G->generic[i][3] = 1;
    }
}
GLFN(void, e_glVertexAttrib4fv, (GLuint i, const GLfloat *v))
{
    if (i < kAttribs)
        std::memcpy(G->generic[i], v, 16);
}
GLFN(void, e_glVertexAttrib4f, (GLuint i, GLfloat x, GLfloat y, GLfloat z, GLfloat w))
{
    const GLfloat v[4] = {x, y, z, w};
    e_glVertexAttrib4fv(i, v);
}

// draws
// port 6625: triangle fans (SDL_GPU has none) and 8-bit indices (none either) drawn as 32-bit indexed triangle lists /
// 16-bit indices, the indices made here and put in the pass's stream bytes (an internal stream buffer)
void drawWithIndices(GLenum mode, const std::vector<uint32_t> &ix)
{
    if (ix.empty())
        return;
    if (!G->fanBuf)
    {
        G->fanBuf = newObj(G->buf);
        G->buf[G->fanBuf]->stream = true;
    }
    Buf &b = *G->buf[G->fanBuf];
    b.data.resize(ix.size() * 4);
    std::memcpy(b.data.data(), ix.data(), b.data.size());
    Vao &va = curVao();
    const GLuint was = va.elementBuffer;
    va.elementBuffer = G->fanBuf;
    recordDraw(mode, 0, static_cast<GLsizei>(ix.size()), true, GL_UNSIGNED_INT, 0);
    va.elementBuffer = was;
}
std::vector<uint32_t> fanToList(const std::vector<uint32_t> &fan)
{
    std::vector<uint32_t> out;
    for (size_t i = 1; i + 1 < fan.size(); ++i)
        out.insert(out.end(), {fan[0], fan[i], fan[i + 1]});
    return out;
}
GLFN(void, e_glDrawArrays, (GLenum mode, GLint first, GLsizei count))
{
    if (mode == GL_TRIANGLE_FAN)
    {
        std::vector<uint32_t> fan(static_cast<size_t>(std::max(count, 0)));
        for (size_t i = 0; i < fan.size(); ++i)
            fan[i] = static_cast<uint32_t>(first) + static_cast<uint32_t>(i);
        drawWithIndices(GL_TRIANGLES, fanToList(fan));
        return;
    }
    recordDraw(mode, first, count, false, 0, 0);
}
GLFN(void, e_glDrawElements, (GLenum mode, GLsizei count, GLenum type, const void *off))
{
    if (mode == GL_TRIANGLE_FAN || type == GL_UNSIGNED_BYTE)
    {
        const Buf *ib = getObj(G->buf, curVao().elementBuffer);
        const size_t isz = type == GL_UNSIGNED_INT ? 4 : type == GL_UNSIGNED_SHORT ? 2 : 1, at = reinterpret_cast<uintptr_t>(off);
        if (!ib || count <= 0 || at + static_cast<size_t>(count) * isz > ib->data.size())
            return;
        std::vector<uint32_t> ix(static_cast<size_t>(count));
        for (size_t i = 0; i < ix.size(); ++i)
        {
            const uint8_t *p = ib->data.data() + at + i * isz;
            if (isz == 4)
                std::memcpy(&ix[i], p, 4);
            else if (isz == 2)
            {
                uint16_t v;
                std::memcpy(&v, p, 2);
                ix[i] = v;
            }
            else
                ix[i] = *p;
        }
        drawWithIndices(mode == GL_TRIANGLE_FAN ? GL_TRIANGLES : mode, mode == GL_TRIANGLE_FAN ? fanToList(ix) : ix);
        return;
    }
    recordDraw(mode, 0, count, true, type, reinterpret_cast<uintptr_t>(off));
}

// shaders and programs
GLFN(GLuint, e_glCreateShader, (GLenum type))
{
    const GLuint id = newObj(G->sh);
    G->sh[id]->type = type;
    return id;
}
GLFN(void, e_glShaderSource, (GLuint id, GLsizei n, const GLchar *const *str, const GLint *len))
{
    ShaderObj *s = getObj(G->sh, id);
    if (!s)
        return;
    s->source.clear();
    for (GLsizei i = 0; i < n; ++i)
        s->source += (len && len[i] >= 0) ? std::string(str[i], static_cast<size_t>(len[i])) : std::string(str[i]);
}
GLFN(void, e_glCompileShader, (GLuint)) {} // (compiled with its partner when the program is linked)
GLFN(void, e_glGetShaderiv, (GLuint, GLenum n, GLint *v)) { *v = n == GL_COMPILE_STATUS ? GL_TRUE : 0; }
GLFN(void, e_glGetShaderInfoLog, (GLuint, GLsizei max, GLsizei *len, GLchar *log))
{
    if (max > 0)
        log[0] = 0;
    if (len)
        *len = 0;
}
GLFN(void, e_glDeleteShader, (GLuint id))
{
    if (getObj(G->sh, id))
        G->sh[id].reset();
}
GLFN(GLuint, e_glCreateProgram, ()) { return newObj(G->prog); }
GLFN(void, e_glAttachShader, (GLuint p, GLuint s))
{
    if (Prog *pr = getObj(G->prog, p))
        pr->attached.push_back(s);
}
GLFN(void, e_glDetachShader, (GLuint p, GLuint s))
{
    if (Prog *pr = getObj(G->prog, p))
        pr->attached.erase(std::remove(pr->attached.begin(), pr->attached.end(), s), pr->attached.end());
}
GLFN(void, e_glBindAttribLocation, (GLuint p, GLuint index, const GLchar *name))
{
    if (Prog *pr = getObj(G->prog, p))
        pr->boundAttribs.push_back({name, static_cast<int>(index)});
}
GLFN(void, e_glLinkProgram, (GLuint p))
{
    Prog *pr = getObj(G->prog, p);
    if (pr && !linkProgramNow(*pr))
        std::fprintf(stderr, "[gfx] port 6621: shader program %u didn't build for SDL_GPU: %s\n", p, pr->log.c_str());
}
GLFN(void, e_glGetProgramiv, (GLuint p, GLenum n, GLint *v))
{
    Prog *pr = getObj(G->prog, p);
    *v = 0;
    if (!pr)
        return;
    if (n == GL_LINK_STATUS)
        *v = pr->linked ? GL_TRUE : GL_FALSE;
    else if (n == GL_INFO_LOG_LENGTH)
        *v = static_cast<GLint>(pr->log.size() + 1);
    else if (n == GL_ACTIVE_UNIFORMS)
        *v = static_cast<GLint>(pr->entries.size());
    else if (n == GL_ACTIVE_ATTRIBUTES)
        *v = static_cast<GLint>(pr->p.inputs.size());
}
GLFN(void, e_glGetProgramInfoLog, (GLuint p, GLsizei max, GLsizei *len, GLchar *log))
{
    Prog *pr = getObj(G->prog, p);
    const std::string s = pr ? pr->log : std::string();
    const GLsizei n = std::min<GLsizei>(max - 1, static_cast<GLsizei>(s.size()));
    if (max > 0)
    {
        std::memcpy(log, s.data(), static_cast<size_t>(std::max(n, 0)));
        log[std::max(n, 0)] = 0;
    }
    if (len)
        *len = std::max(n, 0);
}
GLFN(void, e_glDeleteProgram, (GLuint p))
{
    if (Prog *pr = getObj(G->prog, p))
    {
        closePass(); // (recorded draws may still use its shaders)
        dropPipes(pr->serial);
        releaseLater(pr->vs);
        releaseLater(pr->fs);
        G->prog[p].reset();
        if (G->program == p)
            G->program = 0;
    }
}
GLFN(void, e_glUseProgram, (GLuint p)) { G->program = p; }
GLFN(GLint, e_glGetUniformLocation, (GLuint p, const GLchar *name))
{
    Prog *pr = getObj(G->prog, p);
    if (!pr || !pr->linked || !name)
        return -1;
    std::string n = name;
    int elem = 0;
    const size_t br = n.find('[');
    if (br != std::string::npos)
    {
        elem = std::atoi(n.c_str() + br + 1);
        n.resize(br);
    }
    for (size_t i = 0; i < pr->entries.size(); ++i)
        if (pr->entries[i].name == n && elem < static_cast<int>(pr->entries[i].arraySize) && elem < 256)
            return static_cast<GLint>(i << 8 | static_cast<size_t>(elem));
    return -1;
}
GLFN(GLint, e_glGetAttribLocation, (GLuint p, const GLchar *name))
{
    Prog *pr = getObj(G->prog, p);
    if (!pr || !pr->linked)
        return -1;
    for (const auto &[n, loc] : pr->p.inputs)
        if (n == name)
            return loc;
    return -1;
}
GLFN(void, e_glUniform1i, (GLint l, GLint v)) { writeUniform(l, 1, 1, &v, 1, UKind::Int); }
GLFN(void, e_glUniform1f, (GLint l, GLfloat v)) { writeUniform(l, 1, 1, &v, 1, UKind::Float); }
GLFN(void, e_glUniform2f, (GLint l, GLfloat x, GLfloat y))
{
    const GLfloat v[2] = {x, y};
    writeUniform(l, 2, 1, v, 1, UKind::Float);
}
GLFN(void, e_glUniform4f, (GLint l, GLfloat x, GLfloat y, GLfloat z, GLfloat w))
{
    const GLfloat v[4] = {x, y, z, w};
    writeUniform(l, 4, 1, v, 1, UKind::Float);
}
GLFN(void, e_glUniform4i, (GLint l, GLint x, GLint y, GLint z, GLint w))
{
    const GLint v[4] = {x, y, z, w};
    writeUniform(l, 4, 1, v, 1, UKind::Int);
}
GLFN(void, e_glUniform1fv, (GLint l, GLsizei n, const GLfloat *v)) { writeUniform(l, 1, 1, v, n, UKind::Float); }
GLFN(void, e_glUniform2fv, (GLint l, GLsizei n, const GLfloat *v)) { writeUniform(l, 2, 1, v, n, UKind::Float); }
GLFN(void, e_glUniform3fv, (GLint l, GLsizei n, const GLfloat *v)) { writeUniform(l, 3, 1, v, n, UKind::Float); }
GLFN(void, e_glUniform4fv, (GLint l, GLsizei n, const GLfloat *v)) { writeUniform(l, 4, 1, v, n, UKind::Float); }
GLFN(void, e_glUniform1iv, (GLint l, GLsizei n, const GLint *v))
{
    if (n == 1)
        e_glUniform1i(l, v[0]);
    else
        writeUniform(l, 1, 1, v, n, UKind::Int);
}
GLFN(void, e_glUniform2iv, (GLint l, GLsizei n, const GLint *v)) { writeUniform(l, 2, 1, v, n, UKind::Int); }
GLFN(void, e_glUniform3iv, (GLint l, GLsizei n, const GLint *v)) { writeUniform(l, 3, 1, v, n, UKind::Int); }
GLFN(void, e_glUniform4iv, (GLint l, GLsizei n, const GLint *v)) { writeUniform(l, 4, 1, v, n, UKind::Int); }
GLFN(void, e_glUniform1uiv, (GLint l, GLsizei n, const GLuint *v)) { writeUniform(l, 1, 1, v, n, UKind::UInt); }
GLFN(void, e_glUniform2uiv, (GLint l, GLsizei n, const GLuint *v)) { writeUniform(l, 2, 1, v, n, UKind::UInt); }
GLFN(void, e_glUniform3uiv, (GLint l, GLsizei n, const GLuint *v)) { writeUniform(l, 3, 1, v, n, UKind::UInt); }
GLFN(void, e_glUniform4uiv, (GLint l, GLsizei n, const GLuint *v)) { writeUniform(l, 4, 1, v, n, UKind::UInt); }
GLFN(void, e_glUniformMatrix4fv, (GLint l, GLsizei n, GLboolean transpose, const GLfloat *v))
{
    if (!transpose)
    {
        writeUniform(l, 4, 4, v, n, UKind::Float);
        return;
    }
    std::vector<GLfloat> t(static_cast<size_t>(n) * 16);
    for (GLsizei k = 0; k < n; ++k)
        for (int r = 0; r < 4; ++r)
            for (int c = 0; c < 4; ++c)
                t[k * 16 + c * 4 + r] = v[k * 16 + r * 4 + c];
    writeUniform(l, 4, 4, t.data(), n, UKind::Float);
}
GLFN(void, e_glUniformMatrix3fv, (GLint l, GLsizei n, GLboolean, const GLfloat *v)) { writeUniform(l, 3, 3, v, n, UKind::Float); }

// framebuffers
GLFN(void, e_glGenFramebuffers, (GLsizei n, GLuint *ids))
{
    for (GLsizei i = 0; i < n; ++i)
        ids[i] = newObj(G->fbo);
}
GLFN(void, e_glDeleteFramebuffers, (GLsizei n, const GLuint *ids))
{
    for (GLsizei i = 0; i < n; ++i)
        if (getObj(G->fbo, ids[i]))
        {
            if (G->drawFbo == ids[i])
                G->drawFbo = 0;
            if (G->readFbo == ids[i])
                G->readFbo = 0;
            G->fbo[ids[i]].reset();
        }
}
GLFN(void, e_glBindFramebuffer, (GLenum target, GLuint id))
{
    if (id && !getObj(G->fbo, id))
    {
        if (id >= G->fbo.size())
            G->fbo.resize(id + 1);
        G->fbo[id] = std::make_unique<Fbo>();
    }
    if (target == GL_FRAMEBUFFER || target == GL_DRAW_FRAMEBUFFER)
        G->drawFbo = id;
    if (target == GL_FRAMEBUFFER || target == GL_READ_FRAMEBUFFER)
        G->readFbo = id;
}
GLFN(void, e_glFramebufferTexture2D, (GLenum target, GLenum attach, GLenum, GLuint tex, GLint))
{
    Fbo *f = getObj(G->fbo, target == GL_READ_FRAMEBUFFER ? G->readFbo : G->drawFbo);
    if (!f)
        return;
    if (G->pass.open)
        closePass(); // (the framebuffer's target changes)
    if (attach == GL_COLOR_ATTACHMENT0)
        f->color = tex;
    else if (attach == GL_DEPTH_ATTACHMENT || attach == GL_DEPTH_STENCIL_ATTACHMENT)
        f->depth = tex;
}
GLFN(void, e_glGenRenderbuffers, (GLsizei n, GLuint *ids))
{
    for (GLsizei i = 0; i < n; ++i)
    {
        ids[i] = newObj(G->rbo);
        GLuint t;
        e_glGenTextures(1, &t);
        G->rbo[ids[i]]->tex = t;
    }
}
GLFN(void, e_glDeleteRenderbuffers, (GLsizei n, const GLuint *ids))
{
    for (GLsizei i = 0; i < n; ++i)
        if (Rbo *r = getObj(G->rbo, ids[i]))
        {
            e_glDeleteTextures(1, &r->tex);
            G->rbo[ids[i]].reset();
        }
}
GLFN(void, e_glBindRenderbuffer, (GLenum, GLuint id)) { G->renderbuffer = id; }
GLFN(void, e_glRenderbufferStorage, (GLenum, GLenum fmt, GLsizei w, GLsizei h))
{
    Rbo *r = getObj(G->rbo, G->renderbuffer);
    if (!r)
        return;
    Tex *t = getObj(G->tex, r->tex);
    if (!t)
        return;
    makeTexture(*t, fmt, w, h, 1);
    t->definedLevels = 1;
}
GLFN(void, e_glFramebufferRenderbuffer, (GLenum target, GLenum attach, GLenum, GLuint rb))
{
    Rbo *r = getObj(G->rbo, rb);
    e_glFramebufferTexture2D(target, attach, GL_TEXTURE_2D, r ? r->tex : 0, 0);
}
GLFN(GLenum, e_glCheckFramebufferStatus, (GLenum target))
{
    const TargetInfo t = targetOf(target == GL_READ_FRAMEBUFFER ? G->readFbo : G->drawFbo);
    return (t.color || t.depth) ? GL_FRAMEBUFFER_COMPLETE : GL_FRAMEBUFFER_INCOMPLETE_MISSING_ATTACHMENT;
}
GLFN(void, e_glGetFramebufferAttachmentParameteriv, (GLenum, GLenum, GLenum, GLint *v)) { *v = 0; }
GLFN(void, e_glBlitFramebuffer, (GLint sx0, GLint sy0, GLint sx1, GLint sy1, GLint dx0, GLint dy0, GLint dx1, GLint dy1, GLbitfield mask, GLenum filter))
{
    if (!(mask & GL_COLOR_BUFFER_BIT))
    {
        warnOnce("depth blits");
        return;
    }
    const TargetInfo s = targetOf(G->readFbo), d = targetOf(G->drawFbo);
    if (!s.color || !d.color)
        return;
    closePass();
    SDL_GPUBlitInfo bi{};
    bi.source.texture = s.color;
    bi.source.x = static_cast<Uint32>(std::min(sx0, sx1));
    bi.source.y = static_cast<Uint32>(std::min(sy0, sy1));
    bi.source.w = static_cast<Uint32>(std::abs(sx1 - sx0));
    bi.source.h = static_cast<Uint32>(std::abs(sy1 - sy0));
    bi.destination.texture = d.color;
    bi.destination.x = static_cast<Uint32>(std::min(dx0, dx1));
    bi.destination.y = static_cast<Uint32>(std::min(dy0, dy1));
    bi.destination.w = static_cast<Uint32>(std::abs(dx1 - dx0));
    bi.destination.h = static_cast<Uint32>(std::abs(dy1 - dy0));
    bi.load_op = SDL_GPU_LOADOP_LOAD;
    const bool fx = (sx1 < sx0) != (dx1 < dx0), fy = (sy1 < sy0) != (dy1 < dy0);
    bi.flip_mode = static_cast<SDL_FlipMode>((fx ? SDL_FLIP_HORIZONTAL : 0) | (fy ? SDL_FLIP_VERTICAL : 0));
    bi.filter = filter == GL_LINEAR ? SDL_GPU_FILTER_LINEAR : SDL_GPU_FILTER_NEAREST;
    if (bi.source.w && bi.source.h && bi.destination.w && bi.destination.h)
        later([bi] { SDL_BlitGPUTexture(cmd(), &bi); });
}

// reading pictures back
void readTexture(SDL_GPUTexture *tex, SDL_GPUTextureFormat fmt, int level, int x, int y, int w, int h, GLenum format, GLenum type, void *out)
{
    if (!tex || w <= 0 || h <= 0 || !out)
        return;
    const Uint32 bpp = SDL_GPUTextureFormatTexelBlockSize(fmt);
    finishNow();
    SDL_GPUTransferBufferCreateInfo ti{};
    ti.usage = SDL_GPU_TRANSFERBUFFERUSAGE_DOWNLOAD;
    ti.size = static_cast<Uint32>(w * h) * bpp;
    SDL_GPUTransferBuffer *tb = SDL_CreateGPUTransferBuffer(G->dev, &ti);
    SDL_GPUCommandBuffer *cb = SDL_AcquireGPUCommandBuffer(G->dev);
    SDL_GPUCopyPass *cp = SDL_BeginGPUCopyPass(cb);
    SDL_GPUTextureRegion src{};
    src.texture = tex;
    src.mip_level = static_cast<Uint32>(level);
    src.x = static_cast<Uint32>(x);
    src.y = static_cast<Uint32>(y);
    src.w = static_cast<Uint32>(w);
    src.h = static_cast<Uint32>(h);
    src.d = 1;
    SDL_GPUTextureTransferInfo dst{tb, 0, static_cast<Uint32>(w), static_cast<Uint32>(h)};
    SDL_DownloadFromGPUTexture(cp, &src, &dst);
    SDL_EndGPUCopyPass(cp);
    step6640("read back: submit");
    SDL_GPUFence *f = SDL_SubmitGPUCommandBufferAndAcquireFence(cb);
    step6640("read back: waiting for the GPU (fence)");
    SDL_WaitForGPUFences(G->dev, true, &f, 1);
    SDL_ReleaseGPUFence(G->dev, f);
    step6640("read back: map");
    const auto *m = static_cast<const uint8_t *>(SDL_MapGPUTransferBuffer(G->dev, tb, false));
    const bool rgba8 = fmt == SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM;
    int outBpp = 4;
    if (format == GL_RGB && type == GL_UNSIGNED_BYTE)
        outBpp = 3;
    else if ((format == GL_RED || format == GL_RED_INTEGER) && type == GL_UNSIGNED_BYTE)
        outBpp = 1;
    else if (format == GL_RG && type == GL_UNSIGNED_BYTE)
        outBpp = 2;
    else if (type == GL_FLOAT)
        outBpp = 4 * (format == GL_RED ? 1 : format == GL_RGB ? 3 : 4);
    size_t pitch = static_cast<size_t>(w) * outBpp;
    const size_t a = static_cast<size_t>(std::max(1, G->packAlign));
    pitch = (pitch + a - 1) / a * a;
    auto *o = static_cast<uint8_t *>(out);
    for (int row = 0; row < h; ++row)
    {
        const uint8_t *s = m + static_cast<size_t>(row) * w * bpp;
        uint8_t *dd = o + row * pitch;
        if (static_cast<int>(bpp) == outBpp)
            std::memcpy(dd, s, static_cast<size_t>(w) * bpp);
        else if (rgba8 && outBpp == 3)
            for (int i = 0; i < w; ++i)
                std::memcpy(dd + i * 3, s + i * 4, 3);
        else
        {
            warnOnce("reading a picture back in another format");
            std::memcpy(dd, s, static_cast<size_t>(w) * std::min<Uint32>(bpp, static_cast<Uint32>(outBpp)));
        }
    }
    SDL_UnmapGPUTransferBuffer(G->dev, tb);
    SDL_ReleaseGPUTransferBuffer(G->dev, tb);
}
GLFN(void, e_glReadPixels, (GLint x, GLint y, GLsizei w, GLsizei h, GLenum format, GLenum type, void *out))
{
    const TargetInfo t = targetOf(G->readFbo);
    readTexture(t.color, t.colorFmt, 0, x, y, w, h, format, type, out);
}
GLFN(void, e_glGetTexImage, (GLenum, GLint level, GLenum format, GLenum type, void *out))
{
    Tex *t = boundTex();
    if (!t || !t->t)
        return;
    readTexture(t->t, t->fmt, level, 0, 0, std::max(1, t->w >> level), std::max(1, t->h >> level), format, type, out);
}
// port 6625: what librw and its drawing code (ps2x_librw_draw.cpp) ask besides
GLenum uniformType(const UMember &m)
{
    if (m.matrixStride)
        return m.columns == 4 ? GL_FLOAT_MAT4 : m.columns == 3 ? GL_FLOAT_MAT3 : GL_FLOAT_MAT2;
    static const GLenum f[] = {GL_FLOAT, GL_FLOAT_VEC2, GL_FLOAT_VEC3, GL_FLOAT_VEC4};
    static const GLenum i[] = {GL_INT, GL_INT_VEC2, GL_INT_VEC3, GL_INT_VEC4};
    static const GLenum u[] = {GL_UNSIGNED_INT, GL_UNSIGNED_INT_VEC2, GL_UNSIGNED_INT_VEC3, GL_UNSIGNED_INT_VEC4};
    static const GLenum b[] = {GL_BOOL, GL_BOOL_VEC2, GL_BOOL_VEC3, GL_BOOL_VEC4};
    const int n = std::clamp(static_cast<int>(m.rows), 1, 4) - 1;
    switch (m.kind)
    {
    case UKind::Int: return i[n];
    case UKind::UInt: return u[n];
    case UKind::Bool: return b[n];
    default: return f[n];
    }
}
void putName(const std::string &s, GLsizei max, GLsizei *len, GLchar *name)
{
    const GLsizei n = std::max<GLsizei>(0, std::min<GLsizei>(max - 1, static_cast<GLsizei>(s.size())));
    if (name && max > 0)
    {
        std::memcpy(name, s.data(), static_cast<size_t>(n));
        name[n] = 0;
    }
    if (len)
        *len = n;
}
GLFN(void, e_glGetActiveUniform, (GLuint p, GLuint index, GLsizei max, GLsizei *len, GLint *size, GLenum *type, GLchar *name))
{
    const Prog *pr = getObj(G->prog, p);
    if (!pr || index >= pr->entries.size())
        return;
    const UEntry &e = pr->entries[index];
    GLenum t = GL_FLOAT;
    if (e.fsSampler >= 0 || e.vsSampler >= 0)
    {
        const bool isInt = e.fsSampler >= 0 ? (static_cast<size_t>(e.fsSampler) < pr->p.fs.samplerIsInt.size() && pr->p.fs.samplerIsInt[e.fsSampler])
                                            : (static_cast<size_t>(e.vsSampler) < pr->p.vs.samplerIsInt.size() && pr->p.vs.samplerIsInt[e.vsSampler]);
        t = isInt ? GL_UNSIGNED_INT_SAMPLER_2D : GL_SAMPLER_2D;
    }
    else if (e.vs >= 0)
        t = uniformType(pr->p.vs.members[e.vs]);
    else if (e.fs >= 0)
        t = uniformType(pr->p.fs.members[e.fs]);
    if (size)
        *size = static_cast<GLint>(e.arraySize);
    if (type)
        *type = t;
    putName(e.arraySize > 1 ? e.name + "[0]" : e.name, max, len, name);
}
GLFN(void, e_glGetActiveAttrib, (GLuint p, GLuint index, GLsizei max, GLsizei *len, GLint *size, GLenum *type, GLchar *name))
{
    const Prog *pr = getObj(G->prog, p);
    if (!pr || index >= pr->p.inputs.size())
        return;
    if (size)
        *size = 1;
    if (type)
        *type = GL_FLOAT_VEC4;
    putName(pr->p.inputs[index].first, max, len, name);
}
void getUniform(GLuint p, GLint location, void *out) // (the 4-byte values, as stored)
{
    const Prog *pr = getObj(G->prog, p);
    if (!pr || location < 0)
        return;
    const int ei = location >> 8, elem = location & 0xFF;
    if (ei >= static_cast<int>(pr->entries.size()))
        return;
    const UEntry &e = pr->entries[ei];
    if (e.fsSampler >= 0 || e.vsSampler >= 0)
    {
        const GLint unit = e.fsSampler >= 0 ? pr->fsSamplerUnit[e.fsSampler] : pr->vsSamplerUnit[e.vsSampler];
        std::memcpy(out, &unit, 4);
        return;
    }
    const std::vector<uint8_t> &blk = e.vs >= 0 ? pr->vsBlock : pr->fsBlock;
    const UMember &m = e.vs >= 0 ? pr->p.vs.members[e.vs] : pr->p.fs.members[e.fs];
    const uint32_t base = m.offset + static_cast<uint32_t>(elem) * m.arrayStride;
    auto *o = static_cast<uint8_t *>(out);
    for (uint32_t c = 0; c < m.columns; ++c)
    {
        const uint32_t at = base + (m.matrixStride ? c * m.matrixStride : 0);
        if (at + m.rows * 4 <= blk.size())
            std::memcpy(o + c * m.rows * 4, blk.data() + at, m.rows * 4);
    }
}
GLFN(void, e_glGetUniformfv, (GLuint p, GLint l, GLfloat *v)) { getUniform(p, l, v); }
GLFN(void, e_glGetUniformiv, (GLuint p, GLint l, GLint *v)) { getUniform(p, l, v); }
GLFN(void, e_glGetBooleanv, (GLenum n, GLboolean *v))
{
    switch (n)
    {
    case GL_DEPTH_WRITEMASK: *v = G->depthMask ? GL_TRUE : GL_FALSE; break;
    case GL_COLOR_WRITEMASK:
        for (int i = 0; i < 4; ++i)
            v[i] = G->colorMask[i] ? GL_TRUE : GL_FALSE;
        break;
    case GL_BLEND: *v = G->blend; break;
    case GL_DEPTH_TEST: *v = G->depthTest; break;
    case GL_CULL_FACE: *v = G->cull; break;
    case GL_SCISSOR_TEST: *v = G->scissorTest; break;
    case GL_STENCIL_TEST: *v = G->stencilTest; break;
    default: *v = GL_FALSE; break;
    }
}
GLFN(void, e_glGetFloatv, (GLenum n, GLfloat *v))
{
    switch (n)
    {
    case 0x84FF: *v = 1.0f; break; // GL_MAX_TEXTURE_MAX_ANISOTROPY_EXT (none here yet)
    case GL_COLOR_CLEAR_VALUE: std::memcpy(v, G->clearC, sizeof G->clearC); break;
    case GL_DEPTH_CLEAR_VALUE: *v = static_cast<GLfloat>(G->clearD); break;
    case GL_VIEWPORT:
        for (int i = 0; i < 4; ++i)
            v[i] = static_cast<GLfloat>(G->vp[i]);
        break;
    default: *v = 0.0f; break;
    }
}
// program binaries: none (no OpenGL driver to make them); a program "loaded" from one isn't linked, so it is built from
// its text
GLFN(void, e_glProgramParameteri, (GLuint, GLenum, GLint)) {}
GLFN(void, e_glGetProgramBinary, (GLuint, GLsizei, GLsizei *len, GLenum *format, void *))
{
    if (len)
        *len = 0;
    if (format)
        *format = 0;
}
GLFN(void, e_glProgramBinary, (GLuint p, GLenum, const void *, GLsizei))
{
    if (Prog *pr = getObj(G->prog, p))
        pr->linked = false;
}
// uniform blocks: librw's own aren't used (RW_GL_USE_UBOS is off); a program's explicit block is named, not filled yet
GLFN(GLuint, e_glGetUniformBlockIndex, (GLuint p, const GLchar *name))
{
    const Prog *pr = getObj(G->prog, p);
    if (!pr || !name)
        return GL_INVALID_INDEX;
    for (const auto *st : {&pr->p.vs, &pr->p.fs})
        for (size_t i = 0; i < st->blocks.size(); ++i)
            if (st->blocks[i].name == name)
                return static_cast<GLuint>(i);
    return GL_INVALID_INDEX;
}
GLFN(void, e_glUniformBlockBinding, (GLuint, GLuint, GLuint)) { warnOnce("uniform block bindings"); }
GLFN(void, e_glGetCompressedTexImage, (GLenum, GLint, void *)) { warnOnce("reading a compressed texture back"); }
// a part of the read framebuffer copied into the bound texture (both kept in OpenGL's row order: no turning over)
GLFN(void, e_glCopyTexSubImage2D, (GLenum, GLint level, GLint xoff, GLint yoff, GLint x, GLint y, GLsizei w, GLsizei h))
{
    Tex *t = boundTex();
    const TargetInfo s = targetOf(G->readFbo);
    if (!t || !t->t || !s.color || w <= 0 || h <= 0)
        return;
    const int sx = std::max(x, 0), sy = std::max(y, 0);
    const int cw = std::min(w - (sx - x), s.w - sx), ch = std::min(h - (sy - y), s.h - sy);
    if (cw <= 0 || ch <= 0)
        return;
    closePass();
    SDL_GPUTexture *src = s.color, *dst = t->t;
    const bool same = s.colorFmt == t->fmt;
    const Uint32 dx = static_cast<Uint32>(xoff + (sx - x)), dy = static_cast<Uint32>(yoff + (sy - y)), lv = static_cast<Uint32>(level);
    later([src, dst, same, sx, sy, cw, ch, dx, dy, lv] {
        if (same)
        {
            SDL_GPUCopyPass *cp = SDL_BeginGPUCopyPass(cmd());
            SDL_GPUTextureLocation a{src, 0, 0, static_cast<Uint32>(sx), static_cast<Uint32>(sy), 0}, b{dst, lv, 0, dx, dy, 0};
            SDL_CopyGPUTextureToTexture(cp, &a, &b, static_cast<Uint32>(cw), static_cast<Uint32>(ch), 1, false);
            SDL_EndGPUCopyPass(cp);
        }
        else // (another format: drawn across, if the texture can be drawn into)
        {
            SDL_GPUBlitInfo bi{};
            bi.source = {src, 0, 0, static_cast<Uint32>(sx), static_cast<Uint32>(sy), static_cast<Uint32>(cw), static_cast<Uint32>(ch)};
            bi.destination = {dst, lv, 0, dx, dy, static_cast<Uint32>(cw), static_cast<Uint32>(ch)};
            bi.load_op = SDL_GPU_LOADOP_LOAD;
            bi.filter = SDL_GPU_FILTER_NEAREST;
            SDL_BlitGPUTexture(cmd(), &bi);
        }
    });
    t->definedLevels = std::max(t->definedLevels, level + 1);
}
GLFN(void, e_glReadBuffer, (GLenum)) {}
GLFN(void, e_glDrawBuffer, (GLenum)) {}

struct ProcEntry
{
    const char *name;
    void *fn;
};
#define P(n) {#n, reinterpret_cast<void *>(&e_##n)}
// port 6628: a clear OpenGL limits (colour mask, stencil write mask, scissor box) drawn as one triangle over the
// target with those limits: depth always passes and is written as the clear value, stencil replaced by it
void clearByDraw(bool color, bool depth, bool stencil)
{
    static GLuint prog = 0, vao = 0;
    static GLint locC = -1, locD = -1;
    if (!prog)
    {
        static const char *vs = "#version 330\nuniform float uPs2xClearZ6628;\nvoid main()\n{\n"
                                "    vec2 p = vec2(float((gl_VertexID << 1) & 2), float(gl_VertexID & 2)) * 2.0 - 1.0;\n"
                                "    gl_Position = vec4(p, uPs2xClearZ6628 * 2.0 - 1.0, 1.0);\n}\n";
        static const char *fs = "#version 330\nuniform vec4 uPs2xClearC6628;\nout vec4 o;\nvoid main() { o = uPs2xClearC6628; }\n";
        // port 6650: DIRECTX 9 (shader model 3) has no gl_VertexID: the triangle's corners from a buffer instead
        static const char *vs9 = "#version 330\nuniform float uPs2xClearZ6628;\nin vec2 ps2xClearPos6650;\nvoid main()\n{\n"
                                 "    gl_Position = vec4(ps2xClearPos6650, uPs2xClearZ6628 * 2.0 - 1.0, 1.0);\n}\n";
        const GLuint v = e_glCreateShader(GL_VERTEX_SHADER), f = e_glCreateShader(GL_FRAGMENT_SHADER);
        if (G->d3d9)
            vs = vs9;
        e_glShaderSource(v, 1, &vs, nullptr);
        e_glShaderSource(f, 1, &fs, nullptr);
        e_glCompileShader(v);
        e_glCompileShader(f);
        prog = e_glCreateProgram();
        e_glAttachShader(prog, v);
        e_glAttachShader(prog, f);
        if (G->d3d9) // port 6650
            e_glBindAttribLocation(prog, 0, "ps2xClearPos6650");
        e_glLinkProgram(prog);
        locC = e_glGetUniformLocation(prog, "uPs2xClearC6628");
        locD = e_glGetUniformLocation(prog, "uPs2xClearZ6628");
        e_glGenVertexArrays(1, &vao);
        if (G->d3d9) // port 6650: the corners, in a buffer of the triangle's own vertex array
        {
            static const float corners[6] = {-1.0f, -1.0f, 3.0f, -1.0f, -1.0f, 3.0f};
            GLuint vbo = 0;
            const GLuint oldVao = G->boundVao;
            GLuint *arr = bufferTarget(GL_ARRAY_BUFFER);
            const GLuint oldArr = arr ? *arr : 0;
            e_glGenBuffers(1, &vbo);
            e_glBindVertexArray(vao);
            e_glBindBuffer(GL_ARRAY_BUFFER, vbo);
            e_glBufferData(GL_ARRAY_BUFFER, sizeof corners, corners, GL_STATIC_DRAW);
            e_glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, nullptr);
            e_glEnableVertexAttribArray(0);
            e_glBindBuffer(GL_ARRAY_BUFFER, oldArr);
            e_glBindVertexArray(oldVao);
        }
    }
    Prog *pr = getObj(G->prog, prog);
    if (!pr || !pr->linked)
    {
        warnOnce("a clear with a mask or scissor box (its program didn't build)");
        return;
    }
    // the state the draw needs, the game's put back after
    const GLuint program = G->program, boundVao = G->boundVao;
    const bool blend = G->blend, depthTest = G->depthTest, cull = G->cull, stencilTest = G->stencilTest, polyOffset = G->polyOffsetFill;
    const GLenum depthFunc = G->depthFunc, stFunc = G->stFunc, stFail = G->stFail, stZFail = G->stZFail, stZPass = G->stZPass;
    const bool depthMask = G->depthMask;
    bool colorMask[4];
    std::memcpy(colorMask, G->colorMask, sizeof colorMask);
    const GLint stRef = G->stRef;
    const GLuint stMask = G->stMask;
    GLint vp[4];
    std::memcpy(vp, G->vp, sizeof vp);
    G->program = prog;
    G->boundVao = vao;
    e_glUniform4f(locC, G->clearC[0], G->clearC[1], G->clearC[2], G->clearC[3]);
    e_glUniform1f(locD, static_cast<GLfloat>(std::clamp(G->clearD, 0.0, 1.0)));
    G->blend = false;
    G->cull = false;
    G->polyOffsetFill = false;
    G->depthTest = depth;
    G->depthFunc = GL_ALWAYS;
    G->depthMask = depth;
    if (!color)
        G->colorMask[0] = G->colorMask[1] = G->colorMask[2] = G->colorMask[3] = false;
    G->stencilTest = stencil;
    G->stFunc = GL_ALWAYS;
    G->stFail = G->stZFail = G->stZPass = GL_REPLACE;
    G->stRef = G->clearS;
    G->stMask = 0xFF;
    const TargetInfo t = targetOf(G->drawFbo);
    G->vp[0] = G->vp[1] = 0;
    G->vp[2] = t.w;
    G->vp[3] = t.h;
    recordDraw(GL_TRIANGLES, 0, 3, false, 0, 0);
    G->program = program;
    G->boundVao = boundVao;
    G->blend = blend;
    G->cull = cull;
    G->polyOffsetFill = polyOffset;
    G->depthTest = depthTest;
    G->depthFunc = depthFunc;
    G->depthMask = depthMask;
    std::memcpy(G->colorMask, colorMask, sizeof colorMask);
    G->stencilTest = stencilTest;
    G->stFunc = stFunc;
    G->stFail = stFail;
    G->stZFail = stZFail;
    G->stZPass = stZPass;
    G->stRef = stRef;
    G->stMask = stMask;
    std::memcpy(G->vp, vp, sizeof vp);
}

const ProcEntry kProcs[] = {
    P(glGetString), P(glGetStringi), P(glGetIntegerv), P(glGetError), P(glFinish), P(glFlush), P(glTextureBarrier), {"glTextureBarrierNV", reinterpret_cast<void *>(&e_glTextureBarrier)}, P(glEnable), P(glDisable), P(glIsEnabled),
    P(glBlendFunc), P(glBlendFuncSeparate), P(glBlendEquation), P(glBlendEquationSeparate), P(glDepthFunc), P(glDepthMask), P(glCullFace),
    P(glFrontFace), P(glColorMask), P(glViewport), P(glScissor), P(glPolygonOffset), P(glStencilFunc), P(glStencilOp), P(glStencilMask),
    P(glClearColor), P(glClearDepth), P(glClearStencil), P(glClear), P(glPixelStorei), P(glGenTextures), P(glDeleteTextures),
    // (port 9951: glTexImage3D / glCopyImageSubData in the next line)
    P(glActiveTexture), P(glBindTexture), P(glTexImage2D), P(glTexImage3D), P(glCopyImageSubData), P(glTexSubImage2D), P(glCompressedTexImage2D), P(glTexParameteri),
    P(glTexParameterf), P(glTexParameteriv), P(glGenerateMipmap), P(glGenBuffers), P(glDeleteBuffers), P(glBindBuffer), P(glBufferData),
    P(glBufferSubData), P(glBindBufferBase), P(glBindBufferRange), P(glGenVertexArrays), P(glDeleteVertexArrays), P(glBindVertexArray),
    P(glEnableVertexAttribArray), P(glDisableVertexAttribArray), P(glVertexAttribPointer), P(glVertexAttrib2fv), P(glVertexAttrib3fv),
    P(glVertexAttrib4fv), P(glVertexAttrib4f), P(glDrawArrays), P(glDrawElements), P(glCreateShader), P(glShaderSource),
    P(glCompileShader), P(glGetShaderiv), P(glGetShaderInfoLog), P(glDeleteShader), P(glCreateProgram), P(glAttachShader),
    P(glDetachShader), P(glBindAttribLocation), P(glLinkProgram), P(glGetProgramiv), P(glGetProgramInfoLog), P(glDeleteProgram),
    P(glUseProgram), P(glGetUniformLocation), P(glGetAttribLocation), P(glUniform1i), P(glUniform1f), P(glUniform2f), P(glUniform4f),
    P(glUniform4i), P(glUniform1fv), P(glUniform2fv), P(glUniform3fv), P(glUniform4fv), P(glUniform1iv), P(glUniform2iv),
    P(glUniform3iv), P(glUniform4iv), P(glUniform1uiv), P(glUniform2uiv), P(glUniform3uiv), P(glUniform4uiv), P(glUniformMatrix4fv),
    P(glUniformMatrix3fv), P(glGenFramebuffers), P(glDeleteFramebuffers), P(glBindFramebuffer), P(glFramebufferTexture2D),
    P(glGenRenderbuffers), P(glDeleteRenderbuffers), P(glBindRenderbuffer), P(glRenderbufferStorage), P(glFramebufferRenderbuffer),
    P(glCheckFramebufferStatus), P(glGetFramebufferAttachmentParameteriv), P(glBlitFramebuffer), P(glReadPixels), P(glGetTexImage),
    P(glReadBuffer), P(glDrawBuffer),
    P(glGetActiveUniform), P(glGetActiveAttrib), P(glGetUniformfv), P(glGetUniformiv), P(glGetBooleanv), P(glGetFloatv),
    P(glProgramParameteri), P(glGetProgramBinary), P(glProgramBinary), P(glGetUniformBlockIndex), P(glUniformBlockBinding),
    P(glGetCompressedTexImage), P(glCopyTexSubImage2D),
};
#undef P

void makeBackbuffer(int w, int h)
{
    closePass();
    releaseLater(G->backColor);
    releaseLater(G->backDepth);
    SDL_GPUTextureCreateInfo ci{};
    ci.type = SDL_GPU_TEXTURETYPE_2D;
    ci.format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM;
    ci.usage = SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER;
    ci.width = static_cast<Uint32>(std::max(w, 1));
    ci.height = static_cast<Uint32>(std::max(h, 1));
    ci.layer_count_or_depth = 1;
    ci.num_levels = 1;
    G->backColor = SDL_CreateGPUTexture(G->dev, &ci);
    ci.format = G->depthFmt;
    ci.usage = SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET;
    G->backDepth = SDL_CreateGPUTexture(G->dev, &ci);
    G->backW = static_cast<int>(ci.width);
    G->backH = static_cast<int>(ci.height);
}

SDL_GPUTexture *onePixel(SDL_GPUTextureFormat fmt, bool arr9951 = false)
{
    SDL_GPUTextureCreateInfo ci{};
    ci.type = arr9951 ? SDL_GPU_TEXTURETYPE_2D_ARRAY : SDL_GPU_TEXTURETYPE_2D; // (port 9951)
    ci.format = fmt;
    ci.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER;
    ci.width = ci.height = 1;
    ci.layer_count_or_depth = 1;
    ci.num_levels = 1;
    SDL_GPUTexture *t = SDL_CreateGPUTexture(G->dev, &ci);
    Tex tmp;
    tmp.t = t;
    tmp.w = tmp.h = 1;
    std::vector<uint8_t> px(SDL_GPUTextureFormatTexelBlockSize(fmt), 0);
    if (fmt == SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM)
        px[3] = 255;
    uploadTexture(tmp, 0, 0, 0, 1, 1, px);
    return t;
}
} // namespace

bool start(SDL_Window *window, const char *driver, bool vsync)
{
    if (G)
        return true;
    G = new Ctx();
    for (auto &g : G->generic)
    {
        g[0] = g[1] = g[2] = 0;
        g[3] = 1;
    }
    G->win = window;
    G->vsync = vsync;
#if defined(PS2X_GLGPU_DEBUG)
    const bool debug = true;
#else
    // port 6630: PS2X_GLGPU_DEBUG=1: SDL_GPU's debug mode (the Vulkan validation layers when they are installed, the
    // DirectX 12 debug layer), its messages in the log
    const char *dbgEnv = std::getenv("PS2X_GLGPU_DEBUG");
    const bool debug = dbgEnv && dbgEnv[0] == '1';
    if (debug)
    {
        SDL_SetLogPriority(SDL_LOG_CATEGORY_GPU, SDL_LOG_PRIORITY_VERBOSE);
        std::fprintf(stderr, "[gfx] port 6630: SDL_GPU debug mode on (PS2X_GLGPU_DEBUG=1)\n");
    }
#endif
    // port 6627: SPIR-V for Vulkan, DXBC (made here from the SPIR-V) for DirectX 12
    // port 6650: "direct3d9": our own layer on Direct3D 9 (ps2x_gpu9.cpp; SDL 3 has no DirectX 9 driver)
#if defined(_WIN32)
    if (driver && std::strcmp(driver, "direct3d9") == 0)
    {
        G->d3d9 = true;
        setShaderModel3(true); // port 6651
        G->dev = ps2x::gpu9::CreateDevice(window, vsync);
    }
    else
#endif
        G->dev = SDL_CreateGPUDevice(SDL_GPU_SHADERFORMAT_SPIRV | SDL_GPU_SHADERFORMAT_DXBC, debug, driver);
    if (!G->dev)
    {
        std::fprintf(stderr, "[gfx] port 6621: no SDL_GPU device (%s): %s\n", driver ? driver : "any", SDL_GetError());
        delete G;
        G = nullptr;
        return false;
    }
    G->driver = SDL_GetGPUDeviceDriver(G->dev);
    G->dxbc = !G->d3d9 && (SDL_GetGPUShaderFormats(G->dev) & SDL_GPU_SHADERFORMAT_SPIRV) == 0; // port 6627 (6650: not DIRECTX 9's)
    if (!SDL_ClaimWindowForGPUDevice(G->dev, window))
    {
        std::fprintf(stderr, "[gfx] port 6621: SDL_GPU can't draw in the window: %s\n", SDL_GetError());
        SDL_DestroyGPUDevice(G->dev);
        delete G;
        G = nullptr;
        return false;
    }
    setVsync(vsync);
    if (SDL_GPUTextureSupportsFormat(G->dev, SDL_GPU_TEXTUREFORMAT_D24_UNORM_S8_UINT, SDL_GPU_TEXTURETYPE_2D,
                                     SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER))
        G->depthFmt = SDL_GPU_TEXTUREFORMAT_D24_UNORM_S8_UINT;
    int w = 0, h = 0;
    SDL_GetWindowSizeInPixels(window, &w, &h);
    makeBackbuffer(w, h);
    G->black = onePixel(SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM);
    G->blackInt = onePixel(SDL_GPU_TEXTUREFORMAT_R8_UNORM); // port 6632
    if (!G->d3d9)
        G->blackArr9951 = onePixel(SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, true); // port 9951
    {
        SDL_GPUBufferCreateInfo ci{};
        ci.usage = SDL_GPU_BUFFERUSAGE_VERTEX; // port 6636: vertices only (indices: istreamBuf)
        ci.size = 64 * 1024;
        G->streamBuf = SDL_CreateGPUBuffer(G->dev, &ci);
        G->streamBufSize = ci.size;
        ci.usage = SDL_GPU_BUFFERUSAGE_INDEX;
        G->istreamBuf = SDL_CreateGPUBuffer(G->dev, &ci);
        G->istreamBufSize = ci.size;
    }
    G->versionStr = "3.3.0 ps2x on SDL_GPU (" + G->driver + ")";
    G->rendererStr = "SDL_GPU " + G->driver;
    G->vp[2] = G->sc[2] = G->backW;
    G->vp[3] = G->sc[3] = G->backH;
    std::fprintf(stderr, "[gfx] port 6621: OpenGL calls answered on SDL_GPU (%s), %dx%d\n", G->driver.c_str(), G->backW, G->backH);
    if (!g_watch6640) // port 6640
    {
        g_watch6640 = new Watch6640();
        g_watch6640->th = std::thread([] {
            ThreadNaming::SetCurrentThreadName("SDL_GPU watch");
            uint64_t last = ~0ull;
            int still = 0;
            std::unique_lock<std::mutex> lock(g_watch6640->m);
            while (!g_watch6640->cv.wait_for(lock, std::chrono::seconds(1), [] { return g_watch6640->quit; }))
            {
                const uint64_t now = g_stepCount6640.load(std::memory_order_relaxed);
                still = now == last ? still + 1 : 0;
                last = now;
                if (still == 5 || (still > 5 && still % 30 == 0))
                    std::fprintf(stderr, "[gfx] port 6640: nothing has moved in the drawing layer for %d s: game / window thread at \"%s\", render thread at \"%s\", frame %llu\n",
                                 still, g_stepGame6640.load(), g_stepRender6640.load(), G ? static_cast<unsigned long long>(G->frameNo) : 0ull);
            }
        });
    }
    // port 6623: the render thread (PS2X_6623_OFF=1: none)
    const char *off6623 = std::getenv("PS2X_6623_OFF");
    if (off6623 && off6623[0] == '1')
        std::fprintf(stderr, "[gfx] port 6623: off (PS2X_6623_OFF=1): SDL_GPU commands recorded on the game thread\n");
    else
    {
        finishNow(); // (start's own uploads first, on this thread)
        W = new Worker();
        W->th = std::thread(workerLoop);
        std::fprintf(stderr, "[gfx] port 6623: SDL_GPU commands recorded and submitted on a render thread of their own\n");
    }
    return true;
}

bool running() { return G != nullptr; }
const char *driverName() { return G ? G->driver.c_str() : ""; }

void *getProc(const char *name)
{
    if (!G || !name)
        return nullptr;
    for (const ProcEntry &p : kProcs)
        if (std::strcmp(p.name, name) == 0)
            return p.fn;
    // port 6628: a function asked for once the game runs (not by the loaders at start, which ask for everything) that
    // isn't here: logged once, as its caller may quietly skip what it does
    if (G->frameNo > 0)
        warnOnce((std::string("function ") + name).c_str());
    return nullptr;
}

void setVsync(bool on)
{
    if (!G)
        return;
    drain(); // (port 6623: the swapchain changed only with the render thread idle)
    G->vsync = on;
    SDL_GPUPresentMode mode = SDL_GPU_PRESENTMODE_VSYNC;
    if (!on)
    {
        if (SDL_WindowSupportsGPUPresentMode(G->dev, G->win, SDL_GPU_PRESENTMODE_IMMEDIATE))
            mode = SDL_GPU_PRESENTMODE_IMMEDIATE;
        else if (SDL_WindowSupportsGPUPresentMode(G->dev, G->win, SDL_GPU_PRESENTMODE_MAILBOX))
            mode = SDL_GPU_PRESENTMODE_MAILBOX;
    }
    SDL_SetGPUSwapchainParameters(G->dev, G->win, SDL_GPU_SWAPCHAINCOMPOSITION_SDR, mode);
}

void windowResized(int w, int h)
{
    if (G && (w != G->backW || h != G->backH) && w > 0 && h > 0)
        makeBackbuffer(w, h);
}

// port 6633: PS2X_GLGPU_DUMP=N: at the end of frame N, each picture drawn into (the window's and every framebuffer's)
// saved as logs/glgpu_dump_<frame>_<what>.bmp, with a log line saying how much of it isn't black; then the same
// line (no file) for every other texture of 64x64 or more, so a black picture shows where the black starts
void dumpPictures()
{
    static long long at = -2;
    if (at == -2)
    {
        const char *e = std::getenv("PS2X_GLGPU_DUMP");
        at = e && *e ? std::atoll(e) : -1;
        if (at >= 0)
            std::fprintf(stderr, "[gfx] port 6633: pictures saved at the end of frame %lld (PS2X_GLGPU_DUMP)\n", at);
    }
    if (at < 0 || G->frameNo != static_cast<unsigned long long>(at) + 1) // (frameNo already counts this frame)
        return;
    const char *base = SDL_GetBasePath();
    const std::string dir = std::string(base ? base : "") + "logs/";
    auto one = [&](SDL_GPUTexture *tex, int w, int h, const std::string &what, bool save) {
        std::vector<uint8_t> px(static_cast<size_t>(w) * h * 4);
        const int keepAlign = G->packAlign;
        G->packAlign = 1;
        readTexture(tex, SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, 0, 0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, px.data());
        G->packAlign = keepAlign;
        size_t lit = 0;
        double sum[4] = {0, 0, 0, 0};
        for (size_t i = 0; i < px.size(); i += 4)
        {
            lit += (px[i] | px[i + 1] | px[i + 2]) != 0;
            for (int c = 0; c < 4; ++c)
                sum[c] += px[i + c];
        }
        const double n = static_cast<double>(w) * h;
        std::fprintf(stderr, "[gfx] port 6633: frame %lld %s %dx%d: %.1f%% not black, average r %.0f g %.0f b %.0f a %.0f\n",
                     at, what.c_str(), w, h, 100.0 * lit / n, sum[0] / n, sum[1] / n, sum[2] / n, sum[3] / n);
        if (!save)
            return;
        const std::string path = dir + "glgpu_dump_" + std::to_string(at) + "_" + what + ".bmp";
        FILE *f = std::fopen(path.c_str(), "wb");
        if (!f)
            return;
        // (32-bit BMP, rows bottom first as OpenGL has them; BGRA)
        const uint32_t dataSize = static_cast<uint32_t>(px.size());
        uint8_t hd[54] = {'B', 'M'};
        auto put32 = [&](int at, uint32_t v) { std::memcpy(hd + at, &v, 4); };
        put32(2, 54 + dataSize);
        put32(10, 54);
        put32(14, 40);
        put32(18, static_cast<uint32_t>(w));
        put32(22, static_cast<uint32_t>(h));
        hd[26] = 1;
        hd[28] = 32;
        put32(34, dataSize);
        std::fwrite(hd, 1, 54, f);
        for (size_t i = 0; i < px.size(); i += 4)
            std::swap(px[i], px[i + 2]);
        std::fwrite(px.data(), 1, px.size(), f);
        std::fclose(f);
    };
    one(G->backColor, G->backW, G->backH, "window", true);
    std::vector<GLuint> targets;
    for (size_t i = 0; i < G->fbo.size(); ++i)
        if (G->fbo[i] && G->fbo[i]->color)
            targets.push_back(G->fbo[i]->color);
    for (size_t i = 0; i < G->tex.size(); ++i)
    {
        const Tex *t = G->tex[i].get();
        if (!t || !t->t || t->fmt != SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM || t->definedLevels == 0)
            continue;
        const bool target = std::find(targets.begin(), targets.end(), static_cast<GLuint>(i)) != targets.end();
        if (!target && (t->w < 64 || t->h < 64))
            continue;
        one(t->t, t->w, t->h, (target ? "target" : "texture") + std::to_string(i), target);
    }
}

void present()
{
    if (!G)
        return;
    closePass();
    if (tracing()) // port 6628
        std::fprintf(stderr, "[gfx] port 6628 trace: frame %llu ends\n", static_cast<unsigned long long>(G->frameNo));
    ++G->frameNo;
    if (G->stats < 0)
    {
        const char *e = std::getenv("PS2X_GLGPU_STATS");
        G->stats = e && e[0] == '1' ? 1 : 0;
    }
    if (G->stats && ++G->statFrames % 300 == 0)
    {
        std::fprintf(stderr, "[gfx] port 6624: per frame (last 300): %.1f passes, %.1f draws, %.1f KB streamed\n", G->statPasses / 300.0,
                     G->statDraws / 300.0, G->statStream / 300.0 / 1024.0);
        G->statPasses = G->statDraws = G->statStream = 0;
        std::string why; // port 6628: and the draws left out
        for (int i = 0; i < 11; ++i)
            if (G->skips[i])
                why += std::string(why.empty() ? "" : ", ") + kSkipWhy[i] + " " + std::to_string(G->skips[i]);
        std::fprintf(stderr, "[gfx] port 6628: draws left out (last 300 frames): %s\n", why.empty() ? "none" : why.c_str());
        std::memset(G->skips, 0, sizeof G->skips);
    }
    // port 6623: the frame's commands submitted on the render thread; then (on the window's thread, as SDL_GPU wants)
    // the swapchain picture taken and the frame copied in, in a command buffer of its own
    later([] {
        if (G->cmd)
        {
            PS2X_ZONE("SDL_GPU submit"); // port 6629 (Tracy)
            step6640("frame submit");
            SDL_SubmitGPUCommandBuffer(G->cmd);
            G->cmd = nullptr;
        }
    });
    {
        PS2X_ZONE("wait for render thread"); // port 6629
        drain();
    }
    dumpPictures(); // port 6633
    step6640("present: SDL_AcquireGPUCommandBuffer");
    SDL_GPUCommandBuffer *cb = SDL_AcquireGPUCommandBuffer(G->dev);
    if (!cb)
        return;
    SDL_GPUTexture *sw = nullptr;
    Uint32 sw_w = 0, sw_h = 0;
    bool got = false;
    {
        PS2X_ZONE("swapchain wait"); // port 6629 (vsync and frames in flight)
        step6640("present: SDL_WaitAndAcquireGPUSwapchainTexture");
        got = SDL_WaitAndAcquireGPUSwapchainTexture(cb, G->win, &sw, &sw_w, &sw_h);
    }
    if (got && sw)
    {
        // (OpenGL's frame has row 0 at the bottom: turned over on the way to the window)
        SDL_GPUBlitInfo bi{};
        bi.source.texture = G->backColor;
        bi.source.w = static_cast<Uint32>(G->backW);
        bi.source.h = static_cast<Uint32>(G->backH);
        bi.destination.texture = sw;
        bi.destination.w = sw_w;
        bi.destination.h = sw_h;
        bi.load_op = SDL_GPU_LOADOP_DONT_CARE;
        bi.flip_mode = SDL_FLIP_VERTICAL;
        bi.filter = SDL_GPU_FILTER_NEAREST;
        SDL_BlitGPUTexture(cb, &bi);
    }
    step6640("present: submit");
    SDL_SubmitGPUCommandBuffer(cb);
    step6640("frame shown (back in the game's code)");
    if (G->frameNo == 1)
        std::fprintf(stderr, "[gfx] port 6640: first frame shown on %s\n", G->driver.c_str());
}

void stop()
{
    if (!G)
        return;
    finishNow();
    if (g_watch6640) // port 6640
    {
        {
            std::lock_guard<std::mutex> lock(g_watch6640->m);
            g_watch6640->quit = true;
        }
        g_watch6640->cv.notify_all();
        g_watch6640->th.join();
        delete g_watch6640;
        g_watch6640 = nullptr;
    }
    if (W) // port 6623: the render thread ends (its queue is empty after finishNow)
    {
        {
            std::lock_guard<std::mutex> lock(W->m);
            W->quit = true;
        }
        W->cv.notify_all();
        W->th.join();
        delete W;
        W = nullptr;
    }
    SDL_WaitForGPUIdle(G->dev);
    for (auto &[k, slot] : G->pipes)
        if (slot->pipe)
            SDL_ReleaseGPUGraphicsPipeline(G->dev, slot->pipe);
    for (auto &[k, s] : G->samplers)
        SDL_ReleaseGPUSampler(G->dev, s);
    for (auto &t : G->tex)
    {
        if (t && t->t)
            SDL_ReleaseGPUTexture(G->dev, t->t);
        if (t && t->shadow) // port 6631
            SDL_ReleaseGPUTexture(G->dev, t->shadow);
    }
    for (auto &b : G->buf)
        if (b && b->gpu)
            SDL_ReleaseGPUBuffer(G->dev, b->gpu);
    for (auto &p : G->prog)
        if (p)
        {
            if (p->vs)
                SDL_ReleaseGPUShader(G->dev, p->vs);
            if (p->fs)
                SDL_ReleaseGPUShader(G->dev, p->fs);
        }
    for (SDL_GPUTexture *t : {G->backColor, G->backDepth, G->black, G->blackInt, G->blackArr9951}) // (port 9951)
        if (t)
            SDL_ReleaseGPUTexture(G->dev, t);
    if (G->streamBuf)
        SDL_ReleaseGPUBuffer(G->dev, G->streamBuf);
    if (G->istreamBuf) // port 6636
        SDL_ReleaseGPUBuffer(G->dev, G->istreamBuf);
    if (G->upTb) // port 6655
        SDL_ReleaseGPUTransferBuffer(G->dev, G->upTb);
    SDL_ReleaseWindowFromGPUDevice(G->dev, G->win);
    SDL_DestroyGPUDevice(G->dev);
    delete G;
    G = nullptr;
}
} // namespace ps2x::glgpu
