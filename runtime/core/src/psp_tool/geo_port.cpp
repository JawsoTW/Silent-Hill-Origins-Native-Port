// geo_port.py, line for line (see geo.h). Python names kept; comments say where Python semantics needed care.
#include "geo.h"

#include <algorithm>
#include <set>

namespace pt
{
// ---------------------------------------------------------------------------------------------- helpers
// bytearray[a:b] = v (clamped; the array grows or shrinks when the lengths differ)
static void slice_assign(Bytes &buf, int64_t a, int64_t b, const Bytes &v)
{
    int64_t n = (int64_t)buf.size();
    if (a < 0)
        a = std::max<int64_t>(0, a + n);
    if (b < 0)
        b = std::max<int64_t>(0, b + n);
    a = std::min(a, n);
    b = std::min(b, n);
    if (b < a)
        b = a;
    buf.replace((size_t)a, (size_t)(b - a), v);
}
template <class T>
static void pk(Bytes &o, T v)
{
    o.append((const char *)&v, sizeof(T));
}
static void pf(Bytes &o, double v) { pk<float>(o, (float)v); }
static Bytes packI(std::initializer_list<uint32_t> v)
{
    Bytes o;
    for (uint32_t x : v)
        pu32(o, x);
    return o;
}
static int64_t bit_length(int64_t v)
{
    uint64_t u = v < 0 ? (uint64_t)(-v) : (uint64_t)v; // abs
    int64_t n = 0;
    while (u)
    {
        n++;
        u >>= 1;
    }
    return n;
}
// Python's sum(max(lo[j] - p[j], 0, p[j] - hi[j]) for j in range(3))
static double box_dist(const V3 &lo, const V3 &hi, const V3 &p)
{
    PySum s;
    for (int j = 0; j < 3; j++)
    {
        double m = lo[j] - p[j];
        if (0 > m)
            m = 0; // (the int 0: adding it is the same)
        double c = p[j] - hi[j];
        if (c > m)
            m = c;
        s.add(m);
    }
    return s.get();
}

// a PSP vertex (pos, uv, rgba, normal)
struct PV
{
    V3 p;
    double u, v;
    Bytes rgba;
    V3 n;
};
using Strip = std::vector<PV>;
using Run = std::pair<int64_t, Strip>; // (start, strip)

// ---------------------------------------------------------------------------------------------- PSP vertices
static std::optional<std::vector<std::optional<Strip>>> psp_mesh_vertices(const Bytes &b, size_t nmeshes, const V3 &lo,
                                                                         const V3 &hi)
{
    int64_t s = 12;
    if (u32(b, s) != 0x0A)
        return std::nullopt;
    std::vector<std::pair<uint32_t, uint32_t>> recs; // (cnt, off)
    for (size_t i = 0; i < nmeshes; i++)
    {
        int64_t o = s + 12 + 32 * (int64_t)i;
        need(b, o, 32);
        recs.push_back({u32(b, o + 20), u32(b, o + 28)});
    }
    int64_t data0 = s + 4;
    std::vector<std::optional<Strip>> out;
    for (auto &r : recs)
    {
        Strip vs;
        for (int64_t k = 0; k < (int64_t)r.first; k++)
        {
            int64_t o = data0 + r.second + 36 * k;
            need(b, o, 8);
            PV v;
            v.u = f32(b, o);
            v.v = f32(b, o + 4);
            v.rgba = sl(b, o + 8, o + 12);
            need(b, o + 12, 12);
            v.n = {f32(b, o + 12), f32(b, o + 16), f32(b, o + 20)};
            need(b, o + 24, 12);
            v.p = {f32(b, o + 24), f32(b, o + 28), f32(b, o + 32)};
            vs.push_back(std::move(v));
        }
        bool ok = true;
        for (auto &q : vs)
        {
            for (int j = 0; j < 3; j++)
                if (!(lo[j] - 0.05 <= q.p[j] && q.p[j] <= hi[j] + 0.05))
                {
                    ok = false;
                    break;
                }
            if (!ok)
                break;
        }
        if (!ok)
            out.push_back(std::nullopt);
        else
            out.push_back(std::move(vs));
    }
    return out;
}

// ---------------------------------------------------------------------------------------------- PS2 mesh writer
static const uint32_t NOP = 0x00000000, STMOD0 = 0x05000000, STCYCL = 0x01000104;
static const uint32_t FLUSH = 0x11000000, MSCAL0 = 0x15000000, MSCNT = 0x17000000;

struct Unpack
{
    uint32_t cmd, imm, vn, vl;
};
// (unpacks, batch); unpacks empty = None
static std::pair<std::vector<Unpack>, int64_t> template_unpacks(const Bytes &p)
{
    int64_t o = 16 + 8 + 16;
    std::vector<Unpack> codes;
    int64_t first_num = 0;
    while (o + 4 <= (int64_t)p.size())
    {
        uint32_t c = u32(p, o);
        o += 4;
        uint32_t cmd = (c >> 24) & 0x7F, num = (c >> 16) & 0xFF;
        if ((cmd & 0x60) == 0x60)
        {
            uint32_t vn = (cmd >> 2) & 3, vl = cmd & 3;
            if (codes.empty())
                first_num = num;
            codes.push_back({cmd, c & 0xFFFF, vn, vl});
            o += ((int64_t)(num ? num : 256) * (32 >> vl) * (vn + 1) + 31) / 32 * 4;
        }
        else if (cmd == 0x14 || cmd == 0x15 || cmd == 0x17)
            break;
    }
    if (codes.empty())
        return {{}, 0};
    return {codes, first_num};
}

using Colour = std::function<Bytes(const Bytes &)>;

static Bytes attr_bytes(uint32_t vn, uint32_t vl, const PV *verts, size_t nv, double w_value, const Colour &colour)
{
    Bytes out;
    for (size_t i = 0; i < nv; i++)
    {
        const PV &q = verts[i];
        if (vn == 2 && vl == 0)
        {
            pf(out, q.p[0]);
            pf(out, q.p[1]);
            pf(out, q.p[2]);
        }
        else if (vn == 3 && vl == 0)
        {
            pf(out, q.p[0]);
            pf(out, q.p[1]);
            pf(out, q.p[2]);
            pf(out, w_value);
        }
        else if (vn == 1 && vl == 0)
        {
            pf(out, q.u);
            pf(out, q.v);
        }
        else if (vn == 3 && vl == 2)
            out += colour(q.rgba);
        else if (vn == 2 && vl == 2)
        {
            for (double x : q.n)
            {
                int64_t r = py_round(x * 127);
                r = std::max<int64_t>(-127, std::min<int64_t>(127, r));
                out.push_back((char)(r & 0xFF));
            }
        }
        else
            raise(Exc::Value, fmt("unknown attribute V%d-%d", vn + 1, 32 >> vl));
    }
    while (out.size() % 4)
        out.push_back('\0');
    return out;
}

static Bytes build_mesh(const Strip &strip, const std::vector<Unpack> &unpacks, int64_t batch, double w_value,
                        const Colour &colour)
{
    std::vector<uint32_t> words;
    auto align = [&]() {
        while (words.size() % 4)
            words.push_back(NOP);
    };
    std::vector<std::pair<size_t, size_t>> batches; // (start, len)
    int64_t i = 0, n = (int64_t)strip.size();
    while (true)
    {
        int64_t a = std::min(i, n), e = std::min(i + batch, n);
        batches.push_back({(size_t)a, (size_t)std::max<int64_t>(0, e - a)});
        if (i + batch >= n)
            break;
        i += batch - 2;
    }
    for (size_t bi = 0; bi < batches.size(); bi++)
    {
        const PV *bv = strip.data() + batches[bi].first;
        size_t bl = batches[bi].second;
        for (auto &u : unpacks)
        {
            align();
            words.push_back(NOP);
            words.push_back(STMOD0);
            words.push_back(STCYCL);
            words.push_back((u.cmd << 24) | ((uint32_t)bl << 16) | u.imm);
            Bytes data = attr_bytes(u.vn, u.vl, bv, bl, w_value, colour);
            for (size_t k = 0; k < data.size(); k += 4)
                words.push_back(u32(data, k));
        }
        align();
        bool last = bi == batches.size() - 1;
        words.push_back(0x04000000 | (uint32_t)bl);
        words.push_back(bi == 0 ? MSCAL0 : MSCNT);
        words.push_back(last ? FLUSH : NOP);
        words.push_back(last ? FLUSH : NOP);
    }
    uint32_t qwc = (uint32_t)(words.size() / 4);
    Bytes dma = packI({0x60000000 | qwc, 0, FLUSH, FLUSH});
    for (uint32_t w : words)
        pu32(dma, w);
    dma += Bytes(127, '\xe5');
    return packI({(uint32_t)dma.size(), 1}) + dma;
}

// ---------------------------------------------------------------------------------------------- strips
static std::vector<Run> tri_runs(const Strip &vs, const std::function<bool(int64_t)> &keep)
{
    std::vector<Run> runs;
    bool have = false;
    Strip cur;
    int64_t start = 0;
    for (int64_t i = 0; i + 2 < (int64_t)vs.size(); i++)
    {
        if (keep(i))
        {
            if (!have)
            {
                cur = {vs[i], vs[i + 1], vs[i + 2]};
                start = i;
                have = true;
            }
            else
                cur.push_back(vs[i + 2]);
        }
        else if (have)
        {
            runs.push_back({start, std::move(cur)});
            cur.clear();
            have = false;
        }
    }
    if (have)
        runs.push_back({start, std::move(cur)});
    return runs;
}

static Strip join_runs(const std::vector<Run> &runs)
{
    Strip out;
    for (auto &sr : runs)
    {
        int64_t start = sr.first;
        const Strip &r = sr.second;
        if (!out.empty())
        {
            PV last = out.back();
            out.push_back(last);
            out.push_back(r.at(0));
            if ((int64_t)(out.size() % 2) != pymod(start, 2))
                out.push_back(r.at(0));
        }
        else if (pymod(start, 2))
            out.push_back(r.at(0));
        out.insert(out.end(), r.begin(), r.end());
    }
    return out;
}

// ---------------------------------------------------------------------------------------------- worlds
static void walk_sectors(const NP &n, std::vector<NP> &out)
{
    for (auto &k : kids_of(n))
    {
        if (R(k).cid == 0x09)
            out.push_back(k);
        else if (k->cid == 0x0A)
            walk_sectors(k, out);
    }
}
static std::vector<NP> world_sectors(const NP &node)
{
    std::vector<NP> out;
    walk_sectors(node, out);
    return out;
}

static std::vector<Bytes> mat_names(const NP &world)
{
    NP ml = R(world).find(0x08);
    Bytes raw = R(ml).bytes();
    return read_matlist(raw, 12, (int64_t)raw.size());
}

static NP new_material(const NP &templ, const Bytes &tex)
{
    Bytes tb = R(templ).bytes();
    NP m = Node::parse1(tb, false);
    NP t = m->find(0x06);
    if (!t)
        return nullptr;
    std::vector<NP> strs;
    for (auto &k : kids_of(t))
        if (R(k).cid == 0x02)
            strs.push_back(k);
    Bytes name = tex + Bytes(1, '\0');
    while (name.size() % 4)
        name.push_back('\0');
    if (strs.empty())
        raise(Exc::Index, "list index out of range");
    strs[0]->data = name;
    if (strs.size() > 1)
        strs[1]->data = Bytes(4, '\0');
    return m;
}

static std::map<Bytes, int64_t> add_materials(const NP &world, const std::vector<Bytes> &names)
{
    NP ml = R(world).find(0x08);
    NP st = R(ml).find(0x01);
    uint32_t n = u32(R(st).data, 0);
    std::vector<int32_t> idx;
    need(st->data, 4, 4 * (int64_t)n);
    for (uint32_t i = 0; i < n; i++)
        idx.push_back(i32(st->data, 4 + 4 * (int64_t)i));
    std::vector<Bytes> have;
    for (auto &x : mat_names(world))
        have.push_back(lower(x));
    NP templ;
    for (auto &k : kids_of(ml))
        if (R(k).cid == 0x07 && k->find(0x06))
        {
            templ = k;
            break;
        }
    std::map<Bytes, int64_t> out;
    for (auto &t : names)
    {
        Bytes tl = lower(t);
        auto hit = std::find(have.begin(), have.end(), tl);
        if (hit != have.end())
        {
            out[t] = hit - have.begin();
            continue;
        }
        if (starts(t, "(untextured ") && templ)
        {
            Bytes tb = templ->bytes();
            NP m = Node::parse1(tb, false);
            std::vector<NP> keep;
            for (auto &k : kids_of(m))
                if (R(k).cid != 0x06)
                    keep.push_back(k);
            m->kids = keep;
            NP s1 = m->find(0x01);
            Bytes sd = R(s1).data;
            slice_assign(sd, 4, 8, unhex(sl(t, 12, 20)));
            poke<uint32_t>(sd, 12, 0);
            s1->data = sd;
            ml->kids.push_back(m);
            idx.push_back(-1);
            out[t] = (int64_t)idx.size() - 1;
            have.push_back(tl);
            continue;
        }
        NP m = templ ? new_material(templ, t) : nullptr;
        if (!m)
            continue;
        ml->kids.push_back(m);
        idx.push_back(-1);
        out[t] = (int64_t)idx.size() - 1;
        have.push_back(tl);
    }
    Bytes d;
    pu32(d, (uint32_t)idx.size());
    for (int32_t x : idx)
        pi32(d, x);
    st->data = d;
    return out;
}

// struct "<3i6f2i" (44 bytes) of a sector
struct SecHead
{
    int32_t i[3];
    double f[6];
    int32_t j[2];
};
static SecHead sec_head(const Bytes &d)
{
    need(d, 0, 44);
    SecHead h;
    for (int k = 0; k < 3; k++)
        h.i[k] = i32(d, 4 * k);
    for (int k = 0; k < 6; k++)
        h.f[k] = f32(d, 12 + 4 * k);
    for (int k = 0; k < 2; k++)
        h.j[k] = i32(d, 36 + 4 * k);
    return h;
}
static Bytes sec_pack(const SecHead &h, const Bytes &rest)
{
    Bytes o;
    for (int k = 0; k < 3; k++)
        pi32(o, h.i[k]);
    for (int k = 0; k < 6; k++)
        pf(o, h.f[k]);
    for (int k = 0; k < 2; k++)
        pi32(o, h.j[k]);
    return o + rest;
}
// "<3i6f" box of a sector struct: (lo, hi)
static std::pair<V3, V3> sector_lohi(const Bytes &d)
{
    need(d, 0, 36);
    V3 lo, hi;
    for (int j = 0; j < 3; j++)
    {
        double a = f32(d, 12 + 4 * j), b = f32(d, 24 + 4 * j);
        lo[j] = std::min(a, b);
        hi[j] = std::max(a, b);
    }
    return {lo, hi};
}

static std::pair<int64_t, int64_t> append_meshes(const NP &sector, const std::vector<std::pair<int64_t, Strip>> &meshes,
                                                 const std::vector<Unpack> &unpacks, int64_t batch, double w_value,
                                                 const Colour &colour)
{
    NP st = R(sector).find(0x01);
    NP ext = sector->find(0x03);
    NP bm = R(ext).find(0x50E);
    NP nat = ext->find(0x510);
    Bytes &bmd = R(bm).data;
    need(bmd, 0, 12);
    uint32_t flags = u32(bmd, 0);
    int64_t n = u32(bmd, 4), total = u32(bmd, 8);
    Bytes recs = sl_from(bmd, 12);
    NP inner = Node::parse1(R(nat).data, false);
    Bytes body = inner->data;
    int64_t tris = 0, verts = 0;
    for (auto &ms : meshes)
    {
        pu32(recs, (uint32_t)ms.second.size());
        pu32(recs, (uint32_t)ms.first);
        total += (int64_t)ms.second.size();
        n += 1;
        body += build_mesh(ms.second, unpacks, batch, w_value, colour);
        tris += (int64_t)ms.second.size() - 2;
        verts += (int64_t)ms.second.size();
    }
    bm->data = packI({flags, (uint32_t)n, (uint32_t)total}) + recs;
    inner->data = body;
    nat->data = inner->bytes();
    SecHead f = sec_head(R(st).data);
    f.i[1] += (int32_t)tris;
    f.i[2] += (int32_t)verts;
    for (auto &ms : meshes)
        for (auto &q : ms.second)
            for (int j = 0; j < 3; j++)
            {
                f.f[j] = std::min(f.f[j], q.p[j]);
                f.f[3 + j] = std::max(f.f[3 + j], q.p[j]);
            }
    st->data = sec_pack(f, sl_from(st->data, 44));
    return {tris, verts};
}

// world struct "<i3f6I6f" (64 bytes)
struct WorldHead
{
    int32_t a;
    double b[3];
    uint32_t c[6];
    double d[6];
};
static WorldHead world_head(const Bytes &s)
{
    need(s, 0, 64);
    WorldHead h;
    h.a = i32(s, 0);
    for (int k = 0; k < 3; k++)
        h.b[k] = f32(s, 4 + 4 * k);
    for (int k = 0; k < 6; k++)
        h.c[k] = u32(s, 16 + 4 * k);
    for (int k = 0; k < 6; k++)
        h.d[k] = f32(s, 40 + 4 * k);
    return h;
}
static Bytes world_pack(const WorldHead &h, const Bytes &rest)
{
    Bytes o;
    pi32(o, h.a);
    for (int k = 0; k < 3; k++)
        pf(o, h.b[k]);
    for (int k = 0; k < 6; k++)
        pu32(o, h.c[k]);
    for (int k = 0; k < 6; k++)
        pf(o, h.d[k]);
    return o + rest;
}

static void fix_world_header(const NP &world, int64_t tris, int64_t verts)
{
    NP st = R(world).find(0x01);
    WorldHead f = world_head(R(st).data);
    f.c[0] = (uint32_t)(f.c[0] + tris);
    f.c[1] = (uint32_t)(f.c[1] + verts);
    V3 lo = {1e30, 1e30, 1e30}, hi = {-1e30, -1e30, -1e30};
    for (auto &s : world_sectors(world))
    {
        const Bytes &g = R(R(s).find(0x01)).data;
        need(g, 0, 36);
        for (int j = 0; j < 3; j++)
        {
            double a = f32(g, 12 + 4 * j), b = f32(g, 24 + 4 * j);
            lo[j] = std::min(std::min(lo[j], a), b);
            hi[j] = std::max(std::max(hi[j], a), b);
        }
    }
    for (int j = 0; j < 3; j++)
    {
        f.d[j] = hi[j];
        f.d[3 + j] = lo[j];
    }
    st->data = world_pack(f, sl_from(st->data, 64));
}

static NP sector_for(const NP &world, const V3 &p)
{
    NP best;
    double bd = 1e30;
    for (auto &s : world_sectors(world))
    {
        auto lh = sector_lohi(R(R(s).find(0x01)).data);
        double d = box_dist(lh.first, lh.second, p);
        if (d < bd && s->find(0x03) && s->find(0x03)->find(0x510))
        {
            best = s;
            bd = d;
        }
    }
    return best;
}

// ---------------------------------------------------------------------------------------------- one zone
using Props = ODict<Bytes, std::vector<Run>>; // texture -> runs

static std::pair<Props, std::vector<Group>> psp_props(const Bytes &b, const std::vector<Tri> &ps2_shape,
                                                      const Points &ps2_points)
{
    auto top = chunks(b);
    if (top.empty())
        raise(Exc::Index, "list index out of range");
    Chunk root = top[0];
    auto ml = child(b, root.s, root.e, 0x08);
    std::vector<Bytes> mats = ml ? read_matlist(b, ml->s, ml->e) : std::vector<Bytes>();
    // port 4443: an untextured material by its colour, "(untextured 666666ff)", as psp_world_meshes names it:
    // read_matlist calls them all "(untextured)", which the texture lookups don't know, so PSP GEOMETRY left every
    // untextured PSP prop out (to_sa, to_th)
    if (ml && std::find(mats.begin(), mats.end(), Bytes("(untextured)")) != mats.end())
    {
        try
        {
            NP w = Node::parse1(b, false);
            NP mst = R(R(w).find(0x08)).find(0x01);
            const Bytes &md = R(mst).data;
            need(md, 0, 4);
            uint32_t n = u32(md, 0);
            need(md, 4, 4 * (int64_t)n);
            std::vector<NP> own;
            for (auto &k : kids_of(w->find(0x08)))
                if (R(k).cid == 0x07)
                    own.push_back(k);
            std::vector<NP> full;
            for (uint32_t q = 0; q < n; q++)
            {
                int32_t i = (int32_t)u32(md, 4 + 4 * (int64_t)q);
                size_t j = i < 0 ? full.size() : (size_t)i;
                full.push_back(j < own.size() ? own[j] : nullptr);
            }
            for (size_t i = 0; i < full.size() && i < mats.size(); i++)
            {
                const NP &m = full[i];
                if (mats[i] == "(untextured)" && m && !m->find(0x06))
                    mats[i] = "(untextured " + hex(sl(R(m->find(0x01)).data, 4, 8)) + ")";
            }
        }
        catch (PyError &e)
        {
            if (!is(e, {Exc::Struct, Exc::Index, Exc::Attribute, Exc::Value}))
                throw;
        }
    }
    std::vector<Chunk> sectors;
    std::function<void(int64_t, int64_t)> walk = [&](int64_t s, int64_t e) {
        for (auto &c : chunks(b, s, e))
        {
            if (c.cid == 0x0A)
                walk(c.s, c.e);
            else if (c.cid == 0x09)
                sectors.push_back(c);
        }
    };
    walk(root.s, root.e);
    std::vector<std::pair<Bytes, Strip>> meshes;
    for (auto &c : sectors)
    {
        auto sst = child(b, c.s, c.e, 0x01);
        if (!sst)
            raise(Exc::Attribute, "TypeError: 'NoneType' object is not subscriptable");
        need(b, sst->s, 36);
        V3 lo, hi;
        for (int j = 0; j < 3; j++)
        {
            double x = f32(b, sst->s + 12 + 4 * j), y = f32(b, sst->s + 24 + 4 * j);
            lo[j] = std::min(x, y);
            hi[j] = std::max(x, y);
        }
        auto ext = child(b, c.s, c.e, 0x03);
        std::optional<Chunk> nat;
        if (ext)
            nat = child(b, ext->s, ext->e, 0x510);
        if (!nat)
            continue;
        auto bmr = read_binmesh(b, ext->s, ext->e);
        auto vv = psp_mesh_vertices(b.substr((size_t)nat->s, (size_t)(nat->e - nat->s)), bmr.second.size(), lo, hi);
        if (!vv)
            continue;
        size_t n = std::min(bmr.second.size(), vv->size());
        for (size_t i = 0; i < n; i++)
        {
            auto &vs = (*vv)[i];
            if (vs && !vs->empty())
            {
                uint32_t mat = bmr.second[i].first;
                meshes.push_back({mat < mats.size() ? mats[mat] : Bytes("?"), *vs});
            }
        }
    }
    Points pts;
    for (auto &m : meshes)
        for (auto &q : m.second)
            pts[round3(q.p)] = m.first;
    std::vector<Group> groups;
    {
        auto lo = leftovers(pts, ps2_shape);
        if (lo)
            for (auto &c : *lo)
                if (big(c) && !rebuilt_on_ps2(c, ps2_points, pts))
                    groups.push_back(c);
    }
    TriGrid grid(ps2_shape);
    std::unordered_set<V3, V3Hash> inside;
    for (auto &g : groups)
        for (auto &kv : pts)
        {
            const V3 &p = kv.first;
            bool in = true;
            for (int j = 0; j < 3; j++)
                if (!(g.lo[j] - 1e-3 <= p[j] && p[j] <= g.hi[j] + 1e-3))
                {
                    in = false;
                    break;
                }
            if (in && !grid.near(p, TOL))
                inside.insert(p);
        }
    Props out;
    for (auto &m : meshes)
    {
        const Strip &vs = m.second;
        std::vector<V3> keys;
        keys.reserve(vs.size());
        for (auto &q : vs)
            keys.push_back(round3(q.p));
        auto keep = [&](int64_t i) {
            const V3 &a = keys[i], &b_ = keys[i + 1], &c = keys[i + 2];
            if (a == b_ || b_ == c || a == c)
                return false;
            return inside.count(a) && inside.count(b_) && inside.count(c);
        };
        auto runs = tri_runs(vs, keep);
        if (!runs.empty())
        {
            auto &dst = out[m.first];
            dst.insert(dst.end(), runs.begin(), runs.end());
        }
    }
    return {out, groups};
}

struct Found // one zone_props entry: (ps2 guid, props, groups)
{
    Bytes ga;
    Props props;
    std::vector<Group> groups;
};
struct ZoneProps
{
    std::vector<Found> found;
    std::shared_ptr<Member> a, b;
};

static ZoneProps zone_props(const Bytes &name, const Bytes &ps2_data, const Bytes &psp_data)
{
    ZoneProps z;
    z.a = std::make_shared<Member>(name, ps2_data);
    z.b = std::make_shared<Member>(name, psp_data);
    if (!(z.a->studio && z.b->studio))
        return z;
    auto m = match_assets(*z.a, *z.b);
    for (auto &pr : m.pairs)
    {
        const Asset &x = z.a->asset(pr.first), &y = z.b->asset(pr.second);
        if (!x.world || !y.world || x.world->shape.empty())
            continue;
        if (x.world->all_collision())
            continue;
        auto pp = psp_payload(psp_data, pr.second);
        auto r = psp_props(pp.second, x.world->shape, x.world->points);
        if (!r.first.empty())
            z.found.push_back({pr.first, std::move(r.first), std::move(r.second)});
    }
    return z;
}

using Rename = std::function<std::optional<Bytes>(const Bytes &)>; // rename(t); nullopt / "" = falsy

static bool truthy(const std::optional<Bytes> &r) { return r && !r->empty(); }

static std::optional<Bytes> twin_of(const Member &a, const Bytes &ga)
{
    const Asset &x = a.asset(ga);
    Bytes sp = short_path(x);
    for (auto &g : a.order)
        if (g != ga && a.asset(g).type == "rwID_WORLD" && short_path(a.asset(g)) == sp)
            return g;
    return std::nullopt;
}

static Bytes white(const Bytes &) { return Bytes(4, '\xff'); }
static Bytes own_rgba(const Bytes &c) { return c; }

static std::pair<std::optional<Bytes>, std::set<Bytes>> port_zone(const Bytes &name, const Bytes &ps2_data, const ZoneProps &zp,
                                                                  const Rename &rename, const Log &log)
{
    ODict<Bytes, Bytes> new_payloads;
    std::set<Bytes> textures;
    for (auto &fd : zp.found)
    {
        Props props;
        for (auto &kv : fd.props)
            if (truthy(rename(kv.first)))
                props[kv.first] = kv.second;
        if (props.empty())
            continue;
        std::vector<std::pair<Bytes, bool>> targets{{fd.ga, false}};
        auto twin = twin_of(*zp.a, fd.ga);
        if (twin)
            targets.push_back({*twin, true});
        for (auto &tg : targets)
        {
            auto hr = psp_payload(ps2_data, tg.first);
            NP world = Node::parse1(hr.second, false);
            auto secs = world_sectors(world);
            NP nat0;
            if (!secs.empty() && secs[0]->find(0x03))
                nat0 = secs[0]->find(0x03)->find(0x510);
            if (!nat0)
                continue;
            auto tu = template_unpacks(nat0->data);
            if (tu.first.empty())
                continue;
            double w_value = 0.0;
            Colour colour;
            std::map<Bytes, int64_t> matmap;
            if (tg.second)
            {
                colour = own_rgba;
                for (auto &kv : props)
                    matmap[kv.first] = 0;
            }
            else
            {
                colour = white;
                std::set<Bytes> want;
                for (auto &kv : props)
                    want.insert(*rename(kv.first));
                auto got = add_materials(world, std::vector<Bytes>(want.begin(), want.end()));
                for (auto &kv : props)
                {
                    auto it = got.find(*rename(kv.first));
                    if (it != got.end())
                        matmap[kv.first] = it->second;
                }
            }
            std::unordered_map<Node *, std::vector<std::pair<Bytes, const Run *>>> per_sector;
            for (auto &kv : props)
            {
                if (!matmap.count(kv.first))
                    continue;
                for (auto &run : kv.second)
                {
                    const V3 &c = run.second.at(run.second.size() / 2).p;
                    per_sector[sector_for(world, c).get()].push_back({kv.first, &run});
                }
            }
            int64_t T = 0, V = 0;
            for (auto &s : secs)
            {
                auto it = per_sector.find(s.get());
                if (it == per_sector.end() || it->second.empty())
                    continue;
                std::map<Bytes, std::vector<Run>> bytex; // sorted(bytex.items())
                for (auto &tr : it->second)
                    bytex[tr.first].push_back(*tr.second);
                std::vector<std::pair<int64_t, Strip>> meshes;
                for (auto &kv : bytex)
                    meshes.push_back({matmap.at(kv.first), join_runs(kv.second)});
                auto tv = append_meshes(s, meshes, tu.first, tu.second, w_value, colour);
                T += tv.first;
                V += tv.second;
            }
            fix_world_header(world, T, V);
            new_payloads[tg.first] = hr.first + world->bytes();
        }
        for (auto &kv : props)
            textures.insert(kv.first);
        (void)name;
        (void)log;
    }
    if (new_payloads.empty())
        return {std::nullopt, textures};
    return {rebuild_stream(ps2_data, new_payloads), textures};
}

// ---------------------------------------------------------------------------------------------- whole rooms
static std::pair<std::vector<std::pair<Bytes, Strip>>, int64_t> psp_world_meshes(const Bytes &rwb)
{
    NP w = Node::parse1(rwb, false);
    NP ml = w->find(0x08);
    Bytes raw = R(ml).bytes();
    auto mats = read_matlist(raw, 12, (int64_t)raw.size());
    NP st = R(ml).find(0x01);
    uint32_t cnt = u32(R(st).data, 0);
    std::vector<int32_t> idx;
    need(st->data, 4, 4 * (int64_t)cnt);
    for (uint32_t i = 0; i < cnt; i++)
        idx.push_back(i32(st->data, 4 + 4 * (int64_t)i));
    std::vector<NP> own;
    for (auto &k : kids_of(ml))
        if (R(k).cid == 0x07)
            own.push_back(k);
    std::vector<NP> full;
    for (int32_t i : idx)
    {
        int64_t j = i < 0 ? (int64_t)full.size() : i;
        full.push_back(j < (int64_t)own.size() ? own[(size_t)j] : nullptr);
    }
    for (size_t i = 0; i < full.size() && i < mats.size(); i++)
    {
        NP m = full[i];
        if (m && !m->find(0x06))
            mats[i] = "(untextured " + hex(sl(R(m->find(0x01)).data, 4, 8)) + ")";
    }
    std::vector<std::pair<Bytes, Strip>> out;
    int64_t bad = 0;
    for (auto &s : world_sectors(w))
    {
        NP ext = s->find(0x03);
        if (!ext || !ext->find(0x510))
            continue;
        auto lh = sector_lohi(R(s->find(0x01)).data);
        const Bytes &bm = R(ext->find(0x50E)).data;
        uint32_t n = u32(bm, 4);
        std::vector<std::pair<uint32_t, uint32_t>> ms; // (cnt, mat)
        for (uint32_t i = 0; i < n; i++)
        {
            need(bm, 12 + 8 * (int64_t)i, 8);
            ms.push_back({u32(bm, 12 + 8 * i), u32(bm, 16 + 8 * i)});
        }
        auto vv = psp_mesh_vertices(ext->find(0x510)->data, n, lh.first, lh.second);
        if (!vv)
        {
            bad += n;
            continue;
        }
        size_t k = std::min(ms.size(), vv->size());
        for (size_t i = 0; i < k; i++)
        {
            auto &vs = (*vv)[i];
            if (!vs)
                bad += 1;
            else if (vs->size() >= 3)
            {
                uint32_t mat = ms[i].second;
                out.push_back({mat < mats.size() ? mats[mat] : Bytes("?"), *vs});
            }
        }
    }
    return {out, bad};
}

static void clear_sector(const NP &sector)
{
    NP st = R(sector).find(0x01), ext = sector->find(0x03);
    NP bm = R(ext).find(0x50E), nat = ext->find(0x510);
    uint32_t flags = u32(R(bm).data, 0);
    bm->data = packI({flags, 0, 0});
    NP inner = Node::parse1(R(nat).data, false);
    inner->data = sl(inner->data, 0, 4);
    nat->data = inner->bytes();
    SecHead f = sec_head(R(st).data);
    f.i[1] = f.i[2] = 0;
    st->data = sec_pack(f, sl_from(st->data, 44));
}

static size_t nearest(const std::vector<std::pair<V3, V3>> &boxes, const V3 &p)
{
    size_t best = 0;
    double bd = 1e30;
    for (size_t i = 0; i < boxes.size(); i++)
    {
        double d = box_dist(boxes[i].first, boxes[i].second, p);
        if (d < bd)
        {
            best = i;
            bd = d;
        }
    }
    return best;
}

static inline V3 round4(const V3 &q) { return {py_round_nd(q[0], 4), py_round_nd(q[1], 4), py_round_nd(q[2], 4)}; }

struct RoomOut
{
    bool ok = false;
    Bytes bytes;
    int64_t T = 0, V = 0;
};

static RoomOut room_world(const Bytes &ps2_rwb, const std::vector<std::pair<Bytes, Strip>> &meshes_in, const Rename &rename,
                          bool dark)
{
    RoomOut ro;
    NP world = Node::parse1(ps2_rwb, false);
    std::vector<NP> secs;
    for (auto &s : world_sectors(world))
        if (s->find(0x03) && s->find(0x03)->find(0x510))
            secs.push_back(s);
    if (secs.empty())
        return ro;
    const Bytes *tmpl = nullptr;
    for (auto &s : secs)
        if (!template_unpacks(s->find(0x03)->find(0x510)->data).first.empty())
        {
            tmpl = &s->find(0x03)->find(0x510)->data;
            break;
        }
    if (!tmpl)
        return ro;
    auto tu = template_unpacks(*tmpl);
    std::vector<const std::pair<Bytes, Strip> *> meshes;
    for (auto &m : meshes_in)
        if (truthy(rename(m.first)))
            meshes.push_back(&m);
    Colour colour;
    std::map<Bytes, int64_t> matmap;
    if (dark)
    {
        colour = own_rgba;
        for (auto *m : meshes)
            matmap[m->first] = 0;
    }
    else
    {
        colour = white;
        std::set<Bytes> want;
        for (auto *m : meshes)
            want.insert(*rename(m->first));
        auto got = add_materials(world, std::vector<Bytes>(want.begin(), want.end()));
        for (auto *m : meshes)
        {
            auto it = got.find(*rename(m->first));
            if (it != got.end())
                matmap[m->first] = it->second;
        }
    }
    int64_t old_t = 0, old_v = 0;
    for (auto &s : world_sectors(world))
    {
        const Bytes &d = R(s->find(0x01)).data;
        need(d, 0, 12);
        old_t += i32(d, 4);
        old_v += i32(d, 8);
    }
    for (auto &s : secs)
        clear_sector(s);
    std::vector<std::pair<V3, V3>> boxes;
    for (auto &s : secs)
        boxes.push_back(sector_lohi(R(s->find(0x01)).data));
    std::map<int64_t, std::map<int64_t, std::vector<Run>>> per; // (insertion order of k doesn't change the bytes)
    for (auto *m : meshes)
    {
        auto it = matmap.find(m->first);
        if (it == matmap.end())
            continue;
        const Strip &vs = m->second;
        std::vector<V3> keys;
        for (auto &q : vs)
            keys.push_back(round4(q.p));
        std::vector<int64_t> where;
        for (int64_t i = 0; i + 2 < (int64_t)vs.size(); i++)
        {
            if (keys[i] == keys[i + 1] || keys[i + 1] == keys[i + 2] || keys[i] == keys[i + 2])
            {
                where.push_back(-1);
                continue;
            }
            V3 c;
            for (int j = 0; j < 3; j++)
                c[j] = (vs[i].p[j] + vs[i + 1].p[j] + vs[i + 2].p[j]) / 3;
            where.push_back((int64_t)nearest(boxes, c));
        }
        int64_t last = -1;
        for (int64_t w : where)
            if (w >= 0)
            {
                last = w;
                break;
            }
        if (last < 0)
            continue;
        for (auto &w : where)
        {
            if (w < 0)
                w = last;
            else
                last = w;
        }
        std::set<int64_t> ks(where.begin(), where.end());
        for (int64_t k : ks)
        {
            auto runs = tri_runs(vs, [&](int64_t i) { return where[i] == k; });
            if (!runs.empty())
            {
                auto &dst = per[k][it->second];
                dst.insert(dst.end(), runs.begin(), runs.end());
            }
        }
    }
    int64_t T = 0, V = 0;
    for (auto &kv : per)
    {
        std::vector<std::pair<int64_t, Strip>> ms;
        for (auto &mr : kv.second)
            ms.push_back({mr.first, join_runs(mr.second)});
        auto tv = append_meshes(secs[(size_t)kv.first], ms, tu.first, tu.second, 0.0, colour);
        T += tv.first;
        V += tv.second;
    }
    NP st = world->find(0x01);
    WorldHead f = world_head(R(st).data);
    f.c[0] = (uint32_t)std::max<int64_t>(0, (int64_t)f.c[0] - old_t);
    f.c[1] = (uint32_t)std::max<int64_t>(0, (int64_t)f.c[1] - old_v);
    st->data = world_pack(f, sl_from(st->data, 64));
    fix_world_header(world, T, V);
    ro.ok = true;
    ro.bytes = world->bytes();
    ro.T = T;
    ro.V = V;
    return ro;
}

struct RoomFound
{
    Bytes ga;
    std::optional<Bytes> twin;
    Bytes gb;
};

static std::vector<RoomFound> room_level_worlds(const Bytes &name, const Bytes &ps2_data, const Bytes &psp_data)
{
    Member a(name, ps2_data), b(name, psp_data);
    std::vector<RoomFound> out;
    if (!(a.studio && b.studio))
        return out;
    for (auto &pr : match_assets(a, b).pairs)
    {
        const Asset &x = a.asset(pr.first), &y = b.asset(pr.second);
        if (!x.world || !y.world || x.world->shape.empty())
            continue;
        if (x.world->all_collision())
            continue;
        out.push_back({pr.first, twin_of(a, pr.first), pr.second});
    }
    return out;
}

static std::pair<std::set<Bytes>, std::vector<RoomFound>> room_textures(const Bytes &name, const Bytes &ps2_data,
                                                                        const Bytes &psp_data)
{
    auto found = room_level_worlds(name, ps2_data, psp_data);
    std::set<Bytes> tex;
    for (auto &f : found)
    {
        auto ms = psp_world_meshes(psp_payload(psp_data, f.gb).second);
        for (auto &m : ms.first)
            tex.insert(m.first);
    }
    return {tex, found};
}

static Bytes place_items_as_psp(const Bytes &data, const Bytes &psp_data, int64_t &moved); // port 4431 (geo_port_b.inc)

static std::optional<Bytes> room_zone(const Bytes &name, const Bytes &ps2_data, const Bytes &psp_data, const Log &log,
                                      const Rename &rename, const std::vector<RoomFound> &found)
{
    ODict<Bytes, Bytes> new_payloads;
    for (auto &f : found)
    {
        auto msb = psp_world_meshes(psp_payload(psp_data, f.gb).second);
        if (msb.first.empty())
            continue;
        if (msb.second)
            log(fmt("  %s: %lld PSP meshes not readable, left out", name.c_str(), (long long)msb.second));
        std::vector<std::pair<std::optional<Bytes>, bool>> tg{{f.ga, false}, {f.twin, true}};
        for (auto &t : tg)
        {
            if (!t.first)
                continue;
            auto hr = psp_payload(ps2_data, *t.first);
            auto ro = room_world(hr.second, msb.first, rename, t.second);
            if (!ro.ok)
                continue;
            new_payloads[*t.first] = hr.first + ro.bytes;
        }
    }
    if (new_payloads.empty())
        return std::nullopt;
    int64_t moved = 0;
    Bytes out = place_items_as_psp(rebuild_stream(ps2_data, new_payloads), psp_data, moved);
    if (moved)
        log(fmt("  %s: %lld items placed where the PSP has them (port 4431)", name.c_str(), (long long)moved));
    return out;
}

std::pair<Bytes, Bytes> psp_payload(const Bytes &data, const Bytes &guid)
{
    for (auto &c : chunks(data))
    {
        if (c.cid != 0x716)
            continue;
        Bytes p = data.substr((size_t)c.s, (size_t)(c.e - c.s));
        AssetHeader h = asset_header(p);
        if (h.guid == guid)
            return {sl(p, 0, h.off), sl_from(p, h.off)};
    }
    raise(Exc::Key, guid);
}

Bytes rebuild_stream(const Bytes &data, const ODict<Bytes, Bytes> &new_payloads)
{
    Bytes out;
    out.reserve(data.size() + 1024);
    for (auto &c : chunks(data))
    {
        Bytes p = data.substr((size_t)c.s, (size_t)(c.e - c.s));
        if (c.cid == 0x716)
        {
            AssetHeader h = asset_header(p);
            auto *np = new_payloads.get(h.guid);
            if (np)
            {
                Bytes q = *np;
                int64_t v = (int64_t)q.size() - h.off;
                if (v < 0)
                    raise(Exc::Struct, "argument out of range");
                poke<uint32_t>(q, h.off - 4, (uint32_t)v);
                p = std::move(q);
            }
        }
        pu32(out, c.cid);
        pu32(out, (uint32_t)p.size());
        pu32(out, c.ver);
        out += p;
    }
    return out;
}

// ---------------------------------------------------------------------------------------------- textures
std::vector<std::tuple<Bytes, int64_t, int64_t>> txd_textures(const Bytes &d)
{
    std::vector<std::tuple<Bytes, int64_t, int64_t>> out;
    if (d.size() < 12 || u32(d, 0) != 0x16)
        return out;
    ChunkGen g(d, 12, 12 + (int64_t)u32(d, 4));
    Chunk c;
    while (g.next(c))
    {
        if (c.cid != 0x15)
            continue;
        std::optional<Bytes> name;
        for (auto &c2 : chunks(d, c.s, c.e))
        {
            if (c2.cid == 0x02 && !name)
                name = cstr(sl(d, c2.s, c2.e));
            else if (c2.cid == 0x01 && c2.e - c2.s > 0x90 && !name && sl(d, c2.s + 0x64, c2.s + 0x68) == Bytes("\x0a\0\0\0", 4))
                name = cstr(sl(d, c2.s + 0x6C, c2.s + 0x8C));
        }
        if (name && !name->empty())
            out.emplace_back(*name, c.s - 12, c.e);
    }
    return out;
}

std::shared_ptr<Raster> ps2_raster(const Bytes &d, int64_t s, int64_t e)
{
    auto ch = chunks(d, s + 12, e);
    if (ch.size() < 4 || sl(d, ch[0].s, ch[0].s + 4) != Bytes("PS2\0", 4))
        return nullptr;
    Chunk rs = ch[3];
    auto sub = chunks(d, rs.s, rs.e);
    if (sub.size() < 2 || sub[0].e - sub[0].s != 64)
        return nullptr;
    int64_t o = sub[0].s;
    need(d, o, 64);
    auto r = std::make_shared<Raster>();
    r->w = i32(d, o);
    r->h = i32(d, o + 4);
    r->depth = i32(d, o + 8);
    r->fmt = u16(d, o + 12);
    r->ver = i16(d, o + 14);
    r->pixsize = u32(d, o + 48);
    r->palsize = u32(d, o + 52);
    r->mipval = u32(d, o + 60);
    int64_t po = sub[1].s;
    r->pix_at = po - s;
    r->pal_at = po + r->pixsize - s;
    r->pix = sl(d, po, po + r->pixsize);
    r->pal = sl(d, po + r->pixsize, po + r->pixsize + r->palsize);
    return r;
}

static int64_t swz(int64_t x, int64_t y, int64_t logw)
{
    auto Y = [&](int n) { return (y >> n) & 1; };
    x ^= (Y(1) ^ Y(2)) << 2;
    auto X = [&](int n) { return (x >> n) & 1; }; // (the lambda sees the new x, as Python's closure does)
    int64_t nx = (x & 7) | ((x >> 1) & ~(int64_t)7);
    int64_t ny = (y & 1) | ((y >> 1) & ~(int64_t)1);
    return (Y(1) | X(3) << 1) | nx << 2 | ny << (logw - 1 + 2);
}

static std::vector<int64_t> ps2_index_order(int64_t w, int64_t h, int64_t /*depth*/)
{
    int64_t logw = bit_length(w - 1);
    int64_t mask = ((int64_t)1 << (logw + 2)) - 1;
    std::vector<int64_t> order;
    order.reserve((size_t)std::max<int64_t>(0, w * h));
    for (int64_t y = 0; y < h; y++)
    {
        int64_t y0 = y & ~(int64_t)3;
        for (int64_t x = 0; x < w; x++)
            order.push_back((y0 << logw) + (swz(x, y, logw) & mask));
    }
    return order;
}

static int64_t get_px(const Bytes &buf, int64_t i, int64_t depth)
{
    if (depth == 8)
        return at(buf, i);
    return (i & 1) ? (at(buf, i >> 1) >> 4) : (at(buf, i >> 1) & 15);
}
static void put_px(Bytes &buf, int64_t i, int64_t v, int64_t depth)
{
    auto set = [&](int64_t j, int64_t val) {
        if (j < 0)
            j += (int64_t)buf.size();
        if (j < 0 || j >= (int64_t)buf.size())
            raise(Exc::Index, "bytearray index out of range");
        if (val < 0 || val > 255)
            raise(Exc::Value, "byte must be in range(0, 256)");
        buf[(size_t)j] = (char)val;
    };
    if (depth == 8)
        set(i, v);
    else
    {
        int64_t j = i >> 1;
        int64_t cur = at(buf, j);
        set(j, (i & 1) ? ((cur & 0x0F) | (v << 4)) : ((cur & 0xF0) | v));
    }
}

// geo_port._psp_direct_texture (port 4444): a PSP 16 / 32-bit texture (raster struct b) as an 8-bit palette one, or
// none: its most used colours (5-5-5-4 bits; a popularity palette, ties in first-seen order), each pixel the nearest
static std::shared_ptr<Tex> psp_direct_texture(const Bytes &b, int64_t w, int64_t h, int64_t dep)
{
    uint32_t fmt = u32(b, 0) & 0xF00;
    int64_t bpp = dep / 8, rowb = w * bpp, stride = std::max<int64_t>(16, rowb);
    Bytes px = sl_from(b, 0xAC);
    if (h % 8 || (int64_t)px.size() < stride * h || !(fmt == 0x100 || fmt == 0x200 || fmt == 0x300 || fmt == 0x500))
        return nullptr;
    Bytes lin((size_t)(stride * h), '\0');
    int64_t src = 0;
    for (int64_t by = 0; by < h; by += 8)
        for (int64_t bx = 0; bx < stride / 16; bx++)
            for (int64_t yy = 0; yy < 8; yy++)
            {
                int64_t o = (by + yy) * stride + bx * 16;
                slice_assign(lin, o, o + 16, sl(px, src, src + 16));
                src += 16;
            }
    using C4 = std::array<int64_t, 4>;
    auto colour = [&](int64_t o) -> C4
    {
        if (dep == 32) // 8888
        {
            Bytes q = sl(lin, o, o + 4);
            if (q.size() < 4)
                raise(Exc::Index, "tuple index out of range"); // (a short tuple: c[3] in key)
            return {(uint8_t)q[0], (uint8_t)q[1], (uint8_t)q[2], (uint8_t)q[3]};
        }
        int64_t v = at(lin, o) | at(lin, o + 1) << 8;
        if (fmt == 0x200) // 565
            return {(v & 31) * 255 / 31, ((v >> 5) & 63) * 255 / 63, ((v >> 11) & 31) * 255 / 31, 255};
        if (fmt == 0x100) // 1555
            return {(v & 31) * 255 / 31, ((v >> 5) & 31) * 255 / 31, ((v >> 10) & 31) * 255 / 31, (v >> 15) ? 255 : 0};
        return {(v & 15) * 17, ((v >> 4) & 15) * 17, ((v >> 8) & 15) * 17, (v >> 12) * 17}; // 4444
    };
    std::vector<C4> cols;
    cols.reserve((size_t)(w * h));
    for (int64_t y = 0; y < h; y++)
        for (int64_t x = 0; x < w; x++)
            cols.push_back(colour(y * stride + x * bpp));
    auto key = [](const C4 &c) -> C4 { return {c[0] >> 3, c[1] >> 3, c[2] >> 3, c[3] >> 4}; };
    std::map<C4, size_t> slot; // a Counter: first-seen order
    std::vector<std::pair<C4, int64_t>> use;
    for (auto &c : cols)
    {
        C4 k = key(c);
        auto it = slot.find(k);
        if (it == slot.end())
        {
            slot[k] = use.size();
            use.push_back({k, 1});
        }
        else
            use[it->second].second++;
    }
    std::vector<std::pair<C4, int64_t>> ranked = use; // most_common(256): by count, ties as first seen
    std::stable_sort(ranked.begin(), ranked.end(), [](const auto &x, const auto &y) { return x.second > y.second; });
    if (ranked.size() > 256)
        ranked.resize(256);
    auto t = std::make_shared<Tex>();
    for (auto &r : ranked)
    {
        const C4 &k = r.first;
        Bytes e4;
        e4 += (char)(uint8_t)((k[0] << 3) | 4);
        e4 += (char)(uint8_t)((k[1] << 3) | 4);
        e4 += (char)(uint8_t)((k[2] << 3) | 4);
        e4 += (char)(uint8_t)std::min<int64_t>(255, k[3] * 17);
        t->pal.push_back(e4);
    }
    std::map<C4, int64_t> near;
    for (auto &u : use)
    {
        const C4 &k = u.first;
        int64_t best = -1, bd = 0;
        for (size_t j = 0; j < ranked.size(); j++)
        {
            int64_t d = 0;
            for (int q = 0; q < 4; q++)
                d += (k[q] - ranked[j].first[q]) * (k[q] - ranked[j].first[q]);
            if (best < 0 || d < bd)
                best = (int64_t)j, bd = d;
        }
        if (best < 0)
            raise(Exc::Value, "min() arg is an empty sequence");
        near[k] = best;
    }
    t->idx.reserve(cols.size());
    for (auto &c : cols)
        t->idx.push_back(near[key(c)]);
    while (t->pal.size() < 256)
        t->pal.push_back(Bytes(4, '\0'));
    t->name = cstr(b.substr(0x6C, 0x20));
    t->w = w;
    t->h = h;
    t->depth = 8;
    t->fa = u32(b, 0x68);
    return t;
}

std::shared_ptr<Tex> psp_texture(const Bytes &d, int64_t s, int64_t e)
{
    auto ch = chunks(d, s + 12, e);
    if (ch.empty() || ch[0].cid != 0x01)
        return nullptr;
    Bytes b = sl(d, ch[0].s, ch[0].e);
    if (b.size() < 0xAC || b.substr(0x64, 4) != Bytes("\x0a\0\0\0", 4))
        return nullptr;
    int64_t w = u16(b, 4), h = u16(b, 6);
    int64_t dep = (uint8_t)b[8];
    // port 4444: also narrow textures (a row under 16 bytes: the PSP's buffer is padded to 16 bytes a row) and 16 /
    // 32-bit ones (made 8-bit palette textures: psp_direct_texture)
    if (dep == 16 || dep == 32)
        return psp_direct_texture(b, w, h, dep);
    if (dep != 4 && dep != 8)
        return nullptr;
    int64_t n = dep == 4 ? 16 : 256;
    auto t = std::make_shared<Tex>();
    for (int64_t i = 0; i < n; i++)
        t->pal.push_back(sl(b, 0xAC + 4 * i, 0xAC + 4 * i + 4));
    Bytes px = sl_from(b, 0xAC + 4 * n);
    int64_t rowb = w * dep / 8;
    int64_t stride = std::max<int64_t>(16, rowb); // (port 4444: the padded row)
    if (h % 8 || (int64_t)px.size() < stride * h)
        return nullptr;
    Bytes lin((size_t)(stride * h), '\0');
    int64_t src = 0;
    for (int64_t by = 0; by < h; by += 8)
        for (int64_t bx = 0; bx < stride / 16; bx++)
            for (int64_t yy = 0; yy < 8; yy++)
            {
                int64_t o = (by + yy) * stride + bx * 16;
                slice_assign(lin, o, o + 16, sl(px, src, src + 16));
                src += 16;
            }
    int64_t per_row = stride * 8 / dep; // pixels a padded row holds
    t->idx.reserve((size_t)(w * h));
    for (int64_t y = 0; y < h; y++)
        for (int64_t x = 0; x < w; x++)
            t->idx.push_back(get_px(lin, y * per_row + x, dep));
    t->name = cstr(b.substr(0x6C, 0x20));
    t->w = w;
    t->h = h;
    t->depth = dep;
    t->fa = u32(b, 0x68);
    return t;
}

static int64_t comp(const Bytes &c, int k) // c[k] of a colour tuple (IndexError)
{
    if (k >= (int64_t)c.size())
        raise(Exc::Index, "tuple index out of range");
    return (uint8_t)c[(size_t)k];
}

Bytes ps2_texture_chunk(const Tex &t, const Bytes &name, const Template &tmpl)
{
    const Bytes &tb = tmpl.first;
    const Raster &r = R(tmpl.second);
    int64_t w = t.w, h = t.h, dep = t.depth;
    auto order = ps2_index_order(w, h, dep);
    Bytes img = sl_from(r.pix, 80);
    for (size_t i = 0; i < t.idx.size(); i++)
    {
        if (i >= order.size())
            raise(Exc::Index, "list index out of range");
        put_px(img, order[i], t.idx[i], dep);
    }
    size_t n = t.pal.size();
    std::vector<Bytes> cols;
    for (auto &c : t.pal)
    {
        Bytes x;
        x.push_back((char)comp(c, 0));
        x.push_back((char)comp(c, 1));
        x.push_back((char)comp(c, 2));
        x.push_back((char)(comp(c, 3) * 128 / 255));
        cols.push_back(x);
    }
    if (n == 256)
    {
        std::vector<Bytes> c2(256);
        for (int i = 0; i < 256; i++)
            c2[i] = ((i & 0x18) == 0x08 || (i & 0x18) == 0x10) ? cols[i ^ 0x18] : cols[i];
        cols = c2;
    }
    Bytes pal = r.pal;
    Bytes pj;
    for (auto &c : cols)
        pj += c;
    slice_assign(pal, 80, 80 + 4 * (int64_t)n, pj);
    auto ch = chunks(tb, 12, (int64_t)tb.size());
    if (ch.size() < 4)
        raise(Exc::Index, "list index out of range");
    Chunk rs = ch[3];
    std::optional<Chunk> ext;
    if (ch.size() > 4)
        ext = ch[4];
    Bytes raster = sl(tb, rs.s - 12, rs.e);
    int64_t base = rs.s - 12;
    slice_assign(raster, r.pix_at + 80 - base, r.pix_at + 80 - base + (int64_t)img.size(), img);
    slice_assign(raster, r.pal_at - base, r.pal_at - base + (int64_t)pal.size(), pal);
    Bytes nm = sl(name, 0, 31) + Bytes(1, '\0');
    while (nm.size() % 4)
        nm.push_back('\0');
    Bytes fa;
    pu32(fa, t.fa);
    Bytes body = chunk(0x01, Bytes("PS2\0", 4) + fa) + chunk(0x02, nm) + chunk(0x02, Bytes(4, '\0')) + raster +
                 (ext ? sl(tb, ext->s - 12, ext->e) : chunk(0x03, Bytes()));
    return chunk(0x15, body);
}

Bytes txd_add(const Bytes &d, const std::vector<Bytes> &chunks_)
{
    if (chunks_.empty())
        return d;
    auto sub = chunks(d, 12, 12 + (int64_t)u32(d, 4));
    if (sub.empty())
        raise(Exc::Index, "list index out of range");
    Chunk st = sub[0];
    need(d, st.s, 4);
    uint32_t count = u16(d, st.s), dev = u16(d, st.s + 2);
    if (count + chunks_.size() > 0xFFFF)
        raise(Exc::Struct, "ushort format requires 0 <= number <= 65535");
    Bytes h;
    pu16(h, (uint16_t)(count + chunks_.size()));
    pu16(h, (uint16_t)dev);
    Bytes head = chunk(0x01, h + sl(d, st.s + 4, st.e), st.ver);
    Bytes tex, rest;
    for (size_t i = 1; i < sub.size(); i++)
        (sub[i].cid == 0x15 ? tex : rest) += sl(d, sub[i].s - 12, sub[i].e);
    Bytes all;
    for (auto &c : chunks_)
        all += c;
    return chunk(0x16, head + tex + all + rest, u32(d, 8));
}

TexLib::TexLib(const Members &m, bool ps2) : members(m)
{
    for (auto &n : m.names())
    {
        if (!ends(n, ".txd"))
            continue;
        std::shared_ptr<const Bytes> dp;
        try
        {
            dp = m.get(n);
        }
        catch (PyError &)
        {
            continue;
        }
        const Bytes &d = *dp;
        for (auto &t : txd_textures(d))
        {
            Bytes key = lower(std::get<0>(t));
            if (!by_name.count(key))
                by_name[key] = {n, std::get<1>(t), std::get<2>(t), std::get<0>(t)};
            if (ps2)
            {
                auto r = ps2_raster(d, std::get<1>(t), std::get<2>(t));
                if (r && r->ver == 2 && r->mipval == 0 && (r->fmt == 0x4504 || r->fmt == 0x2504))
                {
                    std::array<int64_t, 3> k = {r->w, r->h, r->depth};
                    if (!templates.count(k))
                        templates[k] = std::make_tuple(n, std::get<1>(t), std::get<2>(t));
                }
            }
        }
    }
}

Bytes TexLib::chunk(const Bytes &key) const
{
    auto it = by_name.find(key);
    if (it == by_name.end())
        raise(Exc::Key, key);
    return sl(*members.get(it->second.m), it->second.s, it->second.e);
}

std::optional<Template> TexLib::tmpl(int64_t w, int64_t h, int64_t depth) const
{
    auto it = templates.find({w, h, depth});
    if (it == templates.end())
        return std::nullopt;
    Bytes tb = sl(*members.get(std::get<0>(it->second)), std::get<1>(it->second), std::get<2>(it->second));
    auto r = ps2_raster(tb, 0, (int64_t)tb.size());
    return Template{tb, r};
}
#include "geo_port_b.inc"
} // namespace pt
