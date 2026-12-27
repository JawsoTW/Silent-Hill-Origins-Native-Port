// port 2134: the game's Im2D calls recorded as it makes them (see runtime/ps2x_ui2d_calls.h)
#include "runtime/ps2x_ui2d_calls.h"
#include "runtime/ps2_memory_constants.h" // port 9712: ps2xRamOff9711 / g_ps2xRamBytes9711

#include <algorithm>
#include <atomic>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <mutex>
#include <unordered_map>
#include <string>

extern std::atomic<uint64_t> g_ps2xGsDisplayFlips;
std::string ps2xLibrwRasterName(uint32_t raster); // ps2x_librw_bridge.cpp: its texture's name from the TXDs ("" not known)

namespace
{
constexpr uint32_t kRamMask = 0x1FFFFFFu;
constexpr uint32_t kGp = 0x6BB070u;
constexpr uint32_t kLine = 0x242A38u, kTriangle = 0x242C58u, kPrimitive = 0x243B20u, kIndexed = 0x2448A0u;
constexpr size_t kMaxCalls = 4096, kMaxVerts = 1u << 17, kKeep = 4;

bool on()
{
    static const bool v = []
    {
        const char *e = std::getenv("PS2X_UI2D_CALLS");
        return !(e && *e == '0');
    }();
    return v;
}

uint32_t rd32(const uint8_t *r, uint32_t a)
{
    uint32_t v;
    std::memcpy(&v, r + (ps2xRamOff9711(a) & ~3u), 4);
    return v;
}
uint64_t rd64(const uint8_t *r, uint32_t a)
{
    uint64_t v;
    std::memcpy(&v, r + (ps2xRamOff9711(a) & ~7u), 8);
    return v;
}
float rdf(const uint8_t *r, uint32_t a)
{
    float v;
    std::memcpy(&v, r + (ps2xRamOff9711(a) & ~3u), 4);
    return v;
}
uint16_t rd16(const uint8_t *r, uint32_t a)
{
    uint16_t v;
    std::memcpy(&v, r + (ps2xRamOff9711(a) & ~1u), 2);
    return v;
}

Ps2xIm2DVert vert(const uint8_t *r, uint32_t base, uint32_t i)
{
    const uint32_t a = base + i * 0x40u;
    Ps2xIm2DVert v{};
    v.x = rdf(r, a);
    v.y = rdf(r, a + 4u);
    v.z = rdf(r, a + 8u);
    v.u = rdf(r, a + 0x10u);
    v.v = rdf(r, a + 0x14u);
    v.q = rdf(r, a + 0x18u);
    for (int k = 0; k < 4; ++k)
        v.rgba[k] = rdf(r, a + 0x20u + 4u * static_cast<uint32_t>(k));
    return v;
}

std::mutex g_m;
Ps2xIm2DFrame g_cur;
std::deque<std::shared_ptr<const Ps2xIm2DFrame>> g_done;
size_t g_curVerts = 0;

// the vertices' order as triangles (or lines) for a RenderWare primitive type over n vertices
void expand(uint32_t prim, uint32_t n, std::vector<uint32_t> &out)
{
    out.clear();
    switch (prim)
    {
    case 1: // line list
        for (uint32_t i = 0; i + 1 < n; i += 2)
            out.insert(out.end(), {i, i + 1});
        break;
    case 2: // polyline
        for (uint32_t i = 0; i + 1 < n; ++i)
            out.insert(out.end(), {i, i + 1});
        break;
    case 3: // triangle list
        for (uint32_t i = 0; i + 2 < n; i += 3)
            out.insert(out.end(), {i, i + 1, i + 2});
        break;
    case 4: // strip
        for (uint32_t i = 0; i + 2 < n; ++i)
            if (i & 1u)
                out.insert(out.end(), {i + 1, i, i + 2});
            else
                out.insert(out.end(), {i, i + 1, i + 2});
        break;
    case 5: // fan
        for (uint32_t i = 1; i + 1 < n; ++i)
            out.insert(out.end(), {0u, i, i + 1});
        break;
    default:
        break;
    }
}

// port 2140: the texture-pick hooks, in the order added
struct PickHook
{
    Ps2xUi2DTexturePick fn;
    void *user;
};
std::mutex g_pickM;
std::vector<PickHook> g_picks;
std::atomic<uint64_t> g_picked{0}, g_asked{0};
} // namespace

void ps2xUi2DAddTexturePick(Ps2xUi2DTexturePick fn, void *user)
{
    if (!fn)
        return;
    std::lock_guard<std::mutex> lock(g_pickM);
    g_picks.push_back({fn, user});
}

bool ps2xUi2DRwTexturesOn()
{
    static const bool v = []
    {
        const char *e = std::getenv("PS2X_UI2D_RW_TEXTURES");
        return !(e && *e == '0');
    }();
    return v;
}

