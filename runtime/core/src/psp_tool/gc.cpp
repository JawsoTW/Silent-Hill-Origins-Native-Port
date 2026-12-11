#include "gc.h"

#include <algorithm>

namespace pt
{
bool ChunkGen::next(Chunk &c)
{
    if (!(o + 12 <= end))
        return false;
    need(b, o, 12);
    uint32_t cid = u32(b, o), size = u32(b, o + 4), ver = u32(b, o + 8);
    if ((int64_t)size > end - o - 12)
        return false;
    c = {cid, o + 12, o + 12 + (int64_t)size, ver};
    o += 12 + (int64_t)size;
    return true;
}

std::vector<Chunk> chunks(const Bytes &b, int64_t o, int64_t end)
{
    std::vector<Chunk> out;
    ChunkGen g(b, o, end);
    Chunk c;
    while (g.next(c))
        out.push_back(c);
    return out;
}

std::optional<Chunk> child(const Bytes &b, int64_t s, int64_t e, uint32_t cid)
{
    ChunkGen g(b, s, e);
    Chunk c;
    while (g.next(c))
        if (c.cid == cid)
            return c;
    return std::nullopt;
}

Bytes read_string(const Bytes &b, int64_t s, int64_t e) { return cstr(sl(b, s, e)); }

Bytes read_material(const Bytes &b, int64_t s, int64_t e)
{
    Bytes tex;
    auto st = child(b, s, e, 0x01);
    uint32_t textured = (st && st->e - st->s >= 16) ? u32(b, st->s + 12) : 0;
    auto t = child(b, s, e, 0x06);
    if (t)
    {
        for (auto &c : chunks(b, t->s, t->e))
            if (c.cid == 0x02)
            {
                tex = read_string(b, c.s, c.e);
                break;
            }
    }
    if (!tex.empty())
        return lower(tex);
    return !textured ? "(untextured)" : "(no name)";
}

std::vector<Bytes> read_matlist(const Bytes &b, int64_t s, int64_t e)
{
    auto st = child(b, s, e, 0x01);
    if (!st)
        return {};
    uint32_t n = u32(b, st->s);
    std::vector<int32_t> idx;
    for (uint32_t i = 0; i < n; i++)
        idx.push_back(i32(b, st->s + 4 + 4 * (int64_t)i));
    std::vector<Bytes> mats;
    for (auto &c : chunks(b, s, e))
        if (c.cid == 0x07)
            mats.push_back(read_material(b, c.s, c.e));
    std::vector<Bytes> out;
    size_t k = 0;
    for (int32_t i : idx)
    {
        if (i < 0)
        {
            out.push_back(k < mats.size() ? mats[k] : Bytes("?"));
            k++;
        }
        else
            out.push_back((size_t)i < out.size() ? out[(size_t)i] : Bytes("?"));
    }
    return out;
}

std::pair<int64_t, std::vector<std::pair<uint32_t, uint32_t>>> read_binmesh(const Bytes &b, int64_t s, int64_t e)
{
    auto bm = child(b, s, e, 0x50E);
    if (!bm)
        return {-1, {}};
    int64_t o = bm->s, end = bm->e;
    need(b, o, 12);
    uint32_t flags = u32(b, o), n = u32(b, o + 4);
    bool native = (end - o) == 12 + 8 * (int64_t)n;
    o += 12;
    std::vector<std::pair<uint32_t, uint32_t>> out;
    for (uint32_t i = 0; i < n; i++)
    {
        if (o + 8 > end)
            break;
        need(b, o, 8);
        uint32_t cnt = u32(b, o), mat = u32(b, o + 4);
        out.push_back({mat, cnt});
        o += 8 + (native ? 0 : 4 * (int64_t)cnt);
    }
    return {flags, out};
}

// ---------------------------------------------------------------------------------------------- vertex decoding
static void vif(const Bytes &b, int64_t s, int64_t e, std::vector<Batch> &batches)
{
    int64_t o = s;
    while (o + 4 <= e)
    {
        uint32_t code = u32(b, o);
        o += 4;
        uint32_t cmd = (code >> 24) & 0x7f, num = (code >> 16) & 0xff, imm = code & 0xffff;
        if ((cmd & 0x60) == 0x60)
        {
            uint32_t vn = (cmd >> 2) & 3, vl = cmd & 3;
            int64_t n = num ? num : 256;
            int64_t size = (n * (32 >> vl) * (vn + 1) + 31) / 32 * 4;
            if (vl == 0 && (vn == 2 || vn == 3))
            {
                int64_t st = 4 * (vn + 1);
                Batch bt;
                for (int64_t k = 0; k < n; k++)
                    if (o + st * k + 12 <= e)
                    {
                        need(b, o + st * k, 12);
                        bt.push_back({f32(b, o + st * k), f32(b, o + st * k + 4), f32(b, o + st * k + 8)});
                    }
                batches.push_back(std::move(bt));
            }
            o += size;
        }
        else if (cmd == 0x20)
            o += 4;
        else if (cmd == 0x30 || cmd == 0x31)
            o += 16;
        else if (cmd == 0x4a)
            o += (int64_t)(num ? num : 256) * 8;
        else if (cmd == 0x50 || cmd == 0x51)
            o += (int64_t)(imm ? imm : 65536) * 16;
    }
}

std::optional<std::vector<std::vector<Batch>>> gc_ps2_meshes(const Bytes &b, int64_t s, int64_t e, size_t nmeshes)
{
    s += 12;
    if (u32(b, s) != 4)
        return std::nullopt;
    int64_t o = s + 4;
    std::vector<std::vector<Batch>> out;
    for (size_t m = 0; m < nmeshes; m++)
    {
        if (o + 8 > e)
            break;
        need(b, o, 8);
        uint32_t size = u32(b, o);
        o += 8;
        int64_t ms = o, me = o + size;
        std::vector<Batch> batches;
        int64_t t = ms;
        for (int it = 0; it < 100000; it++)
        {
            if (t + 16 > me)
                break;
            need(b, t, 8);
            uint32_t lo = u32(b, t), hi = u32(b, t + 4);
            uint32_t qwc = lo & 0xffff, tid = (lo >> 28) & 7, addr = hi & 0x7fffffff;
            vif(b, t + 8, t + 16, batches);
            if (tid == 0 || tid == 3)
            {
                vif(b, ms + addr, ms + addr + 16 * (int64_t)qwc, batches);
                t += 16;
            }
            else
            {
                vif(b, t + 16, t + 16 + 16 * (int64_t)qwc, batches);
                t += 16 + 16 * (int64_t)qwc;
            }
            if (tid == 0 || tid == 6 || tid == 7)
                break;
        }
        out.push_back(std::move(batches));
        o = me;
    }
    return out;
}

std::optional<std::vector<std::vector<Batch>>> gc_psp_meshes(const Bytes &b, int64_t s, int64_t e, size_t nmeshes,
                                                             const V3 &lo, const V3 &hi)
{
    s += 12;
    if (u32(b, s) != 0x0a)
        return std::nullopt;
    int64_t tab = s + 12;
    std::vector<std::array<uint32_t, 8>> recs;
    for (size_t i = 0; i < nmeshes; i++)
    {
        std::array<uint32_t, 8> r;
        need(b, tab + 32 * (int64_t)i, 32);
        for (int k = 0; k < 8; k++)
            r[k] = u32(b, tab + 32 * (int64_t)i + 4 * k);
        recs.push_back(r);
    }
    std::vector<int64_t> offs;
    for (auto &r : recs)
        offs.push_back(r[7]);
    std::sort(offs.begin(), offs.end());
    offs.erase(std::unique(offs.begin(), offs.end()), offs.end());
    int64_t data0 = s + 4;
    if (offs.empty())
        raise(Exc::Index, "list index out of range");
    int64_t end_all;
    {
        bool any = false;
        int64_t m = 0;
        for (auto &r : recs)
            if ((int64_t)r[2] > offs.back())
            {
                if (!any || (int64_t)r[2] < m)
                    m = r[2];
                any = true;
            }
        end_all = any ? m : e - data0;
    }
    auto inside = [&](const V3 &p) {
        const double eps = 0.05;
        for (int j = 0; j < 3; j++)
            if (!(lo[j] - eps <= p[j] && p[j] <= hi[j] + eps))
                return false;
        return true;
    };
    std::vector<std::vector<Batch>> out;
    for (auto &r : recs)
    {
        int64_t cnt = r[5], off = r[7];
        int64_t nxt = end_all;
        {
            bool any = false;
            int64_t m = 0;
            for (int64_t x : offs)
                if (x > off)
                {
                    if (!any || x < m)
                        m = x;
                    any = true;
                }
            if (any)
                nxt = m;
        }
        int64_t gap = nxt - off;
        std::vector<int64_t> cands;
        for (int64_t st = 12; st < 68; st += 4)
            if (cnt * st <= gap)
                cands.push_back(st);
        std::stable_sort(cands.begin(), cands.end(), [&](int64_t a, int64_t c) { return gap - cnt * a < gap - cnt * c; });
        bool found = false;
        Batch best;
        for (int64_t st : cands)
        {
            Batch pts;
            for (int64_t k = 0; k < cnt; k++)
            {
                int64_t q = data0 + off + st * k + st - 12;
                need(b, q, 12);
                pts.push_back({f32(b, q), f32(b, q + 4), f32(b, q + 8)});
            }
            bool all = true;
            for (auto &p : pts)
                if (!inside(p))
                {
                    all = false;
                    break;
                }
            if (all)
            {
                best = std::move(pts);
                found = true;
                break;
            }
        }
        std::vector<Batch> one;
        if (found && !best.empty())
            one.push_back(std::move(best));
        out.push_back(std::move(one));
    }
    return out;
}

static inline V3 sub(const V3 &a, const V3 &b) { return {a[0] - b[0], a[1] - b[1], a[2] - b[2]}; }
static inline double dot(const V3 &a, const V3 &b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }

void strip_tris(const Batch &bt, std::vector<Tri> &out)
{
    for (int64_t i = 0; i + 2 < (int64_t)bt.size(); i++)
    {
        const V3 &a = bt[i], &b = bt[i + 1], &c = bt[i + 2];
        V3 u = sub(b, a), v = sub(c, a);
        V3 n = {u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0]};
        if (dot(n, n) > 1e-12)
            out.push_back({a, b, c});
    }
}

