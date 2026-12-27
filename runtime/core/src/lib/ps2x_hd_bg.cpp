// port 2804: the menu backdrops (see ps2x_hd_bg.h); port 2807: no HD pictures, only which draw is a backdrop
#include "ps2x_hd_bg.h"
#include "runtime/ps2_memory_constants.h" // port 11300: ps2xRamOff9711
#include "runtime/ps2x_ui2d.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

namespace
{
    int64_t nowMs()
    {
        return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
    }

    // FNV-1a, 64 bit
    constexpr uint64_t kFnv0 = 0xCBF29CE484222325ull;
    inline uint64_t fnvByte(uint64_t h, uint8_t b) { return (h ^ b) * 0x100000001B3ull; }
    uint64_t fnvU32(uint64_t h, uint32_t v)
    {
        for (int i = 0; i < 4; ++i)
            h = fnvByte(h, static_cast<uint8_t>(v >> (i * 8)));
        return h;
    }

    // the six backdrops: the file name up to the set (+ pw / nw / p4 / n4 + .jpg)
    const char *const kBackdrops[] = {"sho_opt_bd_", "sho_inv_bd_", "sho_loadsave_bd_", "sho_notes_bd_", "sho_con_", "sho_tips_bd_"};
    constexpr int kNumBackdrops = static_cast<int>(sizeof(kBackdrops) / sizeof(kBackdrops[0]));

    constexpr int kGridW = 16, kGridH = 14; // the coarse signature: averages of 16 x 14 cells
    using Grid = std::array<float, kGridW * kGridH * 3>;

    // a backdrop the game has loaded (by its decoded pixels)
    struct Known
    {
        std::string name; // e.g. sho_opt_bd_nw.jpg
        int backdrop = 0;
        bool wide = true;  // PW / NW (16:9), else P4 / N4 (4:3)
        char set[3] = {};  // "NW" ...
        int w = 0, h = 0;  // the image (512 x 512 or 512 x 448)
        uint64_t rgb = 0, bgr = 0;
        Grid grid{};
        int64_t loadedAt = 0;
        bool matched = false, missSaid = false;
        int64_t lastUsed = 0;
    };

    std::atomic<int> s_mode{1}; // port 3072 (11-23): always HD, no setting any more
    std::atomic<int> s_numKnown{0};
    std::mutex s_mutex;
    std::vector<Known> s_known;                       // (under s_mutex)
    struct Seen
    {
        int gen = -1;
        int known = -1; // index in s_known, -1: not a backdrop
    };
    std::unordered_map<uint64_t, Seen> s_seen; // texture key -> what it is (under s_mutex)
    int s_gen = 0;                             // s_known changed (under s_mutex)
    int s_unknownLogs = 0;
    std::atomic<uint32_t> s_drawn{0};
    std::atomic<int64_t> s_logAt{0};

    // what the game thread is loading (Load_1B42C0 / LoadModel_1B4390's name), until its raster is made
    std::mutex s_pendMutex;
    int s_pendBackdrop = -1;
    std::string s_pendName;
    bool s_pendWide = true;
    char s_pendSet[3] = {};
    int64_t s_pendAt = 0;

    std::string lower(std::string s)
    {
        for (char &c : s)
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        return s;
    }

    // the grid of averages of an image's colours (rgb at p: texel (x, y) at p + y * stride + x * 4)
    template <typename Px>
    Grid gridOf(int w, int h, Px &&px)
    {
        Grid g{};
        for (int gy = 0; gy < kGridH; ++gy)
            for (int gx = 0; gx < kGridW; ++gx)
            {
                const int x0 = gx * w / kGridW, x1 = (gx + 1) * w / kGridW, y0 = gy * h / kGridH, y1 = (gy + 1) * h / kGridH;
                double s[3] = {0, 0, 0};
                for (int y = y0; y < y1; ++y)
                    for (int x = x0; x < x1; ++x)
                    {
                        const uint8_t *c = px(x, y);
                        s[0] += c[0];
                        s[1] += c[1];
                        s[2] += c[2];
                    }
                const double n = std::max(1, (x1 - x0) * (y1 - y0));
                for (int k = 0; k < 3; ++k)
                    g[(gy * kGridW + gx) * 3 + k] = static_cast<float>(s[k] / n);
            }
        return g;
    }
    // close: every cell within 6 levels, on average within 2 (another JPEG decoder, or a colour step on the way)
    bool gridClose(const Grid &a, const Grid &b)
    {
        double sum = 0.0;
        for (size_t i = 0; i < a.size(); ++i)
        {
            const float d = std::fabs(a[i] - b[i]);
            if (d > 6.0f)
                return false;
            sum += d;
        }
        return sum / static_cast<double>(a.size()) <= 2.0;
    }