static std::atomic<Ps2xUi2DOwnTex> g_ownTex4831{nullptr}; // port 4831
static std::atomic<Ps2xUi2DOffscreen> g_offscreen4896{nullptr}; // port 4896
// port 4866: 3D models drawn so far in the frame the game is making (reset as the game shows a frame,
// RwCameraShowRaster, on the game thread)
static std::atomic<uint32_t> g_models4866{0};
static std::atomic<uint64_t> g_modelsTotal4895{0}; // port 4895: every 3D model the game drew, ever
void ps2xUi2DNoteModel4866()
{
    g_models4866.fetch_add(1, std::memory_order_relaxed);
    g_modelsTotal4895.fetch_add(1, std::memory_order_relaxed);
}
uint64_t ps2xUi2DModelsTotal4895() { return g_modelsTotal4895.load(std::memory_order_relaxed); }
// port 7001: item-viewer updates begun in the frame the game is making (reset with 4866's count)
static std::atomic<uint32_t> g_screens7001{0};
void ps2xUi2DNoteScreenCamera7001() { g_screens7001.fetch_add(1, std::memory_order_relaxed); }
// port 5526: the level itself drawn by the screen camera counts as the frame's 3D (not as a model for 4895)
void ps2xUi2DNoteLevel5526() { g_models4866.fetch_add(1, std::memory_order_relaxed); }
// port 4891: whether the game drew 3D models in the frame it showed at each flip (RwCameraShowRaster), so the frame's
// 3D is known from the game's own calls, not from the GS list's 3D batches (which come from the VU1 programs)
static std::atomic<uint64_t> g_shown4891[64];
// port 5403: per frame page, the game flip of its last frame with 3D and whether the game has cleared it since; per
// shown flip, whether that frame (without 3D) is drawn over the page's last 3D picture (flip << 2 | 2 known | 1 keep)
static std::atomic<uint32_t> g_clears5403{0};
static std::atomic<uint64_t> g_keep5403[64];
static std::mutex g_page5403Mutex;
struct Page5403
{
    uint64_t last3D = 0; // flip + 1 (0: never)
    bool cleared = false;
};
static std::unordered_map<uint32_t, Page5403> g_pages5403;
void ps2xUi2DNoteClear5403() { g_clears5403.fetch_add(1, std::memory_order_relaxed); }
bool ps2xUi2DFrameKeep5403(uint64_t flipNo, bool &keep)
{
    const uint64_t v = g_keep5403[flipNo & 63u].load(std::memory_order_relaxed);
    if ((v >> 2) != flipNo || (v & 2u) == 0u)
        return false;
    keep = (v & 1u) != 0u;
    return true;
}
// port 5410: per shown flip, the frame's size (the shown camera's raster: flip << 24 | w << 12 | h) and its model count
static std::atomic<uint64_t> g_size5410[64], g_models5410[64];
void ps2xUi2DNoteSize5410(uint32_t w, uint32_t h)
{
    const uint64_t flip = g_ps2xGsDisplayFlips.load(std::memory_order_relaxed);
    g_size5410[flip & 63u].store((flip << 24) | ((w & 0xFFFu) << 12) | (h & 0xFFFu), std::memory_order_relaxed);
}
bool ps2xUi2DFrameSize5410(uint64_t flipNo, uint32_t &w, uint32_t &h, uint32_t &models)
{
    const uint64_t s = g_size5410[flipNo & 63u].load(std::memory_order_relaxed);
    const uint64_t m = g_models5410[flipNo & 63u].load(std::memory_order_relaxed);
    if ((s >> 24) != flipNo || (m >> 20) != flipNo)
        return false;
    w = static_cast<uint32_t>((s >> 12) & 0xFFFu);
    h = static_cast<uint32_t>(s & 0xFFFu);
    models = static_cast<uint32_t>(m & 0xFFFFFu);
    return true;
}
// port 5407: the display flip of the newest frame with 3D the game has shown (0: none yet)
static std::atomic<uint64_t> g_shown3D5407{0};
uint64_t ps2xUi2DShown3DFlip5407() { return g_shown3D5407.load(std::memory_order_relaxed); }
static void frameShown6901();
void ps2xGameFrameShown7613(uint64_t flip, bool with3D); // ps2_runtime.cpp (port 7613, log only)
void ps2xUi2DFrameShown4866()
{
    frameShown6901(); // port 6901
    const uint64_t flip = g_ps2xGsDisplayFlips.load(std::memory_order_relaxed);
    const uint32_t models = g_models4866.exchange(0, std::memory_order_relaxed);
    g_screens7001.store(0, std::memory_order_relaxed); // port 7001
    g_shown4891[flip & 63u].store((flip << 1) | (models ? 1u : 0u), std::memory_order_relaxed);
    g_models5410[flip & 63u].store((flip << 20) | std::min<uint32_t>(models, 0xFFFFFu), std::memory_order_relaxed); // port 5410
    ps2xGameFrameShown7613(flip, models != 0u); // port 7613
    if (models != 0u) // port 5407: the newest shown frame with 3D, for the 3D's pairing
        g_shown3D5407.store(flip, std::memory_order_relaxed);
    const uint32_t clears = g_clears5403.exchange(0, std::memory_order_relaxed);
    uint32_t page = 0u;
    if (ps2xUi2DFramePage5402(flip, page)) // port 5403 (needs 5402's page)
    {
        std::lock_guard<std::mutex> lock(g_page5403Mutex);
        if (g_pages5403.size() > 64u)
            g_pages5403.clear();
        Page5403 &p = g_pages5403[page];
        bool keep = false;
        if (models != 0u)
        {
            p.last3D = flip + 1u;
            p.cleared = false;
        }
        else
        {
            p.cleared = p.cleared || clears != 0u;
            keep = p.last3D != 0u && !p.cleared && flip + 1u - p.last3D <= 45u;
        }
        g_keep5403[flip & 63u].store((flip << 2) | 2u | (keep ? 1u : 0u), std::memory_order_relaxed);
    }
}
// port 5402: the frame page each shown frame was drawn into, by display flip (flip << 10 | 0x200 | page)
static std::atomic<uint64_t> g_page5402[64];
void ps2xUi2DNotePage5402(uint32_t page)
{
    const uint64_t flip = g_ps2xGsDisplayFlips.load(std::memory_order_relaxed);
    g_page5402[flip & 63u].store((flip << 10) | 0x200u | (page & 0x1FFu), std::memory_order_relaxed);
}
bool ps2xUi2DFramePage5402(uint64_t flipNo, uint32_t &page)
{
    const uint64_t v = g_page5402[flipNo & 63u].load(std::memory_order_relaxed);
    if ((v >> 10) != flipNo || (v & 0x200u) == 0u)
        return false;
    page = static_cast<uint32_t>(v & 0x1FFu);
    return true;
}
bool ps2xUi2DFrameShownAt4892(uint64_t flipNo) // port 4892: the game showed a frame at that flip
{
    return (g_shown4891[flipNo & 63u].load(std::memory_order_relaxed) >> 1) == flipNo;
}
bool ps2xUi2DFrameHad3D4891(uint64_t flipNo)
{
    const uint64_t v = g_shown4891[flipNo & 63u].load(std::memory_order_relaxed);
    return (v >> 1) == flipNo && (v & 1u) != 0u;
}
static uint32_t models4866(uint64_t) { return g_models4866.load(std::memory_order_relaxed); }
uint32_t ps2xUi2DModels4870() { return g_models4866.load(std::memory_order_relaxed); }
void ps2xUi2DSetOwnTex(Ps2xUi2DOwnTex fn) { g_ownTex4831.store(fn); }
void ps2xUi2DSetOffscreen4896(Ps2xUi2DOffscreen fn) { g_offscreen4896.store(fn); }

