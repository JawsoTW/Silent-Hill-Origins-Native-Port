// port 2704: the PC SETTINGS page's paper (see ps2x_pc_paper.h). The same recipe as the previews the tester chose from
// (project file pc-settings-2700/paper): value-noise grain, torn edges, a darker burnt rim, stains, pale torn fibres.
#include "ps2x_pc_paper.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <functional>
#include <random>

namespace ps2xpaper
{
    namespace
    {
        constexpr float kPageW = 1240.0f, kPageH = 730.0f; // layout units (port 2706: 140 wider, the 16:9 page; was 1100)
        constexpr float kD = 140.0f; // how much wider: things on the right half move over this much, the middle half of it

        // value noise: an (n+1) x (n+1) random grid spread over w x h, smoothly between its points
        struct Grid
        {
            int n = 1;
            std::vector<float> v;
            Grid(int cells, std::mt19937 &rng) : n(cells), v(static_cast<size_t>(cells + 1) * (cells + 1))
            {
                std::uniform_real_distribution<float> d(0.0f, 1.0f);
                for (float &x : v)
                    x = d(rng);
            }
            float at(float u, float t) const // u, t in 0..1
            {
                const float fx = std::clamp(u, 0.0f, 1.0f) * n, fy = std::clamp(t, 0.0f, 1.0f) * n;
                const int ix = std::min(static_cast<int>(fx), n - 1), iy = std::min(static_cast<int>(fy), n - 1);
                float ax = fx - ix, ay = fy - iy;
                ax = ax * ax * (3.0f - 2.0f * ax);
                ay = ay * ay * (3.0f - 2.0f * ay);
                const float *r0 = &v[static_cast<size_t>(iy) * (n + 1) + ix], *r1 = r0 + (n + 1);
                return (r0[0] * (1 - ax) + r0[1] * ax) * (1 - ay) + (r1[0] * (1 - ax) + r1[1] * ax) * ay;
            }
        };
        struct Fbm
        {
            std::vector<Grid> g;
            float norm = 1.0f;
            Fbm(int octaves, int base, std::mt19937 &rng)
            {
                float sum = 0.0f;
                for (int o = 0; o < octaves; ++o)
                {
                    g.emplace_back(base << o, rng);
                    sum += 1.0f / static_cast<float>(1 << o);
                }
                norm = 1.0f / sum;
            }
            float at(float u, float t) const
            {
                float s = 0.0f;
                for (size_t o = 0; o < g.size(); ++o)
                    s += g[o].at(u, t) / static_cast<float>(1u << o);
                return s * norm;
            }
        };

        // a torn edge's depth along n texels: wandering (amp) plus fine fibres (fine), from `base` in
        std::vector<float> edge(std::mt19937 &rng, int n, float base, float amp, float fine)
        {
            Fbm f(6, 6, rng);
            std::uniform_real_distribution<float> d(-0.5f, 0.5f);
            std::vector<float> raw(static_cast<size_t>(n)), out(static_cast<size_t>(n));
            for (float &x : raw)
                x = d(rng);
            for (int i = 0; i < n; ++i)
            {
                const float sm = (raw[std::max(i - 1, 0)] + raw[i] + raw[std::min(i + 1, n - 1)]) / 3.0f;
                out[i] = base + (f.at(static_cast<float>(i) / n, 0.5f) - 0.5f) * amp + sm * fine;
            }
            return out;
        }
    } // namespace

    void Scribble(Paper &P); // port 2705

    void Make(int style, float k, Paper &P)
    {
        style = std::clamp(style, 0, 3);
        // port 2705: the otherworld page is the grimy one (its tears, stains and crease) in other colours, with more
        const bool other = style == kOtherworld;
        if (other)
            style = kGrimyRipped;
        const int w = static_cast<int>(kPageW * k), h = static_cast<int>(kPageH * k);
        P.w = w;
        P.h = h;
        P.texelsPerUnit = k;
        P.rgba.assign(static_cast<size_t>(w) * h * 4u, 0u);
        std::mt19937 rng(style == 0 ? 11u : style == 1 ? 23u : 37u);
        float base[3][3] = {{222, 208, 168}, {196, 190, 160}, {214, 204, 170}}; // (2: greyer, as the game's paper)
        const float grainAmp = style == 0 ? 22.0f : style == 1 ? 34.0f : 24.0f;
        // torn edges (units): top, right, bottom, left
        const float tear[3][4] = {{16, 4, 6, 6}, {18, 14, 12, 10}, {10, 10, 10, 10}};
        const auto top = edge(rng, w, tear[style][0] * k, tear[style][0] * k * (style == 0 ? 4.0f : 2.0f), (style == 0 ? 4.0f : 2.0f) * k);
        const auto bottom = edge(rng, w, tear[style][2] * k, tear[style][2] * k * 2.0f, 2.0f * k);
        const auto left = edge(rng, h, tear[style][3] * k, tear[style][3] * k * 2.0f, 2.0f * k);
        const auto right = edge(rng, h, tear[style][1] * k, tear[style][1] * k * 2.0f, 2.0f * k);
        struct Bite
        {
            float x, y, r;
        };
        std::vector<Bite> bites;
        if (style == 1)
            bites = {{static_cast<float>(w), 0.0f, 70 * k}, {0.0f, static_cast<float>(h), 50 * k}};
        else if (style == 2)
            bites = {{0.0f, static_cast<float>(h), 55 * k}};
        auto solid = [&](int x, int y)
        {
            if (y <= top[x] || y >= h - bottom[x] || x <= left[y] || x >= w - right[y])
                return false;
            for (const Bite &b : bites)
            {
                const float a = std::atan2(y - b.y, x - b.x);
                const float rr = b.r * (1.0f + 0.25f * std::sin(a * 7 + 1) + 0.1f * std::sin(a * 23));
                if (std::hypot(x - b.x, y - b.y) <= rr)
                    return false;
            }
            return true;
        };
        // how far in from the nearest edge (texels), for the burnt rim (an estimate: straight edges and bites)
        auto inset = [&](int x, int y)
        {
            float e = std::min({y - top[x], (h - bottom[x]) - y, x - left[y], (w - right[y]) - x});
            for (const Bite &b : bites)
                e = std::min(e, std::hypot(x - b.x, y - b.y) - b.r);
            return std::max(e, 0.0f);
        };

        // stains: rings, blots, spots (units, the page's own corner at 0, 0), and blood (style 1)
        struct Ring
        {
            float x, y, r, width, strength;
        };
        struct Blot
        {
            float x, y, r, strength;
            unsigned seed;
        };
        std::vector<Ring> rings;
        std::vector<Blot> blots, blood;
        int spots = 0;
        if (style == 0)
        {
            rings = {{1010, 640, 78, 5, 40}, {1030, 620, 76, 4, 22}};
            blots = {{120, 560, 90, 26, 5}};
        }
        else if (style == 1)
        {
            blots = {{950 + kD, 160, 150, 34, 7}, {200, 640, 120, 30, 8}, {620 + kD / 2, 700, 60, 20, 9}};
            rings = {{860 + kD, 560, 70, 5, 36}};
            blood = {{1080 + kD, 110, 40, 45, 13}};
            spots = 40;
        }
        else
        {
            blots = {{1000, 620, 110, 28, 4}};
            rings = {{180, 150, 60, 4, 30}};
            spots = 25;
        }
        std::vector<float> st(static_cast<size_t>(w) * h, 0.0f), bl;
        auto addRing = [&](const Ring &r)
        {
            const float cx = r.x * k, cy = r.y * k, R = r.r * k, wd = r.width * k;
            const int x0 = std::max(0, static_cast<int>(cx - R * 1.3f)), x1 = std::min(w - 1, static_cast<int>(cx + R * 1.3f));
            const int y0 = std::max(0, static_cast<int>(cy - R * 1.3f)), y1 = std::min(h - 1, static_cast<int>(cy + R * 1.3f));
            for (int y = y0; y <= y1; ++y)
                for (int x = x0; x <= x1; ++x)
                {
                    const float d = std::hypot(x - cx, y - cy), a = std::atan2(y - cy, x - cx);
                    const float Rr = R * (1 + 0.04f * std::sin(a * 3 + cx) + 0.03f * std::sin(a * 7));
                    const float q = (d - Rr) / wd;
                    st[static_cast<size_t>(y) * w + x] += std::exp(-q * q) * r.strength * (0.6f + 0.4f * std::sin(a * 2 + cy)) +
                                                          (d < Rr ? r.strength * 0.18f : 0.0f);
                }
        };
        auto addBlot = [&](const Blot &b, std::vector<float> &into)
        {
            std::mt19937 r2(b.seed);
            Fbm n(4, 5, r2);
            const float cx = b.x * k, cy = b.y * k, R = b.r * k;
            const int x0 = std::max(0, static_cast<int>(cx - R * 1.6f)), x1 = std::min(w - 1, static_cast<int>(cx + R * 1.6f));
            const int y0 = std::max(0, static_cast<int>(cy - R * 1.6f)), y1 = std::min(h - 1, static_cast<int>(cy + R * 1.6f));
            for (int y = y0; y <= y1; ++y)
                for (int x = x0; x <= x1; ++x)
                {
                    const float d = std::hypot(x - cx, (y - cy) * 1.2f) / R + (n.at(static_cast<float>(x) / w, static_cast<float>(y) / h) - 0.5f) * 0.9f;
                    const float a = std::clamp(1 - d, 0.0f, 1.0f), e = std::clamp(1 - std::fabs(d - 0.95f) * 8, 0.0f, 1.0f);
                    into[static_cast<size_t>(y) * w + x] += a * b.strength * 0.55f + e * b.strength;
                }
        };
        for (const Ring &r : rings)
            addRing(r);
        for (const Blot &b : blots)
            addBlot(b, st);
        if (!blood.empty())
        {
            bl.assign(st.size(), 0.0f);
            for (const Blot &b : blood)
                addBlot(b, bl);
        }
        {
            std::uniform_real_distribution<float> u(0.0f, 1.0f);
            for (int i = 0; i < spots; ++i)
            {
                const float cx = u(rng) * w, cy = u(rng) * h, r = (u(rng) * 5 + 2) * k * 0.8f + 2;
                for (int y = std::max(0, static_cast<int>(cy - 3 * r)); y <= std::min(h - 1, static_cast<int>(cy + 3 * r)); ++y)
                    for (int x = std::max(0, static_cast<int>(cx - 3 * r)); x <= std::min(w - 1, static_cast<int>(cx + 3 * r)); ++x)
                        st[static_cast<size_t>(y) * w + x] += std::exp(-((x - cx) * (x - cx) + (y - cy) * (y - cy)) / (r * r)) * (style == 1 ? 30 : 26);
            }
        }

        Fbm grain(6, 6, rng);
        std::uniform_real_distribution<float> fine(-4.0f, 4.0f);
        const float rimSigma = (style == 1 ? 40.0f : 30.0f) * k, burnAmt = (style == 0 ? 55.0f : style == 1 ? 95.0f : 60.0f) * (other ? 1.7f : 1.0f);
        if (other) // dark rusted paper; blood by the right column's foot and in the top-left corner
        {
            const float b[3] = {126, 106, 80}; // darker (requested: "darker like option 4")
            for (int j = 0; j < 3; ++j)
                base[1][j] = b[j];
            if (bl.empty())
                bl.assign(st.size(), 0.0f);
            // (the two blood rings are drawn in Scribble as dried-blood blotches, 2705)
        }
        P.rowL.assign(static_cast<size_t>(h), -1);
        P.rowR.assign(static_cast<size_t>(h), -1);
        P.colT.assign(static_cast<size_t>(w), -1);
        P.colB.assign(static_cast<size_t>(w), -1);
        for (int y = 0; y < h; ++y)
            for (int x = 0; x < w; ++x)
            {
                if (!solid(x, y))
                    continue;
                if (P.rowL[y] < 0)
                    P.rowL[y] = x;
                P.rowR[y] = x;
                if (P.colT[x] < 0)
                    P.colT[x] = y;
                P.colB[x] = y;
                const float g = (grain.at(static_cast<float>(x) / w, static_cast<float>(y) / h) - 0.5f) * grainAmp + fine(rng);
                float c[3] = {base[style][0] + g, base[style][1] + g, base[style][2] + g};
                const float e = inset(x, y);
                // the burnt rim (the previews' blurred mask: 0.5 at the edge, 1 well inside)
                const float dist = 1.0f - 0.5f * std::exp(-e / (rimSigma * 0.8f));
                const float burn = burnAmt * std::pow(1.0f - dist, 1.5f);
                c[0] -= burn * 0.8f;
                c[1] -= burn * 1.0f;
                c[2] -= burn * 1.25f;
                if (e < 2.5f) // pale torn fibres
                {
                    c[0] += 18;
                    c[1] += 16;
                    c[2] += 12;
                }
                const size_t i = static_cast<size_t>(y) * w + x;
                c[0] -= st[i] * 0.55f;
                c[1] -= st[i] * 0.85f;
                c[2] -= st[i] * 1.2f;
                if (!bl.empty())
                {
                    // (2705, requested: on the otherworld page the blood rings are dried blood, dark rust, not bright red)
                    c[0] -= bl[i] * (other ? 0.35f : 0.2f);
                    c[1] -= bl[i] * (other ? 0.75f : 1.1f);
                    c[2] -= bl[i] * (other ? 0.6f : 1.0f);
                }
                if (style == 1) // a fold crease down the page
                {
                    const float dd = x - (560 + kD / 2) * k - y * 0.02f;
                    const float a = dd / (2 * k), b = (dd - 3 * k) / (3 * k);
                    const float crease = std::exp(-a * a) * 14 - std::exp(-b * b) * 16;
                    c[0] += crease;
                    c[1] += crease;
                    c[2] += crease;
                }
                uint8_t *p = &P.rgba[i * 4u];
                for (int j = 0; j < 3; ++j)
                    p[j] = static_cast<uint8_t>(std::clamp(c[j], 0.0f, 255.0f));
                p[3] = 255;
            }
        if (other)
            Scribble(P);
    }