    // every 5 s: the backdrop draws found, and a backdrop loaded that no draw was found for (under s_mutex)
    void tickLocked()
    {
        const int64_t t = nowMs();
        const int64_t at = s_logAt.load(std::memory_order_relaxed);
        if (at == 0)
        {
            s_logAt = t + 5000;
            return;
        }
        if (t < at)
            return;
        s_logAt = t + 5000;
        if (const uint32_t n = s_drawn.exchange(0))
            std::fprintf(stderr, "[hdbg] last 5 s: %u backdrop draws found (the game's own, for the wide screen's sides) (port 2807)\n", n);
        for (Known &k : s_known)
            if (!k.matched && !k.missSaid && t - k.loadedAt > 5000)
            {
                k.missSaid = true;
                std::fprintf(stderr, "[hdbg] backdrop %s missed: loaded %lld s ago, no 2D draw's texture matched it (no wide screen sides for it) (port 2807)\n",
                             k.name.c_str(), static_cast<long long>((t - k.loadedAt) / 1000));
            }
    }
} // namespace

int ps2xHdBgMode() { return 0; }
void ps2xHdBgSetMode(int mode) { s_mode = mode; } // (remembered, followed by nothing: there is no HD picture)
bool ps2xHdBgWanted() { return s_numKnown.load(std::memory_order_relaxed) > 0; }

void ps2xHdBgOnLoadName(const uint8_t *rdram, uint32_t ramSize, uint32_t name)
{
    if (!rdram || ramSize < 0x100000u)
        return;
    // port 11300: 9713's RAM window isn't a power of two; cut addresses like 10001 does (the CONTROLS page's HD
    // controller and wide menu backdrops were never recognised)
    name = ps2xRamOff9711(name);
    std::string s;
    if (name >= 0x1000u)
        for (uint32_t i = 0; i < 128u && name + i < ramSize && rdram[name + i] != 0u; ++i)
            s += static_cast<char>(rdram[name + i]);
    s = lower(s);
    const size_t slash = s.find_last_of("/\\:");
    if (slash != std::string::npos)
        s = s.substr(slash + 1u);
    int found = -1;
    char set[3] = {};
    for (int b = 0; b < kNumBackdrops && found < 0; ++b)
    {
        const size_t pl = std::strlen(kBackdrops[b]);
        // <prefix><n|p><w|4>.jpg (or no extension)
        if (s.size() >= pl + 2u && s.compare(0, pl, kBackdrops[b]) == 0 && (s[pl] == 'n' || s[pl] == 'p') &&
            (s[pl + 1u] == 'w' || s[pl + 1u] == '4') && (s.size() == pl + 2u || s.compare(pl + 2u, std::string::npos, ".jpg") == 0))
        {
            found = b;
            set[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(s[pl])));
            set[1] = static_cast<char>(std::toupper(static_cast<unsigned char>(s[pl + 1u])));
        }
    }
    std::lock_guard<std::mutex> lock(s_pendMutex);
    s_pendBackdrop = found; // (anything else loaded by name: nothing pending)
    if (found < 0)
        return;
    s_pendName = s;
    s_pendWide = set[1] == 'W';
    std::memcpy(s_pendSet, set, sizeof set);
    s_pendAt = nowMs();
}

// port 7946 (12-10: "the drawing of the controller looks bad. Make it a Playstation 2 controller and also just
// replace the one on the actual background"): the CONTROLS page's backdrop (sho_con_nw / n4 / pw / p4) loses its
// controller sketch as the game decodes it, before it becomes a texture: in the sketch's part of the page, every
// pixel well darker than the paper round it (30 under the average of the paper within 15 pixels; the ruled lines are
// fainter and stay) is ink, and ink is filled in from the paper beside it. The page then gets our own drawing of the
// controller over it (ps2_runtime.cpp, port 7946). Done in EE RAM on the decoded picture (the disc's file is not
// changed and nothing of it is kept). PS2X_7946_OFF=1: the sketch stays (and our drawing isn't drawn).
namespace
{
    std::atomic<bool> s_conWiped7946{false};