void ps2xUi2DPickCounts(uint64_t &picked, uint64_t &asked)
{
    picked = g_picked.load(std::memory_order_relaxed);
    asked = g_asked.load(std::memory_order_relaxed);
}

bool ps2xUi2DCallsWants(uint32_t pc)
{
    return (pc == kLine || pc == kTriangle || pc == kPrimitive || pc == kIndexed) && on();
}

namespace
{
void pushCall(Ps2xIm2DCall &&c); // (port 4416: below)
// port 6800: the map screen's calls held back while it draws (guarded by g_m, below)
int g_hold6800 = 0;
std::vector<Ps2xIm2DCall> g_held6800;
// port 6901: the calls grouped by the game's own frame (closed at RwCameraShowRaster), not by display flip (guarded by
// g_m); off for a while when the game stops showing frames (screens that flip without it), as before
bool g_byFrame6901 = false;
uint64_t g_lastShow6901 = 0;
bool on6901()
{
    static const bool v = [] { const char *e = std::getenv("PS2X_6901_OFF"); return !(e && e[0] == '1'); }();
    return v;
}
// port 6900: the door / area wipe's own frames (ps2_runtime.cpp says when it is up)
std::atomic<bool> g_wipeOn6900{false}, g_wipeUp6900{false};
// port 5903: every Im2D call (hundreds a frame: each letter is one) made 2-4 short lists of its own and freed them
// again (the vertex order, the vertex numbers, a copy of the pick hooks, one empty pick per hook asked). Now the game
// thread's lists are kept and refilled (their memory reused), and one spare pick is kept until a hook takes it. The
// same values in the same order: what each call records is unchanged. PS2X_5903_OFF=1: made fresh each call, as before.
bool off5903()
{
    static const bool v = [] { const char *e = std::getenv("PS2X_5903_OFF"); return e && e[0] == '1'; }();
    return v;
}
// port 12418: THE 2D CALLS' LISTS REUSED. Every Im2D call (hundreds a frame: each letter is one) made its own vertex
// list (and a 4831 letter its own uv list), each frame its own call list, and all were freed again four frames later:
// the steadiest PC memory asker left in play. Now a frame that drops out of the kept four, when nothing else holds it
// any more, gives its lists back (emptied, their memory kept) and the next calls and frames refill them. The same
// values in the same order. PS2X_12418_OFF=1: made fresh, as before.
bool on12418()
{
    static const bool v = [] { const char *e = std::getenv("PS2X_12418_OFF"); return !(e && e[0] == '1'); }();
    return v;
}
constexpr size_t kSpareLists12418 = 8192u, kSpareFrames12418 = 8u;
std::vector<std::vector<Ps2xIm2DVert>> g_spareTris12418; // (guarded by g_m)
std::vector<std::vector<float>> g_spareUv12418;
std::vector<std::vector<Ps2xIm2DCall>> g_spareCalls12418;
thread_local std::vector<Ps2xIm2DVert> t_nextTris12418; // the next call's vertex list on this thread (refilled in pushCall)
thread_local std::vector<float> t_nextUv12418;
// (under g_m) a frame leaving the kept ones: its lists back to the spares when no one else holds it
void recycleLocked12418(std::shared_ptr<const Ps2xIm2DFrame> &&frame)
{
    if (!on12418() || !frame || frame.use_count() != 1)
        return; // (a reader still has it: it goes when the reader lets go, as before)
    // (made as a non-const frame below, so taking its lists back is allowed)
    const std::shared_ptr<Ps2xIm2DFrame> f = std::const_pointer_cast<Ps2xIm2DFrame>(frame);
    frame.reset();
    for (Ps2xIm2DCall &c : f->calls)
    {
        if (c.tris.capacity() != 0u && g_spareTris12418.size() < kSpareLists12418)
        {
            c.tris.clear();
            g_spareTris12418.push_back(std::move(c.tris));
        }
        if (c.ownUv.capacity() != 0u && g_spareUv12418.size() < kSpareLists12418)
        {
            c.ownUv.clear();
            g_spareUv12418.push_back(std::move(c.ownUv));
        }
    }
    if (f->calls.capacity() != 0u && g_spareCalls12418.size() < kSpareFrames12418)
    {
        f->calls.clear();
        g_spareCalls12418.push_back(std::move(f->calls));
    }
}
// (under g_m) the frame being made starts again: with a spare call list when there is one
void startFrameLocked12418()
{
    if (on12418() && !g_spareCalls12418.empty())
    {
        g_cur.calls = std::move(g_spareCalls12418.back());
        g_spareCalls12418.pop_back();
        g_cur.calls.clear();
    }
}
// (under g_m) this thread's next call gets spare lists
void refillLocked12418()
{
    if (!on12418())
        return;
    if (t_nextTris12418.capacity() == 0u && !g_spareTris12418.empty())
    {
        t_nextTris12418 = std::move(g_spareTris12418.back());
        g_spareTris12418.pop_back();
    }
    if (t_nextUv12418.capacity() == 0u && !g_spareUv12418.empty())
    {
        t_nextUv12418 = std::move(g_spareUv12418.back());
        g_spareUv12418.pop_back();
    }
}
}