    // port 2705: occult scribbles, as if from a cursed book (11-23: "scribbles of occult stuff, like the halo of
    // the first sun, Flauros", then "like the scribbles came from Evil Dead"): the Halo of the Sun and the eye triangle gone over
    // again and again in thick jagged ink, cramped cursive scrawl (no real letters) in the margins and empty places,
    // blood-ink blots with drips, the ring symbol, the eye triangle. Original scribbling after the game's symbols, not its art. Kept off every
    // line of text. Units: the 1280 x 800 layout (the page from 90, 40); port 2706: SX moves things over on the wider page.
    void Scribble(Paper &P)
    {
        const float k = P.texelsPerUnit;
        std::mt19937 rng(13u);
        std::normal_distribution<float> gauss(0.0f, 1.0f);
        std::uniform_real_distribution<float> uni(0.0f, 1.0f);
        auto U = [&](float a, float b) { return a + (b - a) * uni(rng); };
        struct Ink
        {
            float r, g, b, a;
        };
        const Ink inkC{30, 10, 6, 0.78f}, blood{90, 8, 4, 0.75f}, faint{40, 14, 8, 0.55f};
        auto blend = [&](int x, int y, const Ink &c, float a)
        {
            if (x < 0 || y < 0 || x >= P.w || y >= P.h || a <= 0.0f)
                return;
            uint8_t *p = &P.rgba[(static_cast<size_t>(y) * P.w + x) * 4u];
            if (p[3] == 0)
                return;
            a = std::min(a * c.a, 1.0f);
            p[0] = static_cast<uint8_t>(p[0] * (1 - a) + c.r * a);
            p[1] = static_cast<uint8_t>(p[1] * (1 - a) + c.g * a);
            p[2] = static_cast<uint8_t>(p[2] * (1 - a) + c.b * a);
        };
        // port 2706: what's drawn next moves this far right (the page is kD wider: the right-hand things by kD, the
        // middle ones by half)
        float SX = 0.0f;
        // one antialiased segment, wid units wide (layout units in, texels out)
        auto seg = [&](float ax, float ay, float bx, float by, float wid, const Ink &c)
        {
            ax = (ax + SX - 90) * k, ay = (ay - 40) * k, bx = (bx + SX - 90) * k, by = (by - 40) * k;
            const float hw = std::max(wid * k * 0.5f, 0.6f);
            const int x0 = static_cast<int>(std::min(ax, bx) - hw - 2), x1 = static_cast<int>(std::max(ax, bx) + hw + 2);
            const int y0 = static_cast<int>(std::min(ay, by) - hw - 2), y1 = static_cast<int>(std::max(ay, by) + hw + 2);
            const float dx = bx - ax, dy = by - ay, len2 = std::max(dx * dx + dy * dy, 1e-4f);
            for (int y = y0; y <= y1; ++y)
                for (int x = x0; x <= x1; ++x)
                {
                    const float t = std::clamp(((x - ax) * dx + (y - ay) * dy) / len2, 0.0f, 1.0f);
                    const float d = std::hypot(x - (ax + t * dx), y - (ay + t * dy));
                    blend(x, y, c, std::clamp(hw + 0.5f - d, 0.0f, 1.0f));
                }
        };
        auto dot = [&](float cx, float cy, float r, const Ink &c)
        {
            cx = (cx + SX - 90) * k, cy = (cy - 40) * k, r *= k;
            for (int y = static_cast<int>(cy - r - 1); y <= static_cast<int>(cy + r + 1); ++y)
                for (int x = static_cast<int>(cx - r - 1); x <= static_cast<int>(cx + r + 1); ++x)
                    blend(x, y, c, std::clamp(r + 0.5f - std::hypot(x - cx, y - cy), 0.0f, 1.0f));
        };
        using Pts = std::vector<std::pair<float, float>>;
        // frantic: several uneven passes, each segment its own width
        auto fscrib = [&](const Pts &pts, const Ink &c, float wmin, float wmax, int passes, float jit)
        {
            for (int pass = 0; pass < passes; ++pass)
            {
                Pts q;
                for (const auto &pt : pts)
                    q.push_back({pt.first + gauss(rng) * jit, pt.second + gauss(rng) * jit});
                for (size_t i = 1; i < q.size(); ++i)
                    seg(q[i - 1].first, q[i - 1].second, q[i].first, q[i].second, U(wmin, wmax), c);
            }
        };
        auto heavy = [&](const Pts &pts, int passes = 3) { fscrib(pts, inkC, 1.5f, 4.0f, passes, 1.6f); };
        auto circle = [](float cx, float cy, float r, int n)
        {
            Pts v;
            for (int i = 0; i <= n; ++i)
            {
                const float a = 6.2831853f * i / n;
                const float rr = r * (1 + 0.03f * std::sin(i * 0.7f + cx));
                v.push_back({cx + rr * std::cos(a), cy + rr * std::sin(a)});
            }
            return v;
        };
        // cramped cursive: one wandering pen line per word, loops and the odd long stroke
        auto script = [&](float x, float y, float wid, int rows, float size, float gap)
        {
            const float slant = 0.35f;
            for (int r = 0; r < rows; ++r)
            {
                float cx = x + U(0, size);
                const float yy = y + r * gap + gauss(rng) * 1.2f;
                while (cx < x + wid - size * 2)
                {
                    const float L = size * U(2.0f, 5.5f), ph = U(0, 6);
                    Pts pts;
                    for (float t = 0; t < L; t += size * 0.16f)
                    {
                        float hgt = size * (0.35f + 0.25f * uni(rng));
                        if (uni(rng) < 0.12f)
                            hgt = size * U(0.9f, 1.5f) * (uni(rng) < 0.6f ? 1.0f : -1.0f);
                        const float a = ph + t / size * 5.2f;
                        const float px = cx + t + std::cos(a) * size * 0.22f - std::sin(a) * hgt * slant * 0.3f;
                        const float py = hgt > 0 ? yy - std::fabs(std::sin(a)) * hgt : yy + std::fabs(std::sin(a)) * -hgt;
                        pts.push_back({px, py});
                    }
                    fscrib(pts, faint, 0.8f, 1.6f, 1, 0.25f);
                    cx += L + size * U(0.6f, 1.4f);
                }
            }
        };
        auto blotch = [&](float x, float y, float r)
        {
            for (int i = 0; i < 9; ++i) // a rough splash: overlapping drops
                dot(x + gauss(rng) * r * 0.35f, y + gauss(rng) * r * 0.35f, r * U(0.45f, 0.8f), blood);
            for (int i = 0; i < 6; ++i)
            {
                const float a = U(0, 6.2831853f), L = r * U(1.2f, 2.2f);
                dot(x + L * std::cos(a), y + L * std::sin(a), U(1.0f, 2.5f) / k * 1.5f, blood);
            }
        };
        auto drips = [&](float x, float y, int n)
        {
            for (int i = 0; i < n; ++i)
            {
                const float xx = x + U(-14, 14), L = U(15, 60);
                seg(xx, y, xx + gauss(rng), y + L, U(1.5f, 3.0f), blood);
                dot(xx, y + L, U(1.8f, 3.2f), blood);
            }
        };

        // the Halo of the Sun, after the picture of it (11-23): an outer ring and a band of runes with the eye at its
        // top and a scroll at its foot, small marks outside it, and inside two close rings round three circles, two
        // branching marks, a cup in the middle and a bug below it
        {
            const float cx = 360, cy = 603, R = 78;
            auto h = [&](const Pts &pts, float wmin, float wmax, int passes) { fscrib(pts, inkC, wmin, wmax, passes, 0.7f); };
            for (float rr : {1.0f, 0.80f, 0.74f})
                h(circle(cx, cy, R * rr, 72), 1.2f, 3.0f, 2);
            {
                const float ex = cx, ey = cy - R * 0.9f, ew = R * 0.26f, eh = R * 0.08f;
                Pts top, bot;
                for (int i = 0; i < 12; ++i)
                {
                    const float a = 3.1415927f * i / 11;
                    top.push_back({ex + ew * std::cos(a), ey - eh * std::sin(a)});
                    bot.push_back({ex + ew * std::cos(a), ey + eh * std::sin(a)});
                }
                h(top, 1.0f, 2.2f, 2);
                h(bot, 1.0f, 2.2f, 2);
                h(circle(ex, ey, eh * 0.7f, 10), 1.0f, 2.0f, 2);
            }
            for (int i = 0; i < 34; ++i) // runes round the band, not over the eye or the scroll
            {
                const float a = 6.2831853f * i / 34, deg = std::fmod(a * 57.29578f, 360.0f);
                if ((deg > 245 && deg < 295) || (deg > 70 && deg < 110))
                    continue;
                const float rx = cx + R * 0.9f * std::cos(a), ry = cy + R * 0.9f * std::sin(a), hh = R * 0.07f;
                const float ux = std::cos(a), uy = std::sin(a), vx = -uy, vy = ux;
                auto Pp = [&](float u, float v) { return std::pair<float, float>{rx + ux * u * hh + vx * v * hh, ry + uy * u * hh + vy * v * hh}; };
                const int kind = static_cast<int>(uni(rng) * 4) & 3;
                Pts pts = kind == 0   ? Pts{Pp(-1, -0.5f), Pp(1, 0), Pp(-1, 0.5f)}
                          : kind == 1 ? Pts{Pp(-1, 0), Pp(1, 0), Pp(0, -0.6f), Pp(0, 0.6f)}
                          : kind == 2 ? Pts{Pp(-1, -0.4f), Pp(1, -0.4f), Pp(1, 0.4f), Pp(-1, 0.4f)}
                                      : Pts{Pp(-1, 0.5f), Pp(0, -0.5f), Pp(1, 0.5f)};
                fscrib(pts, inkC, 0.9f, 1.8f, 1, 0.4f);
            }
            {
                const float sx = cx, sy = cy + R * 0.9f;
                h({{sx - R * 0.16f, sy - R * 0.03f}, {sx + R * 0.16f, sy - R * 0.03f}, {sx + R * 0.18f, sy + R * 0.03f}, {sx - R * 0.18f, sy + R * 0.03f},
                   {sx - R * 0.16f, sy - R * 0.03f}},
                  1.0f, 2.0f, 2);
            }
            h({{cx - 4, cy - R - 12}, {cx + 4, cy - R - 4}, {cx - 4, cy - R - 4}, {cx + 4, cy - R - 12}}, 1.0f, 2.0f, 1);
            for (float sg : {-1.0f, 1.0f})
                h(circle(cx + sg * (R + 9), cy, 3.5f, 8), 1.0f, 1.8f, 1);
            h({{cx - 5, cy + R + 6}, {cx + 5, cy + R + 6}, {cx, cy + R + 12}}, 1.0f, 1.8f, 1);
            for (const auto &o : {std::pair<float, float>{0, -0.36f}, {-0.36f, 0.2f}, {0.36f, 0.2f}})
                h(circle(cx + o.first * R, cy + o.second * R, R * 0.2f, 28), 1.2f, 2.8f, 2);
            for (float sg : {-1.0f, 1.0f})
            {
                const float bx = cx + sg * R * 0.4f, by = cy - R * 0.25f;
                h({{bx, by - R * 0.1f}, {bx, by + R * 0.1f}}, 1.0f, 2.0f, 1);
                for (float kk : {-0.06f, 0.0f, 0.06f})
                    h({{bx - R * 0.07f, by + kk * R - R * 0.03f}, {bx, by + kk * R}, {bx + R * 0.07f, by + kk * R - R * 0.03f}}, 0.9f, 1.8f, 1);
            }
            h({{cx - R * 0.07f, cy - R * 0.02f}, {cx - R * 0.04f, cy + R * 0.08f}, {cx + R * 0.04f, cy + R * 0.08f}, {cx + R * 0.07f, cy - R * 0.02f},
               {cx + R * 0.03f, cy + R * 0.02f}, {cx, cy - R * 0.03f}, {cx - R * 0.03f, cy + R * 0.02f}, {cx - R * 0.07f, cy - R * 0.02f}},
              1.0f, 2.0f, 2);
            h(circle(cx, cy + R * 0.38f, R * 0.06f, 12), 1.0f, 2.0f, 2);
            for (float sg : {-1.0f, 1.0f})
                for (float kk : {-0.04f, 0.03f})
                    h({{cx + sg * R * 0.05f, cy + R * (0.38f + kk)}, {cx + sg * R * 0.12f, cy + R * (0.36f + kk)}}, 0.9f, 1.6f, 1);
        }
        // a shape filled with ink
        auto fillPoly = [&](const Pts &poly, const Ink &c, float alpha)
        {
            float x0 = 1e9f, y0 = 1e9f, x1 = -1e9f, y1 = -1e9f;
            Pts t;
            for (const auto &pt : poly)
            {
                const float X = (pt.first + SX - 90) * k, Y = (pt.second - 40) * k;
                t.push_back({X, Y});
                x0 = std::min(x0, X), y0 = std::min(y0, Y), x1 = std::max(x1, X), y1 = std::max(y1, Y);
            }
            for (int y = static_cast<int>(y0); y <= static_cast<int>(y1) + 1; ++y)
                for (int x = static_cast<int>(x0); x <= static_cast<int>(x1) + 1; ++x)
                {
                    bool in = false;
                    for (size_t i = 0, j = t.size() - 1; i < t.size(); j = i++)
                        if ((t[i].second > y) != (t[j].second > y) &&
                            x < (t[j].first - t[i].first) * (y - t[i].second) / (t[j].second - t[i].second) + t[i].first)
                            in = !in;
                    if (in)
                        blend(x, y, c, alpha * (0.75f + 0.25f * uni(rng)));
                }
        };
        // dried-blood blotches (requested: the rings didn't look like blood): an uneven pool, patchy inside, soft-edged
        auto bloodBlot = [&](float cx, float cy, float R)
        {
            const Ink dried{92, 22, 14, 1.0f}, crust{62, 12, 7, 0.75f};
            const float p1 = U(0, 6.28f), p2 = U(0, 6.28f), p3 = U(0, 6.28f);
            Pts edge;
            for (int i = 0; i <= 64; ++i)
            {
                const float a = 6.2831853f * i / 64;
                const float r = R * (1 + 0.16f * std::sin(3 * a + p1) + 0.09f * std::sin(5 * a + p2) + 0.05f * std::sin(11 * a + p3));
                edge.push_back({cx + r * std::cos(a), cy + r * std::sin(a) * 0.85f});
            }
            fillPoly(edge, dried, 0.38f);
            for (int k = 0; k < 4; ++k) // patches inside
            {
                const float px = cx + U(-0.4f, 0.4f) * R, py = cy + U(-0.35f, 0.35f) * R, pr = R * U(0.2f, 0.4f);
                Pts q;
                for (int i = 0; i <= 20; ++i)
                {
                    const float a = 6.2831853f * i / 20, r = pr * (1 + 0.25f * std::sin(2 * a + k));
                    q.push_back({px + r * std::cos(a), py + r * std::sin(a)});
                }
                fillPoly(q, dried, 0.2f);
            }
            fillPoly(edge, crust, 0.12f); // (requested: no dots, no hard line round it) just a touch darker overall
        };
        SX = kD;
        bloodBlot(1092, 628, 38); // under the ring symbol
        SX = 0;
        bloodBlot(220, 112, 26);  // top left
        SX = kD; // the eye triangle and the hanging child
        // the eye triangle (the picture, 11-23, in place of Flauros): a triangle with a second edge inside it, washed
        // in blood, an eye in the middle, three circles (top, lower left, lower right), a small mark under the eye
        {
            const float x = 1065, y = 118, s = 46;
            const std::pair<float, float> a{x, y - s}, b{x - s * 0.98f, y + s * 0.62f}, c{x + s * 0.98f, y + s * 0.62f};
            fillPoly({a, b, c}, Ink{125, 22, 12, 1.0f}, 0.55f);
            heavy({a, b, c, a});
            const float in = 0.86f, mx = x, my = y + s * 0.08f; // the inner edge, about the middle
            auto shrink = [&](std::pair<float, float> p) { return std::pair<float, float>{mx + (p.first - mx) * in, my + (p.second - my) * in}; };
            fscrib({shrink(a), shrink(b), shrink(c), shrink(a)}, inkC, 1.0f, 2.0f, 2, 0.6f);
            const float ex = x, ey = y + s * 0.05f, ew = 17, eh = 7.5f;
            Pts top, bot;
            for (int i = 0; i <= 16; ++i)
            {
                const float u = -1.0f + 2.0f * i / 16, h = eh * (1.0f - u * u);
                top.push_back({ex + u * ew, ey - h});
                bot.push_back({ex + u * ew, ey + h});
            }
            fscrib(top, inkC, 1.6f, 2.8f, 2, 0.45f);
            fscrib(bot, inkC, 1.6f, 2.8f, 2, 0.45f);
            fscrib(circle(ex, ey, 4.8f, 14), inkC, 1.3f, 2.4f, 2, 0.4f);
            dot(ex, ey, 2.4f, inkC);
            for (const auto &cc : {std::pair<float, float>{x, y - s * 0.5f}, {x - s * 0.5f, y + s * 0.38f}, {x + s * 0.5f, y + s * 0.38f}})
            {
                fscrib(circle(cc.first, cc.second, 6.5f, 14), inkC, 1.2f, 2.4f, 2, 0.5f);
                dot(cc.first, cc.second, 3.0f, blood);
            }
            fscrib({{x - 3, y + s * 0.34f}, {x + 3, y + s * 0.42f}}, inkC, 0.9f, 1.6f, 1, 0.3f);
            fscrib({{x + 3, y + s * 0.34f}, {x - 3, y + s * 0.42f}}, inkC, 0.9f, 1.6f, 1, 0.3f);
        }
        // a child hanging upside down by one ankle from a rope at the torn top edge (the idea, 11-23): a rough
        // original ink scribble, not the game's art; head down, arms dangling, the other leg folded
        {
            const float ox = 1150, oy = 50, sc = 1.1f;
            auto Q = [&](float x, float y) { return std::pair<float, float>{ox + x * sc, oy + y * sc}; };
            auto sk = [&](std::initializer_list<std::pair<float, float>> pts, int passes = 3)
            {
                Pts v;
                for (const auto &pt : pts)
                    v.push_back(Q(pt.first, pt.second));
                fscrib(v, inkC, 1.3f, 2.8f, passes, 0.9f);
            };
            sk({{-1, -14}, {0, 8}, {-2, 16}, {-1, 24}, {-1, 31}});           // rope, two frayed strands
            sk({{3, -14}, {2, 10}, {3, 20}, {1, 31}}, 2);
            sk({{-3, 30}, {4, 34}, {-3, 36}, {4, 39}}, 2);                   // knot round the ankle
            sk({{-3, 37}, {-6, 50}, {-8, 60}});                               // hanging leg
            sk({{3, 39}, {2, 50}, {3, 61}});
            sk({{-8, 60}, {-18, 52}, {-22, 42}, {-17, 40}, {-14, 50}, {-6, 56}}); // the other leg, folded
            sk({{-8, 60}, {-13, 72}, {-15, 84}, {-14, 92}});                  // body
            sk({{3, 61}, {4, 72}, {2, 84}, {-1, 92}});
            for (int i = 0; i < 5; ++i)                                         // ribs, scratched
                sk({{-12.0f + i * 0.3f, 70.0f + i * 4.5f}, {2.0f - i * 0.4f, 69.0f + i * 4.5f}}, 1);
            heavy(circle(Q(-7, 103).first, Q(-7, 103).second, 9.5f * sc, 16), 3); // head, hanging lowest
            dot(Q(-10, 104).first, Q(-10, 104).second, 1.4f, inkC);           // eyes
            dot(Q(-4, 104).first, Q(-4, 104).second, 1.4f, inkC);
            sk({{-14, 90}, {-20, 102}, {-23, 116}, {-24, 124}});              // arms dangling, past the head
            sk({{-24, 124}, {-28, 129}}, 1);
            sk({{-24, 124}, {-24, 131}}, 1);
            sk({{-24, 124}, {-20, 130}}, 1);
            sk({{0, 90}, {7, 100}, {12, 112}, {14, 120}});
            sk({{14, 120}, {10, 126}}, 1);
            sk({{14, 120}, {15, 127}}, 1);
            sk({{14, 120}, {19, 124}}, 1);
        }
        SX = 0;
        // the left margin (outside the red line): a shadow figure (a generic faceless silhouette) and a patient in a straitjacket,
        // rough original scribbles. fillPoly: a shape filled with ink, its edge scratched over
        {
            // a plain shadow of a person (generic), thin, a little stooped, arms hanging, no face
            const float ox = 130, oy = 262;
            Pts body;
            for (const auto &pt : std::initializer_list<std::pair<float, float>>{
                     {0, 0}, {5, 2}, {6, 9}, {4, 15}, {3, 19}, {11, 23}, {14, 30}, {16, 50}, {18, 68}, {15, 70}, {12, 52},
                     {10, 40}, {9, 62}, {8, 70}, {9, 94}, {10, 118}, {12, 124}, {5, 124}, {3, 100}, {1, 78}, {-1, 78},
                     {-3, 100}, {-4, 124}, {-11, 124}, {-9, 118}, {-8, 94}, {-8, 70}, {-9, 62}, {-10, 40}, {-12, 52},
                     {-15, 70}, {-18, 68}, {-16, 50}, {-13, 30}, {-10, 23}, {-3, 19}, {-4, 15}, {-6, 9}, {-5, 2}})
                body.push_back({ox + pt.first + pt.second * 0.06f, oy + pt.second}); // leaning a little
            // shaded in with quick left-right strokes, row by row, a pen scribbling back and forth (requested: "made with
            // left and right lines, so it looks like a shadow scribble"); each stroke a little past or short of the edge
            const Ink shade{20, 10, 7, 0.8f};
            float prevX[4] = {}, prevY[4] = {-1, -1, -1, -1}; // one pen per part across a row (body, or two legs / arms)
            bool goRight[4] = {true, true, true, true};
            for (float y = oy + 0.5f; y < oy + 124; y += 1.15f)
            {
                std::vector<float> xs; // where the outline crosses this row
                for (size_t i = 0, j = body.size() - 1; i < body.size(); j = i++)
                {
                    const auto &p = body[i], &q = body[j];
                    if ((p.second > y) != (q.second > y))
                        xs.push_back(p.first + (q.first - p.first) * (y - p.second) / (q.second - p.second));
                }
                std::sort(xs.begin(), xs.end());
                const size_t parts = std::min<size_t>(xs.size() / 2, 4);
                for (size_t k = 0; k < parts; ++k)
                {
                    const float l = xs[2 * k] + U(-1.4f, 0.6f), r = xs[2 * k + 1] + U(-0.6f, 1.4f);
                    const float x0 = goRight[k] ? l : r, x1 = goRight[k] ? r : l, yy = y + gauss(rng) * 0.2f;
                    if (prevY[k] >= 0 && yy - prevY[k] < 3.0f) // the turn: the same pen line coming back
                        seg(prevX[k], prevY[k], x0, yy, U(0.6f, 1.0f), shade);
                    const float y1 = yy + U(0.6f, 1.4f); // each stroke drops a little, like a fast hand
                    seg(x0, yy, x1, y1, U(0.6f, 1.1f), shade);
                    prevX[k] = x1, prevY[k] = y1;
                    goRight[k] = !goRight[k];
                }
                for (size_t k = parts; k < 4; ++k)
                    prevY[k] = -1;
            }
        }
        {
            // the Straight-Jacket (11-23: "a very low quality quickly sketched version"): a fast, rough ink doodle,
            // no head, the top one bundle wrapped round and round, hunched, its top bent over; long thin legs, knees in,
            // bare feet; lines gone over loosely, hatching down one side
            const float ox = 128, oy = 430;
            auto L = [&](std::initializer_list<std::pair<float, float>> pts, float w0 = 0.9f, float w1 = 1.8f, int passes = 2)
            {
                Pts v;
                for (const auto &pt : pts)
                    v.push_back({ox + pt.first, oy + pt.second});
                fscrib(v, inkC, w0, w1, passes, 0.75f); // loose: a quick hand
            };
            // the body (requested: "less like a cocoon, give it more shape"): broad wrapped shoulders, the arms bound across
            // the chest in a bulge, a pinched waist, narrow hips; the top bends forward and down like a bowed neck
            L({{-6, 58}, {-8, 50}, {-11, 44}, {-16, 36}, {-19, 26}, {-17, 18}, {-10, 14}, {-3, 12}}, 1.0f, 2.0f, 3); // back
            L({{-3, 12}, {-3, 4}, {-1, -4}, {3, -8}, {7, -8}, {10, -4}, {11, 4}, {9, 10}, {8, 15}}, 1.0f, 2.0f, 3); // the top, straight up (requested)
            L({{8, 15}, {15, 18}, {19, 25}, {20, 33}, {16, 40}, {10, 44}, {8, 50}, {6, 58}}, 1.0f, 2.0f, 3);       // front
            L({{-6, 58}, {0, 60}, {6, 58}}, 0.9f, 1.6f);                                                           // hips
            L({{-17, 26}, {-8, 31}, {4, 32}, {16, 27}}, 1.0f, 1.8f, 2); // the bound arms across the chest
            L({{-16, 35}, {-6, 39}, {6, 39}, {17, 34}}, 1.0f, 1.8f, 2);
            for (int i = 0; i < 5; ++i) // wrapping round the top, slanting
                L({{-2.5f, 8.0f - i * 3.2f}, {4.0f, 6.0f - i * 3.2f}, {10.5f, 3.0f - i * 3.2f}}, 0.5f, 0.9f, 1);
            for (int i = 0; i < 4; ++i)
            {
                const float y = 44.0f + i * 3.5f, w = 10.0f - i * 0.8f;
                L({{-w, y + 2}, {0, y}, {w, y - 2}}, 0.6f, 1.1f, 1);
            }
            for (int i = 0; i < 4; ++i) // wrapping on the shoulders
                L({{-17.0f + i * 2.0f, 18.0f + i * 2.0f}, {-9.0f + i * 2.0f, 15.0f + i * 2.5f}}, 0.5f, 0.9f, 1);
            for (int i = 0; i < 7; ++i) // hatching down the shadowed back
                L({{-17.0f + (i % 2) + i * 0.6f, 24.0f + i * 4.0f}, {-12.0f + i * 0.6f, 22.0f + i * 4.0f}}, 0.5f, 0.8f, 1);
            // legs (requested: more proportional): thighs from the hips, a knee, a calf, an ankle; one a little forward
            L({{-7, 58}, {-9, 72}, {-8, 84}, {-10, 98}, {-10, 108}});           // left leg, outer
            L({{-1, 60}, {-2, 72}, {-3, 84}, {-5, 98}, {-5, 108}}, 0.8f, 1.5f); // left leg, inner
            L({{1, 60}, {3, 72}, {4, 84}, {7, 98}, {8, 107}}, 0.8f, 1.5f);      // right leg, inner
            L({{7, 58}, {10, 72}, {10, 84}, {13, 98}, {13, 107}});              // right leg, outer
            L({{-9, 84}, {-6, 86}, {-3, 84}}, 0.5f, 0.9f, 1); // knees
            L({{4, 84}, {7, 86}, {10, 84}}, 0.5f, 0.9f, 1);
            for (int i = 0; i < 5; ++i)
                L({{8.5f, 74.0f + i * 6.0f}, {11.5f, 72.0f + i * 6.0f}}, 0.5f, 0.8f, 1);
            L({{-11, 108}, {-6, 107.5f}, {-1, 110}, {-11, 111}, {-11, 108}}, 0.8f, 1.4f); // bare feet, toes splayed
            L({{7, 107}, {13, 106.5f}, {18, 109}, {7, 110}, {7, 107}}, 0.8f, 1.4f);
            for (int t = 0; t < 3; ++t)
            {
                L({{-3.0f + t * 1.0f, 109}, {-1.5f + t * 1.4f, 111.5f}}, 0.4f, 0.7f, 1);
                L({{15.0f + t * 1.0f, 108}, {16.5f + t * 1.4f, 110.5f}}, 0.4f, 0.7f, 1);
            }
        }
        // the scrawl: the left margin (outside the red line), under the Display list, the top corners
        script(100, 584, 56, 4, 7, 24); // under the two figures
        SX = kD / 2;
        script(520, 560, 280, 4, 8, 26);
        SX = 0;
        script(120, 64, 180, 2, 8, 18);
        SX = kD;
        script(880, 60, 140, 2, 8, 18);
        // blood-ink blots and drips
        SX = 0;
        blotch(470, 560, 9);
        drips(470, 566, 3);
        SX = kD;
        blotch(1180, 330, 7);
        drips(1180, 336, 2);
        SX = 0;
        blotch(440, 80, 6);
        drips(440, 84, 2);
        SX = kD;
        // the symbol on the blood blotch (his picture, 11-23): a ring with three knobs, a stem down with a
        // cross bar, tipped like his; then the title's underline
        {
            const float mx = 1090, my = 616, R = 17, tilt = -0.45f; // about 26 degrees anticlockwise, the stem down to the right
            const float cs = std::cos(tilt), sn = std::sin(tilt);
            auto at = [&](float u, float v) { return std::pair<float, float>{mx + u * cs - v * sn, my + u * sn + v * cs}; };
            // (requested: "more like a sketch") outlines gone over two or three times, loose; hatching in the ring and the stem
            auto sk = [&](const Pts &v, int passes = 3) { fscrib(v, inkC, 0.8f, 1.6f, passes, 0.55f); };
            sk(circle(mx, my, R, 40));
            sk(circle(mx, my, 0.56f * R, 28));
            for (int i = 0; i < 26; ++i) // hatching round the band, slanting
            {
                const float a0 = 6.2831853f * i / 26, r0 = 0.6f * R, r1 = 0.96f * R;
                fscrib({{mx + r0 * std::cos(a0), my + r0 * std::sin(a0)}, {mx + r1 * std::cos(a0 + 0.22f), my + r1 * std::sin(a0 + 0.22f)}},
                       inkC, 0.6f, 1.0f, 1, 0.25f);
            }
            for (float ang : {3.1415927f, 0.0f, -1.5707963f}) // knobs: left, right, top, little circles on short necks
            {
                const float u = std::cos(ang), v = std::sin(ang), pu = -v, pv = u;
                sk({at(u * R + pu * 3.2f, v * R + pv * 3.2f), at(u * (R + 5) + pu * 3.0f, v * (R + 5) + pv * 3.0f)}, 2);
                sk({at(u * R - pu * 3.2f, v * R - pv * 3.2f), at(u * (R + 5) - pu * 3.0f, v * (R + 5) - pv * 3.0f)}, 2);
                const auto c = at(u * (R + 9), v * (R + 9));
                sk(circle(c.first, c.second, 4.6f, 14), 2);
                for (int k = -2; k <= 2; ++k)
                    fscrib({{c.first + k * 1.6f - 1.5f, c.second + 2.5f}, {c.first + k * 1.6f + 1.5f, c.second - 2.5f}}, inkC, 0.5f, 0.9f, 1, 0.2f);
            }
            // the stem and its cross bar, outlined
            const float sw = 3.0f;
            sk({at(-sw, R * 0.98f), at(-sw, R * 1.75f), at(-R * 0.62f, R * 1.75f), at(-R * 0.62f, R * 2.15f), at(-sw, R * 2.15f), at(-sw, R * 2.7f),
                at(sw, R * 2.7f), at(sw, R * 2.15f), at(R * 0.62f, R * 2.15f), at(R * 0.62f, R * 1.75f), at(sw, R * 1.75f), at(sw, R * 0.98f)});
            for (int k = 0; k < 9; ++k) // hatching down the stem
            {
                const float v = R * 1.02f + k * 2.0f;
                if (v > R * 1.72f && v < R * 2.18f)
                    continue;
                fscrib({at(-sw + 0.4f, v + 1.2f), at(sw - 0.4f, v - 0.8f)}, inkC, 0.5f, 0.9f, 1, 0.2f);
            }
        }
        SX = kD / 2;
        fscrib({{515, 125}, {600, 129}, {700, 122}, {770, 127}}, Ink{60, 14, 10, 0.9f}, 1.5f, 3.5f, 3, 1.6f);
    }
} // namespace ps2xpaper