    bool wipeOn7946()
    {
        static const bool on = [] { const char *e = std::getenv("PS2X_7946_OFF"); return !(e && e[0] == '1'); }();
        return on;
    }

    void wipeSketch7946(uint8_t *px, uint32_t stride, int w, int h, bool wide)
    {
        const float sy = static_cast<float>(h) / 448.0f;
        const int bx0 = wide ? 60 : 25, bx1 = wide ? 410 : 450;
        const int by0 = static_cast<int>(88 * sy), by1 = std::min(h, static_cast<int>(420 * sy));
        const size_t n = static_cast<size_t>(w) * h;
        std::vector<float> lum(n), wgt(n, 1.0f), bg(n);
        for (int y = 0; y < h; ++y)
            for (int x = 0; x < w; ++x)
            {
                const uint8_t *c = px + static_cast<size_t>(y) * stride + x * 4;
                lum[static_cast<size_t>(y) * w + x] = (c[0] + c[1] + c[2]) / 3.0f;
            }
        // the paper's local brightness: the average of the pixels that aren't ink, within 15 pixels (3 rounds)
        const int r = 15, W1 = w + 1;
        std::vector<double> sl(static_cast<size_t>(W1) * (h + 1)), sw(sl.size());
        for (int round = 0; round < 3; ++round)
        {
            std::fill(sl.begin(), sl.end(), 0.0);
            std::fill(sw.begin(), sw.end(), 0.0);
            for (int y = 0; y < h; ++y)
                for (int x = 0; x < w; ++x)
                {
                    const size_t i = static_cast<size_t>(y) * w + x, j = static_cast<size_t>(y + 1) * W1 + x + 1;
                    sl[j] = lum[i] * wgt[i] + sl[j - 1] + sl[j - W1] - sl[j - W1 - 1];
                    sw[j] = wgt[i] + sw[j - 1] + sw[j - W1] - sw[j - W1 - 1];
                }
            for (int y = 0; y < h; ++y)
                for (int x = 0; x < w; ++x)
                {
                    const int x0 = std::max(0, x - r), x1 = std::min(w, x + r + 1), y0 = std::max(0, y - r), y1 = std::min(h, y + r + 1);
                    auto box = [&](const std::vector<double> &s) { return s[static_cast<size_t>(y1) * W1 + x1] - s[static_cast<size_t>(y0) * W1 + x1] - s[static_cast<size_t>(y1) * W1 + x0] + s[static_cast<size_t>(y0) * W1 + x0]; };
                    const double cw = box(sw);
                    const size_t i = static_cast<size_t>(y) * w + x;
                    bg[i] = cw > 0.5 ? static_cast<float>(box(sl) / cw) : lum[i];
                }
            for (size_t i = 0; i < n; ++i)
                wgt[i] = lum[i] >= bg[i] - 18.0f ? 1.0f : 0.0f;
        }
        // ink, one pixel wider
        std::vector<uint8_t> ink(n, 0), mask(n, 0);
        for (int y = by0; y < by1; ++y)
            for (int x = bx0; x < bx1; ++x)
            {
                const size_t i = static_cast<size_t>(y) * w + x;
                ink[i] = lum[i] < bg[i] - 30.0f;
            }
        size_t count = 0;
        for (int y = 1; y < h - 1; ++y)
            for (int x = 1; x < w - 1; ++x)
            {
                uint8_t m = 0;
                for (int dy = -1; dy <= 1 && !m; ++dy)
                    for (int dx = -1; dx <= 1 && !m; ++dx)
                        m = ink[static_cast<size_t>(y + dy) * w + x + dx];
                mask[static_cast<size_t>(y) * w + x] = m;
                count += m;
            }
        // filled in from the outside: each round, an ink pixel next to known ones takes their average
        std::vector<size_t> todo;
        for (size_t i = 0; i < n; ++i)
            if (mask[i])
                todo.push_back(i);
        for (int round = 0; round < 80 && !todo.empty(); ++round)
        {
            std::vector<std::pair<size_t, std::array<float, 3>>> done;
            std::vector<size_t> left;
            for (size_t i : todo)
            {
                const int x = static_cast<int>(i % w), y = static_cast<int>(i / w);
                float acc[3] = {0, 0, 0};
                int cnt = 0;
                for (int dy = -1; dy <= 1; ++dy)
                    for (int dx = -1; dx <= 1; ++dx)
                    {
                        const int xx = x + dx, yy = y + dy;
                        if ((dx | dy) == 0 || xx < 0 || yy < 0 || xx >= w || yy >= h || mask[static_cast<size_t>(yy) * w + xx])
                            continue;
                        const uint8_t *c = px + static_cast<size_t>(yy) * stride + xx * 4;
                        acc[0] += c[0], acc[1] += c[1], acc[2] += c[2];
                        ++cnt;
                    }
                if (cnt)
                    done.push_back({i, {acc[0] / cnt, acc[1] / cnt, acc[2] / cnt}});
                else
                    left.push_back(i);
            }
            for (const auto &d : done)
            {
                uint8_t *c = px + static_cast<size_t>(d.first / w) * stride + (d.first % w) * 4;
                for (int k = 0; k < 3; ++k)
                    c[k] = static_cast<uint8_t>(std::clamp(d.second[k] + 0.5f, 0.0f, 255.0f));
                mask[d.first] = 0;
            }
            todo.swap(left);
        }
        s_conWiped7946 = true;
        std::fprintf(stderr, "[controls] port 7946: the CONTROLS backdrop's controller sketch taken off (%zu pixels, %s)\n", count,
                     wide ? "wide" : "4:3");
    }
}