void ps2xUi2DCallsOnIm2D(const uint8_t *rdram, uint32_t pc, uint32_t returnPc, const uint32_t *gpr)
{
    if (!rdram || !gpr)
        return;
    Ps2xIm2DCall c;
    if (on12418()) // port 12418: a spare vertex / uv list from a frame gone by (empty; its memory kept)
    {
        c.tris = std::move(t_nextTris12418);
        c.tris.clear();
        c.ownUv = std::move(t_nextUv12418);
        c.ownUv.clear();
        t_nextTris12418 = std::vector<Ps2xIm2DVert>();
        t_nextUv12418 = std::vector<float>();
    }
    c.entry = pc;
    c.from = returnPc;
    c.flipNo = g_ps2xGsDisplayFlips.load(std::memory_order_relaxed);
    c.models3D = models4866(c.flipNo); // port 4866
    c.screens7001 = g_screens7001.load(std::memory_order_relaxed); // port 7001
    {
        const uint32_t cam = ps2xRamOff9711(rd32(rdram, 0x730FC8u)); // port 4876: the camera being drawn into
        const uint32_t r = cam >= 0x1000u ? ps2xRamOff9711(rd32(rdram, cam + 0x60u)) : 0u;
        if (r >= 0x1000u && r + 0x14u < g_ps2xRamBytes9711)
        {
            c.offscreen = rd32(rdram, r + 0xCu) < 512u || rd32(rdram, r + 0x10u) < 400u;
            if (c.offscreen) // port 4896
            {
                c.camRaster = r;
                c.camW = rd32(rdram, r + 0xCu);
                c.camH = rd32(rdram, r + 0x10u);
            }
        }
    }
    // port 6900: while the door / area wipe is up the PS2 shows only the wipe's own pictures; the game's 2D drawn
    // meanwhile (its HUD; StepWindow_1EF3D0 draws no fade then) is never seen
    if (g_wipeOn6900.load(std::memory_order_relaxed) && !c.offscreen && rd32(rdram, 0x33E850u) != 0u)
        return;
    c.raster = rd32(rdram, kGp - 0x6F38u);
    c.vertexAlpha = rd32(rdram, kGp - 0x6F34u);
    c.srcBlend = rd32(rdram, kGp - 0x7B54u);
    c.dstBlend = rd32(rdram, kGp - 0x7B58u);
    c.flags = rd64(rdram, kGp - 0x7B60u);
    c.test = rd64(rdram, kGp - 0x7BA0u);
    c.alpha = rd64(rdram, kGp - 0x7B70u);
    c.clamp = rd64(rdram, kGp - 0x7B80u);
    c.tex1 = rd64(rdram, kGp - 0x7B78u);
    c.zbuf = rd64(rdram, kGp - 0x7BB0u);
    const uint32_t a0 = gpr[4], a1 = gpr[5], a2 = gpr[6], a3 = gpr[7], t0 = gpr[8];
    static thread_local std::vector<uint32_t> t_order5903, t_idx5903; // port 5903: kept, refilled
    std::vector<uint32_t> ownOrder, ownIdx;
    const bool reuse = !off5903();
    std::vector<uint32_t> &order = reuse ? t_order5903 : ownOrder;
    uint32_t verts = 0;
    std::vector<uint32_t> &idx = reuse ? t_idx5903 : ownIdx; // vertex numbers into verts
    order.clear();
    idx.clear();
    if (pc == kPrimitive) // (type, vertices, count)
    {
        c.prim = a0;
        verts = a1;
        const uint32_t n = std::min<uint32_t>(a2, 4096u);
        expand(c.prim, n, order);
        idx.assign(order.begin(), order.end());
    }
    else if (pc == kIndexed) // (type, vertices, numVertices, indices, numIndices)
    {
        c.prim = a0;
        verts = a1;
        const uint32_t nv = a2, ni = std::min<uint32_t>(t0, 8192u);
        expand(c.prim, ni, order);
        for (uint32_t o : order)
        {
            const uint32_t k = rd16(rdram, a3 + 2u * o);
            if (k < nv)
                idx.push_back(k);
            else
                idx.push_back(0u);
        }
    }
    else if (pc == kTriangle) // (vertices, unused, i0, i1, i2)
    {
        c.prim = 3;
        verts = a0;
        idx.assign({a2, a3, t0});
    }
    else // kLine (vertices, unused, first, last)
    {
        c.prim = 1;
        verts = a0;
        idx.assign({a2, a3});
    }
    if (verts == 0u || (ps2xRamOff9711(verts)) == 0u)
        return;
    c.tris.reserve(idx.size());
    float x0 = 1e30f, y0 = 1e30f, x1 = -1e30f, y1 = -1e30f;
    for (uint32_t k : idx)
    {
        const Ps2xIm2DVert v = vert(rdram, verts, k);
        x0 = std::min(x0, v.x);
        y0 = std::min(y0, v.y);
        x1 = std::max(x1, v.x);
        y1 = std::max(y1, v.y);
        c.tris.push_back(v);
    }
    if (c.tris.empty())
        return;
    c.box[0] = x0;
    c.box[1] = y0;
    c.box[2] = x1;
    c.box[3] = y1;
    // port 2140: the texture-pick hooks, while guest memory is as this call sees it
    if (c.raster != 0u && ps2xUi2DRwTexturesOn())
    {
        static thread_local std::vector<PickHook> t_hooks5903;   // port 5903: kept, refilled
        static thread_local std::shared_ptr<Ps2xUi2DPick> t_spare5903; // port 5903: an empty pick until a hook takes it
        std::vector<PickHook> ownHooks;
        std::vector<PickHook> &hooks = reuse ? t_hooks5903 : ownHooks;
        {
            std::lock_guard<std::mutex> lock(g_pickM);
            hooks.assign(g_picks.begin(), g_picks.end());
        }
        if (!hooks.empty())
        {
            g_asked.fetch_add(1, std::memory_order_relaxed);
            for (const PickHook &h : hooks)
            {
                std::shared_ptr<Ps2xUi2DPick> pk;
                if (reuse)
                {
                    if (!t_spare5903)
                        t_spare5903 = std::make_shared<Ps2xUi2DPick>();
                    else
                        *t_spare5903 = Ps2xUi2DPick{}; // (as new: a hook that said no may have written to it)
                    pk = t_spare5903;
                }
                else
                    pk = std::make_shared<Ps2xUi2DPick>();
                if (h.fn(rdram, c, *pk, h.user) && pk->tex && pk->uv.size() == c.tris.size() * 2u)
                {
                    c.pick = std::move(pk);
                    if (reuse)
                        t_spare5903.reset(); // (the call keeps it; the next call makes a new spare)
                    g_picked.fetch_add(1, std::memory_order_relaxed);
                    break;
                }
            }
        }
        if (const Ps2xUi2DOwnTex own = g_ownTex4831.load(std::memory_order_relaxed)) // port 4831
            own(rdram, c);
    }
    if (c.offscreen && c.camRaster != 0u) // port 4896
        if (const Ps2xUi2DOffscreen off = g_offscreen4896.load(std::memory_order_relaxed))
            off(rdram, c);
    pushCall(std::move(c));
}