namespace ps2xpaper
{
    // port 2706: the window behind the page (see ps2x_pc_paper.h). Dark, so the paper stays the bright thing; darkest
    // at the window's edges.
    void MakeBackdrop(int style, int w, int h, Paper &P)
    {
        style = std::clamp(style, 0, 3);
        P.w = w;
        P.h = h;
        P.texelsPerUnit = static_cast<float>(w) / 1280.0f;
        // port 5916: the RGBA is made just before the last pass below (every texel is written there), not here, so it
        // isn't held while the float picture and the style's own w*h buffers are (4 bytes a texel less at the peak:
        // 8 MB at 1080p). Same pixels. PS2X_5916_OFF=1 makes it here again.
        static const bool s_off5916 = [] { const char *e = std::getenv("PS2X_5916_OFF"); return e && e[0] == '1'; }();
        if (s_off5916)
            P.rgba.assign(static_cast<size_t>(w) * h * 4u, 255u);
        else
            std::vector<uint8_t>().swap(P.rgba);
        std::mt19937 rng(501u + static_cast<unsigned>(style));
        std::uniform_real_distribution<float> uni(0.0f, 1.0f);
        std::normal_distribution<float> gauss(0.0f, 1.0f);
        const float k = P.texelsPerUnit;
        Fbm big(5, 3, rng), mid(5, 8, rng), fineN(4, 40, rng), blotN(4, 5, rng);
        // port 8203: THE PICTURE BEING MADE IN 16 BITS A COLOUR, NOT 32 (12-10: "less ram"). At 2560x1600 its
        // float picture was 47 MB (with the style's own mask beside it or the RGBA after it, the peak was ~63 MB) for the
        // second or so it's made. Each colour is now kept as a 16-bit number in 1/16 steps (-2047..2047, the styles
        // use about -60..330): 23 MB, a peak of ~39 MB. The sums are the same floats; only the value kept between
        // steps is rounded to 1/16, so a texel can come out one shade off now and then. PS2X_8203_OFF=1: floats, as before
        static const bool s_on8203 = []
        {
            const char *e = std::getenv("PS2X_8203_OFF");
            const bool o = !(e && *e == '1');
            std::fprintf(stderr, "[pc] port 8203: the PC backdrop is made in 16 bits a colour (half the memory while it's made)%s\n",
                         o ? " (PS2X_8203_OFF=1: in floats)" : " - OFF");
            return o;
        }();
        std::vector<float> imgF(s_on8203 ? 0u : static_cast<size_t>(w) * h * 3u);
        std::vector<int16_t> img16(s_on8203 ? static_cast<size_t>(w) * h * 3u : 0u);
        struct Ch8203 // one colour of one texel, read and written as a float
        {
            float *f;
            int16_t *s;
            operator float() const { return f ? *f : static_cast<float>(*s) * (1.0f / 16.0f); }
            Ch8203 &operator=(float v)
            {
                if (f)
                    *f = v;
                else
                {
                    const float q = std::clamp(v, -2047.0f, 2047.0f) * 16.0f;
                    *s = static_cast<int16_t>(q >= 0.0f ? q + 0.5f : q - 0.5f);
                }
                return *this;
            }
            Ch8203 &operator=(const Ch8203 &o) { return *this = static_cast<float>(o); }
            Ch8203 &operator*=(float v) { return *this = static_cast<float>(*this) * v; }
            Ch8203 &operator+=(float v) { return *this = static_cast<float>(*this) + v; }
        };
        struct Px8203
        {
            float *f;
            int16_t *s;
            Ch8203 operator[](int i) const { return Ch8203{f ? f + i : nullptr, f ? nullptr : s + i}; }
        };
        auto px = [&](int x, int y)
        {
            const size_t at = (static_cast<size_t>(y) * w + x) * 3u;
            return s_on8203 ? Px8203{nullptr, &img16[at]} : Px8203{&imgF[at], nullptr};
        };

        if (style == kRustWall)
        {
            // plates: seams every ~320 x 230 units, staggered; rivets along the seams; rust that runs down from them
            const float plateW = 320 * k, plateH = 230 * k;
            std::vector<float> streak(static_cast<size_t>(w), 0.0f); // per column: how much rust runs down
            for (int x = 0; x < w; ++x)
                streak[x] = std::pow(std::max(0.0f, fineN.at(static_cast<float>(x) / w, 0.13f) - 0.45f) * 2.0f, 2.0f) +
                            std::pow(std::max(0.0f, mid.at(static_cast<float>(x) / w, 0.71f) - 0.5f) * 2.0f, 3.0f) * 0.8f;
            for (int y = 0; y < h; ++y)
                for (int x = 0; x < w; ++x)
                {
                    const float u = static_cast<float>(x) / w, t = static_cast<float>(y) / h;
                    const int row = static_cast<int>(y / plateH);
                    const float sx = x + (row & 1 ? plateW * 0.5f : 0.0f);
                    const float fx = std::fmod(sx, plateW), fy = std::fmod(static_cast<float>(y), plateH);
                    const float seam = std::min({fx, plateW - fx, fy, plateH - fy});
                    // steel: blue-grey grime; rust: orange-brown blotches; streaks under the top seam of each plate
                    const float rust = std::clamp((blotN.at(u, t) - 0.36f) * 3.2f + (mid.at(u * 1.3f, t) - 0.5f) * 1.6f, 0.0f, 1.0f);
                    const float run = streak[x] * std::exp(-fy / (plateH * (0.35f + 0.5f * big.at(u, 0.3f)))) * 1.4f;
                    const float r = std::clamp(rust + run, 0.0f, 1.0f);
                    const float g = (fineN.at(u, t) - 0.5f) * 18 + gauss(rng) * 3 + (big.at(u, t) - 0.5f) * 20;
                    float c[3] = {44 + g, 40 + g, 38 + g};
                    c[0] = c[0] * (1 - r) + (84 + g * 1.4f) * r;
                    c[1] = c[1] * (1 - r) + (38 + g * 0.9f) * r;
                    c[2] = c[2] * (1 - r) + (20 + g * 0.5f) * r;
                    // the seam: a dark groove with a lit lip below / right
                    if (seam < 4 * k)
                    {
                        const float d = 1.0f - seam / (4 * k);
                        for (float &v : c)
                            v *= 1.0f - 0.65f * d;
                    }
                    else if ((fy > 4 * k && fy < 6 * k) || (fx > 4 * k && fx < 6 * k))
                        for (float &v : c)
                            v += 7;
                    auto p = px(x, y);
                    p[0] = c[0];
                    p[1] = c[1];
                    p[2] = c[2];
                }
            // rivets: along each plate's edges, 26 units in
            const int rows = static_cast<int>(h / plateH) + 2, cols = static_cast<int>(w / plateW) + 2;
            for (int j = 0; j < rows; ++j)
                for (int i = -1; i < cols; ++i)
                {
                    const float x0 = i * plateW - (j & 1 ? plateW * 0.5f : 0.0f), y0 = j * plateH;
                    std::vector<std::pair<float, float>> at;
                    for (int n = 0; n < 5; ++n)
                    {
                        const float a = (n + 0.5f) / 5.0f;
                        at.push_back({x0 + plateW * a, y0 + 14 * k});
                        at.push_back({x0 + plateW * a, y0 + plateH - 14 * k});
                    }
                    for (int n = 1; n < 3; ++n)
                    {
                        at.push_back({x0 + 14 * k, y0 + plateH * n / 3.0f});
                        at.push_back({x0 + plateW - 14 * k, y0 + plateH * n / 3.0f});
                    }
                    for (auto [cx, cy] : at)
                    {
                        const float R = 4.5f * k;
                        for (int y = static_cast<int>(cy - 3 * R); y <= static_cast<int>(cy + 3 * R + 26 * k); ++y)
                            for (int x = static_cast<int>(cx - 3 * R); x <= static_cast<int>(cx + 3 * R); ++x)
                            {
                                if (x < 0 || y < 0 || x >= w || y >= h)
                                    continue;
                                auto p = px(x, y);
                                const float dx = x - cx, dy = y - cy, d = std::hypot(dx, dy);
                                if (d < R) // the head: lit top-left
                                {
                                    const float l = (-dx - dy) / R * 10 + 8;
                                    p[0] = p[0] * 0.4f + (62 + l) * 0.6f;
                                    p[1] = p[1] * 0.4f + (40 + l * 0.7f) * 0.6f;
                                    p[2] = p[2] * 0.4f + (28 + l * 0.5f) * 0.6f;
                                }
                                else if (d < R * 1.8f && dy > 0) // its shadow
                                    for (int c = 0; c < 3; ++c)
                                        p[c] *= 0.75f;
                                else if (dy > R && std::fabs(dx) < R * 0.9f * (1 - (dy - R) / (26 * k))) // a rust tear
                                {
                                    const float a = 0.35f * (1 - (dy - R) / (26 * k));
                                    p[0] = p[0] * (1 - a) + 80 * a;
                                    p[1] = p[1] * (1 - a) + 34 * a;
                                    p[2] = p[2] * (1 - a) + 16 * a;
                                }
                            }
                    }
                }
        }
        else if (style == kOldDesk)
        {
            // planks across, ~140 units tall, each its own grain; scratches; a dark ring and a spill
            const float plank = 140 * k;
            for (int y = 0; y < h; ++y)
                for (int x = 0; x < w; ++x)
                {
                    const float u = static_cast<float>(x) / w, t = static_cast<float>(y) / h;
                    const int pi = static_cast<int>(y / plank);
                    const float fy = std::fmod(static_cast<float>(y), plank);
                    const float off = pi * 0.37f;
                    // grain: stretched noise warped a little, bands
                    const float warp = (mid.at(u + off, t * 0.5f) - 0.5f) * 0.25f;
                    const float band = std::sin((t * h / k * 0.22f + warp * 80 + big.at(u * 0.6f + off, t) * 20) * 1.0f);
                    const float grain = band * 0.5f + (fineN.at(u * 0.15f + off, t * 3.0f) - 0.5f) * 1.2f;
                    const float tone = 0.85f + (big.at(u + off, 0.2f + pi * 0.1f) - 0.5f) * 0.5f;
                    float c[3] = {(56 + grain * 14) * tone, (36 + grain * 9) * tone, (23 + grain * 5) * tone};
                    const float gap = std::min(fy, plank - fy);
                    if (gap < 3 * k)
                        for (float &v : c)
                            v *= 0.35f + 0.65f * gap / (3 * k);
                    const float stain = std::clamp((blotN.at(u, t) - 0.6f) * 3.0f, 0.0f, 1.0f);
                    for (float &v : c)
                        v *= 1.0f - 0.45f * stain;
                    auto p = px(x, y);
                    for (int i = 0; i < 3; ++i)
                        p[i] = c[i] + gauss(rng) * 1.5f;
                }
            for (int n = 0; n < 70; ++n) // scratches: thin pale lines
            {
                const float x0 = uni(rng) * w, y0 = uni(rng) * h, a = gauss(rng) * 0.5f, len = (20 + uni(rng) * 120) * k;
                for (float s = 0; s < len; s += 0.5f)
                {
                    const int x = static_cast<int>(x0 + std::cos(a) * s), y = static_cast<int>(y0 + std::sin(a) * s);
                    if (x < 0 || y < 0 || x >= w || y >= h)
                        continue;
                    auto p = px(x, y);
                    const float l = 9 * std::sin(3.14159f * s / len);
                    p[0] += l;
                    p[1] += l * 0.8f;
                    p[2] += l * 0.6f;
                }
            }
        }
        else if (style == kStainedRed)
        {
            // a dark maroon surface, finely mottled like old stained felt / painted metal: speckle at three small
            // sizes, broad darker clouds, soft near-black blots, the odd pale scuff and a few rust-orange flecks
            // made for any window shape: the noise is spread over the longer side (so it's round, not stretched, on
            // ultrawide), its detail and the blots sized by the window's height
            const float L = static_cast<float>(std::max(w, h)), q = L / 1600.0f, kh = h / 800.0f;
            Fbm speck(2, std::max(80, static_cast<int>(240 * q)), rng), mott(3, std::max(20, static_cast<int>(40 * q)), rng),
                cloud(5, std::max(4, static_cast<int>(4 * q)), rng);
            std::vector<float> spots(static_cast<size_t>(w) * h, 0.0f);
            for (int n = 0; n < static_cast<int>(26 * w / (h * 1.6f)); ++n)
            {
                const float cx = uni(rng) * w, cy = uni(rng) * h, r = (10 + uni(rng) * 26) * kh, rx = r * (1.0f + uni(rng));
                for (int y = std::max(0, static_cast<int>(cy - 3 * r)); y <= std::min(h - 1, static_cast<int>(cy + 3 * r)); ++y)
                    for (int x = std::max(0, static_cast<int>(cx - 3 * rx)); x <= std::min(w - 1, static_cast<int>(cx + 3 * rx)); ++x)
                    {
                        const float dx = (x - cx) / rx, dy = (y - cy) / r;
                        float &v = spots[static_cast<size_t>(y) * w + x];
                        v = std::max(v, std::exp(-(dx * dx + dy * dy) * 1.5f) * (0.5f + 0.5f * uni(rng)));
                    }
            }
            for (int y = 0; y < h; ++y)
                for (int x = 0; x < w; ++x)
                {
                    const float u = x / L, t = y / L;
                    const float sp = (speck.at(u, t) - 0.5f) * 2.4f + gauss(rng) * 0.45f;      // fine grain
                    const float md = (mott.at(u, t) - 0.5f) * 2.0f;                              // small mottles
                    const float cl = std::clamp((cloud.at(u, t) - 0.35f) * 1.6f, 0.0f, 1.0f);   // broad light / dark
                    float l = 0.7f + 0.4f * cl + sp * 0.32f + md * 0.2f;
                    l *= 1.0f - 0.55f * spots[static_cast<size_t>(y) * w + x];
                    float c[3] = {66 * l, 19 * l, 19 * l};
                    if (sp > 1.05f) // pale scuffs in the grain
                        for (float &v : c)
                            v += (sp - 1.05f) * 40;
                    auto p = px(x, y);
                    p[0] = c[0];
                    p[1] = c[1];
                    p[2] = c[2];
                }
            for (int n = 0; n < static_cast<int>(14 * w / (h * 1.6f)); ++n) // rust-orange flecks
            {
                const float cx = uni(rng) * w, cy = uni(rng) * h, r = (0.8f + uni(rng) * 1.8f) * kh;
                for (int y = std::max(0, static_cast<int>(cy - 3 * r)); y <= std::min(h - 1, static_cast<int>(cy + 3 * r)); ++y)
                    for (int x = std::max(0, static_cast<int>(cx - 3 * r)); x <= std::min(w - 1, static_cast<int>(cx + 3 * r)); ++x)
                    {
                        const float a = std::exp(-((x - cx) * (x - cx) + (y - cy) * (y - cy)) / (r * r)) * 0.8f;
                        auto p = px(x, y);
                        p[0] = p[0] * (1 - a) + 150 * a;
                        p[1] = p[1] * (1 - a) + 70 * a;
                        p[2] = p[2] * (1 - a) + 30 * a;
                    }
            }
        }
        else // kDampPlaster: old plaster, mottled; big damp stains with tide lines and runs; patches fallen off to the
             // brick behind; branching cracks with a lit lip; black mould low down
        {
            Fbm peelN(5, 4, rng), mould(4, 30, rng);
            std::vector<float> crack(static_cast<size_t>(w) * h, 0.0f);
            std::function<void(float, float, float, float, int)> grow = [&](float x, float y, float a, float len, int depth)
            {
                for (float s = 0; s < len; s += 1.0f)
                {
                    a += gauss(rng) * 0.06f + (uni(rng) < 0.02f ? gauss(rng) * 0.6f : 0.0f); // mostly straight, a sharp turn now and then
                    x += std::cos(a);
                    y += std::sin(a);
                    const float wid = (0.7f + 1.3f * (1.0f - s / len)) * k * (depth == 0 ? 1.0f : 0.65f);
                    for (int dy = -3; dy <= 3; ++dy)
                        for (int dx = -3; dx <= 3; ++dx)
                        {
                            const int ix = static_cast<int>(x) + dx, iy = static_cast<int>(y) + dy;
                            if (ix < 0 || iy < 0 || ix >= w || iy >= h)
                                continue;
                            const float v = std::clamp(wid - std::hypot(static_cast<float>(dx), static_cast<float>(dy)) + 0.5f, 0.0f, 1.0f);
                            float &c = crack[static_cast<size_t>(iy) * w + ix];
                            c = std::max(c, v);
                        }
                    if (depth < 2 && uni(rng) < 0.004f)
                        grow(x, y, a + (uni(rng) < 0.5f ? -1 : 1) * (0.5f + uni(rng) * 0.6f), len * 0.45f, depth + 1);
                }
            };
            for (int n = 0; n < 7; ++n)
                grow(uni(rng) * w, uni(rng) * h, uni(rng) * 6.283f, (180 + uni(rng) * 320) * k, 0);
            std::vector<float> run(static_cast<size_t>(w), 0.0f); // per column: damp running down from the top
            for (int x = 0; x < w; ++x)
                run[x] = std::pow(std::max(0.0f, fineN.at(static_cast<float>(x) / w, 0.4f) - 0.5f) * 2.0f, 1.5f);
            for (int y = 0; y < h; ++y)
                for (int x = 0; x < w; ++x)
                {
                    const float u = static_cast<float>(x) / w, t = static_cast<float>(y) / h;
                    const float g = (fineN.at(u, t) - 0.5f) * 22 + (mid.at(u, t) - 0.5f) * 30 + gauss(rng) * 3.0f;
                    float c[3] = {96 + g, 88 + g, 74 + g};
                    // fallen plaster: the brick behind, a pale broken lip round it
                    const float peel = (peelN.at(u, t) - 0.62f) * 9.0f;
                    if (peel > 0.0f)
                    {
                        const float bw = 46 * k, bh = 18 * k;
                        const int row = static_cast<int>(y / bh);
                        const float bx = std::fmod(x + (row & 1 ? bw * 0.5f : 0.0f), bw), by = std::fmod(static_cast<float>(y), bh);
                        const bool mortar = bx < 3 * k || by < 3 * k;
                        const float tone = (mid.at(u * 4 + row * 0.13f, t) - 0.5f) * 30;
                        float b[3] = {mortar ? 70.0f : 118 + tone, mortar ? 64.0f : 56 + tone * 0.6f, mortar ? 54.0f : 40 + tone * 0.4f};
                        const float a = std::clamp(peel, 0.0f, 1.0f);
                        for (int i = 0; i < 3; ++i)
                            c[i] = c[i] * (1 - a) + b[i] * a;
                    }
                    else if (peel > -0.35f) // the lip
                        for (float &v : c)
                            v += 26 * (1 - (-peel) / 0.35f);
                    // damp: dark patches with a brown tide line round them, and runs down from the top
                    const float dv = (blotN.at(u, t * 0.8f) - 0.5f) * 3.0f + (t - 0.55f) * 1.6f;
                    const float damp = std::clamp(dv, 0.0f, 1.0f);
                    const float tide = std::exp(-dv * dv * 40.0f);
                    const float drip = run[x] * std::clamp(1.2f - t * (1.5f + 2.0f * big.at(u, 0.5f)), 0.0f, 1.0f);
                    const float wet = std::clamp(damp + drip, 0.0f, 1.0f);
                    c[0] = c[0] * (1 - wet * 0.55f) - tide * 22;
                    c[1] = c[1] * (1 - wet * 0.5f) - tide * 26;
                    c[2] = c[2] * (1 - wet * 0.48f) - tide * 30;
                    // black mould, speckled, in the lowest third and in the worst damp
                    const float m = std::clamp((mould.at(u, t) - 0.55f) * 6.0f, 0.0f, 1.0f) * std::clamp((t - 0.6f) * 3.0f + damp * 0.5f, 0.0f, 1.0f);
                    c[0] = c[0] * (1 - m * 0.8f) + 14 * m * 0.8f;
                    c[1] = c[1] * (1 - m * 0.8f) + 18 * m * 0.8f;
                    c[2] = c[2] * (1 - m * 0.8f) + 12 * m * 0.8f;
                    // the crack: dark, its lower edge catching the light
                    const size_t i = static_cast<size_t>(y) * w + x;
                    const float cr = crack[i], below = y > 1 ? crack[i - 2u * w] : 0.0f;
                    for (float &v : c)
                        v = v * (1.0f - 0.8f * cr) + (below > cr ? 18 * (below - cr) : 0.0f);
                    auto p = px(x, y);
                    p[0] = c[0];
                    p[1] = c[1];
                    p[2] = c[2];
                }
        }
        // the dark round the window's edges, then out
        if (!s_off5916)
            P.rgba.assign(static_cast<size_t>(w) * h * 4u, 255u); // port 5916: made here (see above)
        for (int y = 0; y < h; ++y)
            for (int x = 0; x < w; ++x)
            {
                const float dx = (static_cast<float>(x) / w - 0.5f) * 2.0f, dy = (static_cast<float>(y) / h - 0.5f) * 2.0f;
                const float v = std::clamp(1.05f - 0.55f * (dx * dx + dy * dy), 0.25f, 1.0f);
                const auto p = px(x, y);
                uint8_t *o = &P.rgba[(static_cast<size_t>(y) * w + x) * 4u];
                for (int i = 0; i < 3; ++i)
                    o[i] = static_cast<uint8_t>(std::clamp(p[i] * v, 0.0f, 255.0f));
                o[3] = 255;
            }
    }
} // namespace ps2xpaper