double pt_tri(const V3 &p, const V3 &a, const V3 &b, const V3 &c)
{
    V3 ab = sub(b, a), ac = sub(c, a), ap = sub(p, a);
    double d1 = dot(ab, ap), d2 = dot(ac, ap);
    if (d1 <= 0 && d2 <= 0)
        return dot(ap, ap);
    V3 bp = sub(p, b);
    double d3 = dot(ab, bp), d4 = dot(ac, bp);
    if (d3 >= 0 && d4 <= d3)
        return dot(bp, bp);
    double vc = d1 * d4 - d3 * d2;
    if (vc <= 0 && d1 >= 0 && d3 <= 0)
    {
        double v = fdiv(d1, d1 - d3);
        V3 q = {a[0] + v * ab[0] - p[0], a[1] + v * ab[1] - p[1], a[2] + v * ab[2] - p[2]};
        return dot(q, q);
    }
    V3 cp = sub(p, c);
    double d5 = dot(ab, cp), d6 = dot(ac, cp);
    if (d6 >= 0 && d5 <= d6)
        return dot(cp, cp);
    double vb = d5 * d2 - d1 * d6;
    if (vb <= 0 && d2 >= 0 && d6 <= 0)
    {
        double w = fdiv(d2, d2 - d6);
        V3 q = {a[0] + w * ac[0] - p[0], a[1] + w * ac[1] - p[1], a[2] + w * ac[2] - p[2]};
        return dot(q, q);
    }
    double va = d3 * d6 - d5 * d4;
    if (va <= 0 && (d4 - d3) >= 0 && (d5 - d6) >= 0)
    {
        double w = fdiv(d4 - d3, (d4 - d3) + (d5 - d6));
        V3 bc = sub(c, b);
        V3 q = {b[0] + w * bc[0] - p[0], b[1] + w * bc[1] - p[1], b[2] + w * bc[2] - p[2]};
        return dot(q, q);
    }
    double den = fdiv(1.0, va + vb + vc);
    double v = vb * den, w = vc * den;
    V3 q = {a[0] + ab[0] * v + ac[0] * w - p[0], a[1] + ab[1] * v + ac[1] * w - p[1], a[2] + ab[2] * v + ac[2] * w - p[2]};
    return dot(q, q);
}