namespace
{
// (port 4416: the frame bookkeeping, shared by the Im2D calls and the game's own 2D added as calls)
void pushLocked(Ps2xIm2DCall &&c);
void pushCall(Ps2xIm2DCall &&c)
{
    std::lock_guard<std::mutex> lock(g_m);
    refillLocked12418(); // port 12418: spare lists for this thread's next call
    if (g_hold6800 > 0) // port 6800: the map screen drawing: held back until its draw ends
    {
        c.map6800 = true;
        if (g_held6800.size() < kMaxCalls)
            g_held6800.push_back(std::move(c));
        return;
    }
    pushLocked(std::move(c));
}
void closeLocked6901(uint64_t flip, bool always);
void pushLocked(Ps2xIm2DCall &&c)
{
    // port 6901: grouped by the game's frame while it shows its frames itself (RwCameraShowRaster closes each); half a
    // second without one (a screen that flips by itself) and the calls go by display flip again, as before
    if (g_byFrame6901 && c.flipNo > g_lastShow6901 + 30u)
    {
        g_byFrame6901 = false;
        closeLocked6901(c.flipNo, false);
    }
    if (g_byFrame6901)
    {
        if (g_cur.calls.empty() && !g_cur.dropped)
            g_cur.flipNo = c.flipNo;
    }
    else if (c.flipNo != g_cur.flipNo) // a new frame: the last one is whole
    {
        if (!g_cur.calls.empty() || g_cur.dropped)
        {
            g_done.push_back(std::make_shared<Ps2xIm2DFrame>(std::move(g_cur))); // (port 12418: made non-const, kept const)
            while (g_done.size() > kKeep)
            {
                recycleLocked12418(std::move(g_done.front())); // port 12418
                g_done.pop_front();
            }
        }
        g_cur = Ps2xIm2DFrame{};
        startFrameLocked12418(); // port 12418
        g_cur.flipNo = c.flipNo;
        g_curVerts = 0;
    }
    if (g_cur.calls.size() >= kMaxCalls || g_curVerts + c.tris.size() > kMaxVerts)
    {
        ++g_cur.dropped;
        return;
    }
    g_curVerts += c.tris.size();
    g_cur.calls.push_back(std::move(c));
}
// port 6901: the frame being made is whole: tagged with `flip` and kept (with `always` even with no calls: the game
// showed a frame without 2D, so no older frame's 2D may stand in for it), a new one started
void closeLocked6901(uint64_t flip, bool always)
{
    if (always || !g_cur.calls.empty() || g_cur.dropped)
    {
        g_cur.flipNo = flip;
        g_done.push_back(std::make_shared<Ps2xIm2DFrame>(std::move(g_cur))); // (port 12418: made non-const, kept const)
        while (g_done.size() > kKeep)
        {
            recycleLocked12418(std::move(g_done.front())); // port 12418
            g_done.pop_front();
        }
    }
    g_cur = Ps2xIm2DFrame{};
    startFrameLocked12418(); // port 12418
    g_cur.flipNo = flip;
    g_curVerts = 0;
}
} // namespace