bool ps2xConWiped7946() { return s_conWiped7946.load(std::memory_order_relaxed); }

void ps2xHdBgOnRasterFromImage(const uint8_t *rdram, uint32_t ramSize, uint32_t image)
{
    int backdrop;
    std::string name;
    bool wide;
    char set[3];
    {
        std::lock_guard<std::mutex> lock(s_pendMutex);
        backdrop = s_pendBackdrop;
        s_pendBackdrop = -1; // (one raster per name)
        if (backdrop < 0 || nowMs() - s_pendAt > 3000)
            return;
        name = s_pendName;
        wide = s_pendWide;
        std::memcpy(set, s_pendSet, sizeof set);
    }
    if (!rdram || ramSize < 0x100000u)
        return;
    image = ps2xRamOff9711(image); // (port 11300)
    if (image < 0x1000u || image + 0x18u > ramSize)
        return;
    auto rd32 = [&](uint32_t a) { uint32_t v; std::memcpy(&v, rdram + a, 4); return v; }; // (port 11300: only inside the image header, checked above)
    const int w = static_cast<int>(rd32(image + 4u)), h = static_cast<int>(rd32(image + 8u)), depth = static_cast<int>(rd32(image + 0xCu));
    const uint32_t stride = rd32(image + 0x10u), pixels = ps2xRamOff9711(rd32(image + 0x14u)); // (port 11300)
    if (depth != 32 || w != 512 || (h != 512 && h != 448) || stride < static_cast<uint32_t>(w) * 4u || pixels < 0x1000u ||
        static_cast<uint64_t>(pixels) + static_cast<uint64_t>(stride) * static_cast<uint32_t>(h) > ramSize)
    {
        std::fprintf(stderr, "[hdbg] backdrop %s missed: the game made it a %dx%d %d-bit image, not the 512 x 512 / 448 32-bit one looked for (port 2804)\n",
                     name.c_str(), w, h, depth);
        return;
    }
    if (wipeOn7946() && name.compare(0, 8, "sho_con_") == 0) // port 7946 (before the signature: the texture is the wiped one)
        wipeSketch7946(const_cast<uint8_t *>(rdram) + pixels, stride, w, h, wide);
    // the signature: w, h, then every texel's r g b (and b g r, if the GS ever gets them the other way round)
    Known k;
    k.name = name;
    k.backdrop = backdrop;
    k.wide = wide;
    std::memcpy(k.set, set, sizeof set);
    k.w = w;
    k.h = h;
    uint64_t rgb = fnvU32(fnvU32(kFnv0 ^ 0x2804u, static_cast<uint32_t>(w)), static_cast<uint32_t>(h)), bgr = rgb;
    for (int y = 0; y < h; ++y)
    {
        const uint8_t *row = rdram + pixels + static_cast<size_t>(y) * stride;
        for (int x = 0; x < w; ++x)
        {
            const uint8_t *c = row + x * 4;
            rgb = fnvByte(fnvByte(fnvByte(rgb, c[0]), c[1]), c[2]);
            bgr = fnvByte(fnvByte(fnvByte(bgr, c[2]), c[1]), c[0]);
        }
    }
    k.rgb = rgb;
    k.bgr = bgr;
    k.grid = gridOf(w, h, [&](int x, int y) { return rdram + pixels + static_cast<size_t>(y) * stride + x * 4; });
    k.loadedAt = nowMs();
    std::lock_guard<std::mutex> lock(s_mutex);
    const auto old = std::find_if(s_known.begin(), s_known.end(), [&](const Known &o) { return o.name == k.name; });
    if (old != s_known.end())
    {
        k.matched = old->matched && old->rgb == k.rgb; // (loaded again: a miss is told again only if it is new)
        k.missSaid = old->missSaid && old->rgb == k.rgb;
        *old = k;
    }
    else
        s_known.push_back(k);
    ++s_gen;
    s_numKnown = static_cast<int>(s_known.size());
    static std::unordered_map<std::string, bool> s_said;
    if (!s_said[k.name])
    {
        s_said[k.name] = true;
        std::fprintf(stderr, "[hdbg] the game loaded backdrop %s (UiData%s set: %s, %dx%d): drawn as it is, the wide screen's sides "
                             "beside it (port 2807)\n",
                     k.name.c_str(), k.set, wide ? "16:9" : "4:3", w, h);
    }
}