TriGrid::TriGrid(const std::vector<Tri> &t, double c) : cell(c), tris(t)
{
    for (size_t i = 0; i < tris.size(); i++)
    {
        const Tri &x = tris[i];
        V3 lo, hi;
        bool skip = false;
        for (int j = 0; j < 3; j++)
        {
            lo[j] = std::min(std::min(x[0][j], x[1][j]), x[2][j]);
            hi[j] = std::max(std::max(x[0][j], x[1][j]), x[2][j]);
        }
        for (int j = 0; j < 3; j++)
            if (hi[j] - lo[j] > 200)
                skip = true;
        if (skip)
            continue;
        int64_t a0 = py_floor(lo[0] / cell), a1 = py_floor(hi[0] / cell);
        int64_t b0 = py_floor(lo[1] / cell), b1 = py_floor(hi[1] / cell);
        int64_t c0 = py_floor(lo[2] / cell), c1 = py_floor(hi[2] / cell);
        for (int64_t X = a0; X <= a1; X++)
            for (int64_t Y = b0; Y <= b1; Y++)
                for (int64_t Z = c0; Z <= c1; Z++)
                    g[{X, Y, Z}].push_back((uint32_t)i);
    }
}

bool TriGrid::near(const V3 &p, double tol) const
{
    double t2 = tol * tol;
    int64_t k0 = py_floor(p[0] / cell), k1 = py_floor(p[1] / cell), k2 = py_floor(p[2] / cell);
    std::unordered_set<uint32_t> seen;
    for (int dx = -1; dx <= 1; dx++)
        for (int dy = -1; dy <= 1; dy++)
            for (int dz = -1; dz <= 1; dz++)
            {
                auto it = g.find({k0 + dx, k1 + dy, k2 + dz});
                if (it == g.end())
                    continue;
                for (uint32_t ti : it->second)
                {
                    if (!seen.insert(ti).second)
                        continue;
                    const Tri &t = tris[ti];
                    try
                    {
                        if (pt_tri(p, t[0], t[1], t[2]) <= t2)
                            return true;
                    }
                    catch (PyError &e)
                    {
                        if (e.kind != Exc::ZeroDiv)
                            throw;
                    }
                }
            }
    return false;
}