// port 6901: THE 2D GROUPED BY THE GAME'S OWN FRAME (12-05 playthrough: black blink going through doors, a small
// flash in the alleyway from the hospital to Canyon St, random blinking outdoors). A frame's calls were the ones made
// between two display flips, but the flip comes at a vblank, while the game is part way through its next frame (6800
// found the map drawn twice in one picture from this): a picture's 2D held the end of one game frame and the start of
// the next, and the next picture the rest. A fade's black quad (DrawFadeQuad_1EF500, drawn early in the frame) could so
// land with the frame before its 3D: one picture of the room at full light in the middle of a fade to black, or the
// black over a frame that should be lit. Now the calls go into the game's frame and the frame is closed when the game
// shows it (RwCameraShowRaster), tagged with that flip (the same flip 4891 / 5402 / 5410 note it under), even with no
// calls. PS2X_6901_OFF=1: by display flip, as before
static void frameShown6901()
{
    if (!on6901())
        return;
    std::lock_guard<std::mutex> lock(g_m);
    const uint64_t flip = g_ps2xGsDisplayFlips.load(std::memory_order_relaxed);
    closeLocked6901(flip, true);
    g_byFrame6901 = true;
    g_lastShow6901 = flip;
}
bool ps2xUi2DByFrame6901() { return on6901(); }

// port 4416: a 2D draw the game makes without RwIm2D (its own GS packets: the town map), added as a call of the frame
// it's made in, so librw's 2D can be drawn from it as from the Im2D calls (prim, tris, state and pick filled in by
// the caller; flip and box set here)
void ps2xUi2DCallsAddOwn(Ps2xIm2DCall c)
{
    if (!on() || c.tris.empty())
        return;
    c.flipNo = g_ps2xGsDisplayFlips.load(std::memory_order_relaxed);
    float x0 = 1e30f, y0 = 1e30f, x1 = -1e30f, y1 = -1e30f;
    for (const Ps2xIm2DVert &v : c.tris)
    {
        x0 = std::min(x0, v.x);
        y0 = std::min(y0, v.y);
        x1 = std::max(x1, v.x);
        y1 = std::max(y1, v.y);
    }
    c.box[0] = x0;
    c.box[1] = y0;
    c.box[2] = x1;
    c.box[3] = y1;
    pushCall(std::move(c));
}