bool ps2xHdBgIsBackdrop(const Ps2xUi2DTexture &tex, int bits)
{
    if (bits != 0 || tex.width != 512 || tex.height < 448 || tex.greyAlpha ||
        tex.rgba.size() < static_cast<size_t>(tex.width) * tex.height * 4u)
        return false;
    std::lock_guard<std::mutex> lock(s_mutex);
    tickLocked();
    Seen &seen = s_seen[tex.key];
    if (seen.gen != s_gen)
    {
        seen.gen = s_gen;
        seen.known = -1;
        // exact: every texel's colour over the image's rows (a 512 x 448 image sits in a 512 x 512 texture)
        uint64_t sig448 = 0, sig512 = 0;
        for (int h : {448, 512})
        {
            if (tex.height < h)
                continue;
            uint64_t s = fnvU32(fnvU32(kFnv0 ^ 0x2804u, 512u), static_cast<uint32_t>(h));
            for (size_t i = 0, e = static_cast<size_t>(512) * h * 4u; i < e; i += 4u)
                s = fnvByte(fnvByte(fnvByte(s, tex.rgba[i]), tex.rgba[i + 1u]), tex.rgba[i + 2u]);
            (h == 448 ? sig448 : sig512) = s;
        }
        const char *how = "every texel";
        for (size_t i = 0; i < s_known.size() && seen.known < 0; ++i)
        {
            const uint64_t s = s_known[i].h == 448 ? sig448 : sig512;
            if (s != 0u && (s == s_known[i].rgb || s == s_known[i].bgr))
                seen.known = static_cast<int>(i);
        }
        if (seen.known < 0) // close: the grid of averages
            for (size_t i = 0; i < s_known.size() && seen.known < 0; ++i)
            {
                const int h = s_known[i].h;
                if (tex.height < h)
                    continue;
                const Grid g = gridOf(512, h, [&](int x, int y) { return tex.rgba.data() + (static_cast<size_t>(y) * tex.width + x) * 4u; });
                if (gridClose(g, s_known[i].grid))
                {
                    seen.known = static_cast<int>(i);
                    how = "close colours";
                }
            }
        if (seen.known >= 0)
        {
            Known &k = s_known[static_cast<size_t>(seen.known)];
            if (!k.matched)
                std::fprintf(stderr, "[hdbg] backdrop %s matched on screen (%dx%d texture, %s) (port 2807)\n", k.name.c_str(), tex.width,
                             tex.height, how);
            k.matched = true;
        }
        else if (s_unknownLogs < 6)
        {
            ++s_unknownLogs;
            std::fprintf(stderr, "[hdbg] a %dx%d 32-bit texture drawn isn't one of the %zu backdrops loaded (hash %016llX / %016llX) (port 2804)\n",
                         tex.width, tex.height, s_known.size(), static_cast<unsigned long long>(sig448), static_cast<unsigned long long>(sig512));
        }
        if (s_seen.size() > 4096u)
        {
            const Seen keep = seen;
            s_seen.clear();
            s_seen[tex.key] = keep;
        }
    }
    const Seen now = s_seen[tex.key];
    if (now.known < 0 || static_cast<size_t>(now.known) >= s_known.size())
        return false;
    s_known[static_cast<size_t>(now.known)].lastUsed = nowMs();
    s_drawn.fetch_add(1, std::memory_order_relaxed);
    return true;
}