std::vector<std::vector<size_t>> clusters(const std::vector<std::pair<V3, const Bytes *>> &points, double link)
{
    double cell = link;
    std::unordered_map<std::array<int64_t, 3>, std::vector<size_t>, TriGrid::KH> g;
    auto key = [&](const V3 &p) -> std::array<int64_t, 3> {
        return {py_floor(p[0] / cell), py_floor(p[1] / cell), py_floor(p[2] / cell)};
    };
    for (size_t i = 0; i < points.size(); i++)
        g[key(points[i].first)].push_back(i);
    std::vector<char> seen(points.size(), 0);
    std::vector<std::vector<size_t>> out;
    for (size_t i = 0; i < points.size(); i++)
    {
        if (seen[i])
            continue;
        std::vector<size_t> stack{i}, cl;
        seen[i] = 1;
        while (!stack.empty())
        {
            size_t k = stack.back();
            stack.pop_back();
            cl.push_back(k);
            const V3 &p = points[k].first;
            auto c = key(p);
            for (int dx = -1; dx <= 1; dx++)
                for (int dy = -1; dy <= 1; dy++)
                    for (int dz = -1; dz <= 1; dz++)
                    {
                        auto it = g.find({c[0] + dx, c[1] + dy, c[2] + dz});
                        if (it == g.end())
                            continue;
                        for (size_t m : it->second)
                            if (!seen[m])
                            {
                                const V3 &q = points[m].first;
                                double d0 = p[0] - q[0], d1 = p[1] - q[1], d2 = p[2] - q[2];
                                if (pw(d0, 2) + pw(d1, 2) + pw(d2, 2) <= link * link)
                                {
                                    seen[m] = 1;
                                    stack.push_back(m);
                                }
                            }
                    }
        }
        out.push_back(std::move(cl));
    }
    return out;
}