// port 6800: THE MAP SCREEN AS ONE PIECE (12-05 playthrough: "map is shakey when zooming in and out", "moving
// anywhere on the map is laggy"). A frame's calls are the ones made between two display flips, and the flip comes on
// the PS2's own time, often while the game is half way through drawing the next frame: the town map is ~1,500 sprites
// in 6-8 packets (4416), so a picture often held the end of one map draw and the start of the next on top of it (two
// zooms or two scroll places at once), and the next picture the rest. Now everything DrawSpriteMenu_1BF938 draws for a
// map (DrawMapView_195C18's background and tiles, DrawItems_1C1838, the tags, the link arrows) is held back while it
// draws and put into the frame's calls in one go when it ends, tagged with that moment's flip; a map draw already in
// that frame (the game drew two before a flip) is taken out first, so each picture holds exactly one whole map.
void ps2xUi2DCallsHold6800(bool on)
{
    std::lock_guard<std::mutex> lock(g_m);
    if (on)
    {
        if (g_hold6800++ == 0)
            g_held6800.clear();
        return;
    }
    if (g_hold6800 <= 0 || --g_hold6800 > 0)
        return;
    const uint64_t flip = g_ps2xGsDisplayFlips.load(std::memory_order_relaxed);
    if (g_held6800.empty())
        return;
    if (flip == g_cur.flipNo || g_byFrame6901) // an earlier map draw of this frame goes (6901: of this game frame): only the newest whole one is drawn, in its place
    {                         // (so the 2D the game drew over that one, its words, stays over this one)
        auto &v = g_cur.calls;
        const auto first = std::find_if(v.begin(), v.end(), [](const Ps2xIm2DCall &c) { return c.map6800; });
        if (first != v.end())
        {
            const size_t at = static_cast<size_t>(first - v.begin());
            v.erase(std::remove_if(v.begin(), v.end(), [](const Ps2xIm2DCall &c) { return c.map6800; }), v.end());
            size_t verts = 0, held = 0;
            for (const Ps2xIm2DCall &c : v)
                verts += c.tris.size();
            std::vector<Ps2xIm2DCall> in;
            for (Ps2xIm2DCall &c : g_held6800)
            {
                if (v.size() + in.size() >= kMaxCalls || verts + held + c.tris.size() > kMaxVerts)
                {
                    ++g_cur.dropped;
                    continue;
                }
                held += c.tris.size();
                c.flipNo = flip;
                in.push_back(std::move(c));
            }
            v.insert(v.begin() + static_cast<std::ptrdiff_t>(at), std::make_move_iterator(in.begin()), std::make_move_iterator(in.end()));
            g_curVerts = verts + held;
            g_held6800.clear();
            return;
        }
    }
    for (Ps2xIm2DCall &c : g_held6800)
    {
        c.flipNo = flip;
        pushLocked(std::move(c));
    }
    g_held6800.clear();
}

// port 6900: THE DOOR / AREA WIPE HIDES THE GAME'S OWN FRAMES (12-05 playthrough: next area loading blink in
// the hospital, the next area seen before it loads; black blink going through doors). A door's TV-static wipe
// (OpenWindow_1EFC50 id 1 / 2 -> CreateNoiseOverlay 0x1F0668) runs from a VBlank handler until the zone's script closes
// it (CloseMovie33E850 0x1F0C28, from RunCommands' step 0x17B7C0 or ReloadScene_14A9F0): every vblank it flips the
// display to its own picture (SetDisplayFieldBuffers 0x1EFFA8). The game keeps running meanwhile: it loads the next
// zone and draws it (the new room, its camera settling, no fade: StepWindow_1EF3D0 draws nothing while 0x33E850 is
// set) and shows those frames, but on the PS2 they are never seen. The PC showed them between the wipe's pictures:
// the next room for a frame, then the wipe again. Now while the wipe is up the game's own frames are hidden: their
// screen 2D isn't recorded, RwCameraShowRaster doesn't count (no 3D paired, 4891 / 5407), and each wipe run's calls
// (4827) are a frame of their own, shown at its flip, without 3D. PS2X_6900_OFF=1: as before
void ps2xUi2DWipe6900Enable(bool on) { g_wipeOn6900.store(on, std::memory_order_relaxed); }
void ps2xUi2DWipeUp6900(bool up) { g_wipeUp6900.store(up && g_wipeOn6900.load(std::memory_order_relaxed), std::memory_order_relaxed); }
bool ps2xUi2DWipeIsUp6900() { return g_wipeUp6900.load(std::memory_order_relaxed); }
void ps2xUi2DFrameHidden6900()
{
    g_models4866.store(0, std::memory_order_relaxed); // (the hidden frame's models and clears don't go to the next)
    g_clears5403.store(0, std::memory_order_relaxed);
}
void ps2xUi2DWipeRun6900()
{
    if (!g_wipeUp6900.load(std::memory_order_relaxed))
        return;
    const uint64_t flip = g_ps2xGsDisplayFlips.load(std::memory_order_relaxed);
    {
        std::lock_guard<std::mutex> lock(g_m);
        closeLocked6901(flip, false);
        if (on6901())
        {
            g_byFrame6901 = true; // (each run is a frame: the wipe shows its own picture every vblank)
            g_lastShow6901 = flip;
        }
    }
    g_shown4891[flip & 63u].store(flip << 1, std::memory_order_relaxed); // shown, no 3D
    g_models5410[flip & 63u].store(flip << 20, std::memory_order_relaxed);
    g_size5410[flip & 63u].store((flip << 24) | (512u << 12) | 448u, std::memory_order_relaxed);
}