namespace ps2xpaper
{
    // port 2706: the button pictures (see ps2x_pc_paper.h). Each shape is a distance: coverage = how far inside,
    // one texel soft (antialiased at any size).
    void MakeButtonIcons(int cs, Paper &P)
    {
        P.w = cs * kBtnCells;
        P.h = cs;
        P.texelsPerUnit = 1.0f;
        P.rgba.assign(static_cast<size_t>(P.w) * P.h * 4u, 0u);
        const float S = static_cast<float>(cs);
        auto put = [&](int x, int y, float r, float g, float b, float a)
        {
            if (a <= 0.0f || x < 0 || y < 0 || x >= P.w || y >= P.h)
                return;
            uint8_t *p = &P.rgba[(static_cast<size_t>(y) * P.w + x) * 4u];
            const float da = p[3] / 255.0f, oa = a + da * (1 - a);
            if (oa <= 0)
                return;
            const float c[3] = {r, g, b};
            for (int i = 0; i < 3; ++i)
                p[i] = static_cast<uint8_t>(std::clamp((c[i] * a + p[i] * da * (1 - a)) / oa, 0.0f, 255.0f));
            p[3] = static_cast<uint8_t>(std::clamp(oa * 255.0f, 0.0f, 255.0f));
        };
        auto cover = [](float d) { return std::clamp(0.5f - d, 0.0f, 1.0f); }; // d: signed distance in texels
        auto segD = [](float px, float py, float ax, float ay, float bx, float by)
        {
            const float dx = bx - ax, dy = by - ay;
            const float t = std::clamp(((px - ax) * dx + (py - ay) * dy) / (dx * dx + dy * dy), 0.0f, 1.0f);
            return std::hypot(px - ax - t * dx, py - ay - t * dy);
        };
        // a disc: rim (90, 90, 96), inside (34, 34, 38), a soft light at the top
        auto disc = [&](int cell)
        {
            const float cx = cell * S + S * 0.5f, cy = S * 0.5f, R = S * 0.46f, Ri = S * 0.41f;
            for (int y = 0; y < cs; ++y)
                for (int x = cell * cs; x < (cell + 1) * cs; ++x)
                {
                    const float px = x + 0.5f, py = y + 0.5f, d = std::hypot(px - cx, py - cy);
                    put(x, y, 90, 90, 96, cover(d - R));
                    const float lit = 14.0f * std::clamp(1.0f - std::hypot((px - cx) / (R * 0.7f), (py - cy + R * 0.45f) / (R * 0.45f)), 0.0f, 1.0f);
                    put(x, y, 34 + lit, 34 + lit, 38 + lit, cover(d - Ri));
                }
        };
        // the PlayStation symbols, stroke 0.075 of the cell, in the set's colours
        const float st = S * 0.075f;
        auto symbol = [&](int cell, float r, float g, float b, auto dist)
        {
            for (int y = 0; y < cs; ++y)
                for (int x = cell * cs; x < (cell + 1) * cs; ++x)
                    put(x, y, r, g, b, cover(dist(x + 0.5f - cell * S - S * 0.5f, y + 0.5f - S * 0.5f) - st * 0.5f));
        };
        for (int c = 0; c < 5; ++c)
            disc(c);
        const float a = S * 0.2f;
        symbol(kBtnCross, 124, 178, 232, [&](float x, float y) { return std::min(segD(x, y, -a, -a, a, a), segD(x, y, -a, a, a, -a)); });
        symbol(kBtnCircle, 255, 102, 102, [&](float x, float y) { return std::fabs(std::hypot(x, y) - S * 0.2f); });
        symbol(kBtnSquare, 255, 105, 248, [&](float x, float y)
               {
                   const float q = S * 0.18f, dx = std::fabs(x) - q, dy = std::fabs(y) - q;
                   const float out = std::hypot(std::max(dx, 0.0f), std::max(dy, 0.0f)) + std::min(std::max(dx, dy), 0.0f);
                   return std::fabs(out);
               });
        symbol(kBtnTriangle, 64, 226, 160, [&](float x, float y)
               {
                   const float t = S * 0.22f, ax = 0, ay = -t, bx = -t * 0.95f, by = t * 0.68f, cx = t * 0.95f, cy = t * 0.68f;
                   return std::min({segD(x, y, ax, ay, bx, by), segD(x, y, bx, by, cx, cy), segD(x, y, cx, cy, ax, ay)});
               });
        // the symbols alone (8-11): white, twice as big, a heavier stroke, a pen's slightly uneven ends
        {
            const float st2 = S * 0.11f, b = S * 0.36f;
            auto ink = [&](int cell, auto dist)
            {
                for (int y = 0; y < cs; ++y)
                    for (int x = cell * cs; x < (cell + 1) * cs; ++x)
                        put(x, y, 255, 255, 255, cover(dist(x + 0.5f - cell * S - S * 0.5f, y + 0.5f - S * 0.5f) - st2 * 0.5f));
            };
            ink(kInkCross, [&](float x, float y) { return std::min(segD(x, y, -b, -b, b, b), segD(x, y, -b, b, b, -b)); });
            ink(kInkCircle, [&](float x, float y) { return std::fabs(std::hypot(x, y) - b); });
            ink(kInkSquare, [&](float x, float y)
                {
                    const float q = b * 0.9f, dx = std::fabs(x) - q, dy = std::fabs(y) - q;
                    return std::fabs(std::hypot(std::max(dx, 0.0f), std::max(dy, 0.0f)) + std::min(std::max(dx, dy), 0.0f));
                });
            ink(kInkTriangle, [&](float x, float y)
                {
                    const float t = b * 1.05f, ay = -t, bx = -t * 0.95f, by = t * 0.68f, cx = t * 0.95f, cy = t * 0.68f;
                    return std::min({segD(x, y, 0, ay, bx, by), segD(x, y, bx, by, cx, cy), segD(x, y, cx, cy, 0, ay)});
                });
        }
        // the d-pad: a grey plus with a rim, the left and right arrows white, up and down dim
        {
            const float ox = static_cast<float>(kBtnDpadLR) * S + S * 0.5f, oy = S * 0.5f, arm = S * 0.44f, half = S * 0.15f;
            auto plus = [&](float x, float y, float grow)
            {
                auto box = [&](float hx, float hy)
                {
                    const float dx = std::fabs(x) - hx, dy = std::fabs(y) - hy;
                    return std::hypot(std::max(dx, 0.0f), std::max(dy, 0.0f)) + std::min(std::max(dx, dy), 0.0f) - S * 0.04f;
                };
                return std::min(box(arm + grow, half + grow), box(half + grow, arm + grow));
            };
            auto tri = [&](float x, float y, float tx, float ty, float dirx, float diry)
            {
                // a small arrow pointing (dirx, diry) at (tx, ty): inside when within its three edges
                const float s2 = S * 0.07f, nx = -diry, ny = dirx;
                const float p1x = tx + dirx * s2, p1y = ty + diry * s2, p2x = tx - dirx * s2 + nx * s2, p2y = ty - diry * s2 + ny * s2,
                            p3x = tx - dirx * s2 - nx * s2, p3y = ty - diry * s2 - ny * s2;
                auto side = [](float ax, float ay, float bx, float by, float px, float py) { return (bx - ax) * (py - ay) - (by - ay) * (px - ax); };
                const float d1 = side(p1x, p1y, p2x, p2y, x, y), d2 = side(p2x, p2y, p3x, p3y, x, y), d3 = side(p3x, p3y, p1x, p1y, x, y);
                const bool in = (d1 >= 0 && d2 >= 0 && d3 >= 0) || (d1 <= 0 && d2 <= 0 && d3 <= 0);
                return in ? 1.0f : 0.0f;
            };
            for (int y = 0; y < cs; ++y)
                for (int x = kBtnDpadLR * cs; x < (kBtnDpadLR + 1) * cs; ++x)
                {
                    const float px = x + 0.5f - ox, py = y + 0.5f - oy;
                    put(x, y, 96, 96, 102, cover(plus(px, py, S * 0.03f)));
                    put(x, y, 52, 52, 58, cover(plus(px, py, -S * 0.0f)));
                    const float d = S * 0.31f;
                    put(x, y, 240, 240, 240, tri(px, py, -d, 0, -1, 0) + 0.0f);
                    put(x, y, 240, 240, 240, tri(px, py, d, 0, 1, 0));
                    put(x, y, 120, 120, 126, tri(px, py, 0, -d, 0, -1));
                    put(x, y, 120, 120, 126, tri(px, py, 0, d, 0, 1));
                }
        }
        // the shoulder pill: two cells wide, rounded ends
        {
            const float ox = static_cast<float>(kBtnPill) * S + S, oy = S * 0.5f, hx = S * 0.9f, hy = S * 0.4f, rr = S * 0.2f;
            auto box = [&](float x, float y, float g)
            {
                const float dx = std::fabs(x) - (hx - rr) + g, dy = std::fabs(y) - (hy - rr) + g;
                return std::hypot(std::max(dx, 0.0f), std::max(dy, 0.0f)) + std::min(std::max(dx, dy), 0.0f) - rr;
            };
            for (int y = 0; y < cs; ++y)
                for (int x = kBtnPill * cs; x < (kBtnPill + 2) * cs; ++x)
                {
                    const float px = x + 0.5f - ox, py = y + 0.5f - oy;
                    put(x, y, 90, 90, 96, cover(box(px, py, 0)));
                    const float lit = 12.0f * std::clamp(1.0f - (py + hy) / (hy * 1.2f), 0.0f, 1.0f);
                    put(x, y, 34 + lit, 34 + lit, 38 + lit, cover(box(px, py, S * 0.05f)));
                }
        }
    }
} // namespace ps2xpaper