std::optional<std::vector<Group>> leftovers(const Points &pts, const std::vector<Tri> &other_tris)
{
    if (other_tris.empty())
        return std::nullopt;
    TriGrid grid(other_tris);
    std::vector<std::pair<V3, const Bytes *>> off;
    for (auto &kv : pts)
        if (!grid.near(kv.first, TOL))
            off.push_back({kv.first, &kv.second});
    std::vector<Group> out;
    for (auto &cl : clusters(off))
    {
        Group gr;
        gr.n = cl.size();
        for (int j = 0; j < 3; j++)
        {
            double lo = off[cl[0]].first[j], hi = lo;
            for (size_t q = 1; q < cl.size(); q++)
            {
                double v = off[cl[q]].first[j];
                if (v < lo)
                    lo = v;
                if (v > hi)
                    hi = v;
            }
            gr.lo[j] = lo;
            gr.hi[j] = hi;
        }
        std::unordered_set<Bytes> seen;
        for (size_t q : cl)
            if (seen.insert(*off[q].second).second)
                gr.tex.push_back(*off[q].second);
        out.push_back(std::move(gr));
    }
    std::stable_sort(out.begin(), out.end(), [](const Group &a, const Group &b) { return -(int64_t)a.n < -(int64_t)b.n; });
    return out;
}

bool big(const Group &c)
{
    std::array<double, 3> ext = {c.hi[0] - c.lo[0], c.hi[1] - c.lo[1], c.hi[2] - c.lo[2]};
    std::sort(ext.begin(), ext.end());
    return c.n >= MIN_POINTS && ext[2] >= MIN_SIZE && ext[1] >= 0.1;
}

bool rebuilt_on_ps2(const Group &c, const Points &ps2_points, const Points &psp_points)
{
    V3 m;
    for (int j = 0; j < 3; j++)
        m[j] = std::min(0.05, 0.25 * (c.hi[j] - c.lo[j]));
    auto inside = [&](const V3 &p) {
        for (int j = 0; j < 3; j++)
            if (!(c.lo[j] + m[j] <= p[j] && p[j] <= c.hi[j] - m[j]))
                return false;
        return true;
    };
    int64_t a = 0, b = 0;
    for (auto &kv : ps2_points)
        if (inside(kv.first))
            a++;
    for (auto &kv : psp_points)
        if (inside(kv.first))
            b++;
    double lim = 0.3 * (double)b;
    return lim > 5 ? (double)a >= lim : a >= 5;
}

bool World::all_collision() const
{
    for (auto &kv : points)
        if (kv.second != "(collision)")
            return false;
    return true;
}

static void read_plain_sector(const Bytes &b, int64_t s, int64_t e, uint32_t fmt, int32_t nt, int32_t nv,
                              std::vector<V3> &pos, std::vector<Tri> &tris)
{
    int64_t o = s + 44;
    for (int32_t i = 0; i < nv; i++)
    {
        need(b, o + 12 * (int64_t)i, 12);
        pos.push_back({f32(b, o + 12 * i), f32(b, o + 12 * i + 4), f32(b, o + 12 * i + 8)});
    }
    o += 12 * (int64_t)nv;
    if (fmt & 0x10)
        o += 4 * (int64_t)nv;
    if (fmt & 0x08)
        o += 4 * (int64_t)nv;
    int64_t ntex = (fmt >> 16) & 0xff;
    if (!ntex)
        ntex = (fmt & 0x80) ? 2 : ((fmt & 0x04) ? 1 : 0);
    o += 8 * (int64_t)nv * ntex;
    if (o + 8 * (int64_t)nt > e)
        return;
    std::vector<std::array<uint16_t, 4>> raw;
    for (int32_t i = 0; i < nt; i++)
    {
        need(b, o + 8 * (int64_t)i, 8);
        raw.push_back({u16(b, o + 8 * i), u16(b, o + 8 * i + 2), u16(b, o + 8 * i + 4), u16(b, o + 8 * i + 6)});
    }
    static const int orders[2][3] = {{1, 2, 3}, {0, 1, 2}};
    for (auto &ord : orders)
    {
        bool ok = true;
        for (auto &t : raw)
            if (!((int64_t)t[ord[0]] < nv && (int64_t)t[ord[1]] < nv && (int64_t)t[ord[2]] < nv))
            {
                ok = false;
                break;
            }
        if (ok)
        {
            for (auto &t : raw)
                tris.push_back({pos[t[ord[0]]], pos[t[ord[1]]], pos[t[ord[2]]]});
            return;
        }
    }
}