// port 6903: whether the frame shown at `flip` (without 3D) is one of at most 2 such frames in a row right after a shown
// frame with 3D, and that frame's flip (with3D)
bool ps2xUi2DShortNo3D6903(uint64_t flip, uint64_t &with3D)
{
    int run = 0;
    for (uint64_t f = flip; f > 0u && flip - f < 64u; --f)
    {
        const uint64_t v = g_shown4891[f & 63u].load(std::memory_order_relaxed);
        if ((v >> 1) != f)
            continue; // (no frame shown at that flip)
        if ((v & 1u) != 0u)
        {
            with3D = f;
            return run > 0;
        }
        if (++run > 2)
            return false;
    }
    return false;
}

void ps2xUi2DCallsRecent(std::vector<std::shared_ptr<const Ps2xIm2DFrame>> &out)
{
    std::lock_guard<std::mutex> lock(g_m);
    out.assign(g_done.begin(), g_done.end());
}

void ps2xUi2DCallsDump(std::FILE *f)
{
    if (!f)
        return;
    std::vector<std::shared_ptr<const Ps2xIm2DFrame>> frames;
    ps2xUi2DCallsRecent(frames);
    std::fprintf(f, "# port 2134: the game's RwIm2D calls as it made them, the last %zu whole frames (oldest first). PS2X_UI2D_CALLS=0 off.\n"
                    "# per call: entry (242A38 line, 242C58 triangle, 243B20 primitive, 2448A0 indexed), from = return address, prim (RW: 1 lines 2 polyline 3 tris 4 strip 5 fan),\n"
                    "# raster (+ its texture's name), RW's GS register copies TEST ALPHA CLAMP TEX1 ZBUF, flags (gp-0x7B60), vertex_alpha, blend src/dst, box x0 y0 x1 y1,\n"
                    "# then vertices: x y z | u v q | r g b a\n",
                 frames.size());
    if (!on())
        std::fprintf(f, "recording=off\n");
    for (const auto &fr : frames)
    {
        size_t verts = 0;
        for (const auto &c : fr->calls)
            verts += c.tris.size();
        std::fprintf(f, "frame flip=%llu calls=%zu vertices=%zu dropped=%u\n", static_cast<unsigned long long>(fr->flipNo), fr->calls.size(), verts,
                     fr->dropped);
        int n = 0;
        for (const auto &c : fr->calls)
        {
            const std::string name = c.raster ? ps2xLibrwRasterName(c.raster) : std::string();
            std::fprintf(f, " call %d entry=%X from=%X prim=%u n=%zu raster=%X%s%s TEST=%llX ALPHA=%llX CLAMP=%llX TEX1=%llX ZBUF=%llX flags=%llX vertex_alpha=%u blend=%u/%u box=%.1f %.1f %.1f %.1f\n",
                         n++, c.entry, c.from, c.prim, c.tris.size(), c.raster, name.empty() ? "" : " ", name.c_str(),
                         static_cast<unsigned long long>(c.test), static_cast<unsigned long long>(c.alpha), static_cast<unsigned long long>(c.clamp),
                         static_cast<unsigned long long>(c.tex1), static_cast<unsigned long long>(c.zbuf), static_cast<unsigned long long>(c.flags),
                         c.vertexAlpha, c.srcBlend, c.dstBlend, c.box[0], c.box[1], c.box[2], c.box[3]);
            const size_t show = std::min<size_t>(c.tris.size(), 6u);
            for (size_t i = 0; i < show; ++i)
            {
                const Ps2xIm2DVert &v = c.tris[i];
                std::fprintf(f, "  v %.2f %.2f %.4f | %.4f %.4f %.4f | %.0f %.0f %.0f %.0f\n", v.x, v.y, v.z, v.u, v.v, v.q, v.rgba[0], v.rgba[1],
                             v.rgba[2], v.rgba[3]);
            }
        }
    }
}