static void read_sector(const Bytes &b, uint32_t cid, int64_t ss, int64_t se, World &w)
{
    if (cid == 0x0A)
    {
        for (auto &c : chunks(b, ss, se))
            if (c.cid == 0x09 || c.cid == 0x0A)
                read_sector(b, c.cid, c.s, c.e, w);
    }
    else if (cid == 0x09)
    {
        auto sst = child(b, ss, se, 0x01);
        if (!sst)
            return;
        need(b, sst->s, 12);
        int32_t nt = i32(b, sst->s + 4), nv = i32(b, sst->s + 8);
        need(b, sst->s + 12, 24);
        V3 lo = {1e30, 1e30, 1e30}, hi = {-1e30, -1e30, -1e30};
        for (int i = 0; i < 3; i++)
        {
            double a = f32(b, sst->s + 12 + 4 * i), c = f32(b, sst->s + 24 + 4 * i);
            lo[i] = std::min(std::min(lo[i], a), c);
            hi[i] = std::max(std::max(hi[i], a), c);
        }
        w.sectors++;
        auto ext = child(b, ss, se, 0x03);
        if (ext)
        {
            auto bmr = read_binmesh(b, ext->s, ext->e);
            auto &meshes = bmr.second;
            auto nat = child(b, ext->s, ext->e, 0x510);
            if (nat)
            {
                auto r = gc_ps2_meshes(b, nat->s, nat->e, meshes.size());
                if (!r)
                    r = gc_psp_meshes(b, nat->s, nat->e, meshes.size(), lo, hi);
                if (!r)
                    w.undecoded += (int64_t)meshes.size();
                else
                {
                    size_t n = std::min(meshes.size(), r->size());
                    for (size_t i = 0; i < n; i++)
                    {
                        uint32_t mat = meshes[i].first;
                        Bytes name = mat < w.mats.size() ? w.mats[mat] : fmt("mat%u", mat);
                        auto &batches = (*r)[i];
                        if (batches.empty())
                            w.undecoded++;
                        for (auto &bt : batches)
                        {
                            strip_tris(bt, w.shape);
                            for (auto &q : bt)
                                w.points[round3(q)] = name;
                        }
                    }
                }
            }
            else if (nt && nv)
            {
                std::vector<V3> pos;
                std::vector<Tri> tris;
                read_plain_sector(b, sst->s, sst->e, w.format, nt, nv, pos, tris);
                w.shape.insert(w.shape.end(), tris.begin(), tris.end());
                for (auto &q : pos)
                    w.points[round3(q)] = "(collision)";
            }
        }
    }
}

World read_world(const Bytes &b, int64_t s, int64_t e)
{
    World w;
    auto st = child(b, s, e, 0x01);
    if (st)
    {
        need(b, st->s, 40);
        w.tris = u32(b, st->s + 16);
        w.verts = u32(b, st->s + 20);
        w.format = u32(b, st->s + 36);
        if (st->e - st->s >= 64)
            need(b, st->s + 40, 24);
    }
    auto ml = child(b, s, e, 0x08);
    if (ml)
        w.mats = read_matlist(b, ml->s, ml->e);
    for (auto &c : chunks(b, s, e))
        if (c.cid == 0x09 || c.cid == 0x0A)
            read_sector(b, c.cid, c.s, c.e, w);
    return w;
}

AssetHeader asset_header(const Bytes &p)
{
    AssetHeader h;
    uint32_t hsize = u32(p, 0);
    int64_t o = 4;
    uint32_t nl = u32(p, o);
    h.name = read_string(p, o + 4, o + 4 + nl);
    o += 4 + (int64_t)nl;
    h.guid = hex(sl(p, o, o + 16));
    o += 16;
    uint32_t tl = u32(p, o);
    h.type = read_string(p, o + 4, o + 4 + tl);
    o += 4 + (int64_t)tl;
    uint32_t pl = (o + 4 <= (int64_t)hsize) ? u32(p, o) : 0;
    h.path = pl ? read_string(p, o + 4, o + 4 + pl) : Bytes();
    h.off = (int64_t)hsize + 8;
    return h;
}

Entity parse_entity(const Bytes &p)
{
    Entity ent;
    int64_t o = 4;
    while (o + 8 <= (int64_t)p.size())
    {
        uint32_t size = u32(p, o), tag = u32(p, o + 4);
        if (size < 8 || o + (int64_t)size > (int64_t)p.size())
            break;
        Bytes d = p.substr((size_t)o + 8, size - 8);
        if (tag == 0x20000000)
            ent.cls = read_string(d, 0, (int64_t)d.size());
        else if (tag == 0x40000000)
            ent.guid = hex(sl(d, 0, 16));
        o += size;
    }
    return ent;
}

Member::Member(const Bytes &nm, const Bytes &data, bool worlds) : name(nm)
{
    for (auto &c : chunks(data))
    {
        if (c.cid == 0x716)
        {
            studio = true;
            Bytes p = data.substr((size_t)c.s, (size_t)(c.e - c.s));
            AssetHeader h;
            try
            {
                h = asset_header(p);
            }
            catch (PyError &e)
            {
                if (e.kind != Exc::Struct)
                    throw;
                continue;
            }
            Asset a;
            a.name = h.name;
            a.type = h.type;
            a.path = h.path;
            a.size = (int64_t)p.size() - h.off;
            a.guid = h.guid;
            if (worlds && h.type == "rwID_WORLD")
            {
                Chunk r0;
                ChunkGen g(p, h.off);
                if (g.next(r0) && r0.cid == 0x0B)
                {
                    try
                    {
                        a.world = std::make_shared<World>(read_world(p, r0.s, r0.e));
                    }
                    catch (PyError &e)
                    {
                        if (!is(e, {Exc::Struct, Exc::Index}))
                            throw;
                    }
                }
            }
            assets[h.guid] = std::move(a);
            order.push_back(h.guid);
        }
        else if (c.cid == 0x704)
        {
            studio = true;
            Entity ent = parse_entity(data.substr((size_t)c.s, (size_t)(c.e - c.s)));
            if (!ent.guid.empty())
                entity_guids.push_back(ent.guid);
        }
    }
}

Bytes short_path(const Asset &a)
{
    Bytes p = replace_all(a.path, "\\", "/");
    for (const char *cut : {"/Target Resources/", "/Art_Final/"})
    {
        size_t i = p.find(cut);
        if (i != Bytes::npos)
            p = p.substr(i + strlen(cut));
    }
    return !a.name.empty() ? a.name : p;
}

Match match_assets(const Member &a, const Member &b)
{
    Match m;
    std::vector<Bytes> left_a, left_b;
    for (auto &g : a.order)
        if (b.assets.contains(g))
            m.pairs.push_back({g, g});
    for (auto &g : a.order)
        if (!b.assets.contains(g))
            left_a.push_back(g);
    for (auto &g : b.order)
        if (!a.assets.contains(g))
            left_b.push_back(g);
    auto key = [](const Member &mm, const Bytes &g) { return mm.asset(g).type + Bytes(1, '\0') + lower(short_path(mm.asset(g))); };
    ODict<Bytes, std::vector<Bytes>> by_key;
    for (auto &g : left_b)
        by_key[key(b, g)].push_back(g);
    for (auto &g : left_a)
    {
        auto *lst = by_key.get(key(a, g));
        if (lst && !lst->empty())
        {
            m.pairs.push_back({g, lst->front()});
            lst->erase(lst->begin());
        }
        else
            m.rest_a.push_back(g);
    }
    for (auto &kv : by_key)
        for (auto &g : kv.second)
            m.rest_b.push_back(g);
    return m;
}
} // namespace pt
